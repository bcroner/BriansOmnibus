#!/usr/bin/env bash
# Simulates the synthesized gates instead of the RTL.
#   hardware/synth/gatesim.sh <work dir of synth.sh omnibus_fpu>        the FPU against the host's arithmetic
#   hardware/synth/gatesim.sh <work dir of synth.sh omnibus_rv64_cpu>   -> gatesim/omnibus_sim, the SoC with one
#                                                                       hart made of gates; run any program on it
set -euo pipefail
W="$(cd "$1" && pwd)"; H="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"; Y="${YOSYS:-yosys}"; cd "$W"
"$Y" -q -p "read_liberty -ignore_miss_func cells.lib; proc; opt_clean; write_verilog -noattr cells.v"
V=(verilator -O3 --cc --exe --build -j "$(getconf _NPROCESSORS_ONLN)" -Wno-fatal -Wno-lint --Mdir gatesim)
if grep -q '^module omnibus_rv64_cpu' netlist.v; then
    # the netlist has no parameters: wrap it in a module that accepts, and ignores, the hart's
    sed 's/^module omnibus_rv64_cpu *(/module omnibus_rv64_cpu_gates(/' netlist.v > gates.v
    { sed -n '/^module omnibus_rv64_cpu/,/^);/p' "$H/core/omnibus_rv64_cpu.sv"; echo '    omnibus_rv64_cpu_gates gates (.*);'; echo endmodule; } > wrap.sv
    "${V[@]}" --prefix Vomnibus_soc --top-module omnibus_soc -GHARTS=1 "$H"/soc/*.sv "$H"/boner_cores/{boner_core,boner_cluster,boner_dma_2sat,boner_omnibus_mmio}.sv \
        wrap.sv gates.v cells.v "$H/sim/omnibus_sim.cpp" -CFLAGS "-O1 -std=c++20" -o omnibus_sim > gatesim.log
    echo "built $W/gatesim/omnibus_sim"
else
    "${V[@]}" --prefix Vomnibus_fpu --top-module omnibus_fpu netlist.v cells.v "$H/sim/tb_fpu.cpp" -CFLAGS "-O1 -std=c++20 -frounding-math -I$H/../common" -o tb_fpu > gatesim.log
    gatesim/tb_fpu
fi
