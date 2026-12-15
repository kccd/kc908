#ifndef __RFBOARD_H__
#define __RFBOARD_H__
#include <stdint.h>
#include <stdbool.h>
#include "../sysCfg.h"

#define P1_CHANNEL1_FREQ0       (3UL * MHZ)
#define P1_CHANNEL1_FREQ        (30UL * MHZ)
#define P1_CHANNEL1_FREQ1       (35UL * MHZ)
#define P1_CHANNEL2_FREQ        (115UL * MHZ)
#define P1_CHANNEL2_FREQ1       (130UL * MHZ)
#define P1_CHANNEL3_FREQ        (310UL * MHZ)
#define P1_CHANNEL4_FREQ        (500UL * MHZ)
#define P1_CHANNEL4_FREQ_2      (750UL * MHZ)
#define P1_CHANNEL4_FREQ_3      (1000UL * MHZ)
#define P1_CHANNEL5_FREQ        (2000UL * MHZ)
#define P1_CHANNEL5_FREQ_1      (1200UL * MHZ)
#define P1_CHANNEL5_FREQ_2      (3100UL * MHZ)
#define P1_CHANNEL5_FREQ_3      (4000UL * MHZ)
#define P1_CHANNEL5_FREQ_4      (1900UL * MHZ)
#define P1_CHANNEL5_FREQ_5      (3500UL * MHZ)
#define P1_CHANNEL6_FREQ        (6ULL * GHZ)
#define P1_CHANNEL7_FREQ        (19ULL * GHZ)
#define P1_CHANNEL8_FREQ        (34ULL * GHZ)

#define P1_MIX_DIV_FREQ1        (10800UL * MHZ)
#define P1_MIX_DIV_FREQ2        (12400UL * MHZ)
#define P1_MIX_DIV_FREQ3        (11350UL * MHZ)
#define P1_MIX_DIV_FREQ4        (18600UL * MHZ)
#define P1_MIX_DIV_FREQ5        (26000UL * MHZ)

#define P2_CHANNEL1_FREQ        (500UL * MHZ)

#define RF_FR_TX_ATT_MAXIMUM    (31)
#define RF_ADC_TX_STAGE1        (30)
#define RF_ADC_TX_MAXIMUM       (89)
#define RF_TX_MAXIMUM           (RF_FR_TX_ATT_MAXIMUM + RF_ADC_TX_MAXIMUM)
#define PLL1_MAX_FREQ           (22600ULL * MHZ)

typedef enum
{
    EN_A_BALANCE,
    EN_B_BALANCE,
    EN_C_BALANCE,
    EN_A_N,
    EN_A_P,
    EN_B_N,
    EN_B_P,
    EN_C_N,
    EN_C_P,
}adcRxPort;

typedef enum
{
    GAIN_MANUAL,
    GAIN_SLOW_ATTACK,
    GAIN_HYBRID,
    GAIN_FAST_ATTACK,
}adcRxGain;

typedef enum
{
    PORT_1 = 1,
    PORT_2,
}channelEnum;
typedef enum
{
    MODE_RX = 1,
    MODE_TX,
}tRxModeEnum;

typedef enum 
{
    RB_READ,
    RB_CTL,
    RB_UPDATE_START,
    RB_UPDATE_PACKAGE,
    RB_UPDATE_END,
    RB_RST,
}cmdMode;
typedef struct __attribute__((__packed__))
{
    uint8_t         ctl_mode;
    bool            is_port1;
    uint8_t         p1_mode;
    uint8_t         p1_att;
    bool            p1_multiple;
    uint64_t        p1_rf;
    uint64_t        p1_lo;
    bool            is_port2;
    uint8_t         p2_mode;
    uint8_t         p2_att;
    bool            p2_multiple;//26
    uint64_t        p2_rx_rf;
    uint64_t        p2_tx_rf;
    uint64_t        p2_rx_lo;//50
    uint32_t        p2_tx_lo;
    uint8_t         chan_gain;
    bool            is_ex_source;
    uint16_t        xtal;
    uint8_t         p1_lo_lev;
    uint8_t         p2_lo_lev;
    uint8_t         tx_lo_lev;
    uint32_t        tail;
    uint32_t        crc;
}protocol_t;
typedef enum
{
    P1_ONLY = 1,
    P2_ONLY,
    PORT_ALL,
}fe_sweep_mode_t;
typedef struct
{
    bool        is_port1;
    bool        is_enable;
    uint64_t    freq;
    bool        is_auto_gain;
    uint8_t     att_ext;
    int         gain_ext;
    uint8_t     gain_in;
    int16_t     gain;
    uint32_t    bw;
    bool        is_att_ext_manual;
    bool        is_gain_ext_manual;
    bool        is_gain_in_manual; 
	bool 		is_limit;    
    int8_t      att_limit;
    int8_t      gain_ext_limit;
    int8_t      gain_in_limit;       
}fe_port_t;
typedef struct
{
    int64_t     start;
    int64_t     stop;
    uint16_t    delay;
}fe_range_t;
typedef struct 
{
    fe_sweep_mode_t     mode;
    fe_port_t           p1;
    fe_port_t           p2;  
    protocol_t          protocol;  
    uint32_t            bw; 
    fe_range_t          range;
}fe_sweep_t;

