#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUT_DIR="${1:-${SCRIPT_DIR}/../../build/riscv_payload}"
CROSS_PREFIX="${CROSS_COMPILE:-riscv64-linux-gnu-}"

mkdir -p "${OUT_DIR}"

echo "[1/3] Compiling Device Tree Blob (omnibus_board.dtb)..."
dtc -I dts -O dtb -o "${OUT_DIR}/omnibus_board.dtb" "${SCRIPT_DIR}/omnibus_board.dts"

echo "[2/3] Cross-compiling bare-metal M-mode firmware (omnibus_fw.elf) with ${CROSS_PREFIX}gcc..."
"${CROSS_PREFIX}gcc" \
    -march=rv64gc -mabi=lp64d -mcmodel=medany \
    -ffreestanding -nostdlib -O2 \
    -T "${SCRIPT_DIR}/omnibus_fw.ld" \
    "${SCRIPT_DIR}/opensbi_entry.S" \
    "${SCRIPT_DIR}/opensbi_platform.c" \
    -o "${OUT_DIR}/omnibus_fw.elf"

"${CROSS_PREFIX}objcopy" -O binary "${OUT_DIR}/omnibus_fw.elf" "${OUT_DIR}/omnibus_fw.bin"

echo "[3/3] Firmware & DTB artifacts generated in ${OUT_DIR}:"
ls -lh "${OUT_DIR}/omnibus_board.dtb" "${OUT_DIR}/omnibus_fw.elf" "${OUT_DIR}/omnibus_fw.bin"
