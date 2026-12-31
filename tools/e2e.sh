#!/usr/bin/env bash
# End-to-end tests, called by ctest. Exit status 77 = skipped because a cross tool is missing
# (a failure instead when OMNIBUS_REQUIRE=1).
#   e2e.sh loader LOADER_TEST                      parse the Windows and macOS test libraries
#   e2e.sh qemu LIFT x86|arm "CFLAGS" "LIFTFLAGS" [MACOS]   translate, run on QEMU, compare with native
#   e2e.sh rtl  LIFT SIM x86|arm "LIFTFLAGS" "DEFS" the same on the RTL
#   e2e.sh cli LIFT                                the command-line tool, including --elf
#   e2e.sh bare SIM TEST                           hardware/sim/sw/TEST.c on the RTL
#   e2e.sh vector SIM SEED                         random vector program: RTL against QEMU
#   e2e.sh float SIM SEED                          random floating-point program: RTL against QEMU
#   e2e.sh linux LIFT DIR                          translated programs and tests for the Linux image
#   e2e.sh firmware [SIM]                          boot firmware on QEMU, or on the RTL
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
G="$ROOT/compiler/tests"; SW="$ROOT/hardware/sim/sw"
mode="$1"; shift
WORK="${OMNIBUS_WORK:-$ROOT/build/e2e}/$(printf '%s ' "$mode" "$@" | sed "s#$ROOT##g" | cksum | cut -d' ' -f1)"
rm -rf "$WORK"; mkdir -p "$WORK"; cd "$WORK"

pick() { local c; for c in "$@"; do if command -v "$c" >/dev/null; then echo "$c"; return; fi; done
    echo "[SKIP] none of these is installed: $*" >&2
    if [ "${OMNIBUS_REQUIRE:-0}" = 1 ]; then exit 1; fi; exit 77; }
# `x="$(pick ...)"` propagates the exit status because of set -e.

BASE=0x80400000                          # where translated images go: also inside the RTL's RAM
GFLAGS=(-fwrapv -ffp-contract=off -ffreestanding -fno-builtin -fno-stack-protector -fno-jump-tables)
guest() {  # isa cflags macos-version  -> guest.dll or guest.dylib, name in $GUEST
    # shellcheck disable=SC2206
    local extra=($2)
    if [ "$1" = x86 ]; then
        cc="$(pick x86_64-w64-mingw32-gcc)"; GUEST=guest.dll
        "$cc" "${GFLAGS[@]}" "${extra[@]}" -shared -nostdlib -Wl,--image-base,$BASE -Wl,--disable-high-entropy-va -Wl,-e,DllMain "$G/guest.c" -o $GUEST
    else
        cc="$(pick clang clang-18)"; ld="$(pick ld64.lld ld64.lld-18 ld64.lld-20 ld64.lld-19)"; GUEST=guest.dylib
        "$cc" -target "arm64-apple-macos$3" "${GFLAGS[@]}" "${extra[@]}" -mno-outline-atomics -c "$G/guest.c" -o guest.o
        "$ld" -arch arm64 -platform_version macos "$3" "$3" -dylib guest.o -o $GUEST
    fi
}
native() {  # defs
    # shellcheck disable=SC2086
    "$(pick cc gcc clang)" -O1 -fwrapv -ffp-contract=off -fno-builtin -DNATIVE $1 -I"$G" "$G/driver.c" "$G/guest.c" -o native
    ./native > want.txt
    [ "$(tail -1 want.txt)" = end ]
}
blob() { printf '.section .lift,"awx"\n.incbin "lift.bin"\n' > blob.S; }
compare() { if ! diff want.txt "$1" > diff.txt; then echo "[FAIL] these functions differ from native (native <, translated >):"; cat diff.txt; exit 1; fi
    echo "[PASS] $(($(wc -l < want.txt) - 1)) functions match native execution"; }
bare_cc() { "$(pick riscv64-unknown-elf-gcc)" -O2 -Wall -Wextra -mcmodel=medany -ffreestanding -nostdlib -fno-builtin -fno-tree-vectorize \
    -I"$SW" -T "$SW/link.ld" "$@" 2> cc.log || { cat cc.log; exit 1; }; }

