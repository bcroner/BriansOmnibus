#include "Vomnibus_decoder.h"
#include "check.hpp"
#include <cstdint>
#include <memory>

int main() {
    auto d = std::make_unique<Vomnibus_decoder>();
    auto dec = [&](uint32_t w) { d->inst = w; d->eval(); return !d->illegal; };
    CHECK(dec(0x40C58533) && d->cls == 0 && d->rd == 10 && d->rs1 == 11 && d->rs2 == 12 && d->writes_rd && !d->flag_update_en);   // sub
    CHECK(dec(0xFE000EE3) && d->cls == 1 && static_cast<int64_t>(d->imm) == -4);                    // beq x0, x0, -4
    CHECK(dec(0xFF85B503) && d->cls == 4 && d->late_result && static_cast<int64_t>(d->imm) == -8);  // ld a0, -8(a1)
    CHECK(dec(0x7C029073) && d->cls == 8 && d->csr_addr == 0x7C0 && d->use_rs1);                    // csrw 0x7c0, t0
    CHECK(dec(0x00C5950B) && d->is_omnibus_custom && d->flag_update_en && d->writes_rd);            // sub.f a0, a1, a2
    CHECK(dec(0x0060550B) && d->is_omnibus_custom && !d->flag_update_en && !d->use_rs1);            // setcc a0, 6
    for (uint32_t w : {0u, ~0u, 0x00C5E50Bu, 0xC0C5950Bu, 0x00000001u, 0x02A5F553u, 0x0000B003u + 0x4000u})  // unknown funct3/funct7, compressed, FP, ld with funct3 = 7
        CHECK(!dec(w) && !d->writes_rd && !d->flag_update_en);
    std::puts("[PASS] omnibus_decoder");
}
