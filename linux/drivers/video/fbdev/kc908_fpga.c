/*  fpgaCtl.c - The simplest kernel module.
 */
#define pr_fmt(fmt)     "[driver] fpga:" fmt

#include <linux/delay.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/interrupt.h>
#include <linux/capability.h>
#include <linux/mutex.h>
#include <linux/device.h>
#include <linux/miscdevice.h>
#include <linux/cdev.h>
#include <linux/types.h>
#include <linux/sched.h>
#include <linux/poll.h>
#include <linux/fs.h>
#include <linux/platform_device.h>
#include <linux/ioctl.h>
#include <linux/kfifo.h>
#include <linux/wait.h>


#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/of_platform.h>

/* Standard module information, edit as appropriate */
MODULE_AUTHOR("kcl");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("zynq fpga control");
MODULE_VERSION("ver1.0");

#define REG_PRINT  (0)
#define BLOCK_FOREVER 0
//unit
#define MHZ                         (1000000)

#define DEFAULT_UI_FIR      20
#define DEFAULT_DEMODULATE_FIR      20

#define FRAME_TRIGGER_LEV_MINIMUM	(2)
#define FRAME_TRIGGER_LEV_MAXIMUM	(0x7fffffff)

#define FRAME_PKG_LEN_MAXIMUM		(9999)

//driver compatible
#define DRIVER_NAME         "fpga"
#define	DEVICE_CTRL         "xlnx,pl-config"
#define DEVICE_WINDOW       "xlnx,pl-window"
#define DEVICE_USB          "xlnx,pl-usb"
#define DEVICE_RESET        "xlnx,pl-rst"
#define DEVICE_AUDIO_CLK    "xlnx,pl-audio-clk"
#define DEVICE_ADC_CLK      "xlnx,pl-adc-clk"
//! command class
#define FPGA_CMD_MAGIC          'm'

#define FPGA_MODU_STATUS_SER   0x00
#define FPGA_CMD_MODU_STATUS   _IOWR(FPGA_CMD_MAGIC, FPGA_MODU_STATUS_SER, unsigned long)

#define FPGA_FFT_SER            0x01
#define FPGA_CMD_FFT           _IOWR(FPGA_CMD_MAGIC, FPGA_FFT_SER, unsigned long)

#define FPGA_UI_FIR_SER         0x02
#define FPGA_CMD_UI_FIR         _IOWR(FPGA_CMD_MAGIC, FPGA_UI_FIR_SER, unsigned long)

#define FPGA_DDS_SER            0x03
#define FPGA_CMD_DDS           _IOWR(FPGA_CMD_MAGIC, FPGA_DDS_SER, unsigned long)

#define FPGA_DET_SER            0x04
#define FPGA_CMD_DET           _IOWR(FPGA_CMD_MAGIC, FPGA_DET_SER, unsigned long)

#define FPGA_RX_SOURCE_SELECT_SER       0x05
#define FPGA_CMD_RX_SOURCE_SELECT       _IOWR(FPGA_CMD_MAGIC, FPGA_RX_SOURCE_SELECT_SER, unsigned long)

#define FPGA_WINDOW_SER         0x06
#define FPGA_CMD_WINDOW         _IOWR(FPGA_CMD_MAGIC, FPGA_WINDOW_SER, unsigned long)

#define FPGA_RBIO_SER           0x07
#define FPGA_CMD_RBIO           _IOWR(FPGA_CMD_MAGIC, FPGA_RBIO_SER, unsigned long)

#define FPGA_RST_SER            0x08
#define FPGA_CMD_RST            _IOWR(FPGA_CMD_MAGIC, FPGA_RST_SER, unsigned long)

#define FPGA_DIS_SER            0x09
#define FPGA_CMD_DIS            _IOWR(FPGA_CMD_MAGIC, FPGA_DIS_SER, unsigned long)

#define FPGA_LCD_CS_SER         0x0a
#define FPGA_CMD_LCD_CS         _IOWR(FPGA_CMD_MAGIC, FPGA_LCD_CS_SER, unsigned long)

#define FPGA_LCD_SCK_SER        0x0b
#define FPGA_CMD_LCD_SCK        _IOWR(FPGA_CMD_MAGIC, FPGA_LCD_SCK_SER, unsigned long)

#define FPGA_LCD_SDO_SER        0x0c
#define FPGA_CMD_LCD_SDO        _IOWR(FPGA_CMD_MAGIC, FPGA_LCD_SDO_SER, unsigned long)

#define FPGA_PORT_SER           0x0d
#define FPGA_CMD_PORT           _IOWR(FPGA_CMD_MAGIC, FPGA_PORT_SER, unsigned long)

#define FPGA_USB_SER            0x0e
#define FPGA_CMD_USB            _IOWR(FPGA_CMD_MAGIC, FPGA_USB_SER, unsigned long)

#define FPGA_ADC_TEST_NUM_SER   0x0f
#define FPGA_CMD_ADC_TEST_NUM   _IOWR(FPGA_CMD_MAGIC, FPGA_ADC_TEST_NUM_SER, unsigned long)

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

#define FPGA_DDS_DEMODU_SER            0x32
#define FPGA_CMD_DDS_DEMODU           _IOWR(FPGA_CMD_MAGIC, FPGA_DDS_DEMODU_SER, unsigned long)
/**
 * @brief reg offset
 */
/// config all offset
#define REG_CONFIG_ALL_PKG_START_OFFSET                     (0x00 * 4)
#define REG_CONFIG_ALL_PEAK_STOP_OFFSET                     (0x01 * 4)
#define REG_CONFIG_ALL_PEAK_FRAME_COUNT_OFFSET              (0x02 * 4)
#define REG_CONFIG_ALL_PEAK_FFT_POINT_OFFSET                (0x03 * 4)
#define REG_CONFIG_ALL_DDS_FREQ_OFFSET                      (0x04 * 4)
#define REG_CONFIG_ALL_DDS2_FREQ_OFFSET                     (0x05 * 4)
#define REG_CONFIG_ALL_RX_ADC_CHANNEL_OFFSET                (0x06 * 4)
#define REG_CONFIG_ALL_FFT_PARAM_OFFSET                     (0x07 * 4)
#define REG_CONFIG_ALL_MODU_STATUS_OFFSET                   (0x08 * 4)
#define REG_CONFIG_ALL_DDS_IS_DOUBLE                        (0x09 * 4)
#define REG_CONFIG_ALL_ADC_CAL_STATUS_OFFSET                (0x0a * 4)
#define REG_CONFIG_ALL_DNA1_OFFSET                          (0x0b * 4)
#define REG_CONFIG_ALL_DNA2_OFFSET                          (0x0c * 4)
#define REG_CONFIG_ALL_DATA_UNIT_OFFSET                     (0x11 * 4)
#define REG_CONFIG_ALL_LCD_CS_OFFSET                        (0x13 * 4)
#define REG_CONFIG_ALL_LCD_SCK_OFFSET                       (0x14 * 4)
#define REG_CONFIG_ALL_LCD_SDO_OFFSET                       (0x15 * 4)
#define REG_CONFIG_ALL_SUB_ADDR_OFFSET                      (0x17 * 4)
#define REG_CONFIG_ALL_SUB_DATA_OFFSET                      (0x18 * 4)
///config all enum
#define CONFIG_ALL_PEAK_START_ENABLE                (1)
#define CONFIG_ALL_PEAK_START_DISABLE               (0)

#define CONFIG_ALL_PEAK_STOP_ENABLE                 (1)
#define CONFIG_ALL_PEAK_STOP_DISABLE                (0)

#define CONFIG_ALL_RX_ADC_CHANNEL1_1                  (0x36)
#define CONFIG_ALL_RX_ADC_CHANNEL1_2                  (0x0e)
#define CONFIG_ALL_RX_ADC_CHANNEL2_1                  (0x31)
#define CONFIG_ALL_RX_ADC_CHANNEL2_2                  (0x09)


#define CONFIG_ALL_FFT_SCALE_FACTOR(val)            (val << 20)

#define CONFIG_ALL_FFT_DIR_NORMAL                   (1)
#define CONFIG_ALL_FFT_DIR_INV                      (0)
#define CONFIG_ALL_FFT_DIR(val)                     (val << 19)

#define CONFIG_ALL_FFT_OVERLAP_FRAME(val)           (val << 7)

#define CONFIG_ALL_FFT_POINT_8                      (0x03)
#define CONFIG_ALL_FFT_POINT_16                     (0x04)
#define CONFIG_ALL_FFT_POINT_32                     (0x05)
#define CONFIG_ALL_FFT_POINT_64                     (0x06)
#define CONFIG_ALL_FFT_POINT_128                    (0x07)
#define CONFIG_ALL_FFT_POINT_256                    (0x08)
#define CONFIG_ALL_FFT_POINT_512                    (0x09)
#define CONFIG_ALL_FFT_POINT_1024                   (0x0a)
#define CONFIG_ALL_FFT_POINT_2048                   (0x0b)
#define CONFIG_ALL_FFT_POINT_4096                   (0x0c)
#define CONFIG_ALL_FFT_POINT(val)                   (val << 2)

#define CONFIG_ALL_FFT_CTRL_ENABLE                  (1)
#define CONFIG_ALL_FFT_CTRL_DISABLE                 (0)
#define CONFIG_ALL_FFT_CTRL(val)                    (val << 1)

#define CONFIG_ALL_MODU_STATUS_WAIT                 (1)
#define CONFIG_ALL_MODU_STATUS_RECV_DATA            (21)
#define CONFIG_ALL_MODU_STATUS_START                (30)

#define CONFIG_ALL_ADC_CAL_STATUS_WAIT              (1)
#define CONFIG_ALL_ADC_CAL_STATUS_RECV_DATA         (2)
#define CONFIG_ALL_ADC_CAL_STATUS_FULL              (4)
#define CONFIG_ALL_ADC_CAL_STATUS_RETURN            (3)

#define CONFIG_ALL_DATA_UNIT_LOG                    (0)
#define CONFIG_ALL_DATA_UNIT_LINEAR                 (1)

/// sub reg offset
#define SUB_REG_DETECTOR_SWITCH_OFFSET              (0x01)
#define SUB_REG_RECORD_VALID_OFFSET                 (0x03)
#define SUB_REG_RECORD_CHANNEL_OFFSET               (0x04)
#define SUB_REG_FIR_MODE_CTRL_OFFSET                (0x05)
//#define SUB_REG_ADC_IO_CHANNEL_OFFSET               (0x06)
#define SUB_REG_TX_ENABLE_OFFSET                    (0x07)
#define SUB_REG_DAC_DDS_FREQ_OFFSET                 (0x08)
#define SUB_REG_DAC_DATA_SOURCE_OFFSET              (0x09)
#define SUB_REG_FPGA_TX_CHANNEL_OFFSET              (0x0a)
#define SUB_REG_USB_DDS_FREQ_OFFSET                 (0x0b)
#define SUB_REG_USB_SOURCE_OFFSET                   (0x0c)
#define SUB_REG_FIR_CHANGE_SWITCH_OFFSET            (0x0d)
#define SUB_REG_MODU_RESET_OFFSET                   (0x0e)
#define SUB_REG_MODU_BUFF_ADDR_OFFSET               (0x0f)
#define SUB_REG_MODU_BUFF_DATA_OFFSET               (0x10)
#define SUB_REG_MODU_BUFF_NUM_OFFSET                (0x11)
#define SUB_REG_MODU_BUFF_STATUS_OFFSET             (0x12)
#define SUB_REG_ADC_CAL_RESET_OFFSET                (0x13)
#define SUB_REG_ADC_CAL_BUFF_ADDR_OFFSET            (0x14)
#define SUB_REG_ADC_CAL_STATUS_OFFSET               (0x15)
#define SUB_REG_AGC_RATE_OFFSET                     (0x16)
#define SUB_REG_AGC_SET_POINT_OFFSET                (0x17)
#define SUB_REG_AGC_MAXIMUM_OFFSET                  (0x18)
#define SUB_REG_DMA_IN_CHAN_OFFSET                  (0x19)
#define SUB_REG_FIX_FIR_VALUE_OFFSET                (0x1a)
#define SUB_REG_CHANGE_FIR_VALUE_OFFSET             (0x1b)
#define SUB_REG_FIX_FIR_OFFSET                      (0x1c)
#define SUB_REG_CHANGE_NO_FIR                       (0x1e)
#define SUB_REG_CHANNEL_WIN                         (0x1f)
#define SUB_REG_FIX_CIC_AMP                         (0x20)
#define SUB_REG_FIX_FIR_AMP                         (0x21)
#define SUB_REG_CHANGE_CIC_AMP                      (0x22)
#define SUB_REG_CHANGE_FIR_AMP                      (0x23)
#define SUB_REG_INTERFEROMETER_PKG_LEV              (36)
#define SUB_REG_INTERFEROMETER_PKG_FRAME            (30)
#define SUB_REG_INTERFEROMETER_PKG_MODE             (6)
#define SUB_REG_INTERFEROMETER_PKG_VALID            (31)
#define SUB_REG_INTERFEROMETER_PKG_REF              (40)



