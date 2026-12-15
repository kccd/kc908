#ifndef  __FPGACTL_H__
#define __FPGACTL_H__

#include <stdint.h>
#include <stdbool.h>
#include <sys/ioctl.h>
#include "./rfBoard.h"

#define WAIT_DMA_STABLE_CNT (2)
//! command
#define FPGA_CMD_MAGIC      'm'
#define FPGA_MODU_STATUS_SER       0x00
#define FPGA_CMD_MODU_STATUS       _IOWR(FPGA_CMD_MAGIC, FPGA_MODU_STATUS_SER, unsigned long)

#define FPGA_FFT_SER        0x01
#define FPGA_CMD_FFT        _IOWR(FPGA_CMD_MAGIC, FPGA_FFT_SER, unsigned long)

#define FPGA_UI_FIR_SER         0x02
#define FPGA_CMD_UI_FIR         _IOWR(FPGA_CMD_MAGIC, FPGA_UI_FIR_SER, unsigned long)

#define FPGA_DDS_SER        0x03
#define FPGA_CMD_DDS        _IOWR(FPGA_CMD_MAGIC, FPGA_DDS_SER, unsigned long)

#define FPGA_DET_SER        0x04
#define FPGA_CMD_DET        _IOWR(FPGA_CMD_MAGIC, FPGA_DET_SER, unsigned long)

#define FPGA_RX_SOURCE_SELECT_SER       0x05
#define FPGA_CMD_RX_SOURCE_SELECT       _IOWR(FPGA_CMD_MAGIC, FPGA_RX_SOURCE_SELECT_SER, unsigned long)

#define FPGA_WINDOW_SER     0X06
#define FPGA_CMD_WINDOW     _IOWR(FPGA_CMD_MAGIC, FPGA_WINDOW_SER, unsigned long)

#define FPGA_RBIO_SER       0X07
#define FPGA_CMD_RBIO       _IOWR(FPGA_CMD_MAGIC, FPGA_RBIO_SER, unsigned long)

#define FPGA_RST_SER        0X08
#define FPGA_CMD_RST        _IOWR(FPGA_CMD_MAGIC, FPGA_RST_SER, unsigned long)

#define FPGA_DIS_SER        0X09
#define FPGA_CMD_DIS        _IOWR(FPGA_CMD_MAGIC, FPGA_DIS_SER, unsigned long)

#define FPGA_CS_SER         0X0a
#define FPGA_CMD_LCD_CS        _IOWR(FPGA_CMD_MAGIC, FPGA_CS_SER, unsigned long)

#define FPGA_SCK_SER        0X0b
#define FPGA_CMD_LCD_SCK    _IOWR(FPGA_CMD_MAGIC, FPGA_SCK_SER, unsigned long)

#define FPGA_SDO_SER        0X0c
#define FPGA_CMD_LCD_SDO    _IOWR(FPGA_CMD_MAGIC, FPGA_SDO_SER, unsigned long)

#define FPGA_PORT_SER        0X0d
#define FPGA_CMD_PORT    _IOWR(FPGA_CMD_MAGIC, FPGA_PORT_SER, unsigned long)

#define FPGA_USB_SER        0X0e
#define FPGA_CMD_USB    _IOWR(FPGA_CMD_MAGIC, FPGA_USB_SER, unsigned long)

#define FPGA_ADC_TEST_NUM_SER  0x0f
#define FPGA_CMD_ADC_TEST_NUM  _IOWR(FPGA_CMD_MAGIC, FPGA_ADC_TEST_NUM_SER, unsigned long)

#define FPGA_ADC_TEST_SEND_INDEX_SER  0x10
#define FPGA_CMD_ADC_TEST_SEND_INDEX  _IOWR(FPGA_CMD_MAGIC, FPGA_ADC_TEST_SEND_INDEX_SER, unsigned long)

#define FPGA_ADC_TEST_SEND_DATA_SER  0x11
#define FPGA_CMD_ADC_TEST_SEND_DATA  _IOWR(FPGA_CMD_MAGIC, FPGA_ADC_TEST_SEND_DATA_SER, unsigned long)

