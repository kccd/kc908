#ifndef __ENGINE_H__
#define __ENGINE_H__

#include <stdint.h>
#include <stdbool.h>
#include <pthread.h>
#include "../deviceDriver/rfBoard.h"
#include "../deviceDriver/cb.h"
#include "../demo/demo.h"
#include "../deviceDriver/fpgaCtl.h"
#include "../deviceDriver/pm.h"
#include "../deviceDriver/audio.h"
#include "../interferometer/interferometer.h"
#include "../config/file_play.h"


/*
 *message type
 */
enum msgTypeEnum
{
    MSG_FPGA_LED = 2,  // Keep the existing queue IDs. ID 1 is retired.
    MSG_FPGA_FFT,
    MSG_FPGA_DDS,
    MSG_FPGA_WINDOW,
    MSG_FPGA_USB_IRQ_CLEAR,
    MSG_RF_IO,
    MSG_RF_UPDATE,
    MSG_RF_SAMP_RATE,
    MSG_BUZ,
    MSG_RF_CHANGE_DDS,
    MSG_SPEARATE_THREAD,

    MSG_END,
};
/*
 *control message
 */
typedef struct
{
    uint32_t    u32_freq;
    bool        b_isRx;
}rfBwStr;

typedef enum
{
    RBIO_UPDATE_NONE,
    RBIO_UPDATE_UPDATE,
    RBIO_UPDATE_FILE_SIZE,
    RBIO_UPDATE_FILE_END,
}rfUpdateEnum;

typedef enum
{
    IO_WRITE,
    IO_READ,
}gpioEnum;
typedef struct
{
    gpioEnum en_gpio;
    uint32_t u32_data;
}gpioStr;

typedef struct
{
    float   f32_portLev;
    float   f32_rfLev;
    bool    b_deviceNormal;
    gpioStr str_gpio;
}rfValStr;
typedef struct
{
    rfValStr str_rfVal;
}engineValStr;

typedef struct
{
    uint32_t u32_fileSize;
    uint32_t *pu32_buf;
}updateFileStr;

/**
 * @brief control panel device
 */
typedef struct
{
    float   f32_temp;
    float   f32_pressure;
    float   f32_elevation;
    float   cpu_temp;
}barometerStr;
/**
 * @brief messages return
 */
typedef enum
{
    STATE_FAILED,
    STATE_SUCCEEDED,
}msgReturnEnum;

typedef enum
{
    MODU_OFF,
    MODU_AM,
    MODU_FM,
    MODU_PM,
    MODU_IQ,
}rf_source_type;
typedef struct 
{
    rf_source_type  type;
    uint32_t        freq;
    uint32_t        deviation;
}rf_source_val;

struct engineFuncStr
{
    bool (*startInputScan)(void);
    int32_t (*controlMsg_idGet)(void);
    void (*thread_started)(void);
    bool (*is_engine_started)(void);

    void (*msg_dma_start)(bool is_fft);
    void (*msg_dma_stop)(bool is_fft);
    void (*msgFpgaLed)(uint8_t u8_status);
    void (*msgFpgaFft)(uint32_t u32_data);
    void (*msgFpgaDds)(uint32_t u32_data);
    void (*msgFpgaWindow)(windowTypeEnum en_window);
    void (*msgRfIo)(gpioEnum en_gpio, uint32_t u32_data);
    void (*msgRbUpdate)(updateFileStr *pstr_update);
    engineValStr * (*engineValGet)(void);
    pthread_attr_t (*rtThreadSet)(uint8_t prio);
    void (*timer_start)(uint64_t microsecond, void(*func)(void));
    void (*timer_stop)(void);

    /// engine control
    bool (*dataInit)(void);
    void (*stop)(void);
    bool (*dealWithMsg)(void);
    bool (*msgSend)(const void * ptr,uint16_t size);

    /// controller board
    msgReturnEnum (*msgGetBarometer)(barometerStr *pstr_barometer);
    void (*audio_volume)(uint8_t vol);
    uint32_t (*audio_bw)(uint32_t bw);
    void (*audio_device)(uint8_t dev);
    void (*audio_record_channel)(bool is_hand);
    void (*interferometer_start)(void);
    void (*interferometer_stop)(void);
    void (*interferometer_ref_set)(bool is_chan1);
    void (*interferometer_avg_cnt)(uint16_t cnt);
    void (*interferometer_trigger_lev)(float lev);
    void (*interferometer_mode_set)(bool is_single);
    void (*interferometer_fft_grep)(uint16_t grep_point, uint8_t *buf);
    void (*interferometer_stream_data)(ret_data *data);
    void (*interferometer_rbw_mode)(bool manual);
    uint32_t (*interferometer_rbw_value)(uint32_t val);
    void (*interferometer_sweep_trigger)(int_trigger_t *trigger);
    void (*kb_light)(uint8_t percent);
    void (*lcd_light)(uint8_t percent);

