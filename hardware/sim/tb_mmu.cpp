#include "Vomnibus_mmu.h"
#include "check.hpp"
#include <cstdint>
#include <memory>

int main() {
    auto d = std::make_unique<Vomnibus_mmu>();
    auto tick = [&] { d->clk = 0; d->eval(); d->clk = 1; d->eval(); };
    auto set = [&](unsigned slot, uint64_t gva, uint64_t hpa, bool code, bool valid) {
        d->tlb_we = 1; d->tlb_slot = slot; d->cfg_gva_vpn = gva; d->cfg_hpa_ppn = hpa; d->cfg_is_jit_code = code; d->cfg_valid = valid; tick(); d->tlb_we = 0;
    };
    auto look = [&](uint64_t va, bool w) { d->mem_req_valid = 1; d->mem_is_write = w; d->guest_vaddr = va; d->eval(); };
    d->rst_n = 0; tick(); d->rst_n = 1; tick();
    look(0x104020, false); CHECK(!d->tlb_hit);
    for (unsigned s = 0; s < 16; ++s) set(s, 0x104 + s, 0x80200 + 3 * s, s & 1, true);
    for (unsigned s = 0; s < 16; ++s) {
        look((0x104ull + s) << 12 | 0x20, false);
        CHECK(d->tlb_hit && d->host_paddr == ((0x80200ull + 3 * s) << 12 | 0x20) && !d->smc_trap_valid);
        look((0x104ull + s) << 12 | 0x20, true);
        CHECK(d->smc_trap_valid == (s & 1) && (!(s & 1) || d->smc_trap_gpa == ((0x104ull + s) << 12 | 0x20)));
    }
    set(1, 0, 0, false, false);
    look(0x105020, true); CHECK(!d->tlb_hit && !d->smc_trap_valid);
    d->mem_req_valid = 0; d->guest_vaddr = 0x107000; d->eval(); CHECK(!d->tlb_hit && !d->smc_trap_valid);
    std::puts("[PASS] omnibus_mmu");
}