/// sub reg enum
#define SUB_DETECTOR_TYPE_PEAK                      (1)
#define SUB_DETECTOR_TYPE_NPEAK                     (2)
#define SUB_DETECTOR_TYPE_AVERAGE                   (3)
#define SUB_DETECTOR_TYPE_RMS                       (4)

#define SUB_DETECTOR_CHANNEL_LOG                    (0)
#define SUB_DETECTOR_CHANNEL_LINEAR                 (1)

#define SUB_RECORD_INVALID                          (0)
#define SUB_RECORD_VALID                            (1)

#define SUB_RECORD_CHANNEL_HAND                     (1)
#define SUB_RECORD_CHANNEL_MIC                      (0)

#define SUB_ADC_IO_CHANNEL_ENAGC                    (1 << 2)
#define SUB_ADC_IO_CHANNEL_ENABLE                   (1 << 1)
#define SUB_ADC_IO_CHANNEL_TXNRX                    (1 << 0)

#define SUB_TX_ENABLE                               (0x00)
#define SUB_TX_DISABLE                              (0x01)

#define SUB_ADC_DDS_FREQ_DEFAULT                    (0x80)

#define SUB_ADC_DATA_SOURCE_DDS                     (0x05)
#define SUB_ADC_DATA_SOURCE_DC                      (0x00)
#define SUB_ADC_DATA_SOURCE_PC                      (0x0a)
#define SUB_ADC_DATA_SOURCE_ARM                     (0x0f)

#define SUB_ADC_TX_CHANNEL_1                        (0x01)
#define SUB_ADC_TX_CHANNEL_2                        (0x02)
#define SUB_ADC_TX_CHANNEL_ALL                      (0x03)

#define SUB_USB_DATA_SOURCE_DDS                     (0x06)
#define SUB_USB_DATA_SOURCE_EX                      (0x01)
#define SUB_USB_DATA_SOURCE_CHANGE                  (0x06 << 3)
#define SUB_USB_DATA_SOURCE_FIX                     (0x01 << 3)

#define SUB_FIR_SWITCH_NONE                         (0x06)
#define SUB_FIR_SWITCH_FIRST                        (0x01)
#define SUB_FIR_SWITCH_SECOND                       (0x02)
#define SUB_FIR_SWITCH_CHANGE                       (0x03)

#define SUB_FIR_CHANGE_SWITCH_NONE                  (0x36)
#define SUB_FIR_CHANGE_SWITCH_FIRST                 (0x09)
#define SUB_FIR_CHANGE_SWITCH_CHANGE                (0x12)


#define SUB_FIR_CHANGE_NONE                         (0x06)
#define SUB_FIR_CHANGE_AGC                          (0x01)
#define SUB_FIR_CHANGE_GARDNER                      (0x02)

#define SUB_FIR_CARRIER_NONE                        (0x06)
#define SUB_FIR_CARRIER_4                           (0x01)
#define SUB_FIR_CARRIER_MORE                        (0x02)

#define SUB_MODU_STATUS_WAIT                        (1)
#define SUB_MODU_STATUS_RECV                        (2)
#define SUB_MODU_STATUS_SEND                        (3)

#define SUB_ADC_CAL_STATUS_WAIT                     (1)
#define SUB_ADC_CAL_STATUS_STOP                     (3)

#define SUB_DMA_IN_CHAN_IQ                          (1)
#define SUB_DMA_IN_CHAN_MIC                         (2)
#define SUB_DMA_IN_CHAN_INTERFEROMETER              (3)

/// window reg
#define REG_WINDOW_DATA_OFFSET                      (0x00 * 4)
#define REG_WINDOW_STATUS_OFFSET                    (0x01 * 4)
#define REG_WINDOW_POINT_OFFSET                     (0x02 * 4)
#define REG_WINDOW_ADDR_OFFSET                      (0x03 * 4)
#define REG_WINDOW_OUT_STATUS_OFFSET                (0x04 * 4)
#define REG_WINDOW_CHECK_OFFSET                     (0x05 * 4)
#define REG_WINDOW_ERROR_COUNT_OFFSE                (0x06 * 4)

///window enum
#define WINDOW_STATUS_START                         (0x01)
#define WINDOW_STATUS_WRITE                         (0x02)
#define WINDOW_STATUS_FINISH                        (0x03)
#define WINDOW_STATUS_RST_FFT                       (0x04)
#define WINDOW_STATUS_RUN                           (0x05)
#define WINDOW_STATUS_STOP                          (0x06)

#define WINDOW_OUT_STATUS_START                     (0x00)
#define WINDOW_OUT_STATUS_WRITE                     (0x02)
#define WINDOW_OUT_STATUS_RECV_FINISH               (0x05)
#define WINDOW_OUT_STATUS_RESET_FFT                 (0x06)
#define WINDOW_OUT_STATUS_RUN                       (0x07)
#define WINDOW_OUT_STATUS_INVALID                   (0x08)

///reset reg enum
#define FPGA_RESET_DISABLE                          (0xffffffff)
#define FPGA_RESET_ALL                              (0x0)
#define FPGA_RESET_ADC_LOGIC                        (0x01)
#define FPGA_RESET_WIN                              (0x02)
#define FPGA_RESET_LCD                              (0x04)
#define FPGA_RESET_ADC_CHIP                         (0x08)
#define FPGA_RESET_LOGIC                            (0x20)
#define FPGA_RESET_FRAME							(0x80)

/// usb reg offset
#define REG_USB_RESET_OFFSET                        (0x00 * 4)
#define REG_USB_2_PC_DATA_OFFSET                    (0x01 * 4)
#define REG_USB_2_PC_ADDR_OFFSET                    (0x02 * 4)
#define REG_USB_2_PC_NUMBER_OFFSET                  (0X03 * 4)
#define REG_USB_2_PC_CTRL_STATUS_OFFSET             (0x04 * 4)
#define REG_USB_2_PC_READ_STATUS_OFFSET             (0x05 * 4)
#define REG_USB_FSM_OFFSET                          (0x06 * 4)
#define REG_USB_FSM_STATUS_OFFSET                   (0x07 * 4)
#define REG_PC_2_USB_ADDR_OFFSET                    (0x08 * 4)
#define REG_PC_2_USB_DATA_OFFSET                    (0x09 * 4)
#define REG_PC_2_USB_CTRL_SATUS_OFFSET              (0x0a * 4)
#define REG_PC_2_USB_DATANUM_OFFSET                 (0x0b * 4)
#define REG_PC_2_USB_IRQ_OFFSET                     (0x0c * 4)
#define REG_PC_2_USB_READ_STATUS_OFFSET             (0x0d * 4)

/// usb enum
#define USB_2_PC_CTRL_STATUS_WAIT                   (1)
#define USB_2_PC_CTRL_STATUS_FINISH                 (2)
#define USB_2_PC_CTRL_STATUS_RESET                  (3)

#define USB_2_PC_READ_STATUS_RESET                  (1)
#define USB_2_PC_READ_STATUS_WAIT                   (10)
#define USB_2_PC_READ_STATUS_WAIT_DATA              (21)
#define USB_2_PC_READ_STATUS_IDLE                   (30)
#define USB_2_PC_READ_STATUS_FINISH                 (33)

#define USB_FSM_START                               (1)
#define USB_FSM_STOP                                (0)

#define PC_2_USB_CTRL_STATUS_CLEAR                  (11)
#define PC_2_USB_CTRL_STATUS_RESTART                (1)

#define PC_2_USB_CTRL_READ_STATUS_RESET             (1)
#define PC_2_USB_CTRL_READ_STATUS_WAIT              (12)
#define PC_2_USB_CTRL_READ_STATUS_RECV_WAIT         (11)
#define PC_2_USB_CTRL_READ_STATUS_RECV_START        (21)
#define PC_2_USB_CTRL_READ_STATUS_RECV_FINISH       (22)
#define PC_2_USB_CTRL_READ_STATUS_IRQ               (23)
#define PC_2_USB_CTRL_READ_STATUS_CLEAR             (31)

///fifo
#define USB_FIFO_FRAME_SIZE                         (20)
#define USB_FIFO_BUF_SIZE                           (1024)

#define ADC_RX_CHAN_2_1                             (0x31)
#define ADC_RX_CHAN_1_2                             (0x0e)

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
    CMD_CLASS_FIX_CHANGE_AMP = FPGA_CMD_FIX_AMP,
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

struct fpgaCtl_cmd
{
    cmdClassEnum    en_class;
    cmdDirEnum      en_dir;
    uint32_t        u32_data;
};

struct fpgaCtl_local
{
	uint32_t        u32_memStart;
	uint32_t        u32_memEnd;
	void __iomem    *p_baseAddr;
};
struct fpgaCtl_fft
{
    uint8_t         u8_scale;
    uint8_t         u8_dir;
    uint16_t        u16_cpLen;
    uint16_t        u16_point;
    uint32_t		acc_value;
};

struct fpgaCtl_clock
{
    uint32_t  input_clk;
    uint32_t  input_divide;
    uint32_t  input_multiple;
    uint32_t  input_multiple_frac;
    uint32_t  out0_divide;
    uint32_t  out0_divide_frac;
    uint32_t  out1_divide;
    uint32_t  out2_divide;
    uint32_t  out3_divide;
    uint32_t  out4_divide;
    uint32_t  out5_divide;
};

struct fpgaCtl_regval
{
    uint32_t  fir_change_reg;
    uint32_t  dds_change_reg;
    uint32_t  bw;
    uint32_t  is_carrier_fix;
};

struct fpgaCtl_dev
{
    struct mutex irq_gate_lock;
    struct mutex access_lock;
    bool irqs_paused;
    struct miscdevice       str_miscDev;
    struct fpgaCtl_local    str_miscPar;
    struct fpgaCtl_local    str_windowPar;
    struct fpgaCtl_local    str_usbPar;
    unsigned int            i32_usbIrq;
    unsigned int 			irq_frame_rst;
    unsigned int 			irq_frame_trigger;
    struct fpgaCtl_local    str_rfioDirPar;
    struct fpgaCtl_local    str_rfioWritePar;
    struct fpgaCtl_local    str_rfioReadPar;
    struct fpgaCtl_local    str_rstPar;
    uint32_t 				rst_val;
    struct fpgaCtl_local    par_audio_clk;
    struct fpgaCtl_local    par_adc_clk;
    struct fpgaCtl_cmd      str_cmd;
    struct fpgaCtl_fft      str_fft;
    struct fpgaCtl_clock    ctrl_audio_clk;
    struct fpgaCtl_clock    ctrl_adc_clk;
    struct fpgaCtl_regval   regval;
    DECLARE_KFIFO(fifo_usb, uint32_t, USB_FIFO_BUF_SIZE);
    bool 					is_trigger;
    wait_queue_head_t       wait;
    uint32_t 				usb_send_buf[256];
    uint8_t                 rx_current_chan;
#if !BLOCK_FOREVER
    unsigned long           wait_time;
#endif
};
static struct fpgaCtl_dev *fpga_lcd;

/**
 *  @brief: register operation
 */
static uint32_t fpgaCtl_pow(uint8_t x, uint8_t y)
{
    uint32_t u32_val = x;
    uint8_t i = 0;
    for(i = 0; i < y - 1; i++)
    {
        u32_val *= x;
    }

    return u32_val;
}

