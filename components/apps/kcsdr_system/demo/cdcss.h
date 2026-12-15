#ifndef __CDCSS_H__
#define __CDCSS_H__

#include <stdbool.h>
#include <stdint.h>
#include <complex.h>

#include "ctcss.h"

typedef struct
{
    uint32_t (*request_len)(void);
    void (*exec)(float complex *in);
    const ctcss_list_t *(*result)(void);
    bool (*mute)(void);
    void (*sql_freq)(int16_t freq, uint8_t polar);
    bool (*sql_mute)(void);
}dcs_api;

extern dcs_api dcs;
extern void dcs_api_init(float resamp_in_rate);

#endif