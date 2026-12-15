/* Called from menuBar_refresh on the LVGL thread; no MMIO or sleeping. */
#include <unistd.h>
#include <time.h>
#include <fcntl.h>
#include <string.h>
extern bool recvRecordingFlag;
extern cfg_all_set_value cfg_set_value;
#define KC_HEALTH "/sys/module/kc_axidma/parameters/capture_health"
#define KC_AUTO "/run/key-live/auto-pid"
#define KC_USED "/run/key-live/auto-attempted"
#define KC_SOCKET "/run/kc908-switch.sock"

#include "cmp_watch.inc"

static bool kc_measure_mode(int mode)
{
    return mode == SPECTRUM || mode == RECEIVER || mode == INTERFEROMETER;
}

static int kc_fault(int mode, unsigned fft, unsigned iq)
{
    if (mode == RECEIVER || mode == INTERFEROMETER) {
        if ((iq & 3u) == 3u) return 2;
    }
    return (mode == SPECTRUM || mode == RECEIVER) && (fft & 3u) == 3u ? 1 : 0;
}

static bool kc_pcm_closed(void)
{
    FILE *f = fopen("/proc/asound/card0/pcm0p/sub0/hw_params","r");
    char s[24];
    if (!f) return false;
    bool closed = fgets(s, sizeof(s), f) && !strcmp(s, "closed\n");
    fclose(f);
    return closed;
}

static bool kc_mark_request(void)
{
    char line[32];
    int n = snprintf(line,sizeof(line),"%ld\n",(long)getpid());
    int fd = open(KC_AUTO,O_WRONLY|O_CREAT|O_EXCL,0600);
    if (fd < 0) return false;
    bool ok = write(fd,line,n) == n;
    if (close(fd) || !ok) { unlink(KC_AUTO); return false; }
    return true;
}

static void kc_recover_tick(uint16_t key)
{
    static bool done, settling;
    static uint32_t last, started, input, cmp_entered;
    static int previous = -1;
    static unsigned seen, pending;
    static bool from_spectrum;
    struct stat st;
    struct timespec ts;
    if (done || clock_gettime(CLOCK_MONOTONIC,&ts)) return;
    uint32_t now = (uint32_t)ts.tv_sec * 1000u + (uint32_t)ts.tv_nsec / 1000000u;
    if (key != KEY_NOR_NULL) {
        kc_cmp_reset();
        input = now;
        pending = 0;
        if (settling) done = true;
        return;
    }
    if (now-last < 500u || now-input < 1500u) return;
    last = now;
    int mode = CUR_UI_STATUS;
    if (previous != mode) { previous=mode; pending=0; kc_cmp_reset(); cmp_entered=now; }
    if (!kc_measure_mode(mode) || !kc_measure_mode(cfg_set_value.poweroffPicStatus) ||
        picker_card || GetKeyLock() || GetShiftFlag() || GetScrTestFlag() ||
        modecontinuousdown || !isUsb30LocalMode || enter_win_flag ||
        recvRecordingFlag || GetRunflag()!=RUN || spec_autoSet_flag ||
        modebatton.batton.func != modefun ||
        (mode == SPECTRUM && (b_spec_sweep_single || spec_trigger_mode != SPEC_FREERUN ||
                              b_spec_sweep_time_manual)) ||
        stat(KC_SOCKET,&st) || !S_ISSOCK(st.st_mode)) {
        kc_cmp_reset();
        pending = 0;
        if (settling) done = true;
        return;
    }
    if (settling) {
        if (mode != SPECTRUM || now-started > 8000u) { done = true; return; }
        if (now-started < 1500u || !kc_pcm_closed()) return;
        done = true;
        if (from_spectrum) {
            FILE *probe = fopen(KC_HEALTH,"r");
            unsigned status;
            if (!probe) return;
            bool same = fscanf(probe,"%u",&status)==1 && status==seen;
            fclose(probe);
            if (!same) return;
        }
        if (!kc_mark_request()) return;
        if (kc908_picker_submit()) {
            unlink(KC_AUTO);
            fprintf(stderr,"KC908 AUTO submit failed\n");
        } else fprintf(stderr,"KC908 AUTO submitted once\n");
        return;
    }
    FILE *f = fopen(KC_HEALTH,"r");
    if (!f) { kc_cmp_reset(); pending=0; return; }
    unsigned fft, iq;
    int n = fscanf(f,"%u %u",&fft,&iq);
    fclose(f);
    unsigned fault = n == 2 ? kc_fault(mode,fft,iq) : 0;
    bool stalled_pair = false;
    if (mode == INTERFEROMETER) {
        if (now-cmp_entered <= 30000u && n == 2 && !fault && spec_run_flag == RUN && !b_spec_sweep_single &&
            spec_trigger_mode == SPEC_FREERUN && !b_spec_sweep_time_manual) {
            stalled_pair = kc_cmp_step(now, fft, iq);
            if (stalled_pair) fault = 2;
        } else kc_cmp_reset();
    }
    if (!fault) { pending=0; return; }
    unsigned value = fault == 1 ? fft : iq;
    if (pending != (unsigned)fault || seen != value) {
        pending=fault; seen=value;
        return;
    }
    if (spec_run_flag != RUN || b_spec_sweep_single || spec_trigger_mode != SPEC_FREERUN || b_spec_sweep_time_manual) return;
    if (stalled_pair && !kc_cmp_confirm(iq, fft)) {
        pending=0;
        kc_cmp_reset();
        return;
    }
    int fd = open(KC_USED,O_WRONLY|O_CREAT|O_EXCL,0600);
    if (fd < 0) { done = true; return; }
    close(fd);
    if (stalled_pair)
        fprintf(stderr,"KC908 V12 comparator stalled fft=%u iq=%u ms=%u\n",
                fft, iq, (unsigned)(now-cmp_watch.first));
    fprintf(stderr,"KC908 AUTO confirmed channel=%s mode=%d saved=%d\n",
            fault==1 ? "FFT":"IQ", mode,(int)cfg_set_value.poweroffPicStatus);
    from_spectrum = mode == SPECTRUM;
    if (mode != SPECTRUM && app_spec_enter(NULL)) { done=true; return; }
    if (CUR_UI_STATUS != SPECTRUM) { done=true; return; }
    settling=true;
    started=now;
}
