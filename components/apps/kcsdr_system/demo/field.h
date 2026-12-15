#ifndef __FIELD_H__
#define __FIELD_H__
#include <stdint.h>
#include <stdbool.h>
#include <complex.h>
#include "./fir.h"
#include "../deviceDriver/fpgaCtl.h"

#define USE_DOUBLE_RSP 1

struct source_gen
{
    float   *audio_source;
    uint32_t index;
    uint16_t len;
};

struct field_api
{
    bool (*init)(void);
    float (*exec)(float complex *buf, uint16_t size);
    struct source_gen *(*generate_sin_wave)(float freq);
    uint32_t (*trigger_time_get)(void);
    float (*freq_get)(float rssi);
    void (*level_tone)(float val);
    uint32_t (*reset_samp)(fir_resample *sample);
    fir_resample *(*audio_resample_get)(void);
    void (*det_type)(detector_type type);
    void (*tone_len_rst)(float once_time);
    void (*gen_limit_set)(float iq_rate);
};

extern struct field_api field;
extern void field_str_init(void);
#endif