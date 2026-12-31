#!/usr/bin/env bash
# Builds OpenSBI + Linux + a BusyBox userspace into one memory image for the simulator.
#   software/linux/build.sh [work dir]        (default: build/linux)     HARTS=4 for four harts
# Then: tools/boot_linux.sh. Needs riscv64-linux-gnu-gcc with its static glibc
# (libc6-dev-riscv64-cross), dtc, git, flex, bison, bc.
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
mkdir -p "${1:-$HERE/../../build/linux}"; W="$(cd "${1:-$HERE/../../build/linux}" && pwd)"
H="${HARTS:-1}"; J="$(nproc)"; X=(ARCH=riscv CROSS_COMPILE=riscv64-linux-gnu-)
get() { [ -d "$W/$1" ] || { git -c advice.detachedHead=false clone -q --depth 1 --branch "$2" "$3" "$W/$1.tmp" && mv "$W/$1.tmp" "$W/$1"; }; }
get busybox 1_36_1 https://github.com/mirror/busybox
get linux v6.12 https://github.com/torvalds/linux
get opensbi v1.6 https://github.com/riscv-software-src/opensbi

if [ ! -f "$W/busybox/busybox" ]; then
    make -C "$W/busybox" "${X[@]}" defconfig > "$W/busybox.log"
    sed -i 's/^# CONFIG_STATIC is not set/CONFIG_STATIC=y/; s/^CONFIG_TC=y/# CONFIG_TC is not set/' "$W/busybox/.config"
    make -C "$W/busybox" "${X[@]}" -j"$J" >> "$W/busybox.log" 2>&1
fi
# LIFT=path/to/omnibus_lift adds the X-Omnibus tests and translated Windows and Mac code (needs
# the MinGW and Clang cross compilers as well)
if [ -n "${LIFT:-}" ]; then rm -rf "$W/tests"; mkdir -p "$W/tests"; OMNIBUS_WORK="$W/e2e" OMNIBUS_REQUIRE=1 "$HERE/../../tools/e2e.sh" linux "$(realpath "$LIFT")" "$W/tests"; fi
TESTS=; if [ -d "$W/tests" ]; then TESTS="$W/tests"; fi
sh "$HERE/mkinitramfs.sh" "$W/busybox/busybox" "$HERE/init.sh" "$TESTS" > "$W/initramfs.list"

python3 "$HERE/make_dts.py" --harts "$H" --ram-mb 64 > "$W/omnibus$H.dts"
dtc -q -I dts -O dtb -o "$W/omnibus$H.dtb" "$W/omnibus$H.dts"

for p in "$HERE"/patches/*.patch; do                         # once; a changed patch needs a fresh checkout
    if ! patch -d "$W/linux" -p1 -R --dry-run -s -f < "$p" > /dev/null 2>&1; then patch -d "$W/linux" -p1 -s < "$p"; fi
done
mkdir -p "$W/kbuild"
sed "s|^CONFIG_INITRAMFS_SOURCE=.*|CONFIG_INITRAMFS_SOURCE=\"$W/initramfs.list\"|" "$HERE/omnibus_defconfig" > "$W/linux/arch/riscv/configs/omnibus_defconfig"
make -C "$W/linux" O="$W/kbuild" "${X[@]}" omnibus_defconfig > "$W/linux.log"
make -C "$W/linux" O="$W/kbuild" "${X[@]}" -j"$J" Image >> "$W/linux.log" 2>&1

make -C "$W/opensbi" -j"$J" PLATFORM=generic CROSS_COMPILE=riscv64-linux-gnu- PLATFORM_RISCV_ISA=rv64imafdc_zicsr_zifencei PLATFORM_RISCV_ABI=lp64 \
    FW_FDT_PATH="$W/omnibus$H.dtb" FW_PAYLOAD=y FW_PAYLOAD_PATH="$W/kbuild/arch/riscv/boot/Image" O="$W/sbi$H" > "$W/opensbi.log" 2>&1
cp "$W/sbi$H/platform/generic/firmware/fw_payload.bin" "$W/linux$H.bin"
echo "built $W/linux$H.bin"
