#pragma once
#include <algorithm>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace omnibus::hypervisor {

// Lossless RAM snapshot: all-zero pages shrink to 3 bytes, every other page is stored as it is.
class IgdcSnapshotCompressor {
public:
    static constexpr uint32_t MAGIC     = 0x43444749u;
    static constexpr size_t   PAGE_SIZE = 4096;

    [[nodiscard]] static std::vector<uint8_t> compress_snapshot(std::span<const uint8_t> raw_mem) {
        std::vector<uint8_t> out;
        out.reserve(16 + raw_mem.size() / 2);
        append_u32(out, MAGIC);
        append_u64(out, raw_mem.size());

        for (size_t offset = 0; offset < raw_mem.size(); offset += PAGE_SIZE) {
            size_t len = std::min(PAGE_SIZE, raw_mem.size() - offset);
            auto page = raw_mem.subspan(offset, len);
            if (is_zero_page(page)) {
                out.push_back(0x00);
                append_u16(out, static_cast<uint16_t>(len));
            } else {
                out.push_back(0x01);
                append_u16(out, static_cast<uint16_t>(len));
                out.insert(out.end(), page.begin(), page.end());
            }
        }
        return out;
    }

    [[nodiscard]] static std::vector<uint8_t> decompress_snapshot(std::span<const uint8_t> blob) {
        if (blob.size() < 12 || read_u32(blob, 0) != MAGIC) throw std::runtime_error("Invalid IGDC magic");
        const uint64_t total = read_u64(blob, 4);
        // A valid blob spends at least 3 bytes per page, which bounds what the header may claim.
        if (total > (blob.size() - 12) / 3 * PAGE_SIZE) throw std::runtime_error("IGDC size field does not match the data");
        std::vector<uint8_t> restored;
        restored.reserve(static_cast<size_t>(total));

        size_t pos = 12;
        while (pos < blob.size()) {
            uint8_t tag = blob[pos++];
            if (pos + 2 > blob.size()) throw std::runtime_error("Truncated IGDC chunk");
            uint16_t len = read_u16(blob, pos);
            pos += 2;
            if (len == 0 || len > PAGE_SIZE || len > total - restored.size()) throw std::runtime_error("Bad IGDC chunk length");
            if (tag == 0x00) {
                restored.insert(restored.end(), len, 0x00);
            } else if (tag == 0x01) {
                if (pos + len > blob.size()) throw std::runtime_error("Truncated IGDC data");
                restored.insert(restored.end(), blob.begin() + pos, blob.begin() + pos + len);
                pos += len;
            } else {
                throw std::runtime_error("Unknown IGDC tag");
            }
        }
        if (restored.size() != total) throw std::runtime_error("Truncated IGDC snapshot");
        return restored;
    }

private:
    static bool is_zero_page(std::span<const uint8_t> p) noexcept {
        for (uint8_t b : p) if (b != 0) return false;
        return true;
    }
    static void append_u16(std::vector<uint8_t>& v, uint16_t x) {
        v.push_back(uint8_t(x & 0xFF)); v.push_back(uint8_t((x >> 8) & 0xFF));
    }
    static void append_u32(std::vector<uint8_t>& v, uint32_t x) {
        for (int i = 0; i < 4; ++i) v.push_back(uint8_t((x >> (i * 8)) & 0xFF));
    }
    static void append_u64(std::vector<uint8_t>& v, uint64_t x) {
        for (int i = 0; i < 8; ++i) v.push_back(uint8_t((x >> (i * 8)) & 0xFF));
    }
    static uint16_t read_u16(std::span<const uint8_t> b, size_t o) {
        return uint16_t(b[o]) | (uint16_t(b[o + 1]) << 8);
    }
    static uint32_t read_u32(std::span<const uint8_t> b, size_t o) {
        uint32_t r = 0;
        for (int i = 0; i < 4; ++i) r |= (uint32_t(b[o + i]) << (i * 8));
        return r;
    }
    static uint64_t read_u64(std::span<const uint8_t> b, size_t o) {
        uint64_t r = 0;
        for (int i = 0; i < 8; ++i) r |= (uint64_t(b[o + i]) << (i * 8));
        return r;
    }
};

} // namespace omnibus::hypervisor
