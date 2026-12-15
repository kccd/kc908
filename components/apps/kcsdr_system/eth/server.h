#ifndef __SERVER_H__
#define __SERVER_H__
#include <stdbool.h>
#include <stdint.h>

struct user_input
{
    uint16_t key;
    int16_t   encoder_up;
    int16_t   encoder_down;
    int16_t   encoder_user;    
    int8_t   addkey_speed;
    int8_t   subkey_speed;
};

typedef struct 
{
    uint8_t cmd;
    uint16_t len;
}misc_head;
typedef struct 
{
    bool is_set;
    uint32_t val;
}fft_rbw_t;
typedef enum
{
    UPDATE_START,
    UPDATE_LOG,
    UPDATE_PROGRESS,
    FILE_RECORD_CTL,
    FILE_RECORD_STATUS,
    KC908_RESERVED_SLOT_1,
    KC908_RESERVED_SLOT_2,
    KC908_RESERVED_SLOT_3,
    TX_CAL_GET,
    RF_RX_SPEC_SWEEP_MODE,
    SYS_SPEC_ZERO_TRIG,
    RF_RX_FFT_TRIGGER,
    SYS_TIME_SET,
    SYS_VOLTAGE_GET,
    SYS_TEMP_PRESS_GET,
    SYS_VERSION,
    SYS_BUZ,
    SYS_LCD_LIGHT,
    SYS_KEY_LIGHT,
    SYS_POWER_OFF,
    SYS_CHARGE_STATUS,
    SYS_OVERLOAD_STATUS,
    SYS_MPU_ACCEL,
    SYS_MPU_ANGLE,
    SYS_USER_KEY,
    SYS_AUDIO_RECORD,
    SYS_SDCARD_DET,
    SYS_SPEC_SWEEP_TIME,
    SYS_USB30_STAT,
    SYS_USB30_LOCAL,
    SYS_RESET,
    SYS_BOARD_VER,
    SYS_SPEAKER_MUTE,
    SYS_XTAL_ADJ,
    SYS_NET_INFO,
    SYS_UPDATE_VERSION,
    SYS_LOG_COPY,
    SYS_LOG_STAT,
    SYS_LOG_CLEAR,
    UI_PATH,
    SERIAL_NUM,
    KC908_RESERVED_SLOT_4,
    FREQ_RANGE,
    RESERVED_DEVICE_SETTING,
    BEEP_WARN,
    USB30_SW,
    RF_RX_UI_WIN,
    RF_RX_UI_FFT_POINT,
    RF_RX_UI_DET_TYPE,
    RF_RX_UI_DET_UNIT,
    RF_RX_UI_SPEED,
    RF_RX_DEMODU_CHAN,
    RF_RX_DEMODU_TRIGGER,
    RF_RX_DEMODU_AUDIO,
    RF_RX_DEMODU_BW,
    RF_RX_DEMODU_TYPE,
    KC908_RX_RESERVED_8,
    KC908_RX_RESERVED_9,
    KC908_RX_RESERVED_10,
    RF_RX_DEMODU_CW_FREQ,
    RF_RX_DEMODU_SOUND_SQL,
    RF_RX_DEMODU_SOUND_NC,
    RF_RX_DEMODU_SOUND_MUTE,    
    RF_RX_DEMODU_AGC,
    RF_RX_DEMODU_AUDIO_HPF,
    RF_RX_SPEAKER_STAT,
    RF_RX_FE_ATT,
    RF_RX_FE_AMP,
    RF_RX_RBW_MANUAL,
    RF_RX_RBW_VALUE,
    RF_RX_LEVEL_TONE,
    RF_RX_FIELD_GET,
    RF_RX_FIELD_DET_TYPE,
    RF_RX_SQUELCH,
    RF_RX_WATERFALL,
    RF_RX_GAIN,
    RF_RX_AUTOGAIN_RANGE,
    RF_RX_CTCSS_LIST,
    RF_RX_CTCSS_TYPE,
    RF_RX_CTCSS_ANALYZE,
    RF_RX_CDCSS_LIST,    
    RF_TX_TRIGGER,
    RF_TX_MODE_STAT,
    RF_TX_FILE_OPEN,
    RF_TX_FILE_LOAD_PROCESS,
    RF_TX_FILE_SEND_PROCESS,
    RF_TX_FILE_LOAD_FINISHED,
    RF_TX_FILE_DATA_REVERSE,
    RF_INTER_TRIGGER,
    RF_INTER_REFERENCE,
    RF_INTER_GREP,
    RF_INTER_AVG_CNT,
    RF_INTER_TRIG_LEV,
    RF_INTER_MODE,
    RF_INTER_RBW_MODE,
    RF_INTER_RBW_VALUE,
    RF_INTER_SWEEP_TRIGGER,  
    RF_INTER_STREAM_DATA,
    RF_INTER_FFT_SET,
    RF_SOURCE_VAL,
    RF_DEMO_DDS_OFFSET,    
    AUDIO_VOLUME,
    AUDIO_BW,
    AUDIO_DEVICE,
    AUDIO_RECORD_CHANNEL,
    AUDIO_WAVE_PLAY,
    AUDIO_WAVE_OFFSET,
    AUDIO_WAVE_PROCESS,
    CB_EXT_AMP,
    CAL_STATUS_REPLY,
    KC908_RESERVED_SLOT_5,
    CAL_TX_FREQ_RES,
    KC908_RESERVED_SLOT_6,
    CAL_EXISTENCE,
    CAL_CABLE,

    RF_RX_SWEEP,
    RF_TX_SWEEP,       
}misc_cmd_enum;

#define RECORD_NAME_LEN (50)

typedef struct 
{
    uint8_t type;
    bool    is_start;
    char    name[RECORD_NAME_LEN];
}file_record_t;

struct server_func_str
{
    void (*init)(void);
    void (*start)(void);
    void (*send_user_input)(const struct user_input *input);
    void (*stop_stream_set)(void(*stop)(void));
    void (*misc_send)(uint8_t cmd, uint8_t *buf, uint16_t len);
    void (*clear_stat)(void (*func)(void));
    bool (*remote)(void);
};

extern struct server_func_str server;
extern void server_str_init(void);
#endif
