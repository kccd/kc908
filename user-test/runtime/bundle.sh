#!/bin/sh
# Assemble the private initramfs directory. This script never runs board helpers.
set -eu
if [ "$#" -lt 4 ] || [ "$#" -gt 5 ]; then
    echo "usage: $0 kcsdr_ui kcsdr_system kc908_test.bit.bin new-key-bundle-dir [manual-sha256]" >&2
    exit 2
fi
ui=$1
engine=$2
bit=$3
out=$4
here=$(CDPATH='' cd -- "$(dirname "$0")" && pwd)
spec="$here/../../components/apps/kcsdr_ui/gui/app_spec"
cc=${CROSS_COMPILE:?Set the ARM Linux toolchain prefix}gcc
hash() { sha256sum "$1" | cut -d ' ' -f1; }
test -s "$ui" && test -s "$engine" && test -s "$bit" || exit 1
test "$(hash "$bit")" = f3cde9fd04fa1f1a9cec86b1187ee20fb9de40e248f7f890873466e319dac567
test ! -e "$out"
umask 077
stage=$(mktemp -d "$out.tmp.XXXXXXXX")
trap 'rm -rf "$stage"' EXIT
compile() {
    "$cc" -std=gnu99 -Os -static -s -I"$spec" "$here/$1.c" -o "$stage/$2"
}
compile key_live_service key-worker
compile stop_dma stop-dma
compile panel_init panel-init
compile reset_release reset-release
manual_sha=${5:-}
if [ -n "$manual_sha" ]; then
    test "${#manual_sha}" -eq 64
    case "$manual_sha" in *[!a-f0-9]*) exit 2 ;; esac
fi
sed "s/@MANUAL_SHA@/$manual_sha/" "$here/switch.sh" > "$stage/switch.sh"
cp "$bit" "$stage/hx9508.bit.bin"
sed -e "s/@UI_SHA@/$(hash "$ui")/" -e "s/@ENGINE_SHA@/$(hash "$engine")/" \
    "$here/arm.sh.in" > "$stage/arm.sh"
(
    cd "$stage"
    chmod 700 arm.sh switch.sh key-worker stop-dma panel-init reset-release
    sha256sum hx9508.bit.bin stop-dma panel-init reset-release key-worker switch.sh arm.sh > SHA256SUMS
    chmod 400 SHA256SUMS hx9508.bit.bin
    sha256sum -c SHA256SUMS
)
mv -T "$stage" "$out"
trap - EXIT
