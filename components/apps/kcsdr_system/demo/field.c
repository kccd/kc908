#include "../debug.h"
#include "./field.h"
#include "../deviceDriver/audio.h"
#include <math.h>
#include <assert.h>
#include <liquid/liquid.h>
#include <stdlib.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.141592653
#endif

#define AUDIO_SOURCE_FREQ   (600)
#define TONE_BUFFER         (100)
#define AUDIO_SOURCE_RATE   (32000)
#define SOURCE_GEN_LEN      (160)
#define SOURCE_GEN_MAX_LEN  (320)
#define SOURCE_GEN_APPEND_STEP (0.025f)

#define TONE_FILTER_LEN     (100.0f)

#define TONE_FREQ_UP2       (4700)
#define TONE_FREQ_UP1       (2500)
#define TONE_FREQ_MID       (1500)
#define TONE_FREQ_DOWN1     (800)
#define TONE_FREQ_DOWN2     (300)
#define TONE_LEV1_RANGE     (40)
#define TONE_LEV2_RANGE     (20)

struct field_api field;

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

static struct
{
    struct source_gen wave_sin;
    float  tone_buf[TONE_BUFFER];
    fir_resample        rsp_sin;  
    float           level_tone; 
    float           level_tone_step;
    float   complex * fir_buf;
    detector_type     det_type;
    uint8_t             tone_len;
    uint16_t             warn_th;
    float               gen_limit;
}field_val;

static float field_exec(float complex *buf, uint16_t size)
{
    float sum = 0;
    float real,imag;
    float field_tmp = 0;

    switch(field_val.det_type)
    {
        case PEAK:
        {
            float maximum = -200;
            for(uint16_t i = 0; i < size; i++)
            {
                real = crealf(buf[i]);
                imag = cimagf(buf[i]);


                field_tmp = real * real + imag * imag;
                if(field_tmp > maximum)
                {
                    maximum = field_tmp;
                }
            }

            sum = sqrtf(maximum);
        }break;
        case NPEAK:
        {
            float minimum = 200;
            for(uint16_t i = 0; i < size; i++)
            {
                real = crealf(buf[i]);
                imag = cimagf(buf[i]);


                field_tmp = real * real + imag * imag;
                if(field_tmp < minimum)
                {
                    minimum = field_tmp;
                }
            }

            sum = sqrtf(minimum);
        }break;
        case AVERAGE:
        {
            for(uint16_t i = 0; i < size; i++)
            {
                real = crealf(buf[i]);
                imag = cimagf(buf[i]);

                sum += sqrtf(real * real + imag * imag);
            }

            sum /= size;
        }break;
        case RMS:
        {
            float sum_i = 0;
            float sum_q = 0;
            for(uint16_t i = 0; i < size; i++)
            {
                real = crealf(buf[i]);
                imag = cimagf(buf[i]);

                sum_i += real * real;
                sum_q += imag * imag;
            }    

            sum =  (sum_i  + sum_q) / size;  

            sum = sqrtf(sum);    
        }break;
        default:
        {

        }break;
    }

    return (20 * log10f(sum));
}

