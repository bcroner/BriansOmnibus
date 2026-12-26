#pragma once
#include "omnibus_lifter.hpp"
#include <cstdint>
#include <span>
#include <unordered_map>
#include <vector>

namespace omnibus::compiler {

struct TranslationCacheEntry {
    uint64_t              guest_pc;
    uint64_t              guest_page_addr;
    SourceISA             isa;
    std::vector<uint32_t> host_rv64_code;
    uint64_t              hit_count = 0;
};

class DynamicJITCache {
public:
    static constexpr uint64_t PAGE_SIZE = 4096;

    explicit DynamicJITCache(MultiISALifter lifter = {}) : lifter_(std::move(lifter)) {}

    [[nodiscard]] const TranslationCacheEntry& lookup_or_translate(
        SourceISA isa, uint64_t guest_pc, std::span<const uint8_t> guest_bytes)
    {
        auto it = cache_.find(guest_pc);
        if (it != cache_.end() && it->second.isa == isa) {
            it->second.hit_count++;
            return it->second;
        }
        LiftedBlock lifted = lifter_.lift(isa, guest_pc, guest_bytes);
        uint64_t page_base = guest_pc & ~(PAGE_SIZE - 1);
        TranslationCacheEntry entry{guest_pc, page_base, isa, std::move(lifted.rv64_code), 1};
        auto [inserted_it, _] = cache_.insert_or_assign(guest_pc, std::move(entry));
        page_index_[page_base].push_back(guest_pc);
        return inserted_it->second;
    }

    size_t invalidate_guest_page(uint64_t write_addr) {
        uint64_t page_base = write_addr & ~(PAGE_SIZE - 1);
        auto pit = page_index_.find(page_base);
        if (pit == page_index_.end()) return 0;
        size_t evicted = 0;
        for (uint64_t pc : pit->second) evicted += cache_.erase(pc);
        page_index_.erase(pit);
        return evicted;
    }

    [[nodiscard]] size_t size() const noexcept { return cache_.size(); }

private:
    MultiISALifter lifter_;
    std::unordered_map<uint64_t, TranslationCacheEntry> cache_;
    std::unordered_map<uint64_t, std::vector<uint64_t>> page_index_;
};

} // namespace omnibus::compiler
