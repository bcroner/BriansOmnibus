// omnibus_lift: translates a PE32+ or 64-bit Mach-O image to RV64.
#include "lifter.hpp"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string_view>

using namespace omnibus::compiler;

namespace {

constexpr char kUsage[] =
    "Usage: omnibus_lift <input.exe|.dll|.dylib> [options]\n"
    "  --bin FILE        write a flat image: guest bytes followed by translated code\n"
    "  --header FILE     write a C table of the translated functions in that image\n"
    "  --elf FILE        write an RV64 Linux program that calls one function; its exit status\n"
    "                    is the low byte of the result\n"
    "  --call NAME       translate only this function (and what it calls); with --elf,\n"
    "                    the one to run (default: the image's entry point)\n"
    "  --args A,B,...    up to four integer arguments for --call\n"
    "  --load ADDR       address of the image (default: the address in the file)\n"
    "  --portable        plain RV64GCV: no X-Omnibus instructions or CSRs\n"
    "  --no-fences       with --portable: leave out the fences that give x86 its memory order\n"
    "  --no-fuse         do not merge compare + branch\n"
    "  --allow-unsupported  write the output even if some instructions could not be translated;\n"
    "                    each becomes EBREAK\n";

void write_file(const std::string& path, const std::vector<uint8_t>& bytes) {
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    if (!out) throw std::runtime_error("cannot write " + path);
}
void put(std::vector<uint8_t>& v, size_t at, uint64_t x, int n) {
    if (v.size() < at + static_cast<size_t>(n)) v.resize(at + static_cast<size_t>(n));
    for (int i = 0; i < n; ++i) v[at + static_cast<size_t>(i)] = static_cast<uint8_t>(x >> (8 * i));
}
uint64_t number(const std::string& s) {
    size_t used = 0;
    uint64_t v = std::stoull(s, &used, 0);
    if (used != s.size()) throw std::runtime_error("bad number: " + s);
    return v;
}

// ELF64 executable: one RWX segment holding [image | code], then a start stub, then a context and stack.
std::vector<uint8_t> make_elf(const LoadedExecutable& x, const std::vector<uint8_t>& flat, uint64_t enter, uint64_t target, const std::vector<uint64_t>& args) {
    uint64_t stub = (x.load_address + flat.size() + 15) & ~15ull;
    uint64_t ctx = (stub + 1024 + 4095) & ~4095ull, stack = ctx + 4096 + (1 << 20);
    Rv64Asm a;
    a.li(8, ctx);
    // Windows x64: rcx rdx r8 r9;  Mach-O x86-64: rdi rsi rdx rcx;  ARM64: x0-x3
    static constexpr int win[4] = {1, 2, 8, 9}, sysv[4] = {7, 6, 2, 1}, arm[4] = {0, 1, 2, 3};
    const int* regs = x.target_isa == SourceISA::ARM64 ? arm : x.format == BinaryFormat::PE_COFF ? win : sysv;
    for (size_t i = 0; i < args.size(); ++i) { a.li(T0, args[i]); a.sd(T0, 8, 8 * regs[i]); }
    a.li(T0, stack - 256 - (x.target_isa == SourceISA::X86_64 ? 8 : 0));       // as if just called
    a.sd(T0, 8, 8 * (x.target_isa == SourceISA::X86_64 ? 4 : 31));
    a.mv(10, 8); a.li(11, target); a.li(T0, enter); a.jalr(RA, T0);
    a.ld(10, 8, 0); a.li(17, 93); a.word(0x00000073);                          // exit(result)
    std::vector<uint8_t> seg = flat;
    seg.resize(stub - x.load_address, 0);
    for (uint32_t w : a.finish().code) put(seg, seg.size(), w, 4);
    std::vector<uint8_t> f;
    const uint64_t off = 4096 + (x.load_address & 4095);
    put(f, 0, 0x00010102464C457Full, 8); put(f, 16, 2, 2); put(f, 18, 243, 2); put(f, 20, 1, 4);
    put(f, 24, stub, 8); put(f, 32, 64, 8); put(f, 40, 0, 8); put(f, 48, 5, 4); put(f, 52, 64, 2); put(f, 54, 56, 2); put(f, 56, 1, 2); put(f, 58, 64, 2); put(f, 60, 0, 4);
    put(f, 64, 1, 4); put(f, 68, 7, 4); put(f, 72, off, 8); put(f, 80, x.load_address, 8); put(f, 88, x.load_address, 8);
    put(f, 96, seg.size(), 8); put(f, 104, stack - x.load_address, 8); put(f, 112, 4096, 8);
    f.resize(off, 0);
    f.insert(f.end(), seg.begin(), seg.end());
    return f;
}

int run(int argc, char** argv) {
    std::string input, bin, header, elf, call;
    std::vector<uint64_t> args;
    uint64_t load = UniversalBinaryLoader::kPreferred;
    LiftOptions opt;
    bool allow = false;
    for (int i = 1; i < argc; ++i) {
        std::string_view a = argv[i];
        auto next = [&]() -> std::string { if (i + 1 >= argc) throw std::runtime_error(std::string(a) + " needs a value"); return argv[++i]; };
        if (a == "--help" || a == "-h") { std::cout << kUsage; return 0; }
        else if (a == "--bin") bin = next();
        else if (a == "--header") header = next();
        else if (a == "--elf") elf = next();
        else if (a == "--call") call = next();
        else if (a == "--load") load = number(next());
        else if (a == "--args") { std::istringstream s(next()); for (std::string t; std::getline(s, t, ',');) args.push_back(number(t)); }
        else if (a == "--portable") { opt.hardware_flags = false; if (opt.memory == MemoryModel::HardwareTso) opt.memory = MemoryModel::Fences; }
        else if (a == "--no-fences") opt.memory = MemoryModel::Relaxed;
        else if (a == "--no-fuse") opt.fuse_branches = false;
        else if (a == "--allow-unsupported") allow = true;
        else if (!a.empty() && a[0] == '-') throw std::runtime_error("unknown option " + std::string(a));
        else if (input.empty()) input = a;
        else throw std::runtime_error("more than one input file");
    }
    if (input.empty()) { std::cerr << kUsage; return 2; }
    if (args.size() > 4) throw std::runtime_error("--args takes at most four values");

    std::ifstream in(input, std::ios::binary);
    if (!in) throw std::runtime_error("cannot read " + input);
    std::vector<uint8_t> raw((std::istreambuf_iterator<char>(in)), {});
    LoadedExecutable x = UniversalBinaryLoader::parse(raw, load);
    // Dylibs are linked at address 0, which no Linux program may occupy.
    if (!elf.empty() && load == UniversalBinaryLoader::kPreferred && x.load_address < 0x10000) x = UniversalBinaryLoader::parse(raw, 0x10000000);

    std::vector<uint64_t> roots;                                               // --call, else every export, else the entry point
    uint64_t callee = x.entry_point;
    if (!call.empty()) {
        auto it = x.symbols.find(call);
        if (it == x.symbols.end()) throw std::runtime_error("no exported function named " + call);
        callee = it->second;
        roots = {callee};
    } else if (!elf.empty()) {
        if (!callee) throw std::runtime_error("the image has no entry point; use --call");
        roots = {callee};
    }
    if (call.empty() && (elf.empty() || !bin.empty() || !header.empty()))
        for (auto& [name, a] : x.symbols) roots.push_back(a);
    if (roots.empty() && x.entry_point) roots = {x.entry_point};
    std::vector<uint8_t> flat = x.image;
    flat.resize((flat.size() + 63) & ~size_t{63}, 0);
    opt.code_address = x.load_address + flat.size();
    std::vector<std::string> warnings;
    Translation t = translate_image(x, opt, roots, warnings);
    for (uint32_t w : t.code) put(flat, flat.size(), w, 4);

    std::cout << input << ": " << (x.format == BinaryFormat::PE_COFF ? "PE32+" : "Mach-O") << ' ' << (x.target_isa == SourceISA::X86_64 ? "x86-64" : "ARM64")
              << ", " << t.guest_instructions << " guest instructions -> " << t.code.size() << " RV64 words"
              << (t.uses_float ? " (needs F/D)" : "") << (t.uses_vectors ? " (needs V)" : "") << '\n';
    if (x.imports) std::cout << "note: the image imports from " << x.imports << " libraries; imported functions are not provided\n";
    if (!warnings.empty()) {
        std::cout << "note: " << warnings.size() << " instruction(s) could not be translated in functions reached only through stored pointers; they stop at EBREAK if called\n";
    }
    for (uint64_t pc : t.indirect_jumps)
        std::cout << "note: 0x" << std::hex << pc << std::dec << ": jump through a register; it stops at EBREAK if its target was not translated (jump tables are not followed)\n";
    for (auto& p : t.problems) std::cerr << "  " << p << '\n';
    if (!t.problems.empty() && !allow) { std::cerr << "error: " << t.problems.size() << " problem(s); nothing written (see --allow-unsupported)\n"; return 1; }

    if (!bin.empty()) write_file(bin, flat);
    if (!header.empty()) {
        std::ofstream h(header);
        h << "/* written by omnibus_lift */\n#define LIFT_IMAGE 0x" << std::hex << x.load_address << "ul\n#define LIFT_ENTER 0x" << opt.code_address
          << "ul\n#define LIFT_ISA_" << (x.target_isa == SourceISA::X86_64 ? "X86" : "ARM64") << " 1\n#define LIFT_FUNCTIONS(X)";
        for (auto& [name, a] : x.symbols) if (t.entry.count(a)) h << " \\\n    X(" << name << ", 0x" << t.entry[a] << "ul)";
        h << "\n";
        if (!h) throw std::runtime_error("cannot write " + header);
    }
    if (!elf.empty()) {
        write_file(elf, make_elf(x, flat, opt.code_address, t.entry.at(callee), args));
        std::filesystem::permissions(elf, std::filesystem::perms::owner_exec | std::filesystem::perms::group_exec | std::filesystem::perms::others_exec, std::filesystem::perm_options::add);
        std::cout << "wrote " << elf << " (try: qemu-riscv64 -cpu rv64,v=true,vlen=512 " << elf << ")\n";
    }
    return 0;
}
} // namespace

int main(int argc, char** argv) {
    try { return run(argc, argv); }
    catch (const std::exception& e) { std::cerr << "omnibus_lift: " << e.what() << '\n'; return 1; }
}
