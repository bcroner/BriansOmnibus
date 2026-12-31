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
    -march=rv64ima_zicsr_zifencei -mabi=lp64 -mcmodel=medany -Wall -Wextra -Werror \
    -ffreestanding -nostdlib -static -no-pie -O2 -Wl,--build-id=none,--no-warn-rwx-segments \
    -T "${SCRIPT_DIR}/omnibus_fw.ld" \
    "${SCRIPT_DIR}/opensbi_entry.S" \
    "${SCRIPT_DIR}/opensbi_platform.c" \
    -o "${OUT_DIR}/omnibus_fw.elf"

"${CROSS_PREFIX}objcopy" -O binary "${OUT_DIR}/omnibus_fw.elf" "${OUT_DIR}/omnibus_fw.bin"

echo "[3/3] Firmware & DTB artifacts generated in ${OUT_DIR}:"
ls -lh "${OUT_DIR}/omnibus_board.dtb" "${OUT_DIR}/omnibus_fw.elf" "${OUT_DIR}/omnibus_fw.bin"