case "$mode" in
loader)
    guest x86 -O2 ""; guest arm -O2 11.0; "$1" guest.dll guest.dylib
    guest arm -O2 13.0; "$1" guest.dylib ;;
qemu)
    lift="$1"; isa="$2"; cflags="$3"; lflags="${4:-}"; mac="${5:-11.0}"
    rv="$(pick riscv64-linux-gnu-gcc)"; q="$(pick qemu-riscv64 qemu-riscv64-static)"
    guest "$isa" "$cflags" "$mac"; native ""; blob
    # shellcheck disable=SC2086
    "$lift" $GUEST --load $BASE --bin lift.bin --header lift.h --portable $lflags
    "$rv" -O2 -march=rv64gcv -mabi=lp64d -static -nostdlib -mcmodel=medany -mno-relax -fno-builtin -fno-tree-vectorize -ffreestanding -I. -I"$G" \
        "$G/driver.c" blob.S -Wl,-Ttext=0x80000000 -Wl,--section-start=.lift=$BASE -Wl,--build-id=none -o drv 2> cc.log || { cat cc.log; exit 1; }
    timeout 300 "$q" -cpu rv64,v=true,vlen=512 drv > got.txt 2> qemu.log || { echo "[FAIL] qemu exited with status $?"; cat qemu.log; tail -3 got.txt; exit 1; }
    compare got.txt ;;
rtl)
    lift="$1"; sim="$2"; isa="$3"; lflags="$4"; defs="$5"
    guest "$isa" -O2 11.0; native "$defs"; blob
    # shellcheck disable=SC2086
    "$lift" $GUEST --load $BASE --bin lift.bin --header lift.h $lflags
    # shellcheck disable=SC2086
    bare_cc -march=rv64ima_zicsr_zifencei -mabi=lp64 -DBARE $defs -I. -I"$G" "$SW/crt0.S" "$SW/rt.c" "$G/driver.c" blob.S -Wl,--section-start=.lift=$BASE -o drv.elf
    "$sim" drv.elf --cycles 100000000 > raw.txt || { tail -3 raw.txt; exit 1; }
    grep -v '^#' raw.txt > got.txt
    grep '^#' raw.txt | while read -r line; do echo "${line% *} $((16#${line##* }))"; done
    compare got.txt ;;
linux)                                   # translated programs for Linux on the core, using X-Omnibus: into $2
    lift="$1"; dest="$2"; rv="$(pick riscv64-linux-gnu-gcc)"
    for isa in x86 arm; do
        guest $isa -O2 11.0; native "-DROUNDS=4"; blob
        "$lift" $GUEST --load $BASE --bin lift.bin --header lift.h
        "$rv" -O2 -DROUNDS=4 -march=rv64gc -mabi=lp64d -static -nostdlib -mcmodel=medany -mno-relax -fno-builtin -ffreestanding -I. -I"$G" \
            "$G/driver.c" blob.S -Wl,-Ttext=0x80000000 -Wl,--section-start=.lift=$BASE -Wl,--build-id=none -o "$dest/xlate-$isa" 2> cc.log || { cat cc.log; exit 1; }
        md5sum < want.txt | cut -d' ' -f1 > "$dest/xlate-$isa.md5"
    done
    "$lift" guest.dylib --elf "$dest/gcd" --call gcd --args 0x5A000000000,0x240000000
    "$rv" -O2 -Wall -Wextra -static "$ROOT/software/linux/tests/xomni.c" -o "$dest/xomni" -lpthread
    echo "[PASS] wrote xlate-x86, xlate-arm, gcd and xomni" ;;
