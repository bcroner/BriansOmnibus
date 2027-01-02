#!/usr/bin/env bash
# Synthesizes one module of the hart, or all of it, to SkyWater 130 nm standard cells.
#   hardware/synth/synth.sh <module | omnibus_rv64_cpu> <sky130_fd_sc_hd tt liberty file> [work dir]
# SRAM=<liberty file of sky130_sram_1rw1r_128x256_8> puts that macro in the caches; without it they
# are built from flip-flops, which is only good for a netlist to simulate.
# Prints cell area and the longest logic path between registers as ABC sees it (no wires, no clock
# to output or setup time). hardware/synth/sta.tcl gives the full timing. Needs Yosys 0.40 or later.
set -euo pipefail
TOP="$1"; LIB="$2"; H="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"; W="${3:-$H/../build/synth/$1}"
Y="${YOSYS:-yosys}"
# Block by block by default: mapped as one flat netlist, ABC turns prefix trees back into long chains
FLAT=; if [ "${FLATTEN:-0}" = 1 ]; then FLAT=-flatten; fi
mkdir -p "$W"; cp "$LIB" "$W/cells.lib"
RAM=; if [ -n "${SRAM:-}" ]; then cp "$SRAM" "$W/sram.lib"; RAM="read_liberty -lib sram.lib"; fi
cd "$W"
# the wasm build of Yosys sees only this directory
rm -rf rtl; mkdir rtl; cp "$H"/core/*.sv "$H"/isa_extensions/omnibus_isa_ext.sv "$H"/vector_bridge/omnibus_vector_bridge.sv rtl/
printf 'set_driving_cell sky130_fd_sc_hd__buf_2\nset_load 20 [all_outputs]\n' > abc.constr
# Two ways to map. Control logic gains a lot from ABC restructuring it. Arithmetic loses: ABC turns the
# parallel-prefix adders back into long ripple chains, so those modules are mapped as they stand.
END='&put\nbuffer -c -N 12\ntopo\nstime -c\nupsize -c\ndnsize -c\nstime -p\n'
printf "&get -n\n&nf -R 10\n$END" > arithmetic.abc
{ printf '&get -n\n&st\n&dch\n&nf\n'; for _ in 1 2 3 4 5; do printf '&st\n&syn2\n&if -g -K 6\n&synch2\n&nf\n'; done; printf "$END"; } > control.abc
ABC="abc -liberty cells.lib -constr abc.constr -dont_use *lpflow* -dont_use *probe* -dont_use *dly* -dont_use *_1 -dont_use *_16"
cat > run.ys <<YS
$RAM
read_verilog ${RAM:+-D OMNIBUS_SKY130_SRAM} -sv rtl/*.sv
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
select -set arith *omnibus_fpu* *omnibus_muldiv* *omnibus_alu* *omnibus_vector_element*
select -set control * @arith %d
select -clear
tee -o abc.log $ABC -script arithmetic.abc @arith
tee -a abc.log $ABC -script control.abc @control
setundef -zero
hilomap -singleton -hicell sky130_fd_sc_hd__conb_1 HI -locell sky130_fd_sc_hd__conb_1 LO
opt_clean -purge
tee -o stat.txt stat -liberty cells.lib ${RAM:+-liberty sram.lib}
write_verilog -noattr -noexpr netlist.v
YS
"$Y" -q -w 'Replacing memory' -l yosys.log run.ys > /dev/null
echo "$TOP: $(grep 'Chip area' stat.txt | tail -1 | sed 's/.*: *//') um2"
# longest logic path inside each module, slowest first
awk '/Extracting gate netlist of module/ { m = $0; sub(/.*module ./, "", m); sub(/. to .*/, "", m); name[n++] = m }
     /WireLoad = "none".*Delay/ { d = $0; sub(/.*Delay = */, "", d); sub(/ ps.*/, "", d); print d, name[k++] }' abc.log \
    | sort -rn | awk '{ printf "  %8.0f ps  %s\n", $1, $2 }' | head -"${SHOW:-8}"
