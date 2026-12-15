/* Only the dual-channel comparator uses this additional cold-start check.
 * Each tick is 500 ms or more. A change to the IQ epoch means either a
 * completed transfer or reconfiguration. Both invalidate the whole window. */
#ifndef KC_CMP_TEST
#include "../app_interferometer/app_itfomt_basic.h"
extern itfomtSaveValue_t itfomtSaveValue;
extern bool itfomtTaskFlag_spec;
#endif

struct kc_cmp_watch {
    uint32_t first, last;
    unsigned fft, iq, samples;
};

static struct kc_cmp_watch cmp_watch;

static void kc_cmp_reset(void)
{
    cmp_watch.samples = 0;
}

static bool kc_cmp_step(uint32_t now, unsigned fft, unsigned iq)
{
    struct kc_cmp_watch *w = &cmp_watch;
    if (!itfomt_init_str || !itfomt_init_str->runstop || !itfomtTaskFlag_spec ||
        itfomtSaveValue.itfomt_mode != 1 || itfomtSaveValue.TrigA_flag ||
        itfomtSaveValue.TrigB_flag || !(itfomtSaveValue.span_spec >= 0.05 &&
        itfomtSaveValue.span_spec <= 15.0) || (fft & 3u) != 1 || (iq & 3u) != 1 ||
        fft < 5 || iq < 5) {
        kc_cmp_reset();
        return false;
    }
    if (!w->samples || iq != w->iq || now-w->last > 900u ||
        now-w->last < 500u || fft <= w->fft || fft-w->fft < 8u) {
        w->first = now;
        w->samples = 0;
    }
    w->last = now;
    w->iq = iq;
    w->fft = fft;
    ++w->samples;
    return w->samples >= 7 && now-w->first >= 3000u;
}

static bool kc_cmp_confirm(unsigned iq, unsigned fft)
{
    unsigned current_fft, current_iq;
    FILE *f = fopen(KC_HEALTH,"r");
    if (!f) return false;
    int n = fscanf(f,"%u %u",&current_fft,&current_iq);
    fclose(f);
    return n == 2 && current_iq == iq && current_fft >= fft &&
           (current_fft & 3u) == 1;
}
