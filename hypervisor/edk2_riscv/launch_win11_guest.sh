#!/usr/bin/env bash
set -euo pipefail
VM_DIR="${OMNIBUS_VM_DIR:-./omnibus_win11_vm}"
TPM_DIR="${VM_DIR}/tpm_state"
TPM_SOCK="${TPM_DIR}/swtpm-sock"
DISK_IMG="${VM_DIR}/win11_pro_omnibus.qcow2"
EDK2_CODE="${OMNIBUS_EDK2_CODE:-/usr/share/edk2/riscv/RISCV_VIRT_CODE.fd}"
EDK2_VARS="${VM_DIR}/RISCV_VIRT_VARS.fd"

mkdir -p "${TPM_DIR}"
swtpm socket --tpmstate dir="${TPM_DIR}" --ctrl type=unixio,path="${TPM_SOCK}" --tpm2 --daemon

qemu-system-riscv64 -machine virt,acpi=on -cpu rv64,v=true,vlen=512,h=true -m 16G -smp 8 \
  -drive if=pflash,format=raw,unit=0,file="${EDK2_CODE}",readonly=on \
  -drive if=pflash,format=raw,unit=1,file="${EDK2_VARS}" \
  -chardev socket,id=chrtpm,path="${TPM_SOCK}" -tpmdev emulator,id=tpm0,chardev=chrtpm \
  -device tpm-tis-device,tpmdev=tpm0 -device virtio-gpu-gl-pci,iommu_platform=on \
  -display egl-headless,gl=on -drive file="${DISK_IMG}",if=none,id=nvme0,format=qcow2 \
  -device nvme,serial=OMNIBUSWIN11,drive=nvme0
