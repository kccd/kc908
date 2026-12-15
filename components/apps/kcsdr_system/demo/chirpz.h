#ifndef MATH_CHIRPZ_H__
#define MATH_CHIRPZ_H__

#include <stdint.h>
#include <complex.h>

typedef struct {
    uint16_t points; // the number of input data with complex type
    float samp_rate; // the sample rate of signal
    float f_start; // the start frequency
    float f_stop; // the stop frequency
}chirpz_t;

struct chirpz_api {
    void (*init)(const chirpz_t* par);
    float* (*exec)(float complex* in, uint16_t len);
};

extern struct chirpz_api chirpz;
extern void chirpz_str_init(void);

#endif // MATH_CHIRPZ_H__