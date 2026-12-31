#pragma once
// A small io_uring queue on the raw system calls (no liburing). Where the kernel or a container
// policy does not allow io_uring, and on other systems, requests run synchronously instead.
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>
#include <unistd.h>
#if defined(__linux__)
#include <atomic>
#include <linux/io_uring.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#endif

namespace omnibus::hypervisor {

enum class IoOp : uint8_t { Nop = 0, Read = 22, Write = 23 };       // IORING_OP_* values

struct IoUringSqe {
    IoOp     opcode = IoOp::Nop;
    int32_t  fd = -1;
    uint64_t off = 0;
    uint64_t addr = 0;             // host buffer
    uint32_t len = 0;
    uint64_t user_data = 0;
};
struct IoUringCqe { uint64_t user_data; int32_t res; };             // res: bytes, or -errno

class IoUringQueue {
public:
    explicit IoUringQueue(unsigned entries = 64) { setup(entries); }
    ~IoUringQueue() { teardown(); }
    IoUringQueue(const IoUringQueue&) = delete;
    IoUringQueue& operator=(const IoUringQueue&) = delete;

    [[nodiscard]] bool uses_kernel_ring() const noexcept { return fd_ >= 0; }
    [[nodiscard]] size_t in_flight() const noexcept { return in_flight_; }

    void submit(const IoUringSqe& s) {
#if defined(__linux__)
        if (fd_ >= 0) {
            // Never more in flight than the completion ring holds.
            if (in_flight_ >= entries_) throw std::runtime_error("io_uring queue is full: reap completions first");
            unsigned tail = *sq_tail_, slot = tail & *sq_mask_;
            io_uring_sqe& e = sqes_[slot];
            std::memset(&e, 0, sizeof e);
            e.opcode = static_cast<uint8_t>(s.opcode); e.fd = s.fd; e.off = s.off; e.addr = s.addr; e.len = s.len; e.user_data = s.user_data;
            sq_array_[slot] = slot;
            std::atomic_ref<unsigned>(*sq_tail_).store(tail + 1, std::memory_order_release);
            while (::syscall(__NR_io_uring_enter, fd_, 1U, 0U, 0U, nullptr, 0) < 0)
                if (errno != EINTR && errno != EAGAIN) throw std::runtime_error(std::string("io_uring_enter: ") + std::strerror(errno));
            ++in_flight_;
            return;
        }
#endif
        ssize_t r = 0;
        do {
            if (s.opcode == IoOp::Read) r = ::pread(s.fd, reinterpret_cast<void*>(s.addr), s.len, static_cast<off_t>(s.off));
            else if (s.opcode == IoOp::Write) r = ::pwrite(s.fd, reinterpret_cast<const void*>(s.addr), s.len, static_cast<off_t>(s.off));
        } while (r < 0 && errno == EINTR);
        done_.push_back({s.user_data, r < 0 ? -errno : static_cast<int32_t>(r)});
        ++in_flight_;
    }

    // Returns finished requests; with wait = true blocks until at least one has finished.
    std::vector<IoUringCqe> reap(bool wait = false) {
        std::vector<IoUringCqe> out;
#if defined(__linux__)
        if (fd_ >= 0) {
            for (;;) {
                unsigned head = *cq_head_, tail = std::atomic_ref<unsigned>(*cq_tail_).load(std::memory_order_acquire);
                for (; head != tail; ++head) { const io_uring_cqe& c = cqes_[head & *cq_mask_]; out.push_back({c.user_data, c.res}); }
                std::atomic_ref<unsigned>(*cq_head_).store(head, std::memory_order_release);
                if (!out.empty() || !wait || in_flight_ == 0) break;
                if (::syscall(__NR_io_uring_enter, fd_, 0U, 1U, IORING_ENTER_GETEVENTS, nullptr, 0) < 0 && errno != EINTR)
                    throw std::runtime_error(std::string("io_uring_enter: ") + std::strerror(errno));
            }
            in_flight_ -= out.size();
            return out;
        }
#endif
        (void)wait;
        out.swap(done_);
        in_flight_ -= out.size();
        return out;
    }

private:
    int fd_ = -1;
    size_t in_flight_ = 0;
    std::vector<IoUringCqe> done_;
#if defined(__linux__)
    unsigned entries_ = 0;
    void *ring_ = MAP_FAILED, *cring_ = MAP_FAILED, *sqe_mem_ = MAP_FAILED;
    size_t ring_len_ = 0, cring_len_ = 0, sqe_len_ = 0;
    unsigned *sq_tail_ = nullptr, *sq_mask_ = nullptr, *sq_array_ = nullptr, *cq_head_ = nullptr, *cq_tail_ = nullptr, *cq_mask_ = nullptr;
    io_uring_sqe* sqes_ = nullptr;
    io_uring_cqe* cqes_ = nullptr;

    void setup(unsigned entries) {
        io_uring_params p{};
        fd_ = static_cast<int>(::syscall(__NR_io_uring_setup, entries, &p));
        if (fd_ < 0) { fd_ = -1; return; }
        ring_len_ = p.sq_off.array + p.sq_entries * sizeof(unsigned);
        cring_len_ = p.cq_off.cqes + p.cq_entries * sizeof(io_uring_cqe);
        sqe_len_ = p.sq_entries * sizeof(io_uring_sqe);
        auto map = [&](size_t n, off_t what) { return ::mmap(nullptr, n, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_POPULATE, fd_, what); };
        ring_ = map(ring_len_, IORING_OFF_SQ_RING);
        cring_ = map(cring_len_, IORING_OFF_CQ_RING);
        sqe_mem_ = map(sqe_len_, IORING_OFF_SQES);
        if (ring_ == MAP_FAILED || cring_ == MAP_FAILED || sqe_mem_ == MAP_FAILED) { teardown(); return; }
        auto at = [](void* b, unsigned o) { return reinterpret_cast<unsigned*>(static_cast<char*>(b) + o); };
        sq_tail_ = at(ring_, p.sq_off.tail); sq_mask_ = at(ring_, p.sq_off.ring_mask); sq_array_ = at(ring_, p.sq_off.array);
        cq_head_ = at(cring_, p.cq_off.head); cq_tail_ = at(cring_, p.cq_off.tail); cq_mask_ = at(cring_, p.cq_off.ring_mask);
        cqes_ = reinterpret_cast<io_uring_cqe*>(static_cast<char*>(cring_) + p.cq_off.cqes);
        sqes_ = static_cast<io_uring_sqe*>(sqe_mem_);
        entries_ = p.sq_entries;
    }
    void teardown() noexcept {
        if (ring_ != MAP_FAILED) ::munmap(ring_, ring_len_);
        if (cring_ != MAP_FAILED) ::munmap(cring_, cring_len_);
        if (sqe_mem_ != MAP_FAILED) ::munmap(sqe_mem_, sqe_len_);
        if (fd_ >= 0) ::close(fd_);
        ring_ = cring_ = sqe_mem_ = MAP_FAILED;
        fd_ = -1;
    }
#else
    void setup(unsigned) {}
    void teardown() noexcept {}
#endif
};

} // namespace omnibus::hypervisor