static void field_level_tone(float val)
{
    field_val.level_tone = val;
}
static void field_tone_step(void)
{
    field_val.level_tone_step = (float)(TONE_FREQ_UP1 - TONE_FREQ_DOWN1) / (float)TONE_LEV1_RANGE;
}
static void field_tone_buf_len(uint8_t len)
{
    field_val.tone_len = len > TONE_BUFFER ? TONE_BUFFER : len;
}
static void field_tone_len_rst(float once_time)
{
    field_val.tone_len = TONE_FILTER_LEN / once_time;
    if(field_val.tone_len == 0){
        field_val.tone_len = 1;
    }
}
static float field_tone_freq_get(float rssi)
{
    float sum = 0;
    float rssi_tmp = powf(10, rssi / 20);

    for(uint8_t i = 0; i < field_val.tone_len - 1; i++)
    {
        field_val.tone_buf[i] = field_val.tone_buf[i + 1];
        sum += field_val.tone_buf[i];
    }

    field_val.tone_buf[field_val.tone_len - 1] = rssi_tmp;

    sum += rssi_tmp;

    rssi_tmp = 20 * log10f(sum / field_val.tone_len);

    float diff = rssi_tmp - field_val.level_tone;
    float freq = 0;
    float step = 0;

    if(fabs(diff) <= TONE_LEV1_RANGE)
    {
        if(diff >= 0)
        {
            if(diff > TONE_LEV1_RANGE / 2)
            {
                diff -= TONE_LEV1_RANGE / 2;
                step = (float)(TONE_FREQ_UP2 - TONE_FREQ_UP1) / (float)(TONE_LEV1_RANGE / 2);
                freq = TONE_FREQ_UP1;
            }
            else
            {
                step = (float)(TONE_FREQ_UP1 - TONE_FREQ_MID) / (float)(TONE_LEV1_RANGE / 2);
                freq = TONE_FREQ_MID;
            }
        }
        else 
        {
            if(diff < (-TONE_LEV1_RANGE / 2))
            {
                diff += TONE_LEV1_RANGE / 2;
                step = (float)(TONE_FREQ_DOWN1 - TONE_FREQ_DOWN2) / (float)(TONE_LEV1_RANGE / 2);
                freq = TONE_FREQ_DOWN1;
            }
            else
            {
                step = (float)(TONE_FREQ_MID - TONE_FREQ_DOWN1) / (float)(TONE_LEV1_RANGE / 2);
                freq = TONE_FREQ_MID;
            }
            
        }

        field_val.warn_th = 0;
    }
    else 
    {
        if(diff > 0)
        {
            freq = TONE_FREQ_UP2;

            if(diff >= (TONE_LEV1_RANGE + TONE_LEV2_RANGE))
            {
                diff = (TONE_LEV1_RANGE + TONE_LEV2_RANGE);
            }

            diff -= TONE_LEV1_RANGE;

            float adj = (TONE_LEV2_RANGE - diff);

            adj = 0.1752f * adj * adj + 0.4696f * adj + 1.3094f;

            field_val.warn_th = adj;
        }
        else 
        {
            freq = TONE_FREQ_DOWN2;
            field_val.warn_th = 0;
        }
    }

    freq += diff * step;

    // printf("freq = %f, diff = %f, step = %f\n", freq, diff, step);

    return freq;
}
static struct source_gen * field_generate_sin_wave(float freq)
{
    static float his_freq = TONE_FREQ_MID;
    static float his_phase = 0;
    static float gen_append = 0;

    if(freq <= 0)
    {
        freq = his_freq;
    }

    uint16_t gen_len = field_val.gen_limit;
    gen_append += SOURCE_GEN_APPEND_STEP;
    if(gen_append > 1){
        gen_len += gen_append;
        gen_append = 0;
    }

    float fs = AUDIO_SOURCE_RATE;
    float t1 = (float)gen_len / fs;
    float f0 = his_freq;
    float f1 = freq;
    float t = 0;
    float p = 0;

    // printf("generating wave frequency from %f to %f\n", f0, f1);
    static uint16_t compare_th = 0;
    static uint8_t silence_state = 0;
    // warn_th is used to keep silence period completed.
    static uint16_t warn_th = 0;

    switch(silence_state){
        case 0:{
            warn_th = field_val.warn_th;
            if(warn_th){
                silence_state = 1;
            }
        }break;
        case 1:{
            if(++compare_th >= warn_th){
                compare_th = 0;
                silence_state = 2;
            }
        }break;
        case 2:{
            static uint8_t silence_cnt = 0;

            f0 = f1 = 100;
            if(++silence_cnt >= warn_th / 4){
                silence_cnt = 0;
                silence_state = 0;
            }
        }break;
        default:{
            silence_state = 0;
        }break;
    }

    if(fabs(f0 - f1) > 1e-2f)
    {
        for(uint16_t i = 0; i < gen_len; i++)
        {
            t = i / fs;
            p = t1 / log(f1 / f0) * (f0 * pow(f1 / f0, t / t1) - f0);

            field_val.fir_buf[i] = cos( 2 * M_PI * (p + his_phase)) * 0.2;
        }

        t = gen_len / fs;
        p = t1 / log(f1 / f0) * (f0 * pow(f1 / f0, t / t1) - f0) + his_phase;

        his_phase = p - (int)p;
        his_freq = freq;
    }
    else 
    {
        for(uint16_t i = 0; i < gen_len; i++)
        {
            t = i / fs;

            /*
                note: the line below is meaningless,
                it's only used for guaranteeing consume same time as above for loop.
                Thus they can generate same audio source in same consumption time.
            */
            p = t1 / log(f1 / f0) * (f0 * pow(f1 / f0, t / t1) - f0);

            p = f0 * t;

            field_val.fir_buf[i] = cos( 2 * M_PI *(p + his_phase)) * 0.2;
        }

        p = f0 * gen_len / fs + his_phase;

        his_phase = p - (int)p;
    }

