#!/usr/bin/env bash
# Boots the firmware on QEMU's 4-hart virt machine. Passes only if the firmware says so itself:
# the banner is on the console and the test finisher made QEMU exit with status 0.
#   verify_qemu_boot.sh [payload dir]
set -euo pipefail
DIR="${1:-$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/../../build/riscv_payload}"
QEMU="${QEMU:-qemu-system-riscv64}"
ELF="$DIR/omnibus_fw.elf"
[ -s "$ELF" ] || { echo "[FAIL] $ELF not found: run build_riscv_payload.sh first" >&2; exit 1; }
rc=0
log="$(timeout 60 "$QEMU" -machine virt -cpu rv64 -smp 4 -m 128M -display none -monitor none -serial stdio \
        -bios none -kernel "$ELF" </dev/null 2>&1)" || rc=$?
printf '%s\n' "$log"
if [ "$rc" -ne 0 ]; then echo "[FAIL] QEMU exited with status $rc" >&2; exit 1; fi
grep -q '^\[PASS\] BriansOmnibus firmware: 4 harts up' <<<"$log" || { echo "[FAIL] no boot banner" >&2; exit 1; }
