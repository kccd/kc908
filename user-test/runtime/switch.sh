#!/bin/sh
# Maintenance switch verified on the KC908 3.2.4 test kernel. One direction only.
set -eu
cd /run/key-live
trap 'r=$?; echo KEY-LIVE-RC=$r' EXIT
ui=$1
# Resolve the request while the requesting UI and its PID marker are alive.
manual_sha=@MANUAL_SHA@
automatic=0
bit=hx9508.bit.bin
if [ -f auto-pid ]; then
    test "$(cat auto-pid)" = "$ui"
    automatic=1
elif [ -n "$manual_sha" ]; then
    bit=custom.bit.bin
    printf '%s  %s\n' "$manual_sha" "$bit" | sha256sum -c -
fi
engine=$(pidof kcsdr_system)
test "$(pidof kcsdr_ui)" = "$ui"
test "$(readlink "/proc/$engine/exe")" = /bin/kcsdr_system
id=$(cat /proc/sys/kernel/random/boot_id)
x=/sys/bus/platform/devices/f8007000.devcfg
test "$(cat "$x/enable_aes" "$x/aes_en_lock" "$x/is_partial_bitstream" "$x/prog_done" | tr -d '\n')" = 7001
printf '%s\n' 'f3cde9fd04fa1f1a9cec86b1187ee20fb9de40e248f7f890873466e319dac567  hx9508.bit.bin' | sha256sum -c -
# This board uses an active-low PL reset GPIO. Check before stopping apps.
test "$(tr -d '\000' </sys/firmware/devicetree/base/amba_pl/gpio@41200000/compatible)" = xlnx,pl-rst
command -v devmem >/dev/null
command -v usleep >/dev/null
echo HX-STOP-APPS
kill -STOP "$engine"
if ! kill -TERM "$ui" "$engine"; then kill -CONT "$engine" || :; exit 1; fi
kill -CONT "$engine" || :
for i in 1 2 3 4; do if ! pidof kcsdr_system kcsdr_ui >/dev/null; then break; fi; sleep 1; done
if pidof kcsdr_system kcsdr_ui >/dev/null; then exit 1; fi
sleep 1
if grep -q ' /bin/kcsdr_ui ' /proc/mounts; then umount /bin/kcsdr_ui; fi
# Receiver shutdown can leave IQ DMA in reset. Release reset only after
# the measurement processes have exited, before touching either DMA channel.
echo HX-RELEASE-BEFORE-STOP
devmem 0x41200000 32 0xffffffff
usleep 1000
./stop-dma
stamp() { read -r uptime rest </proc/uptime; printf '%s uptime=%s\n' "$1" "$uptime"; }
stamp HX-TIME-BLANK-START
echo 4 > /sys/class/graphics/fb0/blank
stamp HX-TIME-BLANK-END
op() { echo "HX-$4 $3 $2"; printf '%s\n' "$3" > "/sys/bus/$1/drivers/$2/$4"; }
op platform boardfb kc_display unbind
op platform audio_1761 kc_audio_1761 unbind
op platform axi-i2s kc_audio_i2s unbind
op platform cf_axi_adc 43c50000.axi_ad9361_top unbind
op spi ad9361 spi32766.0 unbind
op platform xiic-i2c 41600000.i2c unbind
op platform misc-io misc_io unbind
op platform kc_axidma dma_fft@0 unbind
op platform kc_axidma dma_demodu unbind
op platform fpga 43c30000.CONFIG_FPGA_ALL unbind
op platform xilinx-vdma 43000000.dma unbind
op platform xilinx-dma 40400000.dma unbind
op platform xilinx-dma 40410000.dma unbind
for n in /sys/bus/platform/devices/*; do
    [ -L "$n/driver" ] || continue
    case "$(readlink -f "$n")" in */amba_pl/*) echo "HX-STILL-BOUND $n"; exit 1;; esac
done
if grep -Eq ' (dma_fft_get|dma_demodu_get|dma_send|fpga|ad9361)$' /proc/misc; then echo HX-STALE-MISC; exit 1; fi
echo HX-CONFIG-START
echo 0 > "$x/enable_aes"
test "$(cat "$x/enable_aes")" = 0
exec 3>/dev/xdevcfg
test "$(cat "$x/prog_done")" = 0
dd if="$bit" bs=2775616 count=1 >&3
for i in 1 2 3; do [ "$(cat "$x/prog_done")" != 1 ] || break; sleep 1; done
test "$(cat "$x/prog_done")" = 1
exec 3>&-
test "$(cat /proc/sys/kernel/random/boot_id)" = "$id"
echo "HX-CONFIG-PASS same-boot=$id"
./reset-release
op platform xilinx-dma 40410000.dma bind
op platform xilinx-dma 40400000.dma bind
op platform xilinx-vdma 43000000.dma bind
op spi ad9361 spi32766.0 bind
op platform xiic-i2c 41600000.i2c bind
op platform cf_axi_adc 43c50000.axi_ad9361_top bind
op platform fpga 43c30000.CONFIG_FPGA_ALL bind
op platform misc-io misc_io bind
op platform kc_axidma dma_demodu bind
op platform kc_axidma dma_fft@0 bind
op platform axi-i2s kc_audio_i2s bind
op platform audio_1761 kc_audio_1761 bind
op platform boardfb kc_display bind
test -c /dev/snd/controlC0
test -c /dev/dma_fft_get
test -c /dev/fb0
test -c /dev/fpga
test -c /dev/i2c-0
stamp HX-TIME-EARLY-LCD-TRY
if /run/key-live/panel-init; then
    stamp HX-TIME-EARLY-LCD-END
    early_lcd=1
else
    stamp HX-TIME-EARLY-LCD-FAILED
    early_lcd=0
fi
cd /
# Manual picker resumes the spectrum. Automatic recovery reads the saved
# startup mode without touching persistent settings or the manual marker.
if [ "$automatic" -eq 1 ]; then
    echo 'KC908 AUTO resume saved startup mode'
else
    : > /run/key-live/resume-spectrum
fi
nohup /bin/kcsdr_system </dev/null >/run/key-live/engine.log 2>&1 &
engine_pid=$!
attempt=0
if command -v usleep >/dev/null 2>&1 && usleep 0; then
    limit=50
    wait_tick() { usleep 100000; }
else
    limit=5
    wait_tick() { sleep 1; }
fi
while [ "$attempt" -lt "$limit" ]; do
    ready_ui=$(pidof kcsdr_ui || :)
    if [ -n "$ready_ui" ] &&
       [ "$(readlink /proc/$engine_pid/exe 2>/dev/null || :)" = /bin/kcsdr_system ] &&
       [ "$(readlink /proc/$ready_ui/exe 2>/dev/null || :)" = /bin/kcsdr_ui ] &&
       [ "$(awk '/^PPid:/{print $2}' /proc/$ready_ui/status 2>/dev/null || :)" = "$engine_pid" ] &&
       grep -q ' /dev/fb0$' /proc/$ready_ui/maps 2>/dev/null; then
        break
    fi
    attempt=$((attempt + 1))
    wait_tick
done
# At the deadline retain the original fallback checks and LCD init order.
pidof kcsdr_system
pidof kcsdr_ui
stamp HX-TIME-APPS-PRESENT
if [ "$early_lcd" -eq 0 ]; then
    stamp HX-TIME-LCD-INIT-START
    /run/key-live/panel-init
    stamp HX-TIME-LCD-INIT-END
fi
echo "KEY-LIVE DISPLAY-INITIALIZED same-boot=$(cat /proc/sys/kernel/random/boot_id)"