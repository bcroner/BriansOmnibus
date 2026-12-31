#pragma once
// PE32+ (Windows) and 64-bit Mach-O (macOS) loader: headers, sections or segments, exports or
// symbols, and PE base relocations. Every offset is checked; malformed input throws.
#include <algorithm>
#include <cstdint>
#include <map>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

namespace omnibus::compiler {

enum class SourceISA : uint8_t { X86_64, ARM64 };
enum class BinaryFormat : uint8_t { PE_COFF, MACH_O };

struct LoadedExecutable {
    BinaryFormat                    format{};
    SourceISA                       target_isa{};
    uint64_t                        load_address = 0;     // where image[0] is meant to live
    uint64_t                        entry_point = 0;      // absolute, 0 if there is none
    uint64_t                        text_start = 0;       // absolute bounds of executable code
    uint64_t                        text_end = 0;
    std::vector<uint8_t>            image;
    std::map<std::string, uint64_t> symbols;              // exported functions, absolute
    std::vector<uint64_t>           code_pointers;        // relocated words that point into the code
    size_t                          imports = 0;          // import descriptors (nothing resolves them)
};

class UniversalBinaryLoader {
public:
    static constexpr uint64_t kPreferred = ~0ull;
    static constexpr size_t   kMaxImage  = size_t{256} << 20;

    [[nodiscard]] static LoadedExecutable parse(std::span<const uint8_t> f, uint64_t load_at = kPreferred) {
        if (f.size() >= 2 && f[0] == 'M' && f[1] == 'Z') return parse_pe(f, load_at);
        if (f.size() >= 4 && u32(f, 0) == 0xFEEDFACFu) return parse_macho(f, load_at);
        throw std::runtime_error("not a PE32+ or 64-bit Mach-O file");
    }

private:
    using Bytes = std::span<const uint8_t>;
    static void need(Bytes b, uint64_t o, uint64_t n) {
        if (o > b.size() || n > b.size() - o) throw std::runtime_error("truncated or malformed executable");
    }
    template <int N> static uint64_t le(Bytes b, uint64_t o) {
        need(b, o, N);
        uint64_t v = 0;
        for (int i = 0; i < N; ++i) v |= static_cast<uint64_t>(b[o + static_cast<uint64_t>(i)]) << (8 * i);
        return v;
    }
    static uint16_t u16(Bytes b, uint64_t o) { return static_cast<uint16_t>(le<2>(b, o)); }
    static uint32_t u32(Bytes b, uint64_t o) { return static_cast<uint32_t>(le<4>(b, o)); }
    static uint64_t u64(Bytes b, uint64_t o) { return le<8>(b, o); }
    static std::string cstr(Bytes b, uint64_t o, size_t max = 1024) {
        std::string s;
        for (;; ++o) {
            need(b, o, 1);
            if (b[o] == 0) return s;
            s += static_cast<char>(b[o]);
            if (s.size() > max) throw std::runtime_error("name too long in executable");
        }
    }
    static bool is_linkedit(Bytes b, uint64_t o) {
        static constexpr char name[] = "__LINKEDIT";
        need(b, o, 16);
        for (size_t i = 0; i < sizeof name; ++i) if (b[o + i] != static_cast<uint8_t>(name[i])) return false;
        return true;
    }
    static void put(LoadedExecutable& x, uint64_t rva, Bytes f, uint64_t off, uint64_t n) {
        need(f, off, n);
        need(x.image, rva, n);
        std::copy_n(f.begin() + static_cast<std::ptrdiff_t>(off), n, x.image.begin() + static_cast<std::ptrdiff_t>(rva));
    }
    static void add_text(LoadedExecutable& x, uint64_t lo, uint64_t hi) {
        if (x.text_end == 0) { x.text_start = lo; x.text_end = hi; }
        else { x.text_start = std::min(x.text_start, lo); x.text_end = std::max(x.text_end, hi); }
    }