static void fpgaCtl_usb_write(struct fpgaCtl_dev *pstr_fpga, uint32_t addr, uint32_t val)
{
    iowrite32(val, pstr_fpga->str_usbPar.p_baseAddr + addr);
}
static uint32_t fpgaCtl_usb_read(struct fpgaCtl_dev *pstr_fpga, uint32_t addr)
{
    return ioread32(pstr_fpga->str_usbPar.p_baseAddr + addr);
}

static void fpgaCtl_window_write(struct fpgaCtl_dev *pstr_fpga, uint32_t addr, uint32_t val)
{
    iowrite32(val, pstr_fpga->str_windowPar.p_baseAddr + addr);
}
static uint32_t fpgaCtl_window_read(struct fpgaCtl_dev *pstr_fpga, uint32_t addr)
{
    return ioread32(pstr_fpga->str_windowPar.p_baseAddr + addr);
}
static uint32_t fpgaCtl_window_status_get(struct fpgaCtl_dev *pstr_fpga)
{
    return fpgaCtl_window_read(pstr_fpga, REG_WINDOW_OUT_STATUS_OFFSET);
}

static void fpgaCtl_subreg_write(struct fpgaCtl_dev *pstr_fpga, uint8_t addr, uint32_t val)
{
    iowrite32(addr, pstr_fpga->str_miscPar.p_baseAddr + REG_CONFIG_ALL_SUB_ADDR_OFFSET);
    udelay(1);
    iowrite32(val, pstr_fpga->str_miscPar.p_baseAddr  + REG_CONFIG_ALL_SUB_DATA_OFFSET);
    udelay(1);

#if REG_PRINT
    pr_info("subreg: %d -> %#x\n", addr, val);
#endif
}
static void fpgaCtl_fix_change_amp(struct fpgaCtl_dev *pstr_fpga, uint8_t fir_amp, uint8_t cic_amp, bool is_fix)
{
    uint32_t fir_amp_reg = SUB_REG_FIX_FIR_AMP;
    uint32_t cic_amp_reg = SUB_REG_FIX_CIC_AMP;
    // pr_info("set fir amp = %d, cic amp = %d\n", fir_amp, cic_amp);
    switch(fir_amp)
    {
        case 2 : ;break;
        case 4 : fir_amp = 3; break;
        case 8 : fir_amp = 4; break;
        case 16 : fir_amp = 5; break;
        case 32 : fir_amp = 6; break;
        case 64 : fir_amp = 7; break;
        default: fir_amp = 1;
    }
    switch(cic_amp)
    {
        case 2 : ;break;
        case 4 : cic_amp = 3; break;
        case 8 : cic_amp = 4; break;
        case 16 : cic_amp = 5; break;
        case 32 : cic_amp = 6; break;
        case 64 : cic_amp = 7; break;
        default: cic_amp = 1;
    }

    if(is_fix == false)
    {
        fir_amp_reg = SUB_REG_CHANGE_FIR_AMP;
        cic_amp_reg = SUB_REG_CHANGE_CIC_AMP;
    }
    fpgaCtl_subreg_write(pstr_fpga, fir_amp_reg, fir_amp);
    fpgaCtl_subreg_write(pstr_fpga, cic_amp_reg, cic_amp);
}

static void fpgaCtl_reset_write(struct fpgaCtl_dev *pstr_fpga, uint32_t val)
{
    iowrite32(0, pstr_fpga->str_rstPar.p_baseAddr + 4);
    iowrite32(val, pstr_fpga->str_rstPar.p_baseAddr);
#if REG_PRINT
    pr_info("reset reg: %#x\n", val);
#endif
}
static uint32_t fpgaCtl_reset_read(struct fpgaCtl_dev *pstr_fpga)
{
    iowrite32(1, pstr_fpga->str_rstPar.p_baseAddr + 4);
    return ioread32(pstr_fpga->str_rstPar.p_baseAddr);
}

static void fpgaCtl_config_write(struct fpgaCtl_dev *pstr_fpga, uint32_t addr, uint32_t val)
{
    iowrite32(val, pstr_fpga->str_miscPar.p_baseAddr + addr);
    udelay(1);
#if REG_PRINT
    pr_info("config reg write: %d -> %#x\n", addr / 4, val);
#endif
}
static uint32_t fpgaCtl_config_read(struct fpgaCtl_dev *pstr_fpga, uint32_t addr)
{
    return ioread32(pstr_fpga->str_miscPar.p_baseAddr + addr);
}

/**
 *  @brief sysfs
 */
static ssize_t usb_status_show(struct device *dev, struct device_attribute *attr, char *buf)
{
    struct platform_device *dev_platform = to_platform_device(dev);
	struct fpgaCtl_dev *pstr_fpga = platform_get_drvdata(dev_platform);
    uint32_t status = fpgaCtl_usb_read(pstr_fpga, REG_PC_2_USB_READ_STATUS_OFFSET);

    return sprintf(buf,"%#x", status);
}

static DEVICE_ATTR_RO(usb_status);

/* Call under irq_gate_lock. disable_irq() drains in-flight handlers. */
static void fpgaCtl_set_irqs_paused(struct fpgaCtl_dev *fpga, bool pause)
{
    if (fpga->irqs_paused == pause)
        return;
    if (pause) {
        disable_irq(fpga->i32_usbIrq);
        disable_irq(fpga->irq_frame_trigger);
    } else {
        enable_irq(fpga->irq_frame_trigger);
        enable_irq(fpga->i32_usbIrq);
    }
    fpga->irqs_paused = pause;
}

static ssize_t irqs_paused_show(struct device *dev,
                               struct device_attribute *attr, char *buf)
{
    struct fpgaCtl_dev *fpga = dev_get_drvdata(dev);
    bool paused;

    if (!fpga)
        return -ENODEV;
    mutex_lock(&fpga->irq_gate_lock);
    paused = fpga->irqs_paused;
    mutex_unlock(&fpga->irq_gate_lock);
    return scnprintf(buf, PAGE_SIZE, "%u\n", paused);
}

static ssize_t irqs_paused_store(struct device *dev,
                                struct device_attribute *attr,
                                const char *buf, size_t count)
{
    struct fpgaCtl_dev *fpga = dev_get_drvdata(dev);
    bool pause;

    if (!capable(CAP_SYS_ADMIN))
        return -EPERM;
    if (sysfs_streq(buf, "1"))
        pause = true;
    else if (sysfs_streq(buf, "0"))
        pause = false;
    else
        return -EINVAL;
    if (!fpga)
        return -ENODEV;
    if (!mutex_trylock(&fpga->access_lock))
        return -EBUSY;
    mutex_lock(&fpga->irq_gate_lock);
    fpgaCtl_set_irqs_paused(fpga, pause);
    mutex_unlock(&fpga->irq_gate_lock);
    mutex_unlock(&fpga->access_lock);
    return count;
}

static DEVICE_ATTR(irqs_paused, 0600, irqs_paused_show, irqs_paused_store);


static void fpgaCtl_dataGet(struct fpgaCtl_dev *pstr_fpga)
{
    uint32_t num = fpgaCtl_usb_read(pstr_fpga, REG_PC_2_USB_DATANUM_OFFSET);
    uint32_t val = 0;
    uint8_t i = 0;
    for(i = 0; i < num; i++)
    {
        fpgaCtl_usb_write(pstr_fpga, REG_PC_2_USB_ADDR_OFFSET, i);
        udelay(1);
        val = fpgaCtl_usb_read(pstr_fpga, REG_PC_2_USB_DATA_OFFSET);
        kfifo_put(&pstr_fpga->fifo_usb, val);
    }
    //pr_info("esize = %d\n", kfifo_esize(&pstr_fpga->fifo_usb));
    //pr_info("recsize = %d\n", kfifo_recsize(&pstr_fpga->fifo_usb));
    //pr_info("size = %d\n", kfifo_size(&pstr_fpga->fifo_usb));
    //pr_info("len = %d\n", kfifo_len(&pstr_fpga->fifo_usb));
}

static void fpgaCtl_usb_enable(struct fpgaCtl_dev *pstr_fpga)
{
    fpgaCtl_usb_write(pstr_fpga, REG_USB_FSM_OFFSET, USB_FSM_START);
}
static void fpgaCtl_usb_irq_flag_clear(struct fpgaCtl_dev *pstr_fpga)
{
    fpgaCtl_usb_write(pstr_fpga, REG_PC_2_USB_CTRL_SATUS_OFFSET, PC_2_USB_CTRL_STATUS_CLEAR);
    fpgaCtl_usb_write(pstr_fpga, REG_PC_2_USB_CTRL_SATUS_OFFSET,PC_2_USB_CTRL_STATUS_RESTART);
}
static irqreturn_t fpgaCtl_usb_irq(int irq, void *lp)
{
    struct fpgaCtl_dev *pstr_fpga = lp;
    pr_info("usb irq\n");
    fpgaCtl_dataGet(pstr_fpga);
    fpgaCtl_usb_irq_flag_clear(pstr_fpga);
    return IRQ_HANDLED;
}
static void fpgaCtl_rst_frame(struct fpgaCtl_dev *fpga)
{
	uint32_t delay = 0xff;

	fpga->rst_val &= ~FPGA_RESET_FRAME;
	fpgaCtl_reset_write(fpga, fpga->rst_val);
	while(--delay);
	fpga->rst_val |= FPGA_RESET_FRAME;
	fpgaCtl_reset_write(fpga, fpga->rst_val);
}
static irqreturn_t fpgaCtl_frame_irq(int irq, void *lp)
{
	struct fpgaCtl_dev *fpga = lp;

	// pr_info("frame irq = %d\n", irq);
	// if(fpga->irq_frame_trigger == irq)
	// {
		fpga->is_trigger = true;
		wake_up_interruptible(&fpga->wait);
	// }
	// else if(fpga->irq_frame_rst == irq)
	// {
	// 	pr_info("I need to reset package\n");
	// 	fpgaCtl_rst_frame(fpga);
	// }
	return IRQ_HANDLED;
}

