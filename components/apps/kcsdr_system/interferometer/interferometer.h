#ifndef __INTERFEROMETER_H__
#define __INTERFEROMETER_H__
#include <stdint.h>
#include <stdbool.h>
#include "../deviceDriver/rfBoard.h"

typedef struct 
{
    float lev;
    int8_t port;
}int_trigger_t;

typedef struct
{
    float p1_lev;
    float p2_lev;
    float lev_rel;
    float phase_rel;
}ret_data;

struct interferometer_api
{
    bool (*init)(void);
    bool (*start)(void);
    bool (*stop)(void);
    void (*ref_set)(bool is_chan1);
    void (*avg_cnt)(uint16_t cnt);
    void (*trigger_lev)(float lev);
    void (*mode_set)(bool is_single);
    void (*fft_grep)(uint16_t point, uint8_t *buf);
    void (*frame_point_refresh)(uint32_t bw);
    void (*rbw_mode)(bool is_manual);
    uint32_t (*rbw_value)(uint32_t rbw_val);
    void (*sweep_trigger)(int_trigger_t *trigger);
    void (*stream_data)(ret_data *data);
    const fft_buf_t *(*buf_set_get)(void);
    bool (*running)(void);
};

extern struct interferometer_api interferometer;
extern void interferometer_str_init(void);
#endif
