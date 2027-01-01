#include "Vomnibus_isa_ext.h"
#include "check.hpp"
#include <memory>

int main() {
    auto d = std::make_unique<Vomnibus_isa_ext>();
    auto tick = [&] { d->clk = 0; d->eval(); d->clk = 1; d->eval(); };
    auto read = [&](unsigned a) { d->csr_addr = a; d->eval(); return d->csr_rdata; };
    d->user_mode = 0; d->rst_n = 0; tick(); d->rst_n = 1; tick();
    CHECK(!d->tso_mode_active && read(0x7C0) == 0 && read(0x7C1) == 0);
    d->csr_we = 1; d->csr_addr = 0x7C0; d->csr_wdata = ~0ull; tick(); d->csr_we = 0;
    CHECK(d->tso_mode_active && read(0x7C0) == 1);
    d->flag_update_en = 1; d->alu_flags = 0x1B; tick(); d->flag_update_en = 0;
    CHECK(read(0x7C1) == 0x1B && d->shadow_flags == 0x1B);
    d->csr_we = 1; d->csr_addr = 0x7C1; d->csr_wdata = 0xFFE4; tick(); d->csr_we = 0; tick();
    CHECK(read(0x7C1) == 0x04 && read(0x7C0) == 1 && read(0x123) == 0);
    // every mode's addresses for the same registers
    d->csr_we = 1; d->csr_addr = 0x801; d->csr_wdata = 0x15; tick(); d->csr_addr = 0x800; d->csr_wdata = 0; tick(); d->csr_we = 0;
    CHECK(read(0x7C1) == 0x15 && read(0x801) == 0x15 && !d->tso_mode_active && read(0x800) == 0);
    // dirty follows user mode only
    CHECK(read(0x5C0) == 0 && !d->user_enable);
    d->csr_we = 1; d->csr_addr = 0x5C0; d->csr_wdata = 1; tick(); d->csr_we = 0; CHECK(d->user_enable && read(0x5C0) == 1);
    d->user_mode = 1; tick(); CHECK(read(0x5C0) == 1);
    d->flag_update_en = 1; tick(); d->flag_update_en = 0; CHECK(read(0x5C0) == 3);
    d->user_mode = 0; d->csr_we = 1; d->csr_addr = 0x5C0; d->csr_wdata = 1; tick(); d->csr_addr = 0x800; tick(); d->csr_we = 0; CHECK(read(0x5C0) == 1);
    d->user_mode = 1; d->csr_we = 1; d->csr_addr = 0x800; tick(); d->csr_we = 0; CHECK(read(0x5C0) == 3);
    std::puts("[PASS] omnibus_isa_ext");
}
