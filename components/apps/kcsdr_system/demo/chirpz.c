#include "chirpz.h"

#include <math.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>

#include <liquid/liquid.h>

#define log_debug printf

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

struct chirpz_api chirpz;

static struct {
    uint16_t N; //input length
    uint16_t M; //output length
    uint16_t L; // fft length
    double complex  A; // start
    double complex  W; //step

    float complex  *fft_in;
    float complex  *fft_out;
    fftplan        fft_forward;
    fftplan        fft_backward;
    float*          fft_result;
    float complex*  yn_scale;
    float complex*  g_scale;
    float complex*  vr;
    uint32_t fft_buffer_size;
}chirpz_val;

static void chirpz_init(const chirpz_t* par) {
    chirpz_val.M = chirpz_val.N = par->points;

    float log_ret = log2f(chirpz_val.M + chirpz_val.N - 1);
    uint16_t ceil = ceilf(log_ret);

    chirpz_val.L = powf(2, ceil);

    log_debug("input length = %d, fft length = %d\n",
    chirpz_val.N, chirpz_val.L);

    double complex step = -I * 2 * M_PI * (par->f_stop - par->f_start)
                    / (par->points * par->samp_rate);
    chirpz_val.W = cexp(step);

    double complex start = I * 2 * M_PI * par->f_start / par->samp_rate;
    chirpz_val.A = cexp(start);

    log_debug("w = %f, %f, A = %f, %f\n",
    creal(chirpz_val.W), cimag(chirpz_val.W),
    creal(chirpz_val.A), cimag(chirpz_val.A));

    chirpz_val.fft_buffer_size = chirpz_val.L * sizeof(float complex);

    chirpz_val.fft_in = (float complex *)malloc(chirpz_val.fft_buffer_size);
    assert(chirpz_val.fft_in);
    memset(chirpz_val.fft_in, 0, chirpz_val.fft_buffer_size);
    chirpz_val.fft_out = (float complex *)malloc(chirpz_val.fft_buffer_size);
    assert(chirpz_val.fft_out);
    memset(chirpz_val.fft_out, 0, chirpz_val.fft_buffer_size);

    chirpz_val.fft_forward = fft_create_plan(chirpz_val.L, chirpz_val.fft_in, chirpz_val.fft_out, LIQUID_FFT_FORWARD, 0);
    chirpz_val.fft_backward = fft_create_plan(chirpz_val.L, chirpz_val.fft_in, chirpz_val.fft_out, LIQUID_FFT_BACKWARD, 0);
    chirpz_val.fft_result = (float *)malloc(chirpz_val.L * sizeof(float));
    assert(chirpz_val.fft_result);

    chirpz_val.yn_scale = (float complex *)malloc(chirpz_val.fft_buffer_size);
    memset(chirpz_val.yn_scale, 0, chirpz_val.fft_buffer_size);

    for (int i = 0; i < chirpz_val.N; ++i) {
        double complex a = cpow(chirpz_val.A, -i);
        double complex b = cpow(chirpz_val.W, (i * i) / 2.0);

        chirpz_val.yn_scale[i] = a * b;
    }

    chirpz_val.vr = (float complex *)malloc(chirpz_val.fft_buffer_size);
    memset(chirpz_val.vr, 0, chirpz_val.fft_buffer_size);

    for (int i = 0; i < chirpz_val.M; ++i) {
        chirpz_val.fft_in[i] = cpow(chirpz_val.W, (-i * i) / 2.0);
    }

    int k = chirpz_val.N - 1;
    for (int i = chirpz_val.L - chirpz_val.N + 1; i < chirpz_val.L; ++i) {
        chirpz_val.fft_in[i] = cpow(chirpz_val.W,
        (-k * k) / 2.0);
        k-= 1;
    }

    fft_execute(chirpz_val.fft_forward);

    memcpy(chirpz_val.vr, chirpz_val.fft_out, chirpz_val.fft_buffer_size);

    chirpz_val.g_scale = (float complex *)malloc(chirpz_val.M * sizeof(float complex));
    for (int i = 0; i < chirpz_val.M; ++i) {
        chirpz_val.g_scale[i] = cpow(chirpz_val.W, (i * i) / 2.0);
    }
}

static float* chirpz_exec(float complex* in, uint16_t len) {
    if (len != chirpz_val.M) {
        return NULL;
    }

    memset(chirpz_val.fft_in, 0, chirpz_val.fft_buffer_size);

    for (int i = 0; i < chirpz_val.M; ++i) {
        chirpz_val.fft_in[i] = in[i] * chirpz_val.yn_scale[i];
    }
    fft_execute(chirpz_val.fft_forward);
    for (int i = 0; i < chirpz_val.L; ++i) {
        chirpz_val.fft_in[i] =
        chirpz_val.fft_out[i] * chirpz_val.vr[i];
    }

    fft_execute(chirpz_val.fft_backward);
    for (int i = 0; i < chirpz_val.M; ++i) {
        chirpz_val.fft_out[i] =
        chirpz_val.fft_out[i] * chirpz_val.g_scale[i];

        chirpz_val.fft_result[i] = cabsf(chirpz_val.fft_out[i] / chirpz_val.L);
    }

    return chirpz_val.fft_result;
}

void chirpz_str_init(void) {
    chirpz.init = chirpz_init;
    chirpz.exec = chirpz_exec;
}