#define FPGA_ADC_TEST_SEND_CTRL_SER  0x12
#define FPGA_CMD_ADC_TEST_SEND_CTRL  _IOWR(FPGA_CMD_MAGIC, FPGA_ADC_TEST_SEND_CTRL_SER, unsigned long)

#define FPGA_ADC_TEST_RST_CTRL_SER  0x13
#define FPGA_CMD_ADC_TEST_RST_CTRL  _IOWR(FPGA_CMD_MAGIC, FPGA_ADC_TEST_RST_CTRL_SER, unsigned long)

#define FPGA_ADC_TEST_READ_CTRL_SER  0x14
#define FPGA_CMD_ADC_TEST_READ_CTRL  _IOWR(FPGA_CMD_MAGIC, FPGA_ADC_TEST_READ_CTRL_SER, unsigned long)

#define FPGA_ADC_TEST_READ_STATUS_SER  0x15
#define FPGA_CMD_ADC_TEST_READ_STATUS  _IOWR(FPGA_CMD_MAGIC, FPGA_ADC_TEST_READ_STATUS_SER, unsigned long)

#define FPGA_DDS_IS_DOUBLE_SER  0x16
#define FPGA_CMD_DDS_IS_DOUBLE  _IOWR(FPGA_CMD_MAGIC, FPGA_DDS_IS_DOUBLE_SER, unsigned long)

#define FPGA_ADC_TEST_READ_INDEX_SER  0x17
#define FPGA_CMD_ADC_TEST_READ_INDEX  _IOWR(FPGA_CMD_MAGIC, FPGA_ADC_TEST_READ_INDEX_SER, unsigned long)

#define FPGA_ADC_CLK_CFG_SER  0x18
#define FPGA_CMD_ADC_CLK_CFG  _IOWR(FPGA_CMD_MAGIC, FPGA_ADC_CLK_CFG_SER, unsigned long)

#define FPGA_RX_CHANNEL_SELECT  0x19
#define FPGA_CMD_RX_CHANNEL_SELECT  _IOWR(FPGA_CMD_MAGIC, FPGA_RX_CHANNEL_SELECT, unsigned long)

#define FPGA_TX_SOURCE_SELECT  0x1a
#define FPGA_CMD_TX_SOURCE_SELECT  _IOWR(FPGA_CMD_MAGIC, FPGA_TX_SOURCE_SELECT, unsigned long)

#define FPGA_IRQ_FLAG_CLEAR  0x1b
#define FPGA_CMD_IRQ_FLAG_CLEAR  _IOWR(FPGA_CMD_MAGIC, FPGA_IRQ_FLAG_CLEAR, unsigned long)

#define FPGA_TX_CHANNEL_SELECT  0x1c
#define FPGA_CMD_TX_CHANNEL_SELECT  _IOWR(FPGA_CMD_MAGIC, FPGA_TX_CHANNEL_SELECT, unsigned long)

#define FPGA_DET_TYPE_SER  0x1d
#define FPGA_CMD_DET_TYPE  _IOWR(FPGA_CMD_MAGIC, FPGA_DET_TYPE_SER, unsigned long)

#define FPGA_DET_UNIT_SER  0x1e
#define FPGA_CMD_DET_UNIT  _IOWR(FPGA_CMD_MAGIC, FPGA_DET_UNIT_SER, unsigned long)

#define FPGA_FIX_DDS_SER  0x1f
#define FPGA_CMD_FIX_DDS  _IOWR(FPGA_CMD_MAGIC, FPGA_FIX_DDS_SER, unsigned long)

#define FPGA_DEMODU_FIR_SER  0x20
#define FPGA_CMD_DEMODU_FIR  _IOWR(FPGA_CMD_MAGIC, FPGA_DEMODU_FIR_SER, unsigned long)

#define FPGA_DEMODU_CHAN_SER  0x21
#define FPGA_CMD_DEMODU_CHAN  _IOWR(FPGA_CMD_MAGIC, FPGA_DEMODU_CHAN_SER, unsigned long)