static int fpgaCtl_ui_fir_set(struct fpgaCtl_dev *pstr_fpga, uint16_t fir)
{
    uint32_t fir_lev1_select = SUB_FIR_SWITCH_CHANGE;

    switch(fir)
    {
    	case 0:
    		{
    			fir_lev1_select = SUB_FIR_SWITCH_NONE;
    		}break;
        case 1:
            {
                fir_lev1_select = SUB_FIR_SWITCH_FIRST;
            }break;
        case 2:
            {
                fir_lev1_select = SUB_FIR_SWITCH_SECOND;
            }break;
        default:
            {
                if(fir < 8)
                {
                    pr_err("fix fir set failed = %d\n", fir);
                    return -EINVAL;
                }
                if(pstr_fpga->rx_current_chan == ADC_RX_CHAN_1_2 ||
                   pstr_fpga->rx_current_chan == ADC_RX_CHAN_2_1)
                {
                    fpgaCtl_subreg_write(pstr_fpga, SUB_REG_FIR_MODE_CTRL_OFFSET, 0x01);
                }
                else
                {
                    fpgaCtl_subreg_write(pstr_fpga, SUB_REG_FIR_MODE_CTRL_OFFSET, 0x00);
                }
                fpgaCtl_subreg_write(pstr_fpga, SUB_REG_FIX_FIR_VALUE_OFFSET, fir | 0x01);
                // usleep_range(10, 20);
                fpgaCtl_subreg_write(pstr_fpga, SUB_REG_FIX_FIR_VALUE_OFFSET, fir);
            }
    }
    // pr_info("un28 reg = %#x\n", fir_lev1_select);
    fpgaCtl_subreg_write(pstr_fpga, SUB_REG_FIX_FIR_OFFSET, fir_lev1_select);

    return 0;
}
static int fpgaCtl_demodulate_fir_set(struct fpgaCtl_dev *pstr_fpga, uint16_t fir)
{
    uint32_t fir_lev1_select = SUB_FIR_CHANGE_SWITCH_CHANGE;
    switch(fir)
    {
    	case 0:
    		{
    			fir_lev1_select = SUB_FIR_CHANGE_SWITCH_NONE;
    		}break;
        case 1:
            {
                fir_lev1_select = SUB_FIR_CHANGE_SWITCH_FIRST;
            }break;
        default:
            {
                if(fir < 8)
                {
                    pr_err("change fir set failed = %d\n", fir);
                    return -EINVAL;
                }
                if(pstr_fpga->rx_current_chan == ADC_RX_CHAN_1_2 ||
                   pstr_fpga->rx_current_chan == ADC_RX_CHAN_2_1)
                {
                    fpgaCtl_subreg_write(pstr_fpga, SUB_REG_FIR_MODE_CTRL_OFFSET, 0x01);
                }
                else
                {
                    fpgaCtl_subreg_write(pstr_fpga, SUB_REG_FIR_MODE_CTRL_OFFSET, 0x00);
                }

                fpgaCtl_subreg_write(pstr_fpga, SUB_REG_CHANGE_FIR_VALUE_OFFSET, fir | 0x01);
                fpgaCtl_subreg_write(pstr_fpga, SUB_REG_CHANGE_FIR_VALUE_OFFSET, fir);
            }
    }

    pstr_fpga->regval.fir_change_reg &= ~0x3f;
    pstr_fpga->regval.fir_change_reg |= fir_lev1_select;
    fpgaCtl_subreg_write(pstr_fpga, SUB_REG_FIR_CHANGE_SWITCH_OFFSET,
            pstr_fpga->regval.fir_change_reg);

    return 0;
}
static void fpgaCtl_demodulate_channel_select(struct fpgaCtl_dev *fpga, uint8_t channel)
{
    /*
    fpga->regval.fir_change_reg &= ~0x07;
    fpga->regval.fir_change_reg |= channel;
    //pr_info("change reg = %#x\n", fpga->regval.fir_change_reg);
    fpgaCtl_subreg_write(fpga, SUB_REG_FIR_CHANGE_SWITCH_OFFSET,
            fpga->regval.fir_change_reg);
    */
    fpgaCtl_subreg_write(fpga, SUB_REG_DMA_IN_CHAN_OFFSET, SUB_DMA_IN_CHAN_IQ);
    fpgaCtl_subreg_write(fpga, SUB_REG_INTERFEROMETER_PKG_LEV, 6);
}
static void fpgaCtl_audio_rx_channel_select(struct fpgaCtl_dev *fpga)
{
    fpgaCtl_subreg_write(fpga, SUB_REG_DMA_IN_CHAN_OFFSET, SUB_DMA_IN_CHAN_IQ);
    fpgaCtl_subreg_write(fpga, SUB_REG_INTERFEROMETER_PKG_LEV, 1);
}
static void fpgaCtl_change_dds_freq(struct fpgaCtl_dev *fpga, uint32_t dds_freq, bool is_dds2)
{
    uint32_t reg = is_dds2 ? REG_CONFIG_ALL_DDS_FREQ_OFFSET : REG_CONFIG_ALL_DDS2_FREQ_OFFSET;

    //pr_info("set %s dds[%#x] : %u\n", is_dds2 ? "dds_demodu" : "dds_fft", reg / 4,dds_freq);

    fpga->regval.dds_change_reg = 0x00;
    fpga->regval.dds_change_reg |= dds_freq << 1;

    fpga->regval.dds_change_reg |= 0 << 31;
    fpgaCtl_config_write(fpga, reg,
            fpga->regval.dds_change_reg | 0x01);
    fpgaCtl_config_write(fpga, reg,
            fpga->regval.dds_change_reg & (~0x01));
}

static void fpgaCtl_detector_type(struct fpgaCtl_dev *fpga, uint8_t type)
{
    fpgaCtl_subreg_write(fpga, SUB_REG_DETECTOR_SWITCH_OFFSET,
            type);
}
static void fpgaCtl_detector_no_fir(struct fpgaCtl_dev *fpga, uint8_t fir)
{
    fpgaCtl_subreg_write(fpga, SUB_REG_CHANGE_NO_FIR,
            fir);
}
static void fpgaCtl_usb_source(struct fpgaCtl_dev *fpga, uint8_t source)
{
	if((source == SUB_USB_DATA_SOURCE_FIX) ||
	   (source == SUB_USB_DATA_SOURCE_CHANGE))
	{
		source |= SUB_USB_DATA_SOURCE_EX;
	}
    fpgaCtl_subreg_write(fpga, SUB_REG_USB_SOURCE_OFFSET,  source);
}
static void fpgaCtl_initialize(struct fpgaCtl_dev *pstr_fpga)
{
    //pstr_fpga->regval.fir_change_reg = SUB_FIR_SWITCH_SECOND << 3 |
        //SUB_FIR_CHANGE_NONE;
    pstr_fpga->regval.fir_change_reg = SUB_FIR_CHANGE_SWITCH_CHANGE;
    pstr_fpga->regval.is_carrier_fix = false;

    pstr_fpga->regval.dds_change_reg = 0 << 31;
    pstr_fpga->str_fft.acc_value = 1000;

    // fpgaCtl_reset_write(pstr_fpga, FPGA_RESET_ALL);
    // usleep_range(1000, 1200);
    // fpgaCtl_reset_write(pstr_fpga, FPGA_RESET_DISABLE);

    fpgaCtl_subreg_write(pstr_fpga, SUB_REG_DAC_DDS_FREQ_OFFSET, SUB_ADC_DDS_FREQ_DEFAULT);
    fpgaCtl_subreg_write(pstr_fpga, SUB_REG_DAC_DATA_SOURCE_OFFSET, SUB_ADC_DATA_SOURCE_DC);
    fpgaCtl_subreg_write(pstr_fpga, SUB_REG_FPGA_TX_CHANNEL_OFFSET, SUB_ADC_TX_CHANNEL_ALL);
    fpgaCtl_usb_source(pstr_fpga, SUB_USB_DATA_SOURCE_FIX);
    fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_RX_ADC_CHANNEL_OFFSET, CONFIG_ALL_RX_ADC_CHANNEL1_1);
    fpgaCtl_subreg_write(pstr_fpga, SUB_REG_RECORD_VALID_OFFSET, SUB_RECORD_VALID);
    fpgaCtl_subreg_write(pstr_fpga, SUB_REG_RECORD_CHANNEL_OFFSET, SUB_RECORD_CHANNEL_MIC);
    fpgaCtl_demodulate_channel_select(pstr_fpga, SUB_FIR_CHANGE_SWITCH_NONE);
    //default channel is mic input
    fpgaCtl_audio_rx_channel_select(pstr_fpga);
    fpgaCtl_ui_fir_set(pstr_fpga, DEFAULT_UI_FIR);
    fpgaCtl_demodulate_fir_set(pstr_fpga, DEFAULT_DEMODULATE_FIR);
    fpgaCtl_detector_no_fir(pstr_fpga, 1);

    // fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_PEAK_START_OFFSET, CONFIG_ALL_PEAK_START_ENABLE);
    //fpgaCtl_subreg_write(pstr_fpga, SUB_REG_CHANNEL_WIN, 0x01);

    init_waitqueue_head(&pstr_fpga->wait);

    // enable mcu power
	iowrite32(1, pstr_fpga->str_miscPar.p_baseAddr + REG_CONFIG_ALL_PKG_START_OFFSET);
}

static bool fpgaCtl_clock_adj(void __iomem *base_addr, struct fpgaCtl_clock *clock_value)
{
    uint32_t clock_config_reg0 = ((uint32_t)1 << 26) | (clock_value->input_multiple << 8) |
                                 (clock_value->input_multiple_frac << 16) |
                                 (clock_value->input_divide);
    uint32_t clock_config_reg2 = ((uint32_t)1 << 18) |
                                (clock_value->out0_divide_frac << 8) |
                                (clock_value->out0_divide);

    uint8_t lock = ioread32(base_addr + 0x04) & 0x01;
    uint32_t timeout = 100000;

    iowrite32(clock_config_reg0, base_addr + 0x200);
    iowrite32(clock_config_reg2, base_addr + 0x208);
    iowrite32(0, base_addr + 0x20c);

    iowrite32(clock_value->out1_divide, base_addr + 0x214);
    iowrite32(0, base_addr + 0x218);

    iowrite32(clock_value->out2_divide, base_addr + 0x220);
    iowrite32(0, base_addr + 0x224);

    iowrite32(clock_value->out3_divide, base_addr + 0x22c);
    iowrite32(0, base_addr + 0x230);

    iowrite32(clock_value->out4_divide, base_addr + 0x238);
    iowrite32(0, base_addr + 0x23c);

    iowrite32(clock_value->out5_divide, base_addr + 0x244);
    iowrite32(90, base_addr + 0x248);

    usleep_range(1000, 1200);


    if(lock)
    {
        iowrite32(0x07, base_addr + 0x25c);
        usleep_range(1000, 1200);
        iowrite32(0x02, base_addr + 0x25c);
        do
        {
            lock = ioread32(base_addr + 0x04) & 0x01;
            if(--timeout == 0)
            {
                pr_err("clock can not locked!\n");
                goto err;
            }
        }while(!lock);
    }
    return true;
err:
    return false;
}
static void fpgaCtl_clock_config(struct fpgaCtl_dev *fpga)
{
    fpga->ctrl_audio_clk.input_clk = 100 * MHZ;
    fpga->ctrl_audio_clk.input_divide = 1;
    fpga->ctrl_audio_clk.input_multiple = 8;
    fpga->ctrl_audio_clk.input_multiple_frac = 0;
    fpga->ctrl_audio_clk.out0_divide = 8;
    fpga->ctrl_audio_clk.out0_divide_frac = 0;
    fpga->ctrl_audio_clk.out1_divide = 12;
    fpga->ctrl_audio_clk.out2_divide = 96;
    fpga->ctrl_audio_clk.out3_divide = 40;
    fpga->ctrl_audio_clk.out4_divide = 80;
    fpga->ctrl_audio_clk.out5_divide = 10;
    fpgaCtl_clock_adj(fpga->par_audio_clk.p_baseAddr, &fpga->ctrl_audio_clk);

    //fpga->ctrl_adc_clk.input_clk = 250 * MHZ;
    //fpga->ctrl_adc_clk.input_divide = 1;
    //fpga->ctrl_adc_clk.input_multiple = 4;
    //fpga->ctrl_adc_clk.out0_divide = 4;
    //fpga->ctrl_adc_clk.out1_divide = 8;
    //fpga->ctrl_adc_clk.out2_divide = 16;
    //fpga->ctrl_adc_clk.out3_divide = 1;
    //fpgaCtl_clock_adj(fpga->par_adc_clk.p_baseAddr, &fpga->ctrl_adc_clk);
}
/* CLKOUT6 also drives the SSD1963 interface and LCD FIFO read side.
 * During boot, keep the inherited clock until boardfb has stopped VDMA.
 * The initial platform probes are synchronous. Serialize the fallback and
 * teardown as well so no deferred device outlives its mapping. */
static DEFINE_MUTEX(kc_clock_lock);
static bool kc_clock_window_closed;
static struct fpgaCtl_dev *kc_pending_clock;

static void kc_clock_probe(struct fpgaCtl_dev *fpga)
{
    mutex_lock(&kc_clock_lock);
    if (system_state == SYSTEM_BOOTING && !kc_clock_window_closed &&
        !kc_pending_clock) {
        kc_pending_clock = fpga;
        pr_info("KC908 shared clock deferred until framebuffer handoff\n");
    } else {
        fpgaCtl_clock_config(fpga);
    }
    mutex_unlock(&kc_clock_lock);
}

void kc908_display_clock_ready(bool fallback);
void kc908_display_clock_ready(bool fallback)
{
    mutex_lock(&kc_clock_lock);
    kc_clock_window_closed = true;
    if (kc_pending_clock) {
        fpgaCtl_clock_config(kc_pending_clock);
        kc_pending_clock = NULL;
        pr_info("KC908 shared clock configuration returned at %s\n",
                fallback ? "framebuffer fallback" : "VDMA handoff");
    }
    mutex_unlock(&kc_clock_lock);
}

static void kc_clock_forget(struct fpgaCtl_dev *fpga)
{
    mutex_lock(&kc_clock_lock);
    if (kc_pending_clock == fpga)
        kc_pending_clock = NULL;
    mutex_unlock(&kc_clock_lock);
}

