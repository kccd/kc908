#ifndef __DEMO_H__
#define __DEMO_H__

#include <stdint.h>
#include <stdbool.h>

#include "./agc.h"
#include "ctcss.h"

#define DBG_STREAM_SEND     0
#define STREAM_PROTOCOL_ETH 1

typedef enum
{
    ATTACH_FIELD,
    ATTACH_A_DEMODU,
    ATTACH_D_DEMODU,
    ATTACH_NONE,
}audio_attach;

typedef struct 
{
    float   lev;
    bool    is_on;
}squelch;

typedef struct
{
    cs_type_t   type;
    bool        is_enable;
}cs_analyze_t;

typedef struct
{
    cs_type_t type;
    int16_t   freq;
    uint8_t   polar;
}cs_control_t;
struct demoFuncStr
{
    bool (*dataInit)(void);
    void (*start)(void);
    void (*stop)(void);
    void (*demodulate)(demoTypeEnum en_type);
    int32_t (*rate_set)(float rate, float kf_val, float fir_in);
    uint16_t (*wave_len_get)(void);
    void    (*audio_attach_set)(audio_attach attach);
    void (*is_changing)(bool status);
    float (*field_get)(void);
    void (*rx_squelch)(const squelch *sql);
    bool (*is_silence)(void);
    void (*cw_freq)(float freq);
    void (*nc)(bool is_on);
    void (*mute)(bool is_on);
    void (*audio_sql)(bool is_on);
    void (*demodu_agc)(uint8_t agc_level);
    bool (*is_audio_bw_div)(void);
    bool (*is_demo_bw_div)(void);
    void (*record)(uint8_t type, bool is_start, char *name);
    int8_t (*record_status)(void);
    void (*ctcss_analyze)(const cs_analyze_t *analyze);
    void (*ctcss_sql)(const cs_control_t *ctl);
    bool (*is_speaker_on)(void);
    void (*demodu_skip)(bool skip);
};

extern struct demoFuncStr demo;
extern void demo_strInit(void);
#endif