#define FPGA_FIX_AMP_SER  0x22
#define FPGA_CMD_FIX_AMP  _IOWR(FPGA_CMD_MAGIC, FPGA_FIX_AMP_SER, unsigned long)

#define FPGA_FFT_TRIGGER_SER  0x23
#define FPGA_CMD_FFT_TRIGGER  _IOWR(FPGA_CMD_MAGIC, FPGA_FFT_TRIGGER_SER, unsigned long)

#define FPGA_TX_DDS_SER  	0x24
#define FPGA_CMD_TX_DDS  _IOWR(FPGA_CMD_MAGIC, FPGA_TX_DDS_SER, unsigned long)

#define FPGA_AUDIO_RECORD_CH  	0x25
#define FPGA_CMD_AUDIO_RECOED_CH  _IOWR(FPGA_CMD_MAGIC, FPGA_AUDIO_RECORD_CH, unsigned long)

#define FPGA_INTERFEROMETER_PKG_LEV  	0x26
#define FPGA_CMD_INTERFEROMETER_PKG_LEV  _IOWR(FPGA_CMD_MAGIC, FPGA_INTERFEROMETER_PKG_LEV, unsigned long)

#define FPGA_INTERFEROMETER_PKG_FRAME  	0x27
#define FPGA_CMD_INTERFEROMETER_PKG_FRAME  _IOWR(FPGA_CMD_MAGIC, FPGA_INTERFEROMETER_PKG_FRAME, unsigned long)

#define FPGA_INTERFEROMETER_PKG_MODE  	0x28
#define FPGA_CMD_INTERFEROMETER_PKG_MODE  _IOWR(FPGA_CMD_MAGIC, FPGA_INTERFEROMETER_PKG_MODE, unsigned long)

#define FPGA_INTERFEROMETER_PKG_REF  	0x29
#define FPGA_CMD_INTERFEROMETER_PKG_REF  _IOWR(FPGA_CMD_MAGIC, FPGA_INTERFEROMETER_PKG_REF, unsigned long)

#define FPGA_DNA_GET  	0x30
#define FPGA_CMD_DNA_GET  _IOWR(FPGA_CMD_MAGIC, FPGA_DNA_GET, unsigned long)

#define FPGA_INTERFEROMETER_PKG_TRIGGER  	0x31
#define FPGA_CMD_INTERFEROMETER_PKG_TRIGGER  _IOWR(FPGA_CMD_MAGIC, FPGA_INTERFEROMETER_PKG_TRIGGER, unsigned long)

