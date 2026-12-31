#!/usr/bin/env bash
# Runs the official riscv-tests that apply to this core on the SoC RTL: every suite in physical
# memory (-p), and the user-level suites again in U mode under Sv39 with demand paging (-v).
#   tools/run_riscv_tests.sh <omnibus_sim> <riscv-tests checkout> [work dir]
set -euo pipefail
SIM="$1"; SRC="$(cd "$2" && pwd)"; OUT="${3:-build/riscv-tests}"
CC="${RISCV_CC:-riscv64-unknown-elf-gcc}"; NM="${CC%gcc}nm"
[ -x "$SIM" ] || { echo "no simulator at $SIM" >&2; exit 1; }
rm -rf "$OUT"; mkdir -p "$OUT"
FLAGS=(-march=rv64imafdc_zicsr_zifencei -mabi=lp64d -static -mcmodel=medany -fvisibility=hidden -nostartfiles -I"$SRC/isa/macros/scalar")
SKIP=" rv64mi-breakpoint rv64mi-pmpaddr "                      # no debug triggers, no physical memory protection
# picolibc supplies string.h for the -v environment
VLIBS=(); if [ -f "$("$CC" -print-file-name=picolibc.specs)" ]; then VLIBS=(--specs=picolibc.specs); fi

one() {  # env suite test
    local env="$1" suite="$2" t="$3" n="$2-$1-$3" src=() to
    if [ "$env" = p ]; then src=("$SRC/isa/$suite/$t.S"); else src=("$SRC/env/v/entry.S" "$SRC/env/v/vm.c" "$SRC/env/v/string.c" "$SRC/isa/$suite/$t.S"); fi
    if [ "$env" = p ]; then set -- -nostdlib; else set -- -nostdlib -DENTROPY=0x5a5a123 -std=gnu99 -O2 "${VLIBS[@]}"; fi
    "$CC" "${FLAGS[@]}" "$@" -I"$SRC/env/$env" -T"$SRC/env/$env/link.ld" "${src[@]}" -o "$OUT/$n.elf" 2> "$OUT/$n.log" || { echo "FAIL $n (did not build)"; return; }
    to=0x$("$NM" "$OUT/$n.elf" | awk '$3 == "tohost" { print $1 }')
    for extra in "" "--seed 7 --latency 5"; do
        # shellcheck disable=SC2086
        if "$SIM" "$OUT/$n.elf" --tohost "$to" --cycles 3000000 $extra 2> "$OUT/$n.log"; then echo "ok $n"; else echo "FAIL $n ($(tail -1 "$OUT/$n.log"))"; fi
    done
}
export -f one; export SIM SRC OUT CC NM
list() { local env="$1" s f; shift; for s in "$@"; do for f in "$SRC/isa/$s"/*.S; do f="$(basename "$f" .S)"; case "$SKIP" in *" $s-$f "*) ;; *) echo "$env $s $f" ;; esac; done; done; }
{ list p rv64ui rv64um rv64ua rv64uc rv64uf rv64ud rv64mi rv64si; list v rv64ui rv64um rv64ua rv64uc rv64uf rv64ud; } > "$OUT/list"
while read -r e s t; do
    while [ "$(jobs -rp | wc -l)" -ge "${JOBS:-2}" ]; do wait -n || true; done
    one "$e" "$s" "$t" > "$OUT/$s-$e-$t.res" 2>&1 &
done < "$OUT/list"
wait
cat "$OUT"/*.res | grep FAIL || true
pass="$(cat "$OUT"/*.res | grep -c '^ok ' || true)"; fail="$(cat "$OUT"/*.res | grep -c FAIL || true)"
echo "riscv-tests: $(wc -l < "$OUT/list") tests, two memory timings: $pass passed, $fail failed"
[ "$fail" -eq 0 ] && [ "$pass" -eq $((2 * $(wc -l < "$OUT/list"))) ]
