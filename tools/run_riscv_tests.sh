#!/usr/bin/env bash
# Runs the official riscv-tests that apply to this core on the SoC RTL.
#   tools/run_riscv_tests.sh <omnibus_sim> <riscv-tests checkout> [work dir]
set -euo pipefail
SIM="$1"; SRC="$(cd "$2" && pwd)"; OUT="${3:-build/riscv-tests}"
CC="${RISCV_CC:-riscv64-unknown-elf-gcc}"
[ -x "$SIM" ] || { echo "no simulator at $SIM" >&2; exit 1; }
mkdir -p "$OUT/env"
# Same start-up and trap code as upstream; only the way a result is reported changes.
python3 - "$SRC/env/p/riscv_test.h" "$OUT/env/riscv_test.h" <<'PY'
import re, sys
s = open(sys.argv[1]).read()
new = ("  write_tohost: \\\n"
       "        li t5, 0x5555; li t6, 1; beq TESTNUM, t6, 1f; \\\n"
       "        slli t5, TESTNUM, 16; li t6, 0x3333; or t5, t5, t6; \\\n"
       "1:      li t6, 0x100000; sw t5, 0(t6); \\\n"
       "        j write_tohost; ")
s, n = re.subn(r"  write_tohost:.*?j write_tohost;[ ]*", lambda m: new, s, flags=re.S)
if n != 1: sys.exit("riscv_test.h: write_tohost not found")
s = s.replace('#include "../encoding.h"', '#include "encoding.h"')
open(sys.argv[2], "w").write(s)
PY
pass=0; fail=0; failed=()
run() {  # suite march tests...
    local suite="$1" march="$2"; shift 2
    for t in "$@"; do
        local elf="$OUT/$suite-$t.elf"
        "$CC" -march="$march" -mabi=lp64 -static -mcmodel=medany -fvisibility=hidden -nostdlib -nostartfiles \
            -I"$OUT/env" -I"$SRC/env" -I"$SRC/isa/macros/scalar" -T"$SRC/env/p/link.ld" \
            "$SRC/isa/$suite/$t.S" -o "$elf"
        for extra in "" "--seed 7 --latency 5"; do
            # shellcheck disable=SC2086
            if "$SIM" "$elf" --cycles 400000 $extra; then pass=$((pass + 1)); else fail=$((fail + 1)); failed+=("$suite-$t"); fi
        done
    done
}
all() { for f in "$SRC/isa/$1"/*.S; do basename "$f" .S; done; }
M=rv64ima_zicsr_zifencei
# shellcheck disable=SC2046
run rv64ui $M $(all rv64ui)
# shellcheck disable=SC2046
run rv64um $M $(all rv64um)
# shellcheck disable=SC2046
run rv64ua $M $(all rv64ua)
# shellcheck disable=SC2046
run rv64uf rv64imafd_zicsr_zifencei $(all rv64uf)
# shellcheck disable=SC2046
run rv64ud rv64imafd_zicsr_zifencei $(all rv64ud)
# Machine-mode tests that do not need S/U mode, PMP, triggers or compressed code.
run rv64mi $M mcsr ma_addr sbreak scall ld-misaligned lw-misaligned lh-misaligned sd-misaligned sw-misaligned sh-misaligned
echo "riscv-tests: $pass passed, $fail failed ${failed[*]:-}"
[ "$fail" -eq 0 ]