#define FPGA_DDS_DEMODU_SER  	0x32
#define FPGA_CMD_DDS_DEMODU  _IOWR(FPGA_CMD_MAGIC, FPGA_DDS_DEMODU_SER, unsigned long)
typedef enum
{
    CMD_CLASS_MODU_STATUS = FPGA_CMD_MODU_STATUS,
    CMD_CLASS_FFT = FPGA_CMD_FFT,
    CMD_CLASS_UI_FIR = FPGA_CMD_UI_FIR,
    CMD_CLASS_DDS = FPGA_CMD_DDS,
    CMD_CLASS_DET = FPGA_CMD_DET,
    CMD_CLASS_RX_SOURCE_SELECT = FPGA_CMD_RX_SOURCE_SELECT,
    CMD_CLASS_WINDOW = FPGA_CMD_WINDOW,
    CMD_CLASS_RBIO = FPGA_CMD_RBIO,
    CMD_CLASS_RST = FPGA_CMD_RST,
    CMD_CLASS_DIS = FPGA_CMD_DIS,
    CMD_CLASS_CS = FPGA_CMD_LCD_CS,
    CMD_CLASS_SCK = FPGA_CMD_LCD_SCK,
    CMD_CLASS_SDO = FPGA_CMD_LCD_SDO,
    CMD_CLASS_PORT = FPGA_CMD_PORT,
    CMD_CLASS_USB = FPGA_CMD_USB,
    CMD_CLASS_ADC_TEST_NUM = FPGA_CMD_ADC_TEST_NUM,
    CMD_CLASS_ADC_TEST_SEND_INDEX = FPGA_CMD_ADC_TEST_SEND_INDEX,
    CMD_CLASS_ADC_TEST_SEND_DATA = FPGA_CMD_ADC_TEST_SEND_DATA,
    CMD_CLASS_ADC_TEST_SEND_CTRL = FPGA_CMD_ADC_TEST_SEND_CTRL,
    CMD_CLASS_ADC_TEST_RST_CTRL = FPGA_CMD_ADC_TEST_RST_CTRL,
    CMD_CLASS_ADC_TEST_READ_CTRL = FPGA_CMD_ADC_TEST_READ_CTRL,
    CMD_CLASS_ADC_TEST_READ_STATUS = FPGA_CMD_ADC_TEST_READ_STATUS,
    CMD_CLASS_DDS_IS_DOUBLE = FPGA_CMD_DDS_IS_DOUBLE,
    CMD_CLASS_ADC_TEST_READ_INDEX = FPGA_CMD_ADC_TEST_READ_INDEX,
    CMD_CLASS_ADC_CLK_CFG = FPGA_CMD_ADC_CLK_CFG,
    CMD_CLASS_RX_CHANNEL_SELECT = FPGA_CMD_RX_CHANNEL_SELECT,
    CMD_CLASS_TX_SOURCE_SELECT = FPGA_CMD_TX_SOURCE_SELECT,
    CMD_CLASS_IRQ_FLAG_CLEAR = FPGA_CMD_IRQ_FLAG_CLEAR,
    CMD_CLASS_TX_CHANNEL_SELECT = FPGA_CMD_TX_CHANNEL_SELECT,
    CMD_CLASS_DET_TYPE = FPGA_CMD_DET_TYPE,
    CMD_CLASS_DET_UNIT = FPGA_CMD_DET_UNIT,
    CMD_CLASS_FIX_DDS = FPGA_CMD_FIX_DDS,
    CMD_CLASS_DEMODU_FIR = FPGA_CMD_DEMODU_FIR,
    CMD_CLASS_DEMODU_CHAN = FPGA_CMD_DEMODU_CHAN,
    CMD_CLASS_FIX_AMP = FPGA_CMD_FIX_AMP,    
    CMD_CLASS_FFT_TRIGGER = FPGA_CMD_FFT_TRIGGER,
    CMD_CLASS_TX_DDS_FREQ = FPGA_CMD_TX_DDS,
    CMD_CLASS_RX_AUDIO_RECORD_CHAN = FPGA_CMD_AUDIO_RECOED_CH,
    CMD_CLASS_INTERFEROMETER_PKG_LEV = FPGA_CMD_INTERFEROMETER_PKG_LEV,
    CMD_CLASS_INTERFEROMETER_PKG_FRAME = FPGA_CMD_INTERFEROMETER_PKG_FRAME,  
    CMD_CLASS_INTERFEROMETER_PKG_MODE = FPGA_CMD_INTERFEROMETER_PKG_MODE,
    CMD_CLASS_INTERFEROMETER_PKG_REF = FPGA_CMD_INTERFEROMETER_PKG_REF,
    CMD_CLASS_DNA_GET = FPGA_CMD_DNA_GET,  
    CMD_CLASS_INTERFEROMETER_PKG_TRIGGER = FPGA_CMD_INTERFEROMETER_PKG_TRIGGER,        
    CMD_CLASS_DDS_DEMODU = FPGA_CMD_DDS_DEMODU,
}cmdClassEnum;
typedef enum
{
    CMD_DIR_SET,
    CMD_DIR_GET,
}cmdDirEnum;
typedef enum
{
    WINDOW_RECTANGULAR,
    WINDOW_HAMMING,
    WINDOW_HANNING,
    WINDOW_BLACKMAN,
    WINDOW_TRIANGULAR,
    WINDOW_KAISER,
    WINDOW_FLATTOP,
    WINDOW_GAUSSIAN,
}windowTypeEnum;
typedef enum
{
    DIS_HDMI = 0,
    DIS_LCD,
}disChannelEnum;


