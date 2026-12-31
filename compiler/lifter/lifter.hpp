#pragma once
#include "arm64_frontend.hpp"
#include "x86_frontend.hpp"

namespace omnibus::compiler {

[[nodiscard]] inline Translation translate(SourceISA isa, const FrontEnd::Guest& g, const std::vector<uint64_t>& roots, const LiftOptions& opt) {
    if (isa == SourceISA::X86_64) return X86FrontEnd(g, opt).run(roots);
    return Arm64FrontEnd(g, opt).run(roots);
}

// Translates everything reachable from `roots`; problems there are in `problems`.
// If that code calls through pointers, every function whose address the image stores in its data is
// translated too. Those may never be called (C runtime start-up code, say), so what could not be
// translated in them is returned separately in `warnings`; reaching it at run time stops at EBREAK.
[[nodiscard]] inline Translation translate_image(const LoadedExecutable& x, const LiftOptions& opt, std::vector<uint64_t> roots, std::vector<std::string>& warnings) {
    if (roots.empty()) throw std::runtime_error("no entry point and no exported functions");
    const FrontEnd::Guest g{x.load_address, x.image, x.text_start, x.text_end};
    Translation t = translate(x.target_isa, g, roots, opt);
    if (!t.uses_indirect || x.code_pointers.empty()) return t;
    roots.insert(roots.end(), x.code_pointers.begin(), x.code_pointers.end());
    Translation all = translate(x.target_isa, g, roots, opt);
    for (auto& p : all.problems)
        if (std::find(t.problems.begin(), t.problems.end(), p) == t.problems.end()) warnings.push_back(p);
    all.problems = std::move(t.problems);
    return all;
}

struct LiftedBlock {
    SourceISA                origin_isa{};
    uint64_t                 guest_pc = 0;
    std::vector<uint32_t>    rv64_code;            // starts with the enter(ctx, entry) stub
    size_t                   entry_offset = 0;     // bytes from the start to guest_pc's translation
    std::vector<std::string> problems;
};

// Translates one run of guest bytes; used by the translation cache.
class MultiISALifter {
public:
    explicit MultiISALifter(LiftOptions opt = {}) : opt_(opt) { opt_.code_address = 0; }
    [[nodiscard]] LiftedBlock lift(SourceISA isa, uint64_t pc, std::span<const uint8_t> code) const {
        Translation t = translate(isa, {pc, code, pc, pc + code.size()}, {pc}, opt_);
        return {isa, pc, std::move(t.code), static_cast<size_t>(t.entry.at(pc)), std::move(t.problems)};
    }
private:
    LiftOptions opt_;
};

} // namespace omnibus::compiler