static void fpgaCtl_fftValGet(struct file *pstr_file)
{
    struct fpgaCtl_fft str_fft;
    struct fpgaCtl_dev *pstr_fpga = container_of(pstr_file->private_data, struct fpgaCtl_dev, str_miscDev);

    str_fft.u8_scale = (pstr_fpga->str_cmd.u32_data >> 20) & 0x03;
    str_fft.u8_dir = (pstr_fpga->str_cmd.u32_data >> 19) & 0x01;
    str_fft.u16_cpLen = (pstr_fpga->str_cmd.u32_data >> 7) & 0xfff;
    str_fft.u16_point = ((pstr_fpga->str_cmd.u32_data >> 2) & 0x1f);
    str_fft.u16_point = fpgaCtl_pow(2, str_fft.u16_point);
    pstr_fpga->str_fft = str_fft;
}

static void fpgaCtl_windowRst(struct fpgaCtl_dev *pstr_fpga)
{
    fpgaCtl_window_write(pstr_fpga, REG_WINDOW_STATUS_OFFSET, WINDOW_STATUS_STOP);
}
static void fpgaCtl_pin_rst_window(struct fpgaCtl_dev *pstr_fpga)
{
    fpgaCtl_reset_write(pstr_fpga, ~FPGA_RESET_WIN);
    usleep_range(5, 10);
    fpgaCtl_reset_write(pstr_fpga, FPGA_RESET_DISABLE);
}
static void fpgaCtl_interferometer_trigger_str(struct fpgaCtl_dev *fpga)
{
	// iowrite32(0, fpga->str_miscPar.p_baseAddr + REG_CONFIG_ALL_PKG_START_OFFSET);
	// udelay(1);
	iowrite32(1, fpga->str_miscPar.p_baseAddr + REG_CONFIG_ALL_PKG_START_OFFSET);
	iowrite32(0, fpga->str_miscPar.p_baseAddr + REG_CONFIG_ALL_PKG_START_OFFSET);
#if REG_PRINT
    pr_info("config reg: %d -> %#x\n", REG_CONFIG_ALL_PKG_START_OFFSET, 1);
    pr_info("config reg: %d -> %#x\n", REG_CONFIG_ALL_PKG_START_OFFSET, 0);
#endif
	// udelay(1);
	// iowrite32(0, fpga->str_miscPar.p_baseAddr + REG_CONFIG_ALL_PKG_START_OFFSET);
	// udelay(1);
	// iowrite32(1, fpga->str_miscPar.p_baseAddr + REG_CONFIG_ALL_PKG_START_OFFSET);
}
static void fpgaCtl_interferometer_trigger_lev(struct fpgaCtl_dev *fpga)
{
    if((fpga->str_cmd.u32_data < FRAME_TRIGGER_LEV_MINIMUM) ||
       (fpga->str_cmd.u32_data > FRAME_TRIGGER_LEV_MAXIMUM))
    {
        pr_err("interferometer package lev is outof range : %d\n",
                fpga->str_cmd.u32_data);
    }
    fpgaCtl_subreg_write(fpga, SUB_REG_INTERFEROMETER_PKG_VALID, 1);
	fpgaCtl_subreg_write(fpga, SUB_REG_INTERFEROMETER_PKG_LEV, fpga->str_cmd.u32_data);
	fpgaCtl_subreg_write(fpga, SUB_REG_INTERFEROMETER_PKG_VALID, 0);
}
static void fpgaCtl_interferometer_pkg_len_rst(struct fpgaCtl_dev *fpga)
{
	fpga->str_cmd.u32_data = FRAME_PKG_LEN_MAXIMUM;
    fpgaCtl_interferometer_trigger_lev(fpga);
    fpgaCtl_subreg_write(fpga, SUB_REG_INTERFEROMETER_PKG_VALID, 1);
}
static void fpgaCtl_interferometer_pkg_len(struct fpgaCtl_dev *fpga)
{
	fpgaCtl_subreg_write(fpga, SUB_REG_INTERFEROMETER_PKG_VALID, 1);
	fpgaCtl_subreg_write(fpga, SUB_REG_INTERFEROMETER_PKG_FRAME, fpga->str_cmd.u32_data);
	fpgaCtl_subreg_write(fpga, SUB_REG_INTERFEROMETER_PKG_VALID, 0);
}
static void fpgaCtl_interferometer_pkg_mode(struct fpgaCtl_dev *fpga)
{
	// pr_info("set interferometer mode = %d\n", fpga->str_cmd.u32_data);
	fpgaCtl_subreg_write(fpga, SUB_REG_INTERFEROMETER_PKG_MODE,
            fpga->str_cmd.u32_data ? 1 : 2);
}
static void fpgaCtl_interferometer_pkg_ref(struct fpgaCtl_dev *fpga)
{
	pr_info("set interferometer package ref = %d\n", fpga->str_cmd.u32_data);
	fpgaCtl_subreg_write(fpga, SUB_REG_INTERFEROMETER_PKG_REF, fpga->str_cmd.u32_data);
}
static uint32_t fpgaCtl_dna_get(struct fpgaCtl_dev *fpga)
{
	uint32_t dna1 = fpgaCtl_config_read(fpga, REG_CONFIG_ALL_DNA1_OFFSET);
	uint32_t dna2 = fpgaCtl_config_read(fpga, REG_CONFIG_ALL_DNA2_OFFSET);

    uint32_t dna = dna1 ^ dna2;

	return dna;
}

static bool fpgaCtl_windowAdd(struct fpgaCtl_dev *pstr_fpga)
{
    int32_t i32_read = fpgaCtl_window_status_get(pstr_fpga);
    uint32_t u32_fftPoint = 0;
    uint16_t i = 0;
    int32_t *pi32_buf = NULL;
    // pr_info("1. read status = %#x\n", i32_read);
    if(i32_read == WINDOW_OUT_STATUS_START)
    {
    }
    else
    {
        pr_err("1.window status failed! %d\n", i32_read);
        fpgaCtl_window_write(pstr_fpga, REG_WINDOW_STATUS_OFFSET, WINDOW_STATUS_RUN);
        i32_read = fpgaCtl_window_status_get(pstr_fpga);
        pr_info("1.1 get window status = %x\n", i32_read);
        fpgaCtl_window_write(pstr_fpga, REG_WINDOW_STATUS_OFFSET, WINDOW_STATUS_STOP);
        i32_read = fpgaCtl_window_status_get(pstr_fpga);
        pr_info("1.2 get window status = %x\n", i32_read);
    }
    //start windows command(1)
    fpgaCtl_window_write(pstr_fpga, REG_WINDOW_STATUS_OFFSET, WINDOW_STATUS_START);
    //fft point

    if(copy_from_user(&u32_fftPoint, (uint32_t *)pstr_fpga->str_cmd.u32_data, sizeof(int32_t) * 1) != 0)
    {
        pr_err("2.can not copy from user!\n");
    }
    // pr_info("2. fft point = %#x\n", u32_fftPoint);
    fpgaCtl_window_write(pstr_fpga, REG_WINDOW_POINT_OFFSET, u32_fftPoint);
    //windows command(2)
    fpgaCtl_window_write(pstr_fpga, REG_WINDOW_STATUS_OFFSET, WINDOW_STATUS_WRITE);
    //i32_read = fpgaCtl_window_status_get(pstr_fpga);
    pi32_buf = (int32_t *)kmalloc(sizeof(int32_t) * u32_fftPoint, GFP_KERNEL);
    if(copy_from_user(pi32_buf, (int32_t *)pstr_fpga->str_cmd.u32_data + 1, sizeof(int32_t) * u32_fftPoint) != 0)
    {
        pr_err("3.can not copy from user!\n");
    }


    for(i = 0; i < u32_fftPoint; i++)
    {
        fpgaCtl_window_write(pstr_fpga, REG_WINDOW_ADDR_OFFSET, i);
        fpgaCtl_window_write(pstr_fpga, REG_WINDOW_DATA_OFFSET, pi32_buf[i]);
    }
    //windows flag(3)
    fpgaCtl_window_write(pstr_fpga, REG_WINDOW_STATUS_OFFSET, WINDOW_STATUS_FINISH);
    i32_read = fpgaCtl_window_status_get(pstr_fpga);
    // pr_info("3. read status = %#x\n", i32_read);
    if(i32_read == WINDOW_OUT_STATUS_RECV_FINISH)
    {
    }
    else
    {
        pr_err("4.get windows flag failed %d\n", i32_read);
    }
    //check value
    for(i = 0; i < u32_fftPoint; i++)
    {
        fpgaCtl_window_write(pstr_fpga, REG_WINDOW_ADDR_OFFSET, i);
        i32_read = fpgaCtl_window_read(pstr_fpga, REG_WINDOW_CHECK_OFFSET);
        if(pi32_buf[i] < 0)
        {
            pi32_buf[i] += 4294967296;
        }
        if(i32_read != pi32_buf[i])
        {
            pr_err("windows data check error %d-> %d is not equal %d\n", i,
                    i32_read, pi32_buf[i]);
            fpgaCtl_pin_rst_window(pstr_fpga);
            goto out;
        }
    }
    //reset fft(4)
    fpgaCtl_window_write(pstr_fpga, REG_WINDOW_STATUS_OFFSET, WINDOW_STATUS_RST_FFT);
    usleep_range(5, 10);
    i32_read = fpgaCtl_window_status_get(pstr_fpga);
    // pr_info("4. read status = %#x\n", i32_read);
    if(i32_read == WINDOW_OUT_STATUS_RESET_FFT)
    {
    }
    else
    {
        pr_err("wait fft reset ....\n");
    }
    //windows(5)
    fpgaCtl_window_write(pstr_fpga, REG_WINDOW_STATUS_OFFSET, WINDOW_STATUS_RUN);
    i32_read = fpgaCtl_window_status_get(pstr_fpga);
    // pr_info("5. read status = %#x\n", i32_read);
    if(i32_read == WINDOW_OUT_STATUS_RUN)
    {
    }
    else if(i32_read == WINDOW_OUT_STATUS_INVALID)
    {
    }
    else
    {
        pr_err("5.windows failed!, %d\n", i32_read);
    }
    i32_read = fpgaCtl_window_status_get(pstr_fpga);
    // pr_info("6. read status = %#x\n", i32_read);
    i32_read = fpgaCtl_window_read(pstr_fpga, REG_WINDOW_ERROR_COUNT_OFFSE);
    // pr_info("7. error count = %#x\n", i32_read);
    if(i32_read)
    {
        pr_err("6.window error count = %d\n", i32_read);
    }
out:
    kfree(pi32_buf);

    return true;
}

