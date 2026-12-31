#!/usr/bin/env bash
# Windows 11 has no RISC-V edition, so it runs on an emulated x86-64 PC (QEMU + UEFI + TPM 2.0).
# Kept as a shortcut; `omnibusd --boot win11 --dry-run` prints the exact commands.
set -euo pipefail
exec "${OMNIBUSD:-$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/../../build/hypervisor/omnibusd}" --boot win11 "$@"
