#ifndef __AGC_H__
#define __AGC_H__
#include <stdint.h>
#include <stdbool.h>
#include <complex.h>

#define USE_SLEF_AGC

typedef enum
{
    EN_NONE,
    //analog demodualtion
    EN_FM,
    EN_AM,
    EN_USB,
    EN_LSB,
    EN_CW,
    EN_IQ,
    EN_END,
}demoTypeEnum;

typedef enum {
    kAgcOff,
    kAgcSlow,
    kAgcMid,
    kAgcFast,
}AgcResponseLevel;

struct agc_func_str
{
    bool    (*init)(void);
    void    (*bw_set)(float bw);
    void    (*exec)(float complex *in, float complex *out, uint32_t size);
    void    (*AgcResponse)(AgcResponseLevel level);
#ifdef USE_SLEF_AGC
    void (*reset)(demoTypeEnum type);
#else    
    void    (*reset)(void);
#endif    
};

extern struct agc_func_str agc;
extern void agc_str_init(void);
#endif
