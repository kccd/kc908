#include "audio_sql.h"
#if __SIZEOF_POINTER__ == 8
#include "rb.h"
#else 
#include "../ds/rb.h"
#endif

#include <liquid/liquid.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>


audio_t audio_sql;

#define DELAY_CNT   (18)
#define AVERAGE_CNT (3)

// #define DEBUG

struct lh
{
    float low;
    float high;
};

static struct 
{
    bool is_voice;
    float complex *in;
    float complex *out;
    float *fft_result;
    float *frame_max;
    float complex *out_buf;
    uint16_t out_size;
    fftplan fft;
    uint16_t point;
    int8_t delay_cnt;
    uint16_t fft_buf_cnt;
    struct lh lfhf;
    struct lh inex;

    struct ring_buffer *in_rb;
}audio_val;

#ifdef DEBUG
FILE *fp_max;
FILE *fp_lh;
FILE *fp_inex;
#endif

static void audio_init(uint16_t point)
{
    audio_val.in = (float complex *)malloc(point * sizeof(float complex));
    assert(audio_val.in);
    audio_val.out = (float complex *)malloc(point * sizeof(float complex));
    assert(audio_val.out);

    audio_val.out_size = point * AVERAGE_CNT;

    audio_val.frame_max = (float *)malloc(AVERAGE_CNT * sizeof(float));
    assert(audio_val.frame_max);

    audio_val.fft_result = (float *)malloc(audio_val.out_size * sizeof(float));
    assert(audio_val.fft_result);

    audio_val.out_buf = (float complex *)malloc(audio_val.out_size * sizeof(float complex));
    assert(audio_val.out_buf);

    audio_val.in_rb = rb.create(point * sizeof(float complex) * 100);
    assert(audio_val.in_rb);

    audio_val.fft = fft_create_plan(point, audio_val.in, audio_val.out, LIQUID_FFT_FORWARD, 0);
    audio_val.point = point;

#ifdef DEBUG
    fp_max = fopen("./squ_maximum", "w");
    assert(fp_max);
    fp_lh = fopen("./squ_lfhf", "w");
    assert(fp_lh);
    fp_inex = fopen("./squ_inex", "w");
    assert(fp_inex);        
#endif    
}
static void audio_push(float complex *buf, uint16_t size)
{
    rb.write(audio_val.in_rb, (uint32_t)size * sizeof(float complex), (uint8_t *)buf);
}
static void audio_clear(void)
{
    rb.flush(audio_val.in_rb, audio_val.in_rb->size, NULL);
    audio_sql.par_rst();
}
static void audio_fft_average(void)
{
    for(int i = 0; i < audio_val.point; i++)
    {
        float sum = audio_val.fft_result[i];

        for(int j = 1; j < AVERAGE_CNT; j++)
        {
            sum += audio_val.fft_result[i + j * audio_val.point];
        }

        audio_val.fft_result[i] = sum / AVERAGE_CNT;
    }
}
static float audio_maximum(int index)
{
    uint16_t start_index = 300.0 / AUDIO_RATE * audio_val.point;
    
    float maximum = 0;

    for(int i = start_index; i < audio_val.point / 2; i++)
    {
        if(maximum < audio_val.fft_result[i + index * audio_val.point])
        {
            maximum = audio_val.fft_result[i + index * audio_val.point];
        }
    }

    return maximum;
}
static struct lh audio_lfhf(int index, uint16_t fft_div)
{
    uint16_t start_index = 300.0 / AUDIO_RATE * audio_val.point;
    uint16_t lf_size = (float)fft_div / AUDIO_RATE * audio_val.point;
    uint16_t lf_index = lf_size;
    struct lh val = {0};

    for(int i = start_index - 1; i < lf_index; i++)
    {
        val.low += audio_val.fft_result[i + index * audio_val.point];     
    }

    for(int i = lf_index - 1 ; i < 2 * lf_index - start_index; i++)
    {
        val.high += audio_val.fft_result[i + index * audio_val.point + 2 * lf_index - start_index];      
    }

    return val;
}
static struct lh audio_inex(int index)
{
    uint16_t start_index = 300.0 / AUDIO_RATE * audio_val.point;
    uint16_t in_index = 3400.0 / AUDIO_RATE * audio_val.point;
    uint16_t ex_index = 4800.0 / AUDIO_RATE * audio_val.point;

    struct lh val = {0};
    for(int i = start_index - 1; i < in_index; i++)
    {
        val.low += audio_val.fft_result[i + index * audio_val.point];      
    }

    for(int i = in_index - 1; i < ex_index; i++)
    {
        val.high += audio_val.fft_result[i + index * audio_val.point + ex_index];         
    }

