#ifndef __RESAMP_H__
#define __RESAMP_H__
#include <complex.h>
#include <stdint.h>

struct resample_func_str
{
    void (*exec)(float complex *in, uint16_t in_num, 
    float complex *out, uint16_t *out_num,
    float ratio);
};
extern struct resample_func_str   resample;
extern void resample_str_init(void);
#endif