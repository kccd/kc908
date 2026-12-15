#ifndef __FILE_RECORD_H__
#define __FILE_RECORD_H__

#define USE_MA3_ENCODER     (0)
#define IQ_NORMALIZATION    (0)

#if USE_MA3_ENCODER
#if __SIZEOF_POINTER__ == 8
#include <lame/lame.h>
#else
#include <lame.h>
#endif
#endif
#include <sndfile.h>
#include <stdio.h>
#include <stdint.h>

#define RECORD_BUF_LEN (40960)

typedef enum 
{
    RCD_IQ,
    RCD_AUDIO,
}RECORD_TYPE;

typedef enum
{
    RCD_FAILED = -1,
    RCD_ING,
    RCD_SAVING,
    RCD_COMPLETE,
    RCD_COMPLETE_TIMEOUT,
    RCD_COMPLETE_SPACEOUT,
}record_status;
typedef struct 
{
    FILE        *fp;
    RECORD_TYPE type;
#if USE_MA3_ENCODER    
    uint8_t     buf[RECORD_BUF_LEN];
    lame_global_flags *audio_ecd;
#else 
    SNDFILE     *audio_ecd;
    SNDFILE     *audio_rcd_sql;
#endif    
    SNDFILE     *iq_ecd;
#if IQ_NORMALIZATION    
    int32_t     iq_maximum;
    int32_t     iq_samp_rate;
#endif    
    char        file_name[100];
}record_obj;


struct record_func_str
{
    void (*init)(void);
    record_obj *(*create)(RECORD_TYPE type, const char *name,uint32_t samp_rate);
    int (*write)(record_obj *obj, uint8_t *buf, uint32_t len);
    int (*write_sql)(record_obj *obj, uint8_t *buf, uint32_t len);
    void (*stop)(record_obj *obj);
};

extern struct record_func_str file_record;
extern void record_str_init(void);
#endif