    static LoadedExecutable parse_pe(Bytes f, uint64_t load_at) {
        LoadedExecutable x;
        x.format = BinaryFormat::PE_COFF;
        uint64_t pe = u32(f, 0x3C);
        if (u32(f, pe) != 0x00004550u) throw std::runtime_error("bad PE signature");
        switch (u16(f, pe + 4)) {
            case 0x8664: x.target_isa = SourceISA::X86_64; break;
            case 0xAA64: x.target_isa = SourceISA::ARM64; break;
            default: throw std::runtime_error("PE machine type is neither x86-64 nor ARM64");
        }
        uint16_t nsec = u16(f, pe + 6), optsz = u16(f, pe + 20);
        uint64_t opt = pe + 24;
        if (u16(f, opt) != 0x20B) throw std::runtime_error("not a PE32+ image");
        uint32_t entry = u32(f, opt + 16);
        uint64_t preferred = u64(f, opt + 24);
        uint32_t size = u32(f, opt + 56), hdrs = u32(f, opt + 60), ndir = u32(f, opt + 108);
        if (size == 0 || size > kMaxImage) throw std::runtime_error("unreasonable PE image size");
        x.image.assign(size, 0);
        x.load_address = load_at == kPreferred ? preferred : load_at;
        put(x, 0, f, 0, std::min<uint64_t>({hdrs, size, f.size()}));
        for (unsigned i = 0; i < nsec; ++i) {
            uint64_t s = opt + optsz + 40ull * i;
            uint32_t vsz = u32(f, s + 8), rva = u32(f, s + 12), rsz = u32(f, s + 16), raw = u32(f, s + 20), ch = u32(f, s + 36);
            uint32_t n = vsz ? std::min(vsz, rsz) : rsz;
            if (n && !(ch & 0x80)) put(x, rva, f, raw, n);
            if (ch & 0x20000000) {
                uint64_t len = vsz ? vsz : rsz;
                need(x.image, rva, len);
                add_text(x, x.load_address + rva, x.load_address + rva + len);
            }
        }
        if (entry) x.entry_point = x.load_address + entry;
        auto dir = [&](unsigned k) -> std::pair<uint32_t, uint32_t> {
            if (k >= ndir || 112 + 8ull * k + 8 > optsz) return {0, 0};
            return {u32(f, opt + 112 + 8ull * k), u32(f, opt + 116 + 8ull * k)};
        };
        Bytes im(x.image);
        if (auto [rva, sz] = dir(0); rva && sz) {                                      // exports
            uint32_t names = u32(im, rva + 24), nfunc = u32(im, rva + 20);
            uint32_t funcs = u32(im, rva + 28), nametab = u32(im, rva + 32), ords = u32(im, rva + 36);
            for (uint32_t i = 0; i < names; ++i) {
                uint16_t ord = u16(im, ords + 2ull * i);
                if (ord >= nfunc) throw std::runtime_error("bad PE export ordinal");
                uint64_t a = x.load_address + u32(im, funcs + 4ull * ord);
                if (a >= x.text_start && a < x.text_end) x.symbols[cstr(im, u32(im, nametab + 4ull * i))] = a;
            }
        }
        if (auto [rva, sz] = dir(1); rva && sz)
            for (uint64_t d = rva; u32(im, d + 12) != 0; d += 20) ++x.imports;
        uint64_t delta = x.load_address - preferred;
        if (auto [rva, sz] = dir(5); rva && sz) {                                      // base relocations
            for (uint64_t p = rva, end = uint64_t{rva} + sz; p + 8 <= end;) {
                uint32_t page = u32(im, p), len = u32(im, p + 4);
                if (len < 8 || p + len > end) throw std::runtime_error("bad PE relocation block");
                for (uint64_t e = p + 8; e + 2 <= p + len; e += 2) {
                    uint16_t v = u16(im, e);
                    if (v >> 12 == 0) continue;
                    if (v >> 12 != 10) throw std::runtime_error("unsupported PE relocation type");
                    uint64_t at = uint64_t{page} + (v & 0xFFF), val = u64(im, at) + delta;
                    for (int b = 0; b < 8; ++b) x.image[at + static_cast<uint64_t>(b)] = static_cast<uint8_t>(val >> (8 * b));
                    if (val >= x.text_start && val < x.text_end) x.code_pointers.push_back(val);
                }
                p += len;
            }
        } else if (delta != 0 && (u16(f, pe + 22) & 1)) {
            throw std::runtime_error("PE image has no relocations and cannot be moved");
        }
        return x;
    }

