#!/bin/sh
# Build in a separate directory. Outputs never replace the packaging inputs.
set -eu
root=$(CDPATH='' cd -- "$(dirname "$0")/.." && pwd)
out=${1:-"$root/build/board"}
k="$out/kernel"
stage="$out/files"
plnx=${KC908_PETALINUX:-/opt/petalinux-v2016.2-final}
export ARCH=arm
export CROSS_COMPILE=${CROSS_COMPILE:-$plnx/tools/linux-i386/gcc-arm-linux-gnueabi/bin/arm-linux-gnueabihf-}
jobs=${JOBS:-4}
test "$("${CROSS_COMPILE}gcc" -dumpmachine)" = arm-linux-gnueabihf
mkdir -p "$k" "$out/drivers" "$stage/test-modules"
cp "$root/linux/arch/arm/configs/kc908_defconfig" "$k/.config"
if [ -n "${KC908_INITRAMFS:-}" ]; then
    case "$KC908_INITRAMFS" in
        /*) ;;
        *) echo 'KC908_INITRAMFS must be an absolute path' >&2; exit 2 ;;
    esac
    test -s "$KC908_INITRAMFS"
    case "$KC908_INITRAMFS" in
        *[!a-zA-Z0-9_./+-]*) echo "Unsupported path for KC908_INITRAMFS" >&2; exit 2 ;;
    esac
    "$root/linux/scripts/config" --file "$k/.config" --set-str INITRAMFS_SOURCE "$KC908_INITRAMFS"
else
    echo 'No embedded initramfs supplied. Build is for compilation checks only.' >&2
fi
km() { make -C "$root/linux" O="$k" "$@"; }
km olddefconfig
km -j"$jobs" Image modules
cp "$root/drivers/"*.c "$root/drivers/Makefile" "$out/drivers/"
km -j"$jobs" M="$out/drivers" modules
dtc=${DTC:-$plnx/tools/linux-i386/petalinux/bin/dtc}
if [ ! -x "$dtc" ]; then dtc="$k/scripts/dtc/dtc"; fi
"$dtc" -p 4096 -I dts -O dtb -o "$stage/system.dtb" "$root/device-tree/system-top.dts"
cp "$k/arch/arm/boot/Image" "$stage/kernel.bin"
for name in configfs inv-mpu6050 inv-mpu6050-i2c libcomposite usb_f_mass_storage xilinx_dma; do
    path=$(find "$k" -type f -name "$name.ko")
    test -f "$path"
    cp "$path" "$stage/test-modules/"
done
for name in audio_1761 axi-i2s kc_axidma kc_keyboard kc_pm misc-io; do
    cp "$out/drivers/$name.ko" "$stage/test-modules/"
done
echo "Board files built in $stage"
