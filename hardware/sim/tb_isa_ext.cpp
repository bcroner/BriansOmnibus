#include "Vomnibus_isa_ext.h"
#include "check.hpp"
#include <memory>

int main() {
    auto d = std::make_unique<Vomnibus_isa_ext>();
    auto tick = [&] { d->clk = 0; d->eval(); d->clk = 1; d->eval(); };
    auto read = [&](unsigned a) { d->csr_addr = a; d->eval(); return d->csr_rdata; };
    d->rst_n = 0; tick(); d->rst_n = 1; tick();
    CHECK(!d->tso_mode_active && read(0x7C0) == 0 && read(0x7C1) == 0);
    d->csr_we = 1; d->csr_addr = 0x7C0; d->csr_wdata = ~0ull; tick(); d->csr_we = 0;
    CHECK(d->tso_mode_active && read(0x7C0) == 1);
    d->flag_update_en = 1; d->alu_flags = 0x1B; tick(); d->flag_update_en = 0;
    CHECK(read(0x7C1) == 0x1B && d->shadow_flags == 0x1B);
    d->csr_we = 1; d->csr_addr = 0x7C1; d->csr_wdata = 0xFFE4; tick(); d->csr_we = 0; tick();
    CHECK(read(0x7C1) == 0x04 && read(0x7C0) == 1 && read(0x123) == 0);
    std::puts("[PASS] omnibus_isa_ext");
}
