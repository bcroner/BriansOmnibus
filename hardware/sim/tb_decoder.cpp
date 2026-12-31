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
    CHECK(dec(0x02A5F553) && d->cls == 16 && !d->writes_rd);                                        // fadd.d fa0, fa1, fa0
    CHECK(dec(0xC2059553) && d->cls == 16 && d->writes_rd && d->late_result);                       // fcvt.w.d a0, fa1, rtz
    CHECK(dec(0x0085B507) && d->cls == 4 && !d->writes_rd);                                         // fld fa0, 8(a1)
    CHECK(dec(0x02209057) && d->cls == 17);                                                         // vfadd.vv v0, v2, v1
    for (uint32_t w : {0u, ~0u, 0x00C5E50Bu, 0xC0C5950Bu, 0x00000001u, 0x04A5F553u, 0x0000B003u + 0x4000u})  // unknown funct3/funct7, compressed, half precision, ld with funct3 = 7
        CHECK(!dec(w) && !d->writes_rd && !d->flag_update_en);
    std::puts("[PASS] omnibus_decoder");
}
