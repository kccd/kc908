#ifndef __FIR_H__
#define __FIR_H__
#include <stdint.h>
#include <stdbool.h>
#include <complex.h>
#include <liquid/liquid.h>


#define USE_NE10

struct win_par
{
    float *buf;
    uint16_t len;
    float cutoff;
    float transition;
    float stop_band;
    float input_freq;
};

struct source_par
{
    float complex *buf;
    uint32_t len;
};

typedef struct
{
    float    final_lambda;
    uint32_t final_fftfs;
    float    alpha;
    bool     is_manual;
    uint32_t real_rbw;
    float    level_offset;
}rbw_t;

typedef struct
{
    msresamp_crcf       q;
    float complex       *x;
    float complex       *y;
    uint16_t            current_audio_rate;
    float               current_input_rate;
    uint32_t            out_frame;
    bool                is_malloc;
    bool                is_reset;
    int16_t            check_cnt;
    int16_t            check_period;
    int16_t            check_sum;
    int16_t            rate_step;
    int8_t             limit_low;
    int8_t             limit_high;
    int8_t             limit_low2;
    int8_t             limit_high2;    
    int32_t            data_tmp;
    uint8_t             data_state;
    float               frame_times;
    uint32_t            limit_th;
}fir_resample;

struct fir_func_str
{
    bool    (*init)(void);
    void    (*audio_win)(float cutoff, float transition, float stop_band);  
#ifdef USE_NE10
    struct source_par * (*kaiser_filter)(float *wave);
#else    
    struct source_par * (*kaiser_filter)(float complex *wave);
#endif    
    struct source_par * (*audio_filter)(float complex *wave, uint32_t len);
    int32_t  (*out_bw)(uint32_t freq);
    uint32_t (*set_audio_bw)(uint32_t bw);
    void     (*int2_float)(const int *in, float *out, int len);
    void     (*float2_int)(float *in, int *out, int len);
    void     (*window_gaussian)(float *win, uint16_t point, float alpha_val);
    uint32_t (*rbw_set)(rbw_t *rbw, uint16_t fft_point, float *win);
    float     (*compensate_handle)(uint16_t fir, uint16_t fft_point, float *compensate);
    void     (*demodu_prepare)(void);
    void     (*demodu_ssb)(bool is_lsb, float complex *in, float *out, int size);
    float    (*offset)(void);
    void    (*bw_limit)(uint32_t limit);
    void    (*audio_hpf)(bool enable);
};

extern struct fir_func_str fir;
extern void fir_str_init(void);
#endif