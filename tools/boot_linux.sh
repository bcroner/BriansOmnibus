#!/usr/bin/env bash
# Boots Linux to a BusyBox shell on the RTL, runs commands in it and powers off.
#   tools/boot_linux.sh <omnibus_sim | omnibus_sim1> <image from software/linux/build.sh> [harts] [log]
# With `qemu` in place of the simulator the same image runs on QEMU's virt machine.
# Passes only if every hart came up, the shell's answers are right and the kernel shut down cleanly.
set -euo pipefail
SIM="$1"; IMG="$2"; H="${3:-1}"; LOG="${4:-linux-boot.log}"
AWK='BEGIN { for (i = 0; i < 2000; i++) s += (i % 2 ? -1 : 1) / (2 * i + 1); print sprintf("%.15f %.15f %.15f", 4 * s, exp(1), sqrt(2)) }'
CMDS=("uname -srm" "grep -c ^processor /proc/cpuinfo" "awk '$AWK'" "seq 1 200 | sort -rn | head -3 | tr '\n' ' '; echo" "grep -E 'ttyS|timer' /proc/interrupts" "poweroff -f")
IN="$(printf '%s\\n' "${CMDS[@]}" | sed "s/tr '\\\\n'/tr '\\\\012'/")"
if [ "$SIM" = qemu ]; then
    { sleep 20; printf '%b' "${IN//\\012/\\\\012}"; sleep 10; } | timeout 60 qemu-system-riscv64 -M virt -m 64 -smp "$H" -display none -monitor none -serial stdio -bios "$IMG" > "$LOG" 2>&1 || true
else
    "$SIM" "$IMG" --latency 0 --cycles "${CYCLES:-900000000}" --stats --input-after '~ # ' --input "$IN" > "$LOG" 2> "$LOG.err" || { cat "$LOG.err"; tail -5 "$LOG"; exit 1; }
fi
out="$(tr -d '\r' < "$LOG")"
need() { grep -qF -- "$1" <<< "$out" || { echo "[FAIL] missing from the console: $1"; tail -20 <<< "$out"; exit 1; }; }
need "smp: Brought up 1 node, $H CPU"
need "Linux 6.12.0 riscv64"
grep -qx "$H" <<< "$out" || { echo "[FAIL] /proc/cpuinfo does not list $H processors"; exit 1; }
need "$(awk "$AWK")"                          # the same digits as this machine
need "200 199 198 "
grep -Eq '^ *[0-9]+: .*[1-9].*PLIC.* ttyS0' <<< "$out" || { echo "[FAIL] no UART interrupts"; exit 1; }
need "reboot: Power down"
! grep -Eqi 'oops|panic|BUG:|unhandled signal|segfault' <<< "$out" || { echo "[FAIL] the kernel complained"; exit 1; }
if [ "$SIM" != qemu ]; then cat "$LOG.err"; fi
echo "[PASS] Linux booted on $H hart(s), ran a shell and shut down"