    for(uint16_t i = 0; i < gen_len;i++)
    {
        field_val.wave_sin.audio_source[2 * i] = crealf(field_val.fir_buf[i]); 
        field_val.wave_sin.audio_source[2 * i + 1] = field_val.wave_sin.audio_source[2 * i];                                   
    }
    field_val.wave_sin.len = gen_len * 2;

    // printf("len = %d\n", field_val.wave_sin.len);

    return &field_val.wave_sin;       
}
static uint32_t field_trigger_time_get(void)
{
    return ONCE_TIME * 1000;
}
static uint32_t field_reset_samp(fir_resample *sample)
{
    float r = sample->current_audio_rate / sample->current_input_rate;
    unsigned int n = sample->out_frame ;
    unsigned int nx = n ;
    unsigned int ny = (float)nx * r;

    // printf("r = %f\n", r);

    if(sample->is_malloc)
    {
        msresamp_crcf_destroy(sample->q);
    }
    
    float slsl = 80.0f;

    //this function will take about 300 ~ 400 ms , fuck!
    sample->q = msresamp_crcf_create(r, slsl);
    

    // printf("nx = %d, ny = %d\n", nx, ny);
    if(sample->x)
    {
        free(sample->x);
        sample->x = NULL;
    }
    // sample->x = (float complex *)realloc(sample->x, sizeof(float complex) * nx);
    sample->x = (float complex *)malloc(sizeof(float complex) * nx);
    assert(sample->x);

    uint32_t cnt = ny >= nx ? ny : nx;
    if(sample->y)
    {
        free(sample->y);
        sample->y = NULL;
    }    
    // sample->y = (float complex *)realloc(sample->y, sizeof(float complex) * cnt);  
    sample->y = (float complex *)malloc(sizeof(float complex) * cnt); 
    assert(sample->y); 
    sample->is_malloc = true;

quick_out:
    return ny;
}
static bool field_init(void)
{
    bool ret = true;

    field_val.wave_sin.len = SOURCE_GEN_MAX_LEN * 3;
    field_val.wave_sin.audio_source = (float *)malloc(sizeof(float) * field_val.wave_sin.len);
    assert(field_val.wave_sin.audio_source);

    field_val.fir_buf = (float complex *)malloc(sizeof(float complex) * field_val.wave_sin.len);
    field_val.rsp_sin.current_audio_rate = SOURCE_GEN_LEN;
    field_val.rsp_sin.current_input_rate = SOURCE_GEN_LEN;
    field_val.rsp_sin.x = NULL;
    field_val.rsp_sin.y = NULL;
    field_val.rsp_sin.check_period = 3;
    field_val.rsp_sin.rate_step = 2;
    field_val.rsp_sin.limit_low = 5;
    field_val.rsp_sin.limit_high = 10;
    field_val.rsp_sin.limit_low2 = 7;
    field_val.rsp_sin.limit_high2 = 9;
    field_val.rsp_sin.limit_th = 10;

    field_val.gen_limit = SOURCE_GEN_MAX_LEN;
    field_tone_step();   
    return ret;
}
static fir_resample *field_audio_resample_get(void)
{
    return &field_val.rsp_sin;
}

static void field_det_type(detector_type type)
{
    field_val.det_type = type;
}

void field_str_init(void)
{
    field.init = field_init;
    field.exec = field_exec;
    field.generate_sin_wave = field_generate_sin_wave;
    field.trigger_time_get = field_trigger_time_get;
    field.freq_get = field_tone_freq_get;
    field.level_tone = field_level_tone;
    field.reset_samp = field_reset_samp;
    field.audio_resample_get =  field_audio_resample_get;
    field.det_type = field_det_type;
    field.tone_len_rst = field_tone_len_rst;
}