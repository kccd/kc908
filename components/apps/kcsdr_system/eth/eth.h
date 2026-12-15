#ifndef __ETH_H__
#define __ETH_H__

#include <stdint.h>
#include <stdbool.h>
#include "../config/config.h"
#include "../deviceDriver/rfBoard.h"
#include "../zerospan/zeroSpan.h"
#include "../deviceDriver/fpgaCtl.h"

typedef enum
{
    OP_OK,
    OP_ERR_UPDATE_FILE,
    OP_ERR_UPDATE_CRC,
    OP_ERR_UPDATE_SYSTEM,
    OP_ERR_UPDATE_ROOTFS,
    OP_ERR_UPDATE_RF,
    OP_ERR_UPDATE_PM,
    OP_ERR_UPDATE_FPGA,
    OP_ERR_UPDATE_ENGINE,
    OP_ERR_UPDATE_UI,
}statusEnum;

struct temp_press
{
    float   rb_temp;
    float   mb_temp;
    float   cpu_temp;
    float   adc_temp;
    float   pressure;
    float   altitude;
};
typedef struct
{
    bool is_flag;
    sweep_freq_t data;
    bool is_block;
}shm_flag;
typedef struct 
{
    uint8_t     val;
    bool        is_p1;
}gain_t;
typedef struct 
{
    bool is_start;
    bool is_double_chan;
}fft_trigger;
typedef struct 
{
    uint32_t val;
    bool     have_fir;
}demode_bw;
struct ethFuncStr
{
    bool (*dataInit)(void);
    bool (*start)(void);
    void (*free)(void);
    void (*send_progress)(uint8_t *buf, uint32_t size);
    void (*send_log)(uint8_t *buf, uint32_t size);
    int  (*shm_send)(uint8_t *buf, uint32_t size, shm_flag *flag);
    int  (*shm_send_fast)(uint8_t *buf, uint32_t size, shm_flag *flag);
    void (*set_actually_fft_point)(uint16_t point);
    void (*fft_channel_trigger)(fft_trigger *trigger);
    void (*cal_det)(bool is_on);
    void (*send_stream)(uint8_t *buf, uint32_t size);
    void (*stream_send_set)(int (*in)(void));
    void (*spec_mode_reset)(spec_mode mode);
    uint32_t (*spec_sweep_time)(void);
    void (*det_type)(detector_type type);
    uint32_t (*rx_ui_speed)(float speed);
    bool (*fft_is_run)(void);
    bool (*data_is_double_chan)(void);
    spec_mode (*sweep_mode)(void);
    void (*refersh_buf)(void);
};

extern struct ethFuncStr eth;
extern void eth_strInit(void);
#endif