    /// RF board
    msgReturnEnum (*msgGetRfTemp)(float* adc_temp, float *rb_temp);
    msgReturnEnum (*msgSendRfBw)(const rfBwStr *pstr_bw);
    msgReturnEnum (*msgSend_rf_sample_rate)(const rfBwStr *sample_rate);
    msgReturnEnum (*msgSend_rf_xtal)(uint16_t xtal);
    bool (*fe_att)(uint8_t val, bool is_p1);
    bool (*fe_amp)(uint8_t val, bool is_p1);
    bool (*tx_control)(bool is_start);
    void (*rbw_is_manual)(bool set);
    void (*real_rbw)(uint32_t *rbw, bool is_set);
    void (*rbw_offset)(float *offset);
    void (*trigger_set)(bool is_rx, bool set);
    uint32_t (*demodulation_bw)(uint32_t bw);
    void (*rx_level_tone)(float val);
    uint8_t (*rx_port_get)(void);
    uint8_t (*tx_port_get)(void);
    float (*rx_field)(void);
    void (*field_det_type)(detector_type type);
    void (*rx_squelch)(const squelch *sql);
    void (*demo_cw_freq)(float freq);
    void (*demo_nc)(bool is_on);
    void (*sound_mute)(bool is_on);
    void (*demo_audio_sql)(bool is_on);
    void (*demo_agc)(uint8_t agc_level);
    void (*demo_audio_hpf)(bool is_on);
    uint32_t (*rf_source)(rf_source_val *val);
    void (*rx_cur_gain)(real_gain_tb *gain);
    const ctcss_list_t (*ctcss_ret)(cs_type_t type);
    void (*ctcss_type)(const cs_control_t *ctl);
    void (*ctcss_analyze)(const cs_analyze_t *analyze);
    void  (*rx_sweep_trigger)(bool is_start);

    fft_buf_t * (*rx_sweep_ctl)(fe_sweep_user_t *rx);
    void (*tx_sweep_ctl)(fe_sweep_user_t *tx);
    /// fpga
    bool (*usb_data_get)(uint32_t *pu32_buf);
    msgReturnEnum (*msgFpga_usb_irq_clear)(void);
    msgReturnEnum (*msgFpga_ui_fir)(uint16_t fir);
    msgReturnEnum (*msgFpga_ui_fft_point)(uint16_t point);
    msgReturnEnum (*msgFpga_ui_det_accumulate)(uint16_t val);
    msgReturnEnum (*msgFpga_ui_det_unit)(bool is_linear);
    msgReturnEnum (*msgFpga_ui_det_type)(detector_type type);
    msgReturnEnum (*msgFpga_ui_win)(windowTypeEnum win);
    msgReturnEnum (*msgFpga_change_dds)(uint32_t freq);
    msgReturnEnum (*msgFpga_demodu_fir)(uint16_t fir);
    msgReturnEnum (*msgFpga_demodu_chan)(demo_chan chan);
    uint8_t       (*fft_trigger_cnt)(void);
    void (*usb_data_write)(uint32_t *buf, uint32_t size);
    void (*waterfall_switch)(bool is_on);
    void (*adc_shift)(bool is_on);
    void (*demo_dds_offset)(int32_t offset);

    /// system
    msgReturnEnum (*msg_send_update)(char *buf);
    msgReturnEnum (*msg_send_voltage)(struct voltage *vol);
    msgReturnEnum (*msg_send_buz)(bool is_on);
    msgReturnEnum (*msg_send_warn)(int warn);
    void (*demo_type)(demoTypeEnum en_type);
    void (*demo_start)(void);
    void (*demo_stop)(void);
    void (*demo_audio_chan)(audio_attach attach);
    void (*record_op)(uint8_t op);

    bool (*thread_cancel)(pthread_t th);
    void (*power_off)(void);
    bool (*is_charging)(void);
    void (*separate_thread)(void (*thread)(void));
    mpu_val (*accel_get)(void);
    mpu_val (*angle_get)(void);
    mpu_val (*result_get)(void);
    uint8_t (*user_key)(void);
    bool (*sdcard_det)(void);
    uint32_t (*spec_sweep_time)(void);
    void (*reset)(void);
    void (*cb_examp)(bool is_on);
    void (*rst_tx_samp_rate)(void);
    bool (*board_version)(void);
    void (*speaker_mute)(bool mute);
    void (*rb_xtal_adj)(int16_t offset);
    bool (*demodu_spk_stat)(void);
    void (*fir_bw_limit)(void);
    void (*update_version)(char* buf);
    void (*tx_mode_status)(bool inout);
    uint8_t (*tx_file_open)(file_load* load_par);
    int8_t (*tx_file_load_process)(void);
    int8_t (*tx_send_process)(void);
    bool (*tx_load_finished)(void);
    void (*tx_file_data_reverse)(bool reverse);
    void (*wave_file_play)(const audio_file_info* info);
    void (*wave_file_offset)(float offset);
    float (*wave_file_process)(void);    
};

extern struct engineFuncStr engine;
extern void engine_strInit(void);
#endif

