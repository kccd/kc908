#ifndef __AUDIO_SQL_H__
#define __AUDIO_SQL_H__

#include <complex.h>
#include <stdbool.h>
#include <stdint.h>

#define AUDIO_RATE  (32000)


typedef struct 
{  
    float maximum;
    bool  finished;
    float complex *out_buf;
    uint16_t out_size;   
}val_t;

typedef struct 
{
    void    (*init)(uint16_t point);
    void    (*push)(float complex *buf, uint16_t size);
    void    (*clear)(void);
    void    (*par_rst)(void);
    val_t   (*squelch)(float *out, uint16_t fft_div);    
    bool    (*status)(void); 
    void    (*destory)(void);
    uint8_t (*avg_cnt)(void);
}audio_t;

extern audio_t audio_sql;
extern void audio_sql_str_init(void);
#endif