#!/bin/sh
# Compile fresh copies so that no old object can enter the link.
set -eu
root=$(CDPATH='' cd -- "$(dirname "$0")/.." && pwd)
stage=${KC908_STAGE:?Set the PetaLinux target staging directory}
test -f "$stage/usr/include/sndfile.h" && test -f "$stage/usr/include/png.h" || {
    echo "Missing PetaLinux target headers under $stage" >&2
    exit 1
}
out=$1
case ${2:-file} in
    file) unset KC908_RECEIVER_SDK ;;
    sdk) export KC908_RECEIVER_SDK="$root/sdk" ;;
    *) echo "Unknown update backend" >&2; exit 2 ;;
esac
mkdir -p "$out"
out=$(cd "$out" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
libs=${KC908_LIBS:?Set the ARM dependency directory}
test -d "$libs/liquid_dsp" || { echo "Set KC908_LIBS to the external components/libs directory" >&2; exit 1; }
mkdir "$tmp/components"
ln -s "$(cd "$libs" && pwd)" "$tmp/components/libs"
apps="$tmp/build/linux/rootfs/apps"
mkdir -p "$apps"
export PETALINUX=${KC908_PETALINUX:-/opt/petalinux-v2016.2-final}
export CROSS_COMPILE=${CROSS_COMPILE:-$PETALINUX/tools/linux-i386/gcc-arm-linux-gnueabi/bin/arm-linux-gnueabihf-}
export CC=${CROSS_COMPILE}gcc
export CFLAGS="-mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard -I$stage/usr/include"
export LDFLAGS="-L$stage/usr/lib -Wl,-rpath-link,$stage/usr/lib:$stage/lib"
for name in kcsdr_system kcsdr_ui; do
    cp -R "$root/components/apps/$name" "$apps/"
    cd "$apps/$name"
    # Use only our explicit toolchain settings, never stale objects.
    test -z "$(find debug -name '*.o' -print -quit)" || {
        echo "Stale objects in $name/debug" >&2
        exit 1
    }
    : > apps.common.mk
    mkdir -p debug/obj debug/bin
    make -j6 "$name" > "$out/$name.log" 2>&1 || {
        grep -E 'error:|undefined reference|cannot find|No rule|not found' "$out/$name.log" | head -20
        tail -8 "$out/$name.log" >&2
        exit 1
    }
    "${CROSS_COMPILE}strip" -o "$out/$name" "$name"
done