struct fpgaCtl_cmd
{
    cmdClassEnum    en_class;
    cmdDirEnum      en_dir;
    uint32_t        u32_data;
};
struct fpgaCtl_simulate
{
    uint32_t u32_str;
    uint32_t u32_stop;
    uint16_t u16_point;
    uint32_t u32_changeTime;
    bool     b_start;
};
typedef enum
{
    TX_DMA,
    TX_DMA_REVERSE,
    TX_DMA_INTER,
    TX_DMA_INTER_REVERSE,    
    TX_DC,
    TX_EXT_IQ_PC,
    TX_EXT_IQ_PC_REVERSE,
    TX_EXT_IQ_ARM,
    TX_CAL_CHANNEL1,
    TX_CAL_CHANNEL2,
}adc_tx_source_t;
typedef enum
{
    PEAK = 1,
    NPEAK,
    AVERAGE,
    RMS,
    NONE,
    AUTO,
    SAMPLE,
}detector_type;
typedef enum
{
    DEMO_THROUGH = 6,
    DEMO_AGC = 1,
    DEMO_GARDNER = 2,
}demo_chan;

#define USB_DATA_OUT_SOURCE_DDS                     (0x06)
#define USB_DATA_OUT_SOURCE_TEST                    (0x02)
#define USB_DATA_OUT_SOURCE_CHANGE                  (0x06 << 3)
#define USB_DATA_OUT_SOURCE_FIX                     (0x01 << 3)
#define USB_DATA_OUT_SOURCE_WIN                     (0x02 << 3 | 0x01)

#define ADC_RX_CHANNEL_1_1          (0x36)
#define ADC_RX_CHANNEL_1_2          (0x0e)
#define ADC_RX_CHANNEL_2_1          (0x31)
#define ADC_RX_CHANNEL_2_2          (0x09)
#define ADC_RX_CHANNEL_1_1_R        (0x12)
#define ADC_RX_CHANNEL_1_2_R        (0x1A)
#define ADC_RX_CHANNEL_2_1_R        (0x13)
#define ADC_RX_CHANNEL_2_2_R        (0x1B)

#define DEFAULT_FFT_P   (4096)

#define FIR_MAXIMUM         (16384)
#define DEFAULT_RATE         (40000000)//(53333333)//(30720000)//(40000000)