static bool fpgaCtl_getIoOperate(struct device *dev, struct fpgaCtl_local *pstr_local, struct resource *pstr_mem)
{
    bool b_return = true;

    pstr_local->u32_memStart = pstr_mem->start;
    pstr_local->u32_memEnd = pstr_mem->end;

    //! 申请I/O操作内存
	if (devm_request_mem_region(dev, pstr_mem->start, pstr_mem->end - pstr_mem->start + 1, DRIVER_NAME) == NULL)
    {
		dev_err(dev, "Couldn't lock memory region at %p\n", (void *)pstr_mem->start);
        b_return = false;
		goto error1;
	}

    //! 映射物理地址到虚拟地址上
	pstr_local->p_baseAddr = devm_ioremap(dev, pstr_local->u32_memStart,
                                          pstr_local->u32_memEnd - pstr_local->u32_memStart + 1);
	if (!pstr_local->p_baseAddr)
    {
		dev_err(dev, "Could not allocate iomem\n");
        b_return = false;
		goto error2;
	}
error2:
	devm_release_mem_region(dev, pstr_local->u32_memStart,
            pstr_local->u32_memEnd - pstr_local->u32_memStart + 1);

error1:
    return b_return;
}
static int fpgaCtl_frame_irq_enable(struct fpgaCtl_dev *pstr_fpga, struct device *dev)
{
	int rc = 0;

	// rc = devm_request_irq(dev,pstr_fpga->irq_frame_rst, fpgaCtl_frame_irq, IRQF_TRIGGER_RISING,
 //            "frame-rst-irq",pstr_fpga);
    rc = devm_request_irq(dev,pstr_fpga->irq_frame_trigger, fpgaCtl_frame_irq, IRQF_TRIGGER_RISING,
            "frame-trigger-irq",pstr_fpga);
    if(rc != 0)
    {
        dev_err(dev, "can not request frame rst irq!\n");
        goto out;
    }
    // enable_irq(pstr_fpga->irq_frame_rst);
#if !BLOCK_FOREVER
	pstr_fpga->wait_time = __msecs_to_jiffies(5000);
#endif
out:
    return rc;
}
static int fpgaCtl_controllerInit(struct platform_device *pdev, struct fpgaCtl_dev *pstr_fpga, struct device *dev)
{
	struct resource *pstr_miscMem; /* IO mem resources */
    bool b_misc;
    int rc = 0;
	/* Get iospace for the device */
	pstr_miscMem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (pstr_miscMem == NULL)
    {
		dev_err(dev, "invalid address\n");
		return -ENODEV;
	}
    b_misc = fpgaCtl_getIoOperate(dev, &pstr_fpga->str_miscPar, pstr_miscMem);
    if(b_misc == false)
    {
        rc = -EIO;
    }
    // pstr_fpga->irq_frame_rst = platform_get_irq(pdev, 0);
    pstr_fpga->irq_frame_trigger = platform_get_irq(pdev, 1);
    // pr_info("I have found frame rst irq number = %d\n", pstr_fpga->irq_frame_rst);
    pr_info("I have found frame trigger irq number = %d\n", pstr_fpga->irq_frame_trigger);
    // if((pstr_fpga->irq_frame_rst < 0) || (pstr_fpga->irq_frame_trigger < 0))
    if(pstr_fpga->irq_frame_trigger < 0)
    {
        dev_err(dev, "can not find frame rst irq!\n");
        rc = -ENODEV;
        goto out;
    }
out:
    return rc;
}
static int fpgaCtl_windowInit(struct fpgaCtl_dev *pstr_fpga, struct device *dev)
{
	struct resource *pstr_windowMem; /* IO mem resources */
    bool  b_window;
    int rc = 0;
    struct platform_device *pstr_window = NULL;
    /* find window device*/
    struct device_node *pstr_windowNode = of_find_compatible_node(NULL, NULL,DEVICE_WINDOW);
    if(pstr_windowNode == NULL)
    {
        dev_err(dev, "can not find window device node!\n");
    }
    pstr_window = of_find_device_by_node(pstr_windowNode);
    pstr_windowMem = platform_get_resource(pstr_window, IORESOURCE_MEM, 0);

	if (pstr_windowMem == NULL)
    {
		dev_err(dev, "invalid address\n");
		return -ENODEV;
	}
    b_window = fpgaCtl_getIoOperate(&pstr_window->dev, &pstr_fpga->str_windowPar, pstr_windowMem);
    if(b_window == false)
    {
        rc = -EIO;
    }

    return rc;
}

static int fpgaCtl_usbInit(struct fpgaCtl_dev *pstr_fpga, struct device *dev)
{
	struct resource *pstr_usbMem; /* IO mem resources */
    bool  b_usb;
    int rc = 0;
    /* find usb device*/
    struct platform_device *pstr_usb = NULL;
    struct device_node *pstr_usbNode = of_find_compatible_node(NULL, NULL,DEVICE_USB);
    if(pstr_usbNode == NULL)
    {
        dev_err(dev, "can not find usb3.0 device node!\n");
		rc = -ENODEV;
        goto out;
    }
    pstr_usb = of_find_device_by_node(pstr_usbNode);
    pstr_usbMem = platform_get_resource(pstr_usb, IORESOURCE_MEM, 0);
	if (pstr_usbMem == NULL)
    {
		dev_err(dev, "invalid address\n");
		rc = -ENODEV;
        goto out;
	}
    pstr_fpga->i32_usbIrq = platform_get_irq(pstr_usb, 0);
    if(pstr_fpga->i32_usbIrq < 0)
    {
        dev_err(dev, "can not find irq!\n");
        rc = -ENODEV;
        goto out;
    }
    b_usb = fpgaCtl_getIoOperate(dev, &pstr_fpga->str_usbPar, pstr_usbMem);
    if(b_usb == false)
    {
        rc = -EIO;
        goto out;
    }
    rc = devm_request_irq(dev,pstr_fpga->i32_usbIrq, fpgaCtl_usb_irq, IRQF_TRIGGER_RISING,
            "usb3.0-irq",pstr_fpga);
    if(rc != 0)
    {
        dev_err(dev, "can not request irq!\n");
        goto out;
    }
    fpgaCtl_usb_enable(pstr_fpga);



out:
    return rc;
}
static int fpgaCtl_rstInit(struct fpgaCtl_dev *pstr_fpga, struct device *dev)
{
	struct resource *pstr_rstMem; /* IO mem resources */
    bool  b_rst;
    int rc = 0;
    struct platform_device *pstr_rst = NULL;
    /* find rst device*/
    struct device_node *pstr_rstNode = of_find_compatible_node(NULL, NULL,DEVICE_RESET);
    if(pstr_rstNode == NULL)
    {
        dev_err(dev, "can not find rst device node!\n");
    }
    pstr_rst = of_find_device_by_node(pstr_rstNode);
    pstr_rstMem = platform_get_resource(pstr_rst, IORESOURCE_MEM, 0);

	if (pstr_rstMem == NULL)
    {
		dev_err(dev, "invalid address\n");
		return -ENODEV;
	}
    b_rst = fpgaCtl_getIoOperate(&pstr_rst->dev, &pstr_fpga->str_rstPar, pstr_rstMem);
    if(b_rst == false)
    {
        rc = -EIO;
    }

    return rc;
}
static int fpgaCtl_audio_clk_init(struct fpgaCtl_dev *pstr_fpga, struct device *dev)
{
	struct resource *pstr_audio_clk_mem; /* IO mem resources */
    bool  b_audio_clk;
    int rc = 0;
    /* find rst device*/
    struct platform_device *pstr_audio_clk = NULL;
    struct device_node *pstr_audio_clk_node = of_find_compatible_node(NULL, NULL,DEVICE_AUDIO_CLK);
    if(pstr_audio_clk_node == NULL)
    {
        dev_err(dev, "can not find audio_clk device node!\n");
    }
    pstr_audio_clk = of_find_device_by_node(pstr_audio_clk_node);
    pstr_audio_clk_mem = platform_get_resource(pstr_audio_clk, IORESOURCE_MEM, 0);

	if (pstr_audio_clk_mem == NULL)
    {
		dev_err(dev, "invalid address\n");
		return -ENODEV;
	}
    b_audio_clk = fpgaCtl_getIoOperate(&pstr_audio_clk->dev, &pstr_fpga->par_audio_clk, pstr_audio_clk_mem);
    if(b_audio_clk == false)
    {
        rc = -EIO;
    }

    return rc;
}
static int fpgaCtl_adc_clk_init(struct fpgaCtl_dev *pstr_fpga, struct device *dev)
{
	struct resource *pstr_adc_clk_mem; /* IO mem resources */
    bool  b_adc_clk;
    int rc = 0;
    /* find rst device*/
    struct platform_device *pstr_adc_clk = NULL;
    struct device_node *pstr_adc_clk_node = of_find_compatible_node(NULL, NULL,DEVICE_ADC_CLK);
    if(pstr_adc_clk_node == NULL)
    {
        dev_err(dev, "can not find adc_clk device node!\n");
    }
    pstr_adc_clk = of_find_device_by_node(pstr_adc_clk_node);
    pstr_adc_clk_mem = platform_get_resource(pstr_adc_clk, IORESOURCE_MEM, 0);

	if (pstr_adc_clk_mem == NULL)
    {
		dev_err(dev, "invalid address\n");
		return -ENODEV;
	}
    b_adc_clk = fpgaCtl_getIoOperate(&pstr_adc_clk->dev, &pstr_fpga->par_adc_clk, pstr_adc_clk_mem);
    if(b_adc_clk == false)
    {
        rc = -EIO;
    }

    return rc;
}

/**
 * @brief char device operation
 */

static int fpgaCtl_open(struct inode *pstr_inode, struct file *pstr_file)
{
    int ret = 0;


    return ret;
}