    // LC_DYLD_INFO rebase byte code
    template <class Fn> static void apply_rebases(Bytes f, uint64_t p, uint64_t len, Fn&& at) {
        need(f, p, len);
        const uint64_t end = p + len;
        auto uleb = [&] {
            uint64_t v = 0;
            for (int s = 0;; s += 7) {
                if (p >= end || s > 63) throw std::runtime_error("bad Mach-O rebase data");
                uint8_t b = f[p++];
                v |= static_cast<uint64_t>(b & 127) << s;
                if (!(b & 128)) return v;
            }
        };
        uint32_t seg = 0; uint64_t off = 0;
        auto run = [&](uint64_t n, uint64_t skip) {
            if (n > kMaxImage / 8) throw std::runtime_error("bad Mach-O rebase data");
            for (; n; --n) { at(seg, off); off += 8 + skip; }
        };
        while (p < end) {
            uint8_t b = f[p++], imm = b & 15;
            switch (b >> 4) {
                case 0: return;
                case 1: if (imm != 1) throw std::runtime_error("unsupported Mach-O rebase type"); break;
                case 2: seg = imm; off = uleb(); break;
                case 3: off += uleb(); break;
                case 4: off += imm * 8u; break;
                case 5: run(imm, 0); break;
                case 6: run(uleb(), 0); break;
                case 7: run(1, uleb()); break;
                case 8: { uint64_t n = uleb(); run(n, uleb()); break; }
                default: throw std::runtime_error("bad Mach-O rebase opcode");
            }
        }
    }
    // LC_DYLD_CHAINED_FIXUPS, pointer formats 2 and 6 (plain 64-bit). Imported pointers become 0.
    template <class Fn> static void apply_chains(Bytes f, uint64_t d, LoadedExecutable& x, uint64_t lo, Fn&& fix) {
        x.imports = u32(f, d + 16);
        uint64_t starts = d + u32(f, d + 4);
        for (uint32_t k = 0, n = u32(f, starts); k < n; ++k) {
            uint32_t so = u32(f, starts + 4 + 4ull * k);
            if (!so) continue;
            uint64_t s = starts + so;
            uint16_t page = u16(f, s + 4), fmt = u16(f, s + 6), pages = u16(f, s + 20);
            uint64_t segoff = u64(f, s + 8);
            if (fmt != 2 && fmt != 6) throw std::runtime_error("unsupported Mach-O pointer format (arm64e?)");
            for (uint32_t g = 0; g < pages; ++g) {
                uint16_t first = u16(f, s + 22 + 2ull * g);
                if (first == 0xFFFF) continue;
                if (first & 0x8000) throw std::runtime_error("unsupported Mach-O fixup chain");
                uint64_t at = segoff + uint64_t{g} * page + first;
                for (;;) {
                    uint64_t raw = u64(x.image, at), next = (raw >> 51 & 0xFFF) * 4;
                    if (raw >> 63) for (uint64_t b = 0; b < 8; ++b) x.image[at + b] = 0;
                    else fix(at, (raw & 0xFFFFFFFFFull) + (fmt == 6 ? lo : 0) + ((raw >> 36 & 255) << 56));
                    if (!next) break;
                    at += next;
                }
            }
        }
    }

