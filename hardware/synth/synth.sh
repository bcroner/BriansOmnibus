#!/usr/bin/env bash
# Synthesizes one module of the hart, or all of it, to SkyWater 130 nm standard cells.
#   hardware/synth/synth.sh <module | omnibus_rv64_cpu> <sky130_fd_sc_hd tt liberty file> [work dir]
# Prints cell area and the longest logic path between registers as ABC sees it (no wires, no clock
# to output or setup time). hardware/synth/sta.sh gives the full timing. Needs Yosys 0.40 or later.
set -euo pipefail
TOP="$1"; LIB="$2"; H="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"; W="${3:-$H/../build/synth/$1}"
Y="${YOSYS:-yosys}"
# Block by block by default: mapped as one flat netlist, ABC turns prefix trees back into long chains
FLAT=; if [ "${FLATTEN:-0}" = 1 ]; then FLAT=-flatten; fi
mkdir -p "$W"; cp "$LIB" "$W/cells.lib"; cd "$W"
# the wasm build of Yosys sees only this directory
rm -rf rtl; mkdir rtl; cp "$H"/core/*.sv "$H"/isa_extensions/omnibus_isa_ext.sv "$H"/vector_bridge/omnibus_vector_bridge.sv rtl/
printf 'set_driving_cell sky130_fd_sc_hd__buf_2\nset_load 20 [all_outputs]\n' > abc.constr
# map for speed, then buffer and size; ABC's default recipe turns carry trees back into ripple chains
{ echo '&get -n'; echo '&st'; echo '&dch'; echo '&nf'
  for _ in 1 2 3 4 5; do printf '&st\n&syn2\n&if -g -K 6\n&synch2\n&nf\n'; done
  printf '&put\nbuffer -c -N 12\ntopo\nstime -c\nupsize -c\ndnsize -c\nstime -p\n'; } > speed.abc
cat > run.ys <<YS
read_verilog -sv rtl/*.sv
hierarchy -check -top $TOP
check -assert
synth -top $TOP $FLAT -noshare -booth -run begin:fine
opt -fast -mux_undef -undriven -fine
memory_map
opt -undriven -fine
techmap -map +/choices/han-carlson.v
techmap
opt -fast
dfflegalize -cell \$_DFF_P_ 01 -cell \$_DFF_PN0_ 01 -cell \$_DFF_PN1_ 01 -mince 99999999
opt_expr
opt_clean
dfflibmap -liberty cells.lib
opt_expr
opt_clean
tee -o abc.log abc -liberty cells.lib -script speed.abc -constr abc.constr -dont_use *lpflow* -dont_use *probe* -dont_use *dly* -dont_use *_1 -dont_use *_16
setundef -zero
hilomap -singleton -hicell sky130_fd_sc_hd__conb_1 HI -locell sky130_fd_sc_hd__conb_1 LO
opt_clean -purge
tee -o stat.txt stat -liberty cells.lib
write_verilog -noattr -noexpr netlist.v
YS
"$Y" -q -w 'Replacing memory' -l yosys.log run.ys > /dev/null
echo "$TOP: $(grep 'Chip area' stat.txt | tail -1 | sed 's/.*: *//') um2; $(grep -oE 'Delay = *[0-9.]+ ps' abc.log | tail -1)"