static int fpgaCtl_release(struct inode *pstr_inode, struct file *pstr_file)
{
    int ret = 0;

    return ret;
}
static ssize_t fpgaCtl_read_impl(struct file *filep, char __user *buf, size_t count, loff_t *ppos)
{
    int ret;
    struct fpgaCtl_dev *pstr_fpga = container_of(filep->private_data, struct fpgaCtl_dev, str_miscDev);


    if(kfifo_to_user(&pstr_fpga->fifo_usb,buf,count,&count))
    {
        ret = -EFAULT;
        goto out;
    }
    ret = count;
out:
    return ret;
}
static ssize_t fpgaCtl_write_impl(struct file *pstr_file, const char __user *buf, size_t count, loff_t *ppos)
{
    ssize_t ret = 0;
    uint16_t send_cnt = 0;
    uint16_t i = 0;
    uint8_t wait_cnt = 20;
    struct fpgaCtl_dev *pstr_fpga = container_of(pstr_file->private_data, struct fpgaCtl_dev, str_miscDev);

    //prepare send data
    fpgaCtl_usb_write(pstr_fpga, REG_USB_2_PC_CTRL_STATUS_OFFSET, 1);
    //pr_info("prepare data , status = %d\n", fpgaCtl_usb_read(pstr_fpga, REG_USB_2_PC_READ_STATUS_OFFSET));
    //send count
    copy_from_user(pstr_fpga->usb_send_buf, buf, count);
    send_cnt = count / 4;

    fpgaCtl_usb_write(pstr_fpga, REG_USB_2_PC_NUMBER_OFFSET, send_cnt);
    //pr_info("set data number, status = %d\n", fpgaCtl_usb_read(pstr_fpga, REG_USB_2_PC_READ_STATUS_OFFSET));
    //writing
    for(i = 0; i < send_cnt; i++)
    {
        fpgaCtl_usb_write(pstr_fpga, REG_USB_2_PC_ADDR_OFFSET, i);
        udelay(10);
        fpgaCtl_usb_write(pstr_fpga, REG_USB_2_PC_DATA_OFFSET, pstr_fpga->usb_send_buf[i]);
        udelay(10);
        //pr_info("w:%d = %#x\n", i, pstr_fpga->usb_send_buf[i]);
    }
    //pr_info("write data completed, status = %d\n", fpgaCtl_usb_read(pstr_fpga, REG_USB_2_PC_READ_STATUS_OFFSET));
    //sending
    fpgaCtl_usb_write(pstr_fpga, REG_USB_2_PC_CTRL_STATUS_OFFSET, 2);
    //pr_info("send data command, status = %d\n", fpgaCtl_usb_read(pstr_fpga, REG_USB_2_PC_READ_STATUS_OFFSET));
    do
    {
        usleep_range(100, 150);
    }while((fpgaCtl_usb_read(pstr_fpga, REG_USB_2_PC_READ_STATUS_OFFSET) != 10) &&
            (--wait_cnt> 0));

    //pr_info("wait_cnt = %d\n", wait_cnt);
    if(wait_cnt == 0)
    {
        pr_err("send status abnormal = %d\n", fpgaCtl_usb_read(pstr_fpga, REG_USB_2_PC_READ_STATUS_OFFSET));
        pr_err("send fsm status abnormal = %d\n", fpgaCtl_usb_read(pstr_fpga, REG_USB_FSM_STATUS_OFFSET));
    }

    return ret;
}
static long fpgaCtl_ioctl_impl(struct file *pstr_file, unsigned int cmd, unsigned long arg)
{
    long ret = 0;
    uint32_t u32_readData = 0;
    uint32_t channel = 0;
    uint32_t data = 0;
    struct fpgaCtl_dev *pstr_fpga = container_of(pstr_file->private_data, struct fpgaCtl_dev, str_miscDev);
    DECLARE_WAITQUEUE(trigger_wait, current);

    pstr_fpga->str_cmd.en_class = (cmdClassEnum)cmd;


    add_wait_queue(&pstr_fpga->wait, &trigger_wait);

    if(copy_from_user(&pstr_fpga->str_cmd, (struct fpgaCtl_cmd *)arg, sizeof(struct fpgaCtl_cmd)) != 0)
    {
        pr_err("can not copy from user!\n");
        ret = -EINVAL;
    }
    switch(pstr_fpga->str_cmd.en_class)
    {
        case CMD_CLASS_MODU_STATUS:
        {
            if(pstr_fpga->str_cmd.en_dir == CMD_DIR_SET)
            {
            }
            else
            {
                u32_readData = fpgaCtl_config_read(pstr_fpga, REG_CONFIG_ALL_MODU_STATUS_OFFSET);
                pstr_fpga->str_cmd.u32_data = u32_readData;
                if(copy_to_user((struct fpgaCtl_cmd *)arg, &pstr_fpga->str_cmd,
                            sizeof(struct fpgaCtl_cmd)) != 0)
                {
                    pr_err("can not copy to user!\n");
                }
            }
        }break;
        case CMD_CLASS_UI_FIR:
        {
            ret = fpgaCtl_ui_fir_set(pstr_fpga, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_FFT:
        {
            if(pstr_fpga->str_cmd.en_dir == CMD_DIR_SET)
            {
                fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_FFT_PARAM_OFFSET,pstr_fpga->str_cmd.u32_data);
                fpgaCtl_fftValGet(pstr_file);
            }
            else
            {

            }
        }break;
        case CMD_CLASS_DET:
        {
            if(pstr_fpga->str_cmd.en_dir == CMD_DIR_SET)
            {
                fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_PEAK_FRAME_COUNT_OFFSET,pstr_fpga->str_cmd.u32_data);
                fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_PEAK_FFT_POINT_OFFSET,pstr_fpga->str_fft.u16_point);
                pstr_fpga->str_fft.acc_value = pstr_fpga->str_cmd.u32_data;

                fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_PEAK_STOP_OFFSET,CONFIG_ALL_PEAK_STOP_DISABLE);
            }
            else
            {

            }
        }break;
        case CMD_CLASS_WINDOW:
        {
            if(pstr_fpga->str_cmd.en_dir == CMD_DIR_GET)
            {
                fpgaCtl_windowRst(pstr_fpga);
            }
            else
            {
                fpgaCtl_windowAdd(pstr_fpga);
            }
        }break;
        case CMD_CLASS_RST:
        {
            if(pstr_fpga->str_cmd.en_dir == CMD_DIR_GET)
            {
                uint32_t u32_readData = 0;
                u32_readData = fpgaCtl_reset_read(pstr_fpga);
                pstr_fpga->str_cmd.u32_data = u32_readData;
                if(copy_to_user((struct fpgaCtl_cmd *)arg, &pstr_fpga->str_cmd,
                            sizeof(struct fpgaCtl_cmd)) != 0)
                {
                    pr_err("can not copy to user!\n");
                }
            }
            else
            {
            	// pr_info("reset = %#x\n", pstr_fpga->str_cmd.u32_data);
            	pstr_fpga->rst_val = pstr_fpga->str_cmd.u32_data;
                fpgaCtl_reset_write(pstr_fpga, pstr_fpga->str_cmd.u32_data);
            }
        }break;
        case CMD_CLASS_DDS:
        {
            if(pstr_fpga->str_cmd.en_dir == CMD_DIR_SET)
            {
                fpgaCtl_change_dds_freq(pstr_fpga, pstr_fpga->str_cmd.u32_data, false);
            }
            else
            {

            }
        }break;
        case CMD_CLASS_DDS_DEMODU:
        {
            fpgaCtl_change_dds_freq(pstr_fpga, pstr_fpga->str_cmd.u32_data, true);
        }break;
        case CMD_CLASS_CS:
        {
            fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_LCD_CS_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_SCK:
        {
            fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_LCD_SCK_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_SDO:
        {
            fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_LCD_SDO_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_PORT:
        {
            fpgaCtl_subreg_write(pstr_fpga, pstr_fpga->str_cmd.u32_data >> 16,
                    pstr_fpga->str_cmd.u32_data & 0xffff);
        }break;
        case CMD_CLASS_USB:
        {
            if(pstr_fpga->str_cmd.en_dir == CMD_DIR_GET)
            {
                uint32_t status = fpgaCtl_usb_read(pstr_fpga, pstr_fpga->str_cmd.u32_data);
                pstr_fpga->str_cmd.u32_data = status;
                if(copy_to_user((struct fpgaCtl_cmd *)arg, &pstr_fpga->str_cmd,
                            sizeof(struct fpgaCtl_cmd)) != 0)
                {
                    pr_err("can not copy to user!\n");
                }
            }
            else
            {
            }
        }break;
        case CMD_CLASS_IRQ_FLAG_CLEAR:
        {
            fpgaCtl_usb_irq_flag_clear(pstr_fpga);
        }break;
        case CMD_CLASS_ADC_TEST_NUM:
        {
            fpgaCtl_subreg_write(pstr_fpga, SUB_REG_MODU_BUFF_NUM_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_ADC_TEST_SEND_INDEX:
        {
            fpgaCtl_subreg_write(pstr_fpga, SUB_REG_MODU_BUFF_ADDR_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_ADC_TEST_SEND_DATA:
        {
            fpgaCtl_subreg_write(pstr_fpga, SUB_REG_MODU_BUFF_DATA_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_ADC_TEST_SEND_CTRL:
        {
            fpgaCtl_subreg_write(pstr_fpga, SUB_REG_MODU_BUFF_STATUS_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_ADC_TEST_RST_CTRL:
        {
            fpgaCtl_subreg_write(pstr_fpga, SUB_REG_ADC_CAL_RESET_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_ADC_TEST_READ_CTRL:
        {
            fpgaCtl_subreg_write(pstr_fpga, SUB_REG_ADC_CAL_STATUS_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_ADC_TEST_READ_STATUS:
        {
            if(pstr_fpga->str_cmd.en_dir == CMD_DIR_GET)
            {
                uint32_t u32_readData = 0;
                u32_readData = fpgaCtl_config_read(pstr_fpga, REG_CONFIG_ALL_ADC_CAL_STATUS_OFFSET);
                pstr_fpga->str_cmd.u32_data = u32_readData;
                if(copy_to_user((struct fpgaCtl_cmd *)arg, &pstr_fpga->str_cmd,
                            sizeof(struct fpgaCtl_cmd)) != 0)
                {
                    pr_err("can not copy to user!\n");
                }
            }
            else
            {
            }
        }break;
        case CMD_CLASS_DDS_IS_DOUBLE:
        {
            //pr_info("dds is double : %d\n", pstr_fpga->str_cmd.u32_data);
            fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_DDS_IS_DOUBLE,
                    pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_ADC_TEST_READ_INDEX:
        {
            fpgaCtl_subreg_write(pstr_fpga, SUB_REG_ADC_CAL_BUFF_ADDR_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_ADC_CLK_CFG:
        {
            fpgaCtl_clock_config(pstr_fpga);
        }break;
        case CMD_CLASS_RX_CHANNEL_SELECT:
        {
            pstr_fpga->rx_current_chan = pstr_fpga->str_cmd.u32_data;
            fpgaCtl_config_write(pstr_fpga,REG_CONFIG_ALL_RX_ADC_CHANNEL_OFFSET, pstr_fpga->str_cmd.u32_data);
            fpgaCtl_subreg_write(pstr_fpga, SUB_REG_TX_ENABLE_OFFSET, SUB_TX_DISABLE);
        }break;
        case CMD_CLASS_TX_CHANNEL_SELECT:
        {
            channel = pstr_fpga->str_cmd.u32_data ?
                SUB_ADC_TX_CHANNEL_2 : SUB_ADC_TX_CHANNEL_1;
            fpgaCtl_config_write(pstr_fpga,SUB_REG_FPGA_TX_CHANNEL_OFFSET, channel);
        }break;
        case CMD_CLASS_TX_SOURCE_SELECT:
        {
            fpgaCtl_subreg_write(pstr_fpga, SUB_REG_TX_ENABLE_OFFSET, SUB_TX_ENABLE);
            fpgaCtl_subreg_write(pstr_fpga, SUB_REG_DAC_DATA_SOURCE_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_RX_SOURCE_SELECT:
        {
            fpgaCtl_usb_source(pstr_fpga, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_DET_TYPE:
        {
            fpgaCtl_detector_type(pstr_fpga, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_DEMODU_FIR:
        {
            ret = fpgaCtl_demodulate_fir_set(pstr_fpga, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_DEMODU_CHAN:
        {
            fpgaCtl_demodulate_channel_select(pstr_fpga, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_FIX_CHANGE_AMP:
        {
            fpgaCtl_fix_change_amp(pstr_fpga, pstr_fpga->str_cmd.u32_data, pstr_fpga->str_cmd.u32_data >> 8,
                                              pstr_fpga->str_cmd.u32_data >> 16);
        }break;
        case CMD_CLASS_FFT_TRIGGER:
        {
        	data = pstr_fpga->str_cmd.u32_data ? CONFIG_ALL_PEAK_STOP_DISABLE : CONFIG_ALL_PEAK_STOP_ENABLE;
        	fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_PEAK_STOP_OFFSET,data);
        	if(pstr_fpga->str_cmd.u32_data == false)
        	{
                fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_PEAK_FRAME_COUNT_OFFSET,pstr_fpga->str_fft.acc_value);
                fpgaCtl_config_write(pstr_fpga, REG_CONFIG_ALL_PEAK_FFT_POINT_OFFSET,pstr_fpga->str_fft.u16_point);
        	}
        }break;
        case CMD_CLASS_TX_DDS_FREQ:
        {
        	fpgaCtl_subreg_write(pstr_fpga, SUB_REG_DAC_DDS_FREQ_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_RX_AUDIO_RECORD_CHAN:
        {
        	fpgaCtl_audio_rx_channel_select(pstr_fpga);
        	fpgaCtl_subreg_write(pstr_fpga, SUB_REG_RECORD_CHANNEL_OFFSET, pstr_fpga->str_cmd.u32_data);
        }break;
        case CMD_CLASS_INTERFEROMETER_PKG_LEV:
        {
        	fpgaCtl_interferometer_trigger_lev(pstr_fpga);
        }break;
        case CMD_CLASS_INTERFEROMETER_PKG_FRAME:
        {
            fpgaCtl_interferometer_pkg_len(pstr_fpga);
        }break;
        case CMD_CLASS_INTERFEROMETER_PKG_MODE:
        {
        	fpgaCtl_interferometer_pkg_mode(pstr_fpga);
        	fpgaCtl_subreg_write(pstr_fpga, SUB_REG_DMA_IN_CHAN_OFFSET, SUB_DMA_IN_CHAN_INTERFEROMETER);
        }break;
        case CMD_CLASS_INTERFEROMETER_PKG_REF:
        {
        	fpgaCtl_interferometer_pkg_ref(pstr_fpga);
        }break;
        case CMD_CLASS_DNA_GET:
        {
        	pstr_fpga->str_cmd.u32_data = fpgaCtl_dna_get(pstr_fpga);
            if(copy_to_user((struct fpgaCtl_cmd *)arg, &pstr_fpga->str_cmd,
                        sizeof(struct fpgaCtl_cmd)) != 0)
            {
                pr_err("can not copy to user!\n");
            }
        }break;
        case CMD_CLASS_INTERFEROMETER_PKG_TRIGGER:
        {
			if(pstr_fpga->is_trigger == false)
			{
				fpgaCtl_interferometer_trigger_str(pstr_fpga);
		        if(pstr_file->f_flags & O_NONBLOCK)
                {
                    ret = -EAGAIN;
                    goto quick_out;
                }
                #if BLOCK_FOREVER
                __set_current_state(TASK_INTERRUPTIBLE);
                schedule();
                // disable_irq(pstr_fpga->irq_frame_trigger);
                if(signal_pending(current))
                {
                    ret = -ERESTARTSYS;
                    goto quick_out;
                }
				ret = 0;
                #else
                ret = wait_event_interruptible_timeout(pstr_fpga->wait,
                        pstr_fpga->is_trigger, pstr_fpga->wait_time);
                if(ret == 1)
                {
                    pr_info("timeout and true!\n");
                }
                else if(ret == 0)
                {
                    pr_info("timeout and false~~~~~\n");
                    goto quick_out;
                }
                else if(ret == -ERESTARTSYS)
                {
                    pr_info("interrupted by a signal\n");
                    goto quick_out;
                }
                else
                {
                    // pr_info("succedded!\n");
                    ret = 0;
                }
                #endif
			}
        	pstr_fpga->str_cmd.u32_data = pstr_fpga->is_trigger;
        	pstr_fpga->is_trigger = false;
            if(copy_to_user((struct fpgaCtl_cmd *)arg, &pstr_fpga->str_cmd,
            sizeof(struct fpgaCtl_cmd)) != 0)
            {
                pr_err("can not copy to user!\n");
            }
        }break;
        default:
        {
            ret = -EINVAL;
        }
    }

quick_out:
    remove_wait_queue(&pstr_fpga->wait, &trigger_wait);
    set_current_state(TASK_RUNNING);
    return ret;
}

static int fpga_ctl_enter(struct fpgaCtl_dev *fpga)
{
    if (!mutex_trylock(&fpga->access_lock))
        return -EBUSY;
    if (fpga->irqs_paused) {
        mutex_unlock(&fpga->access_lock);
        return -EBUSY;
    }
    return 0;
}
static ssize_t fpgaCtl_read(struct file *file, char __user *buf, size_t count, loff_t *pos)
{
    struct fpgaCtl_dev *fpga = container_of(file->private_data,
                                             struct fpgaCtl_dev, str_miscDev);
    ssize_t ret = fpga_ctl_enter(fpga);

    if (ret)
        return ret;
    ret = fpgaCtl_read_impl(file, buf, count, pos);
    mutex_unlock(&fpga->access_lock);
    return ret;
}

static ssize_t fpgaCtl_write(struct file *file, const char __user *buf, size_t count, loff_t *pos)
{
    struct fpgaCtl_dev *fpga = container_of(file->private_data,
                                             struct fpgaCtl_dev, str_miscDev);
    ssize_t ret = fpga_ctl_enter(fpga);

    if (ret)
        return ret;
    ret = fpgaCtl_write_impl(file, buf, count, pos);
    mutex_unlock(&fpga->access_lock);
    return ret;
}

static long fpgaCtl_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    struct fpgaCtl_dev *fpga = container_of(file->private_data,
                                             struct fpgaCtl_dev, str_miscDev);
    long ret = fpga_ctl_enter(fpga);

    if (ret)
        return ret;
    ret = fpgaCtl_ioctl_impl(file, cmd, arg);
    mutex_unlock(&fpga->access_lock);
    return ret;
}

static const struct file_operations fpgaCtl_fops =
{
    .owner = THIS_MODULE,
    .read = fpgaCtl_read,
    .write = fpgaCtl_write,
    .unlocked_ioctl = fpgaCtl_ioctl,
    .open = fpgaCtl_open,
    .release = fpgaCtl_release,
};

static void fpgaCtl_spi_cs(struct fpgaCtl_dev *fpga, uint8_t u8_val)
{
    fpgaCtl_config_write(fpga, REG_CONFIG_ALL_LCD_CS_OFFSET, u8_val);
}
static void fpgaCtl_spi_sck(struct fpgaCtl_dev *fpga, uint8_t u8_val)
{
    fpgaCtl_config_write(fpga, REG_CONFIG_ALL_LCD_SCK_OFFSET, u8_val);
}
static void fpgaCtl_spi_sdo(struct fpgaCtl_dev *fpga, uint8_t u8_val)
{
    fpgaCtl_config_write(fpga, REG_CONFIG_ALL_LCD_SDO_OFFSET, u8_val);
}
static void fpgaCtl_lcd_byte(struct fpgaCtl_dev *fpga, uint8_t u8_byte)
{
	uint8_t i = 0;
    for(; i < 8; i++)
    {
        fpgaCtl_spi_sck(fpga, 0);
        usleep_range(10, 11);
        if(u8_byte & 0x80)
        {
            fpgaCtl_spi_sdo(fpga, 1);
        }
        else
        {
            fpgaCtl_spi_sdo(fpga, 0);
        }
        usleep_range(10, 11);
        fpgaCtl_spi_sck(fpga, 1);
        usleep_range(10, 11);
        u8_byte <<= 1;
    }
    fpgaCtl_spi_sck(fpga, 0);
    usleep_range(10, 11);
}
static void fpgaCtl_lcd_cmd(struct fpgaCtl_dev *fpga, uint8_t u8_cmd)
{
    fpgaCtl_spi_cs(fpga, 0);
    usleep_range(100, 102);
    fpgaCtl_spi_sck(fpga, 0);
    usleep_range(10, 12);
    fpgaCtl_spi_sdo(fpga, 0);
    usleep_range(5, 6);
    fpgaCtl_spi_sck(fpga, 1);
    usleep_range(10, 12);
    fpgaCtl_lcd_byte(fpga, u8_cmd);
    usleep_range(100, 102);
    fpgaCtl_spi_cs(fpga, 1);
    usleep_range(100, 105);
}
static void fpgaCtl_lcd_data(struct fpgaCtl_dev *fpga, uint8_t u8_data)
{
    fpgaCtl_spi_cs(fpga, 0);
    usleep_range(100, 103);
    fpgaCtl_spi_sck(fpga, 0);
    usleep_range(10, 12);
    fpgaCtl_spi_sdo(fpga, 1);
    usleep_range(5, 7);
    fpgaCtl_spi_sck(fpga, 1);
    usleep_range(10, 12);
    fpgaCtl_lcd_byte(fpga, u8_data);
    usleep_range(100, 103);
    fpgaCtl_spi_cs(fpga, 1);
    usleep_range(100, 104);
}
static void fpgaCtl_lcd_write(struct fpgaCtl_dev *fpga, uint8_t u8_cmd, uint8_t u8_data)
{
    fpgaCtl_lcd_cmd(fpga, u8_cmd);
    fpgaCtl_lcd_data(fpga, u8_data);
}
static void fpgaCtl_rst_lcd(struct fpgaCtl_dev *fpga)
{
	fpgaCtl_reset_write(fpga, ~FPGA_RESET_LCD);
    usleep_range(1000, 1200);
    fpgaCtl_reset_write(fpga, FPGA_RESET_DISABLE);
    usleep_range(1000, 1200);
}
static void fpgaCtl_lcd_initialize(struct fpgaCtl_dev *fpga)
{
    fpgaCtl_spi_cs(fpga, 1);
    usleep_range(100, 105);
    fpgaCtl_spi_cs(fpga, 0);
    fpgaCtl_rst_lcd(fpga);


    fpgaCtl_lcd_cmd(fpga, 0x29);
    fpgaCtl_lcd_cmd(fpga, 0x11);
    msleep(120);
    fpgaCtl_lcd_write(fpga, 0x36, 0x00);
    fpgaCtl_lcd_write(fpga, 0x3a, 0x70);
    fpgaCtl_lcd_write(fpga, 0xb0, 0x00);
    fpgaCtl_lcd_write(fpga, 0xb8, 0x00);
    fpgaCtl_lcd_write(fpga, 0xb9, 0x01);
    fpgaCtl_lcd_data(fpga, 0x7f);
    fpgaCtl_lcd_write(fpga, 0xb0, 0x03);
}
void fpgaCtl_lcd_init(void)
{
	if (fpga_lcd)
    fpgaCtl_lcd_initialize(fpga_lcd);
}
EXPORT_SYMBOL_GPL(fpgaCtl_lcd_init);
/**
 *  @brief probe and release
 */
static int fpgaCtl_probe(struct platform_device *pdev)
{
    struct fpgaCtl_dev   *pstr_fpga;
	struct device *dev = &pdev->dev;
	int rc = 0;

	dev_info(dev, "%s\n", __func__);
	pstr_fpga = (struct fpgaCtl_dev *) devm_kzalloc(dev, sizeof(struct fpgaCtl_dev), GFP_KERNEL);
    if (pstr_fpga == NULL)
    {
		dev_err(dev, "Can not allocate fpgaCtl device\n");
		return -ENOMEM;
	}
    mutex_init(&pstr_fpga->irq_gate_lock);
    mutex_init(&pstr_fpga->access_lock);
    INIT_KFIFO(pstr_fpga->fifo_usb);
    if(fpgaCtl_controllerInit(pdev, pstr_fpga, dev) !=0)
    {
        dev_err(dev, "controller initialization failed!\n");
        rc = -EIO;
        goto error1;
    }
    if(fpgaCtl_windowInit(pstr_fpga, dev) !=0)
    {
        dev_err(dev, "window initialization failed!\n");
        rc = -EIO;
        goto error1;
    }
    if(fpgaCtl_rstInit(pstr_fpga, dev) !=0)
    {
        dev_err(dev, "rst initialization failed!\n");
        rc = -EIO;
        goto error1;
    }
    if(fpgaCtl_usbInit(pstr_fpga, dev) != 0)
    {
        dev_err(dev, "usb initialize failed!\n");
        rc = -EIO;
        goto error1;
    }
    if(fpgaCtl_audio_clk_init(pstr_fpga, dev) != 0)
    {
        dev_err(dev, "audio clock initialize failed!\n");
        rc = -EIO;
        goto error1;
    }
    if(fpgaCtl_adc_clk_init(pstr_fpga, dev) != 0)
    {
        dev_err(dev, "adc clock initialize failed!\n");
        rc = -EIO;
        goto error1;
    }

    pstr_fpga->str_miscDev.minor = MISC_DYNAMIC_MINOR;
    pstr_fpga->str_miscDev.name = DRIVER_NAME;
    pstr_fpga->str_miscDev.fops = &fpgaCtl_fops;
    platform_set_drvdata(pdev, pstr_fpga);

    //! 申请注册一个杂散设备
    rc = misc_register(&pstr_fpga->str_miscDev);
    if(rc < 0)
    {
        goto error1;
    }

    fpgaCtl_initialize(pstr_fpga);
    kc_clock_probe(pstr_fpga);

    rc = fpgaCtl_frame_irq_enable(pstr_fpga, dev);
    if (rc) {
        misc_deregister(&pstr_fpga->str_miscDev);
        platform_set_drvdata(pdev, NULL);
        goto error1;
    }

    rc = device_create_file(dev, &dev_attr_usb_status);
    if (rc) {
        misc_deregister(&pstr_fpga->str_miscDev);
        platform_set_drvdata(pdev, NULL);
        goto error1;
    }
    rc = device_create_file(dev, &dev_attr_irqs_paused);
    if (rc) {
        device_remove_file(dev, &dev_attr_usb_status);
        misc_deregister(&pstr_fpga->str_miscDev);
        platform_set_drvdata(pdev, NULL);
        goto error1;
    }
    fpga_lcd = pstr_fpga;
    // fpgaCtl_lcd_init(pstr_fpga);
	return 0;
error1:
    kc_clock_forget(pstr_fpga);
	return rc;
}

static int fpgaCtl_remove(struct platform_device *pdev)
{
	struct fpgaCtl_dev *pstr_fpga = platform_get_drvdata(pdev);

    device_remove_file(&pdev->dev, &dev_attr_irqs_paused);
    device_remove_file(&pdev->dev, &dev_attr_usb_status);
    devm_free_irq(&pdev->dev, pstr_fpga->i32_usbIrq, pstr_fpga);
    // devm_free_irq(&pdev->dev, pstr_fpga->irq_frame_rst, pstr_fpga);
    devm_free_irq(&pdev->dev, pstr_fpga->irq_frame_trigger, pstr_fpga);
    kc_clock_forget(pstr_fpga);
    if (fpga_lcd == pstr_fpga)
        fpga_lcd = NULL;
    platform_set_drvdata(pdev, NULL);
    misc_deregister(&pstr_fpga->str_miscDev);
	return 0;
}

#ifdef CONFIG_OF
static struct of_device_id fpgaCtl_of_match[] = {
	{ .compatible = DEVICE_CTRL, },
	{ /* end of list */ },
};
MODULE_DEVICE_TABLE(of, fpgaCtl_of_match);
#else
# define fpgaCtl_of_match
#endif


static struct platform_driver fpgaCtl_driver = {
	.driver = {
		.name = DRIVER_NAME,
		.owner = THIS_MODULE,
		.of_match_table	= fpgaCtl_of_match,
	},
	.probe		= fpgaCtl_probe,
	.remove		= fpgaCtl_remove,
};

static int __init fpgaCtl_init(void)
{
	return platform_driver_register(&fpgaCtl_driver);
}


static void __exit fpgaCtl_exit(void)
{
	platform_driver_unregister(&fpgaCtl_driver);
}

//module_init(fpgaCtl_init);
fs_initcall_sync(fpgaCtl_init);
module_exit(fpgaCtl_exit);