typedef struct
{
    bool        is_auto_gain;
    uint8_t     att_ext;
    int         gain_ext;
    uint8_t     gain_in;
    int16_t     gain;
    bool        is_att_ext_manual;
    bool        is_gain_ext_manual;
    bool        is_gain_in_manual;    
	bool 		is_limit;    
    int8_t      att_limit;
    int8_t      gain_ext_limit;
    int8_t      gain_in_limit;    
}fe_port_user_t;
typedef struct 
{
    fe_sweep_mode_t     mode;
    fe_port_user_t      p1;
    fe_port_user_t      p2;    
    uint32_t            bw; 
    fe_range_t          range;
}fe_sweep_user_t;

typedef struct 
{
    uint16_t point;
    uint32_t span;
}fft_buf_t;

typedef struct 
{
    int64_t  str;
    int64_t  stop;
    int64_t  cur_freq;
    bool     is_overload;
}sweep_freq_t;


typedef struct __attribute__((__packed__))
{
    uint8_t hw;
    uint8_t sw;
    float   temp;
    uint8_t lock_status;
}rb_ver_t;

typedef struct 
{
    uint8_t att;
    int8_t lna;
    uint8_t adc_gain;
}real_gain_tb;

typedef struct
{
    bool h;
    bool l;
}assertl_t;
typedef struct 
{
    assertl_t rssi;
    assertl_t fft;
    assertl_t field;
}input_limit_t;


struct rfBoardFuncStr
{
    void (*tx_thread_stop)(void);
    void (*tx_thread_start)(void);    
    uint8_t (*tx_port_get)(void);
    bool (*dataInit)(void);
    bool (*adcInit)(void);
    uint32_t (*crc)(uint32_t *ptr, int len);
    bool (*sample_rate)(uint32_t u32_freq, bool b_isRx, int *dec_ret);
    uint8_t (*fe_att)(uint8_t val, bool is_set, bool is_p1);
    bool (*has_locked)(bool is_rx);
    void (*lock_clear)(bool is_rx);
    void (*start_next_point)(bool is_rx);
    uint16_t (*sweep_point_get)(bool is_rx);
    sweep_freq_t (*current_freq)(bool is_rx);
    float (*current_gain)(bool is_rx, int is_p1);
    float (*adc_gain)(bool is_rx, int is_p1);
    void (*rx_thread_stop)(void);
    bool (*rx_thread_start)(void);   
    void (*dma_mutex_get)(void);
    void (*dma_mutex_release)(void);
    uint8_t (*rx_port_get)(void);     
    float (*fe_amp)(uint8_t val, bool is_set, bool is_p1);  
    void (*chip_write)(uint8_t *buf, uint32_t number);
    uint8_t (*chip_read)(void);      
    bool (*rfTemp)(float* adc_temp, float *rb_temp); 
    void (*xtal)(uint16_t value);   
    int8_t (*rx_ext_amp)(int8_t val, bool is_set, uint8_t port);
    bool (*is_low_lo)(bool is_rx);
    bool (*is_hold_low_lo)(bool is_rx);
    bool (*is_fft_dds_reverse)(void);
    bool (*is_iq_reverse)(void);
    void (*temp_monitor)(void);
    float (*rssi)(bool is_port2);
    void (*status)(void);
    void (*is_update)(bool sw);
    uint64_t (*adc_freq)(void);
    uint64_t (*rf_id)(void);
    bool (*is_changing)(bool is_rx);
    void (*is_receiver)(bool val);
    bool (*use_receiver_filter)(void);

    fft_buf_t * (*rx_sweep)(fe_sweep_user_t *rx);
    void (*tx_sweep)(fe_sweep_user_t *tx);

    void (*lo_lev)(uint8_t lev);
    void (*input_limit)(input_limit_t *l);
    bool (*gain_limit_stat)(void);
    void (*cur_gain)(real_gain_tb *gain);
    bool (*is_normal)(void);
    bool (*is_more_seg)(uint64_t freq, uint32_t span);
    bool (*mcu_normal)(void);
    bool (*rb_temp_normal)(void);
    bool (*mix)(void);
    uint8_t (*vco_lock_status)(void);

    uint16_t (*checksum)(uint16_t *buf, uint32_t size);
    uint8_t (*ver)(void);
    void (*xtal_adj)(int16_t offset);
    uint32_t (*lf_div_get)(void);
};

extern struct rfBoardFuncStr rfBoard;
extern void rfBoard_strInit(void);
#endif