    return val;
}
static val_t audio_squelch(float *out, uint16_t fft_div)
{
    val_t val = {0};

    bool  handle = false;
    val.finished = false;

    for(int i = 0; i < AVERAGE_CNT; i++)
    {
        if(rb.read(audio_val.in_rb, 
        audio_val.point * sizeof(float complex), 
        (uint8_t *)audio_val.in) == true)
        {
            memcpy(audio_val.out_buf + audio_val.fft_buf_cnt * audio_val.point, audio_val.in, 
            sizeof(float complex) * audio_val.point);

            fft_execute(audio_val.fft);

            for(int i = 0; i < audio_val.point; i++)
            {
                audio_val.fft_result[i + audio_val.fft_buf_cnt * audio_val.point] = 
                sqrtf(crealf(audio_val.out[i]) * crealf(audio_val.out[i]) + 
                cimagf(audio_val.out[i]) * cimagf(audio_val.out[i]));  
            
            }

            float maximum = audio_maximum(audio_val.fft_buf_cnt);
            audio_val.frame_max[audio_val.fft_buf_cnt] = maximum;       

            struct lh lh_tmp = audio_lfhf(audio_val.fft_buf_cnt, fft_div);

            audio_val.lfhf.low += lh_tmp.low;
            audio_val.lfhf.high += lh_tmp.high;

            struct lh inex_tmp = audio_inex(audio_val.fft_buf_cnt);

            audio_val.inex.low += inex_tmp.low;
            audio_val.inex.high += inex_tmp.high;
    #ifdef DEBUG
            for(int i = 0; i < audio_val.point; i++)
            {
                fwrite(&maximum, sizeof(maximum), 1, fp_max);
            }
    #endif         

            if(++audio_val.fft_buf_cnt >= AVERAGE_CNT)
            {
    #ifdef DEBUG
            for(int i = 0; i < audio_val.point * AVERAGE_CNT; i++)
            {
                float val = audio_val.lfhf.low / audio_val.lfhf.high;
                fwrite(&val, sizeof(val), 1, fp_lh);
                val = audio_val.inex.low / audio_val.inex.high;
                fwrite(&val, sizeof(val), 1, fp_inex);
            }
    #endif             

                audio_val.fft_buf_cnt = 0;
                handle = true;
                break;
            }
        }
        else 
        {
            break;
        }
    }


    if(handle == true)
    {
        val.out_buf = audio_val.out_buf;
        val.out_size = audio_val.out_size;
        val.finished = true;

        if(out != NULL)
        {
            memcpy(out, audio_val.fft_result, sizeof(float) * audio_val.point * AVERAGE_CNT);
        }
        //average
        // audio_fft_average();

        for(int i = 0; i < AVERAGE_CNT; i++)
        {
            audio_val.is_voice = 0;

            if(audio_val.frame_max[i] < 1)
            {
                audio_val.is_voice = 1;
            }
            else 
            {
                float lfhf_result = audio_val.lfhf.low / audio_val.lfhf.high;
                float inex_result = audio_val.inex.low / audio_val.inex.high;

                if(lfhf_result > inex_result)
                {
                    audio_val.is_voice = 1;
                }
                else if((lfhf_result > (1.9 + 1.5)) || (lfhf_result < 0.08))
                {
                    audio_val.is_voice = 1;
                }
                else if(lfhf_result < (1.35 + 0.8))
                {
                    audio_val.is_voice = 0;
                }
                else 
                {
                    if((inex_result > 0.5) && (inex_result < 2.0))
                    {
                        audio_val.is_voice = 0;
                    }
                    else 
                    {
                        audio_val.is_voice = 1;
                    }
                }
            }

            if(audio_val.is_voice)
            {
                audio_val.delay_cnt = DELAY_CNT;
            }
            else if(--audio_val.delay_cnt > 0)
            {
                audio_val.is_voice = 1;
            }
            else 
            {
                audio_val.is_voice = 0;
                audio_val.delay_cnt = 0;
            }            

            if(audio_val.is_voice == 0)
            {
                memset(audio_val.out_buf + i * audio_val.point,
                0, sizeof(float complex) * audio_val.point);
            }
        }
        memset(&audio_val.lfhf, 0, sizeof(audio_val.lfhf));
        memset(&audio_val.inex, 0, sizeof(audio_val.inex));
    }

    return val;
}
static bool audio_status(void)
{
    return audio_val.is_voice;
}
static void audio_par_rst(void)
{   
    audio_val.fft_buf_cnt = 0;
    audio_val.delay_cnt = 0;
}
static void audio_destory(void)
{
    free(audio_val.in);
    free(audio_val.out);
    free(audio_val.out_buf);
    rb.destory(audio_val.in_rb);
#ifdef DEBUG
    fclose(fp_max);
    fclose(fp_lh);
    fclose(fp_inex);
#endif    
}
static uint8_t audio_avg_cnt(void)
{
    return AVERAGE_CNT;
}
void audio_sql_str_init(void)
{
    audio_sql.init = audio_init;
    audio_sql.squelch = audio_squelch;
    audio_sql.status = audio_status;
    audio_sql.push = audio_push;
    audio_sql.clear = audio_clear;
    audio_sql.destory = audio_destory;
    audio_sql.avg_cnt = audio_avg_cnt;
    audio_sql.par_rst = audio_par_rst;
}