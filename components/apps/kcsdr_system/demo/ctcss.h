#ifndef __CTCSS_H__
#define __CTCSS_H__

#include <stdint.h>
#include <stdbool.h>
#include <complex.h>

#define FREQ_LIST_SIZE (10)

typedef struct
{
    int16_t freq_list[FREQ_LIST_SIZE];
    uint8_t cnt;
}ctcss_list_t;

typedef enum
{
    CS_OFF,
    CS_CTC,
    CS_CDC,
}cs_type_t;




struct ctcss_api
{
    void (*init)(void);
    void (*filter)(float complex *in);
    float *(*fft)(float complex *in, uint32_t *fft_len);
    uint32_t (*request_cpl_len)(void);
    void     (*exec)(int samp_rate);
    const ctcss_list_t *(*result)(void);
    void (*sql_rate)(int samp_rate);
    void (*sql_freq)(float freq);
    bool (*sql_mute)(float in);
};

extern struct ctcss_api ctcss;
extern void ctcss_str_init(void);
#endif