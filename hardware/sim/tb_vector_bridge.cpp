#include "Vomnibus_vector_bridge.h"
#include "check.hpp"
#include <memory>

int main() {
    auto d = std::make_unique<Vomnibus_vector_bridge>();
    auto at = [&](unsigned isa, unsigned idx) { d->vreg_we = 1; d->guest_isa_mode = isa; d->guest_vreg_idx = idx; d->eval(); return static_cast<unsigned>(d->rvv_vreg_addr); };
    for (unsigned i = 0; i < 16; ++i) { CHECK(at(1, i) == 16 + i && d->rvv_vreg_we); CHECK(d->rvv_byte_mask == ~0ull); }
    for (unsigned i = 0; i < 32; ++i) {
        at(2, i);
        if (i >= 12 && i < 16) CHECK(!d->rvv_vreg_we);
        else CHECK(d->rvv_vreg_we && d->rvv_vreg_addr == (i < 12 ? i + 4 : i) && d->rvv_byte_mask == 0xFFFF);
        CHECK(at(0, i) == i && d->rvv_byte_mask == 0xFFFFFFFF);
    }
    std::puts("[PASS] omnibus_vector_bridge");
}