struct fpgaCtlFuncStr
{
    bool (*dataInit)(void);
    bool (*sysInit)(void);
    bool (*cmd)(struct fpgaCtl_cmd *pstr_fpgaCmd);
    void (*adc_rx_source_select)(uint8_t source);
    void (*displayInit)(void);
    uint32_t (*usb_irq_status)(void);
    bool (*usbDataRead)(uint32_t *pu32_buf);
    bool (*mdlt_status_get)(uint32_t *status);
    bool (*adc_test_num_set)(uint32_t test_num);
    bool (*adc_test_send_index_set)(uint32_t index);
    bool (*adc_test_send_data_set)(uint32_t data);
    bool (*adc_test_send_ctrl)(uint8_t state);
    bool (*adc_test_rst_ctrl)(bool is_rst);
    bool (*adc_test_read_ctrl)(bool is_start);
    bool (*adc_test_read_status_get)(uint32_t *status);
    void (*dds_is_double)(bool set);
    bool (*adc_test_read_index_set)(uint32_t index);
    bool (*adc_clk_cfg)(void);
    bool (*adc_rx_channel_select)(uint8_t chan);
    bool (*adc_tx_channel_select)(bool is_channel2);
    bool (*adc_tx_source_select)(adc_tx_source_t source);
    bool (*irq_flag_clear)(void);
    void (*lcd_light)(uint8_t light);
    void (*ui_fir_set)(uint16_t fir);
    void (*ui_window)(windowTypeEnum win);
    void (*ui_fft_point)(uint32_t point);
    void (*ui_det_accumulate)(void);
    void (*ui_det_type)(detector_type type);
    void (*ui_det_unit)(bool is_linear);
    void (*fix_dds_freq)(uint32_t freq);
    void (*rx_bw_get)(uint32_t *bw);
    void (*change_dds_freq)(uint32_t freq);
    float (*demodulate_freq)(uint32_t freq);
    void (*demodulate_channel)(demo_chan chan);
    void (*adc_interface_rst)(uint32_t sample_rate);
    void (*adc_freq_shift)(uint32_t *shift);
    const fft_buf_t *(*ui_bw_set)(uint32_t bw);
    void (*fix_change_amp_set)(uint8_t fir_amp, uint8_t cic_amp, bool is_fix);
    uint32_t (*ui_bw_get)(void);
    uint32_t (*change_bw_get)(void);
    bool (*ui_unit_is_linear)(void);
    float (*ui_data_speed)(float speed);
    void (*fft_trigger)(bool is_start);
    void (*gas_alpha_set)(float alpha);
    void (*fft_channel_rst)(bool is_rst);
    void (*dac_freq_shift)(uint32_t *shift);
    float * (*rx_fir_compensate_get)(void);
    void (*rbw_is_manual)(bool set);
    void (*real_rbw)(uint32_t *rbw, bool is_set);
    void (*rbw_offset)(float *offset);
    void (*audio_rx_reset)(bool is_reset);
    void (*audio_record_chan)(bool is_hand);
    uint16_t (*current_fix_fir)(void);
    detector_type (*current_det)(void);
    void (*interferometer_pkg_lev)(uint16_t lev);
    void (*interferometer_pkg_frame)(uint16_t frame);
    void (*interferometer_pkg_mode)(bool is_single_mode);
    void (*interferometer_pkg_ref)(bool is_port2);
    bool (*interferometer_trigger_wait)(uint64_t prep_time);
    uint32_t (*dna_get)(void);
    void (*reset_win_only)(void);
    void (*reset_iq_package)(void);
    uint8_t (*fft_trigger_cnt)(void);
    uint16_t (*fft_point_get)(void);
    void (*usb30_write)(uint32_t *buf, uint32_t size);
    void (*fft_ret_par)(uint16_t *p, uint32_t *span);
    void (*fpga_gain_set)(int gain);
    uint16_t (*fpga_cur_gain)(void);
    void (*waterfall_switch)(bool is_on);
    uint16_t (*gain_delay_get)(void);
    void (*reset_fir)(void);
    float (*demo_compensate_get)(void);
    void (*stable_wait_sw)(bool is_on);
    uint16_t (*change_fir_get)(void);
    void (*dma_rst)(bool is_rst, bool is_fft);
    void (*rst_cic)(void);
    void (*tx_am)(uint32_t freq, uint8_t deep, bool sw, uint32_t samp_rate);
    uint32_t (*tx_fm)(uint32_t freq, uint32_t deviation, bool sw, uint32_t samp_rate);
    uint32_t (*tx_pm)(uint32_t freq, uint32_t deviation, bool sw, uint32_t samp_rate);
    void (*tx_iq)(bool sw);
    void (*adc_rx_rst)(void);
    uint32_t (*sweep_time)(void);
    void (*adc_shift_en)(bool is_on);
    bool (*adc_shift_val)(void);
    uint8_t (*dma_stable_cnt)(void);
    void (*bw_par_refresh_callback)(void (*cb) (void));
    void (*usb30_rst)(bool is_ip, bool is_rst);
    void (*demo_fir_set)(uint16_t fir);
    void (*set_tx_samp_rate)(uint32_t same_rate);
    bool (*dma_status)(bool is_fft);
    void (*refresh_tx_data)(void);
    void (*demo_dds_offset)(int32_t offset);
    void (*demo_dds_offset_reverse)(bool is_reverse);
    void (*iq_reverse)(void);
    void (*reset_tx_bytes)(uint32_t bytes);
    void (*tx_source_iq_reverse)(bool is_reverse);
    void (*tx_source_send_reverse)(bool is_reverse);
    void (*tx_source_iq_interpolator)(bool enable);
};

extern struct fpgaCtlFuncStr fpga;
extern void fpga_strInit(void);
#endif

