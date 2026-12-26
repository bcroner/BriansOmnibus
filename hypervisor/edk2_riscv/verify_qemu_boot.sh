#!/usr/bin/env bash
set -euo pipefail

PAYLOAD_DIR="${1:-./build/riscv_payload}"
FW_ELF="${PAYLOAD_DIR}/omnibus_fw.elf"
DTB_FILE="${PAYLOAD_DIR}/omnibus_board.dtb"

if [ ! -f "${FW_ELF}" ] || [ ! -f "${DTB_FILE}" ]; then
    echo "[ERROR] Missing ${FW_ELF} or ${DTB_FILE}. Run build_riscv_payload.sh first."
    exit 1
fi

echo "[QEMU] Booting BriansOmnibus bare-metal M-mode firmware on 4-core RV64 SMP..."
BOOT_LOG=$(timeout 15s qemu-system-riscv64 \
    -machine virt \
    -cpu rv64 \
    -smp 4 \
    -m 512M \
    -nographic \
    -bios "${FW_ELF}" \
    -dtb "${DTB_FILE}" 2>&1 || true)

echo "${BOOT_LOG}"

if echo "${BOOT_LOG}" | grep -q "\[PASS\] BriansOmnibus M-Mode Zero-Stage Firmware booted on 4-core SMP RV64!"; then
    echo "[PASS] QEMU bare-metal 4-core RISC-V boot verification succeeded."
    exit 0
else
    echo "[FAIL] Expected UART boot banner not observed."
    exit 1
fi
