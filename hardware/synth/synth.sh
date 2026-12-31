#!/usr/bin/env bash
# Synthesizes one module of the hart, or all of it, to SkyWater 130 nm standard cells.
#   hardware/synth/synth.sh <module | omnibus_rv64_cpu> <sky130_fd_sc_hd tt liberty file> [target ps] [work dir]
# Prints cell area and the longest logic path between registers as ABC sees it (no wires, no clock
# to output or setup time). hardware/synth/sta.sh gives the full timing. Needs Yosys 0.40 or later.
set -euo pipefail
TOP="$1"; LIB="$2"; PS="${3:-10000}"; H="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"; W="${4:-$H/../build/synth/$1}"
Y="${YOSYS:-yosys}"
mkdir -p "$W"; cp "$LIB" "$W/cells.lib"; cd "$W"
# the wasm build of Yosys sees only this directory
rm -rf rtl; mkdir rtl; cp "$H"/core/*.sv "$H"/isa_extensions/omnibus_isa_ext.sv "$H"/vector_bridge/omnibus_vector_bridge.sv rtl/
printf 'set_driving_cell sky130_fd_sc_hd__buf_2\nset_load 20 [all_outputs]\n' > abc.constr
cat > run.ys <<YS
read_verilog -sv rtl/*.sv
hierarchy -check -top $TOP
check -assert
synth -top $TOP -flatten -run begin:fine
memory_map
opt -undriven -fine
techmap
opt -fast
dfflegalize -cell \$_DFF_P_ 01 -cell \$_DFF_PN0_ 01 -cell \$_DFF_PN1_ 01 -mince 99999999
opt -fast
dfflibmap -liberty cells.lib
opt -fast
tee -o abc.log abc -liberty cells.lib -D $PS -constr abc.constr
setundef -zero
opt_clean -purge
tee -o stat.txt stat -liberty cells.lib
write_verilog -noattr -noexpr netlist.v
YS
"$Y" -q -w 'Replacing memory' -l yosys.log run.ys > /dev/null
echo "$TOP: $(grep 'Chip area' stat.txt | tail -1 | sed 's/.*: *//') um2; $(grep -oE 'Delay = *[0-9.]+ ps' abc.log | tail -1)"