cli)
    lift="$1"; q="$(pick qemu-riscv64 qemu-riscv64-static)"
    guest x86 -O2 ""; guest arm -O2 11.0
    for f in guest.dll guest.dylib; do
        "$lift" $f --portable --elf gcd.elf --call gcd --args 0x5A000000000,0x240000000
        rc=0; "$q" -cpu rv64,v=true,vlen=512 gcd.elf || rc=$?
        [ $rc -eq 9 ] || { echo "[FAIL] $f: gcd(368640, 9) returned $rc"; exit 1; }
    done
    if "$lift" $f --call nothing --elf x.elf 2>/dev/null; then echo "[FAIL] unknown function accepted"; exit 1; fi
    if "$lift" "$G/guest.c" --bin x.bin 2>/dev/null; then echo "[FAIL] C source accepted as a binary"; exit 1; fi
    # an ordinary DLL, C runtime included, is no obstacle when the function itself translates
    printf '__declspec(dllexport) unsigned long long gcd(unsigned long long a, unsigned long long b) { while (b) { unsigned long long t = a %% b; a = b; b = t; } return a; }' > m.c
    x86_64-w64-mingw32-gcc -O2 -shared m.c -o mylib.dll
    "$lift" mylib.dll --portable --elf out.elf --call gcd --args 1071,462
    rc=0; "$q" -cpu rv64,v=true,vlen=512 out.elf || rc=$?
    [ $rc -eq 21 ] || { echo "[FAIL] gcd(1071, 462) returned $rc"; exit 1; }
    # code that cannot be translated must not produce output unless asked for
    printf '__declspec(dllexport) unsigned f(void) { unsigned a = 0, b, c = 0, d; __asm__("cpuid" : "+a"(a), "=b"(b), "+c"(c), "=d"(d)); return a; }' > u.c
    x86_64-w64-mingw32-gcc -O2 -shared -nostdlib -Wl,-e,f u.c -o u.dll
    if "$lift" u.dll --bin u.bin 2> u.log; then echo "[FAIL] CPUID accepted"; exit 1; fi
    grep -q 'unsupported x86-64 instruction: f a2' u.log && [ ! -e u.bin ]
    "$lift" u.dll --bin u.bin --allow-unsupported 2>/dev/null && [ -s u.bin ]
    echo "[PASS] command line" ;;
bare)
    arch="-march=rv64ima_zicsr_zifencei -mabi=lp64"
    if [ "$2" = t_fpu ]; then arch="-march=rv64imafdv_zicsr_zifencei -mabi=lp64d"; fi
    # shellcheck disable=SC2086
    bare_cc $arch "$SW/crt0.S" "$SW/rt.c" "$SW/$2.c" -o t.elf
    if [ "$2" = t_must_fail ]; then
        if "$1" t.elf 2> log; then echo "[FAIL] a failing program was reported as passing"; exit 1; fi
        grep -q 'test 7' log && echo "[PASS] failures are reported"
    else "$1" t.elf --cycles 5000000 --expect "[PASS]"; fi ;;
vector|float)
    q="$(pick qemu-system-riscv64)"
    gen=mkvec.py; if [ "$mode" = float ]; then gen=mkfp.py; fi
    python3 "$SW/$gen" "$2" > v.c
    bare_cc -march=rv64imafdv_zicsr_zifencei -mabi=lp64d "$SW/crt0.S" "$SW/rt.c" v.c -o v.elf
    timeout 60 "$q" -M virt -cpu rv64,v=true,vlen=512 -smp 4 -bios none -display none -monitor none -serial stdio -kernel v.elf < /dev/null > qemu.txt 2> qemu.log
    "$1" v.elf --cycles 20000000 --expect "[PASS]" > rtl.txt
    diff qemu.txt rtl.txt > diff.txt || { echo "[FAIL] QEMU < and RTL > differ:"; head -6 diff.txt; exit 1; }; tail -1 rtl.txt ;;
firmware)
    pick riscv64-linux-gnu-gcc > /dev/null; pick dtc > /dev/null
    "$ROOT/hypervisor/edk2_riscv/build_riscv_payload.sh" "$WORK"
    if [ $# -gt 0 ]; then "$1" omnibus_fw.elf --expect "4 harts up, CSR 0x7C0 present"
    else pick qemu-system-riscv64 > /dev/null; "$ROOT/hypervisor/edk2_riscv/verify_qemu_boot.sh" "$WORK"; fi ;;
*) echo "unknown mode $mode" >&2; exit 2 ;;
esac