    static LoadedExecutable parse_macho(Bytes f, uint64_t load_at) {
        LoadedExecutable x;
        x.format = BinaryFormat::MACH_O;
        switch (u32(f, 4)) {
            case 0x01000007: x.target_isa = SourceISA::X86_64; break;
            case 0x0100000C: x.target_isa = SourceISA::ARM64; break;
            default: throw std::runtime_error("Mach-O CPU type is neither x86-64 nor ARM64");
        }
        if (u32(f, 12) == 1) throw std::runtime_error("Mach-O object files must be linked first");
        uint32_t ncmds = u32(f, 16);
        struct Seg { uint64_t va, vsz, off, fsz; uint32_t prot; };
        std::vector<Seg> segs, all;                                                    // all: numbered as in the file, for fixups
        uint64_t p = 32, symoff = 0, nsyms = 0, stroff = 0, strsz = 0, main_off = 0;
        std::vector<std::pair<uint64_t, uint64_t>> code;
        uint64_t rebase_off = 0, rebase_len = 0, chains = 0;
        bool has_main = false;
        for (uint32_t i = 0; i < ncmds; ++i) {
            uint32_t cmd = u32(f, p), len = u32(f, p + 4);
            if (len < 8) throw std::runtime_error("bad Mach-O load command");
            need(f, p, len);
            if (cmd == 0x19) {                                                         // LC_SEGMENT_64
                Seg s{u64(f, p + 24), u64(f, p + 32), u64(f, p + 40), u64(f, p + 48), u32(f, p + 60)};
                all.push_back(s);
                for (uint32_t k = 0, n = u32(f, p + 64); k < n; ++k) {
                    uint64_t q = p + 72 + 80ull * k;
                    if (q + 80 > p + len) throw std::runtime_error("bad Mach-O section table");
                    if (u32(f, q + 64) & 0x80000000u) code.emplace_back(u64(f, q + 32), u64(f, q + 40));      // pure instructions
                }
                if (s.prot != 0 && s.vsz != 0 && !is_linkedit(f, p + 8)) segs.push_back(s);
            } else if (cmd == 0x2) {
                symoff = u32(f, p + 8); nsyms = u32(f, p + 12); stroff = u32(f, p + 16); strsz = u32(f, p + 20);
            } else if (cmd == 0x80000028) { has_main = true; main_off = u64(f, p + 8); }
            else if (cmd == 0x80000034) chains = u32(f, p + 8);                        // LC_DYLD_CHAINED_FIXUPS
            else if (cmd == 0x80000022 || cmd == 0x22) { rebase_off = u32(f, p + 8); rebase_len = u32(f, p + 12); }   // LC_DYLD_INFO
            p += len;
        }
        if (segs.empty()) throw std::runtime_error("Mach-O file has no segments");
        uint64_t lo = ~0ull, hi = 0;
        for (const Seg& s : segs) {
            if (s.va + s.vsz < s.va) throw std::runtime_error("bad Mach-O segment");
            lo = std::min(lo, s.va); hi = std::max(hi, s.va + s.vsz);
        }
        if (hi - lo > kMaxImage) throw std::runtime_error("unreasonable Mach-O image size");
        x.image.assign(hi - lo, 0);
        x.load_address = load_at == kPreferred ? lo : load_at;
        for (const Seg& s : segs) put(x, s.va - lo, f, s.off, std::min(s.fsz, s.vsz));
        for (auto [va, n] : code) {                                                    // sections, not segments: __TEXT also holds strings
            if (va < lo || va > hi || n > hi - va) throw std::runtime_error("bad Mach-O section");
            add_text(x, va - lo + x.load_address, va - lo + x.load_address + n);
        }
        // A pointer the image holds: store its final value, remember it if it points into the code.
        auto fix = [&](uint64_t off, uint64_t linked) {
            need(x.image, off, 8);
            uint64_t v = linked - lo + x.load_address;
            for (int b = 0; b < 8; ++b) x.image[off + static_cast<uint64_t>(b)] = static_cast<uint8_t>(v >> (8 * b));
            if (v >= x.text_start && v < x.text_end) x.code_pointers.push_back(v);
        };
        if (rebase_len) apply_rebases(f, rebase_off, rebase_len, [&](uint32_t seg, uint64_t off) {
            if (seg >= all.size()) throw std::runtime_error("bad Mach-O rebase");
            uint64_t at = all[seg].va + off - lo;
            fix(at, u64(x.image, at));
        });
        if (chains) apply_chains(f, chains, x, lo, fix);
        if (has_main)
            for (const Seg& s : segs)
                if (main_off >= s.off && main_off - s.off < s.fsz) x.entry_point = x.load_address + (s.va - lo) + (main_off - s.off);
        if (nsyms) {
            need(f, stroff, strsz);
            Bytes strs = f.subspan(stroff, strsz);
            for (uint64_t i = 0; i < nsyms; ++i) {
                uint64_t e = symoff + 16 * i;
                uint32_t type = static_cast<uint32_t>(le<1>(f, e + 4)), strx = u32(f, e);
                uint64_t v = u64(f, e + 8);
                if ((type & 0xE0) || (type & 0x0E) != 0x0E || !(type & 1)) continue;       // external, defined in a section
                uint64_t a = v - lo + x.load_address;
                if (v < lo || a < x.text_start || a >= x.text_end) continue;
                std::string n = cstr(strs, strx);
                if (!n.empty() && n[0] == '_') n.erase(0, 1);
                if (n != "_mh_execute_header" && n != "_mh_dylib_header") x.symbols[n] = a;
            }
        }
        return x;
    }
};

} // namespace omnibus::compiler
