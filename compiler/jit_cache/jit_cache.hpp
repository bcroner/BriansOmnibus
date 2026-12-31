#pragma once
// Cache of translated blocks, indexed by every guest page a block's bytes touch, so that a write
// to any of those pages (reported by the SMC trap) drops the block.
#include "lifter.hpp"
#include <cstdint>
#include <span>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace omnibus::compiler {

struct TranslationCacheEntry {
    uint64_t                 guest_pc = 0;
    uint64_t                 guest_len = 0;
    SourceISA                isa{};
    std::vector<uint32_t>    host_rv64_code;
    size_t                   entry_offset = 0;
    std::vector<std::string> problems;       // instructions that could not be translated
    uint64_t                 use_count = 0;
};

class DynamicJITCache {
public:
    static constexpr uint64_t PAGE_SIZE = 4096;

    explicit DynamicJITCache(MultiISALifter lifter = MultiISALifter{}) : lifter_(std::move(lifter)) {}

    // The reference stays valid until the entry is invalidated.
    const TranslationCacheEntry& lookup_or_translate(SourceISA isa, uint64_t guest_pc, std::span<const uint8_t> guest_bytes) {
        if (auto it = cache_.find(guest_pc); it != cache_.end()) {
            if (it->second.isa == isa) { ++hits_; ++it->second.use_count; return it->second; }
            erase(it);
        }
        ++misses_;
        LiftedBlock b = lifter_.lift(isa, guest_pc, guest_bytes);
        auto it = cache_.emplace(guest_pc, TranslationCacheEntry{guest_pc, guest_bytes.size(), isa, std::move(b.rv64_code), b.entry_offset, std::move(b.problems), 1}).first;
        for_pages(it->second, [&](uint64_t p) { page_index_[p].insert(guest_pc); });
        return it->second;
    }

    size_t invalidate_guest_page(uint64_t write_addr) {
        auto pit = page_index_.find(write_addr / PAGE_SIZE);
        if (pit == page_index_.end()) return 0;
        const std::vector<uint64_t> victims(pit->second.begin(), pit->second.end());
        for (uint64_t pc : victims) erase(cache_.find(pc));
        evictions_ += victims.size();
        return victims.size();
    }

    [[nodiscard]] bool contains(uint64_t guest_pc) const { return cache_.count(guest_pc) != 0; }
    [[nodiscard]] size_t size() const noexcept { return cache_.size(); }
    [[nodiscard]] uint64_t hits() const noexcept { return hits_; }
    [[nodiscard]] uint64_t misses() const noexcept { return misses_; }
    [[nodiscard]] uint64_t evictions() const noexcept { return evictions_; }

private:
    using Map = std::unordered_map<uint64_t, TranslationCacheEntry>;
    template <class Fn> static void for_pages(const TranslationCacheEntry& e, Fn&& fn) {
        if (e.guest_len == 0) return;
        for (uint64_t p = e.guest_pc / PAGE_SIZE, last = (e.guest_pc + e.guest_len - 1) / PAGE_SIZE;; ++p) { fn(p); if (p == last) break; }
    }
    void erase(Map::iterator it) {
        for_pages(it->second, [&](uint64_t p) {
            auto pit = page_index_.find(p);
            if (pit == page_index_.end()) return;
            pit->second.erase(it->first);
            if (pit->second.empty()) page_index_.erase(pit);
        });
        cache_.erase(it);
    }

    MultiISALifter lifter_;
    Map            cache_;
    std::unordered_map<uint64_t, std::unordered_set<uint64_t>> page_index_;
    uint64_t       hits_ = 0, misses_ = 0, evictions_ = 0;
};

} // namespace omnibus::compiler
