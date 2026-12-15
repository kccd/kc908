#define __USE_MISC
#include "./rfBoard.h"
#include "../sysCfg.h"
#include "./fpgaCtl.h"
#include "./axiDma.h"
#include "../cal/cal.h"
#include "../usb3_0/usb3_0.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <linux/types.h>
#include <linux/spi/spidev.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <semaphore.h>
#include <iio.h>
#include <stdio.h>
#include <assert.h>
#include "../config/config.h"
#include "../engine/engine.h"

#include "../debug.h"
DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);
#define ADC_LOCK_TIME_DBG 0
#define ADC_LOOPBACK_TEST 0
#define EXT_AMP_AUTO      1

#define SPI_SEND_DEBUG          0
#define SPI_SPEED               (15000000)
#define SPI_MODE                (SPI_MODE_1)

#define RFIC_MODE_RX            0X01
#define RFIC_MODE_TX            0X02

#define RF_DEFAULT_FREQ_LO      (2500025ULL * KHZ)
#define RF_DEFAULT_TX_LO        (3600ULL * MHZ)
#define RF_DEFAULT_AN_FILTER    (56ULL * MHZ)
#define TX_F_1  (2350000000)
#define TX_F_2  (2450000000)

#define RF_FE_ATT_MAXIMUM       (30)
#define ADC_RX_GAIN_MAXIMUM     (50)

struct rfBoardFuncStr rfBoard;

#define ADC_TX_MINIMUM          (89.75f)
#define ADC_DEFAULT_IF          (2650UL * MHZ)
#define ADC_DEFAULT_IF_L6G      (3650UL * MHZ)
#define ADC_DEFAULT_IF_4G       (ADC_DEFAULT_IF + 10UL * MHZ)

#define ADC_FIR_BUF_SIZE	8192
#define USE_ADC_DIG_FIR     1

#define AD9361_CMD_MAGIC 'a'

#define AD9361_LO_SER        (0x00)
#define AD9361_CMD_LO        _IOW(AD9361_CMD_MAGIC, AD9361_LO_SER, unsigned int)

#define AD9361_GAIN_RX_SER      (0x01)
#define AD9361_CMD_GAIN_RX      _IOW(AD9361_CMD_MAGIC, AD9361_GAIN_RX_SER, unsigned int)

struct ad9361_cmd
{
    uint8_t  channel;
    int64_t  val;
};

static const int16_t fir_128_4[] = {
	-15,-27,-23,-6,17,33,31,9,-23,-47,-45,-13,34,69,67,21,-49,-102,-99,-32,69,146,143,48,-96,-204,-200,-69,129,278,275,97,-170,
	-372,-371,-135,222,494,497,187,-288,-654,-665,-258,376,875,902,363,-500,-1201,-1265,-530,699,1748,1906,845,-1089,-2922,-3424,
	-1697,2326,7714,12821,15921,15921,12821,7714,2326,-1697,-3424,-2922,-1089,845,1906,1748,699,-530,-1265,-1201,-500,363,902,875,
	376,-258,-665,-654,-288,187,497,494,222,-135,-371,-372,-170,97,275,278,129,-69,-200,-204,-96,48,143,146,69,-32,-99,-102,-49,21,
	67,69,34,-13,-45,-47,-23,9,31,33,17,-6,-23,-27,-15};

static const int16_t fir_128_2[] = {
	-0,0,1,-0,-2,0,3,-0,-5,0,8,-0,-11,0,17,-0,-24,0,33,-0,-45,0,61,-0,-80,0,104,-0,-134,0,169,-0,
	-213,0,264,-0,-327,0,401,-0,-489,0,595,-0,-724,0,880,-0,-1075,0,1323,-0,-1652,0,2114,-0,-2819,0,4056,-0,-6883,0,20837,32767,
	20837,0,-6883,-0,4056,0,-2819,-0,2114,0,-1652,-0,1323,0,-1075,-0,880,0,-724,-0,595,0,-489,-0,401,0,-327,-0,264,0,-213,-0,
	169,0,-134,-0,104,0,-80,-0,61,0,-45,-0,33,0,-24,-0,17,0,-11,-0,8,0,-5,-0,3,0,-2,-0,1,0,-0, 0 };

static const int16_t fir_96_2[] = {
	-4,0,8,-0,-14,0,23,-0,-36,0,52,-0,-75,0,104,-0,-140,0,186,-0,-243,0,314,-0,-400,0,505,-0,-634,0,793,-0,
	-993,0,1247,-0,-1585,0,2056,-0,-2773,0,4022,-0,-6862,0,20830,32767,20830,0,-6862,-0,4022,0,-2773,-0,2056,0,-1585,-0,1247,0,-993,-0,
	793,0,-634,-0,505,0,-400,-0,314,0,-243,-0,186,0,-140,-0,104,0,-75,-0,52,0,-36,-0,23,0,-14,-0,8,0,-4,0};

 static const int16_t fir_64_2[] = {
	-58,0,83,-0,-127,0,185,-0,-262,0,361,-0,-488,0,648,-0,-853,0,1117,-0,-1466,0,1954,-0,-2689,0,3960,-0,-6825,0,20818,32767,
	20818,0,-6825,-0,3960,0,-2689,-0,1954,0,-1466,-0,1117,0,-853,-0,648,0,-488,-0,361,0,-262,-0,185,0,-127,-0,83,0,-58,0};

static fe_sweep_t sweep_rx;
static fe_sweep_t sweep_tx;
typedef struct 
{
    bool        is_rx;
    int64_t     step;
    uint16_t    point;
    bool        is_running;
    bool        has_started;
    pthread_t   handle;
    bool        has_locked;
    sem_t       next_point;
    uint16_t    cur_point;
    bool        is_changing;
    sweep_freq_t   current_freq;
    uint16_t    loop_cnt;
}sweep_ctl;

static sweep_ctl sweep_rx_ctl;
static sweep_ctl sweep_tx_ctl;

static struct 
{
    int                 rfic_fd;
    int                 adc_fd;
    float               temp;
    float               rssi;
    pthread_mutex_t     mutex_fe;
    uint8_t             crc_len;
    uint8_t             spi_recv_buf[100];
    fe_port_t           *p1;
    fe_port_t           *p2;
    protocol_t          *protocol;

    struct iio_device   *adc_dev;
    bool                dig_fir_en;
    char                str_buf[100]; 
    uint32_t            adc_current_rate;
    float               adc_tx_p1_gain;  
    float               adc_tx_p2_gain; 
    float               adc_rx_p1_gain; 
    float               adc_rx_p2_gain;
    uint32_t            adc_freq_shift; 

    float               board_rx_p1_gain;
    float               board_rx_p2_gain;
    float               board_tx_p1_gain;
    float               board_tx_p2_gain;
    pthread_mutex_t     mutex_data;
    pthread_mutex_t     mtx_samp_rate;    
    uint64_t            adc_rx_freq;
    uint32_t            lf_div;
    bool                is_rx_low_lo;
    bool                rx_hold_low_lo;
    bool                is_tx_low_lo;
    bool                tx_hold_low_lo;
    char                fir_buf[ADC_FIR_BUF_SIZE];
    rb_ver_t            version;
    char                adc_reg[100];
    struct ad9361_cmd   adc_cmd;

    uint64_t            rf_id;

    bool                is_update;
    int8_t              rx_amp1_status;
    int8_t              rx_amp2_status;
    int8_t              rx_request_gain;

    real_gain_tb        cur_tb;
    real_gain_tb        full_auto_gain_tb;

    input_limit_t       limit;
    bool                is_limit_hfree;
    bool                is_limit_lfree;
    pthread_mutex_t     mtx_rx_str;  

    bool                normal;
    bool                rx_bw_reset;
    bool                is_mcu_normal;
    bool                is_rf_temp_normal;
    bool                is_mix;
    bool                is_adc_sleep;
    bool                fft_dds_reverse;
    bool                iq_reverse;
    bool                adc_channel_reverse;
    bool                fe_lo_double_tmp;
}rf_fe_ctl;

/*
* RF IC control
*/
#define  dwPolynomial  (0X4C11DB7)
static uint32_t cal_crc(uint32_t *ptr, int len)
{
    uint32_t    xbit;
    uint32_t    data;
    uint32_t    CRC = 0xFFFFFFFF;    // init
    int bits=0;
    while (len--)
    {
        xbit = 1 << 31;
        data = *ptr++;
        for (bits = 0; bits < 32; bits++)
        {
            if (CRC & 0x80000000)
            {
                CRC <<= 1;
                CRC ^= dwPolynomial;
            }
            else
            {
                CRC <<= 1;
            }
            if (data & xbit)
            {
                CRC ^= dwPolynomial;
            }
            xbit >>= 1;
        }
    }
    return CRC;
}
static void transfer (const uint8_t *tx, const uint8_t *rx, size_t len)
{
    int ret = 0;
#if __SIZEOF_POINTER__ == 4
    struct spi_ioc_transfer tr =
    {
        .tx_buf = (unsigned long)tx,
        .rx_buf = (unsigned long)rx,
        .len = len,
        .delay_usecs = 0,
        .speed_hz = SPI_SPEED,
        .bits_per_word = 8,
    };

#if SPI_SEND_DEBUG
    // printf("send spi data:\n");
    // for(uint8_t i = 0; i < len; i++)
    // {
    //     printf("%0X,", tx[i]);
    // }
    // printf("\n\n");
#endif

    if(SPI_MODE & SPI_TX_QUAD)
    {
        tr.tx_nbits = 4;
    }
    else if(SPI_MODE & SPI_TX_DUAL)
    {
        tr.tx_nbits = 2;
    }

    if(SPI_MODE & SPI_RX_QUAD)
    {
        tr.rx_nbits = 4;
    }
    else if(SPI_MODE & SPI_RX_DUAL)
    {
        tr.rx_nbits = 2;
    }
    if(!(SPI_MODE & SPI_LOOP))
    {
        if(SPI_MODE & (SPI_TX_QUAD | SPI_TX_DUAL))
        {
            tr.rx_nbits = 0;
        }
        else if(SPI_MODE & (SPI_RX_QUAD | SPI_RX_DUAL))
        {
            tr.tx_nbits = 0;
        }
    }

    ret = ioctl(rf_fe_ctl.rfic_fd, SPI_IOC_MESSAGE(1), &tr);
#endif    
    if(ret < 1)
    {
        ERR("can't send spi message! error : %s\r\n",errorGet(errno));
    }
}
static void rf_write(uint8_t *buf, uint32_t number)
{
    usleep(1000);
    transfer(buf, NULL, number);
}

static uint8_t rf_read(void)
{
    uint8_t write = 0xff;
    uint8_t read_data = 0;

    transfer(&write, &read_data, 1);

    return read_data;
}
static void rfBoard_fe_mtx(bool is_lock)
{
    if(is_lock)
    {
        mutex_get(&rf_fe_ctl.mutex_fe);        
    }
    else
    {
        if(pthread_mutex_unlock(&rf_fe_ctl.mutex_fe) != 0)
        {
            perror("unlock mutex failed!");
            ASSERT(0);
        }        
    }
}
static bool rfBoard_adc_tx_power(bool is_poweroff);
static protocol_t * rfBoard_combine_transfer(void)
{
    static protocol_t combine;

    memset(&combine, 0, sizeof(protocol_t));

    combine.ctl_mode = sweep_rx.protocol.ctl_mode;
    combine.chan_gain = sweep_rx.protocol.chan_gain;
    combine.is_ex_source = sweep_rx.protocol.is_ex_source;   
    combine.xtal =  sweep_rx.protocol.xtal;
    combine.tail = sweep_rx.protocol.tail;

    rfBoard_fe_mtx(true);
    if(sweep_rx.protocol.is_port1 || sweep_tx.protocol.is_port1)
    {
        combine.is_port1 = true;

        if(sweep_rx.protocol.is_port1)
        {
            combine.p1_mode = sweep_rx.protocol.p1_mode;
            combine.p1_att = sweep_rx.protocol.p1_att;
            combine.p1_multiple = sweep_rx.protocol.p1_multiple;
            combine.p1_rf = sweep_rx.protocol.p1_rf;
            combine.p1_lo = sweep_rx.protocol.p1_lo;
            combine.p1_lo_lev = sweep_rx.protocol.p1_lo_lev;
        }
        else
        {
            combine.p1_mode = sweep_tx.protocol.p1_mode;
            combine.p1_att = sweep_tx.protocol.p1_att;
            combine.p1_rf = sweep_tx.protocol.p1_rf;
        }
        
    }
    if(sweep_rx.protocol.is_port2 || sweep_tx.protocol.is_port2)
    {
        combine.is_port2 = true;
        if(sweep_rx.protocol.is_port2)
        {
            combine.p2_mode = sweep_rx.protocol.p2_mode;
            combine.p2_att = sweep_rx.protocol.p2_att;
            combine.p2_multiple = sweep_rx.protocol.p2_multiple;
            combine.p2_rx_rf = sweep_rx.protocol.p2_rx_rf;
            combine.p2_rx_lo = sweep_rx.protocol.p2_rx_lo;
            combine.p2_lo_lev = sweep_rx.protocol.p2_lo_lev;
        }
        else
        {
            combine.p2_mode = sweep_tx.protocol.p2_mode;
            combine.p2_att = sweep_tx.protocol.p2_att;
            combine.p2_multiple = sweep_tx.protocol.p2_multiple;
            combine.p2_tx_rf = sweep_tx.protocol.p2_tx_rf;
            combine.p2_rx_lo = sweep_tx.protocol.p2_rx_lo;
            combine.p2_tx_lo = sweep_tx.protocol.p2_tx_lo;
            combine.p2_lo_lev = sweep_tx.protocol.p2_lo_lev;
            combine.tx_lo_lev = sweep_tx.protocol.tx_lo_lev;
        }
    }
    // p2_rx_rf should be set
    if (rf_fe_ctl.version.hw >= RB_VER_43G) {
        combine.p2_rx_rf = sweep_rx.protocol.p2_rx_rf;
        combine.tx_lo_lev = sweep_tx.protocol.tx_lo_lev;
    }
    rfBoard_fe_mtx(false);

    if((sweep_rx.protocol.is_port1 || sweep_rx.protocol.is_port2) &&
    (!sweep_tx.protocol.is_port1) && (!sweep_tx.protocol.is_port2))
    {
        rfBoard_adc_tx_power(true);
    }

    return &combine;
}
static void rfBoard_print_protocol(protocol_t *protocol);
static void rfBoard_transfer(protocol_t *protocol)
{ 
    protocol_t *combine = rfBoard_combine_transfer();
#if SPI_SEND_DEBUG        
        rfBoard_print_protocol(combine);
#endif     

    rfBoard_fe_mtx(true);
    combine->crc = cal_crc((uint32_t *)combine, sizeof(protocol_t) / 4 - 1);
#if SPI_SEND_DEBUG
    // uint8_t *send_buf = combine;
    // printf("send:\n");
    // for(uint8_t i = 0; i < sizeof(protocol_t); i++)
    // {
    //     printf("%2x,",send_buf[i]);
    // }
    // printf("\n");
#endif
    transfer((const uint8_t *)combine,(const uint8_t *)rf_fe_ctl.spi_recv_buf,
    sizeof(protocol_t));
// #if SPI_SEND_DEBUG
//     printf("recv = %d\n", sizeof(protocol_t));
//     for(uint8_t i = 0; i < sizeof(protocol_t); i++)
//     {
//         printf("%2x,",rf_fe_ctl.spi_recv_buf[i]);
//     }
//     printf("\n");
// #endif

    rfBoard_fe_mtx(false);
}
static void rfBoard_is_update(bool sw)
{
    rf_fe_ctl.is_update = sw;
}
static void rfBoard_freq_div(void);
static void rfBoard_read(void)
{
    #define RF_CHIP_ID_LEN  (12)
    if((rf_fe_ctl.protocol != NULL) && (rf_fe_ctl.is_update == false))
    {
        uint8_t rf_id[RF_CHIP_ID_LEN];

        rfBoard_transfer(rf_fe_ctl.protocol);
        rf_fe_ctl.version.hw = (~rf_fe_ctl.spi_recv_buf[1]) & 0xf;
        rf_fe_ctl.version.sw = rf_fe_ctl.spi_recv_buf[2];

        if(rf_fe_ctl.version.hw == RB_VER_18G_10G){
            rf_fe_ctl.version.hw = RB_VER_18P6G2;
            config.rb_version_set(RB_VER_18G_10G);
        } else {
            config.rb_version_set(rf_fe_ctl.version.hw);
        }            
       
        if((rf_fe_ctl.version.hw == 0xff) || (rf_fe_ctl.version.sw == 0xff))
        {
            rf_fe_ctl.is_mcu_normal = false;
        }

        // printf("hw: %#x\n", rf_fe_ctl.version.hw);

        rfBoard_freq_div();

        rf_fe_ctl.version.temp = *((float *)&rf_fe_ctl.spi_recv_buf[3]);
        if((rf_fe_ctl.version.temp < -40) || (rf_fe_ctl.version.temp > 125))
        {
            rf_fe_ctl.version.temp = -40;
            rf_fe_ctl.is_rf_temp_normal = false;
        }
        else
        {
            rf_fe_ctl.is_rf_temp_normal = true;
        }
        rf_fe_ctl.version.lock_status = rf_fe_ctl.spi_recv_buf[8];

        uint32_t get_crc = *((uint32_t *)&rf_fe_ctl.spi_recv_buf[64]);
        
        // printf("lock = %#x, stat = %d, get_crc = %#x, real_crc = %#x\n", rf_fe_ctl.version.lock_status, rf_fe_ctl.spi_recv_buf[0],
        // get_crc, rfBoard.crc(rf_fe_ctl.spi_recv_buf, 16));

        for(uint8_t i = 0; i < RF_CHIP_ID_LEN; i++)
        {
            rf_id[i] = rf_fe_ctl.spi_recv_buf[52 + i];
        }

        for(uint8_t i = 0; i < RF_CHIP_ID_LEN / 2; i++)
        {
            rf_id[i] = rf_id[i] ^ rf_id[i + RF_CHIP_ID_LEN / 2];
        }
        rf_fe_ctl.rf_id = *((uint64_t *)rf_id);
    }
}
static uint64_t rfBoard_rf_id(void)
{
    return rf_fe_ctl.rf_id;
}
static void rfBoard_print_protocol(protocol_t *protocol)
{
    printf("control mode = %#x\n", protocol->ctl_mode);
    printf("port1 = %s, mode = %d, att = %d, double = %d\n", protocol->is_port1 ? "enable" : "disable",
    protocol->p1_mode, protocol->p1_att / 2, protocol->p1_multiple);
    printf("port1 freq = %llu, lo = %llu lev = %d, amp _val = %#x\n", 
    protocol->p1_rf, protocol->p1_lo, protocol->p1_lo_lev, protocol->chan_gain);

    printf("port2 = %s, mode = %d, att = %d, amp1 = %d, double = %d\n", protocol->is_port2 ? "enable" : "disable",
    protocol->p2_mode, protocol->p2_att / 2, rf_fe_ctl.rx_amp1_status,protocol->p2_multiple);
    printf("port2 rx_freq = %llu, tx_freq = %llu,rx_lo = %llu ,tx_lo = %u, lev = %d, tx_lev = %d\n", 
    protocol->p2_rx_rf, protocol->p2_tx_rf,protocol->p2_rx_lo, protocol->p2_tx_lo,protocol->p2_lo_lev,
    protocol->tx_lo_lev);
    printf("ext source = %d, xtal = %d\n", protocol->is_ex_source, protocol->xtal);

    printf("tail = %#x\n", protocol->tail);
    printf("crc = %#x\n\n", protocol->crc);
}
static void rfBoard_transfer_start(protocol_t *protocol)
{
    static protocol_t cmd_history = {0};

    if(memcmp(&cmd_history, protocol, sizeof(protocol_t)) != 0)
    {
        protocol->crc = cal_crc((uint32_t *)protocol, sizeof(protocol_t) / 4 - 1);       

        cmd_history = *protocol;
        
        rfBoard_transfer(protocol);
    }    
}
static void rfBoard_fe_port_en(fe_sweep_t *sweep)
{
    sweep->protocol.is_port1 = sweep->mode & P1_ONLY;
    sweep->protocol.is_port2 = sweep->mode & P2_ONLY;

    rfBoard_transfer(&sweep->protocol);
}
static void rfBoard_fe_freq(fe_sweep_t *sweep, uint64_t p1_freq, uint64_t p2_freq)
{
    sweep->protocol.p1_rf = p1_freq;
    sweep->protocol.p2_rx_rf = p2_freq;
}
static void rfBoard_tx_fe_freq(fe_sweep_t *sweep, uint64_t p1_freq, uint64_t p2_freq)
{
    sweep->protocol.p1_rf = p1_freq;
    sweep->protocol.p2_tx_rf = p2_freq;
}
static void rfBoard_fe_att(protocol_t *protocol, fe_port_t *port, int8_t att)
{
    if(att < 0)
    {
        att = 0;
    }
    else if(att > 31)
    {
        att = 31;
    }

    att *= 2;

    if(port->is_port1 == true)
    {
        protocol->p1_att = att;
    }
    else 
    {
        protocol->p2_att = att;
    }
}
static void rfBoard_fe_gain(protocol_t *protocol, fe_port_t *port, int8_t gain)
{
    uint8_t val = protocol->chan_gain;
    uint8_t and = 0xff;
    if(port)
    {
        if(port->is_port1)
        {
            and = 0x0f;
            rf_fe_ctl.rx_amp1_status = gain;
        }
        else
        {
            and = 0xf0;
            rf_fe_ctl.rx_amp2_status = gain;
        }
        val &= and;
    }
    else
    {
        val = 0;
        and = 0x00;
        rf_fe_ctl.rx_amp1_status = gain;
        rf_fe_ctl.rx_amp2_status = gain;
    }

    switch(gain)
    {
        case -1:
        {
            val |= 0x99 & (~and);
            if (rf_fe_ctl.version.hw >= RB_VER_43G) {
                val = 0x00;
            }
        }break;
        case 1:
        {
            val |= 0x11 & (~and);
            if (rf_fe_ctl.version.hw >= RB_VER_43G) {
                val = 0x30;
            }            
        }break;
        default:
        {
            val |= 0;
            if (rf_fe_ctl.version.hw >= RB_VER_43G) {
                val = 0x10;
            }             
        }
    }   
    protocol->chan_gain = val;
}
static void rfBoard_fe_xtal(protocol_t *protocol, uint16_t xtal)
{
    protocol->xtal = xtal;
}
static void rfBoard_tx_lo(protocol_t *protocol, uint32_t freq)
{
    protocol->p2_tx_lo = freq;
}
static void rfBoard_fe_lo_double(fe_sweep_t *sweep, bool is_on)
{
    sweep->protocol.p1_multiple = is_on;
    sweep->protocol.p2_multiple = is_on;
}
static void rfBoard_rx_lo_freq(fe_sweep_t *sweep, uint64_t freq)
{
    sweep->protocol.p1_lo = freq;
    sweep->protocol.p2_rx_lo = freq;
}
static void rfBoard_tx_lo_freq(fe_sweep_t *sweep, uint64_t freq)
{
    sweep->protocol.p2_rx_lo = freq;
    sweep->protocol.p2_tx_lo = freq;
}
static void rfBoard_fe_xtal_refresh(uint16_t xtal)
{
    protocol_t *protocol = &sweep_tx.protocol;
    rfBoard_fe_xtal(protocol, xtal);
    rfBoard_fe_xtal(&sweep_rx.protocol, xtal);
    rfBoard_transfer(protocol);
}
/*
* adc control
*/
static bool rfBoard_adc_reg_read(uint16_t addr, uint8_t *read_data)
{
    bool b_return = true;
    uint32_t val = 0;

    rfBoard_fe_mtx(true);
    if((rf_fe_ctl.adc_dev != NULL) &&
       (iio_device_reg_read(rf_fe_ctl.adc_dev, addr, &val)))
    {
        ERR("can not read data to dir_reg_access!\n");
        b_return = false;
    }
    rfBoard_fe_mtx(false);
    *read_data = val;

    return b_return;
}
// static bool rfBoard_adc_reg_write(uint16_t addr, uint8_t write_data)
// {
//     bool b_return = true;

//     if((rf_fe_ctl.adc_dev != NULL) &&
//        (iio_device_reg_write(rf_fe_ctl.adc_dev, addr, write_data)))
//     {
//         ERR("can not write data to dir_reg_access!\n");
//         b_return = false;
//     }

//     return b_return;
// }
static void rfBoard_adc_sleep(bool is_sleep);
static bool rfBoard_adc_chip_reset(void)
{
    bool ret = true;

    rfBoard_adc_sleep(false);

    rfBoard_fe_mtx(true);
    if((rf_fe_ctl.adc_dev != NULL) &&
    (iio_device_debug_attr_write(rf_fe_ctl.adc_dev, "initialize", "1") < 0))
    {
        perror("can not write data to initialize!\n");
        ret = false;
    }
    rfBoard_fe_mtx(false); 

    return ret;
}
// static bool rfBoard_adc_loopback(bool is_loopback)
// {
//     bool b_return = true;
//     if((rf_fe_ctl.adc_dev != NULL) &&
//     (iio_device_debug_attr_write(rf_fe_ctl.adc_dev, "loopback", is_loopback ? "1" : "0") < 0))
//     {
//         perror("can not write data to loopback!\n");
//         b_return = false;
//     }     
//     return b_return;
// }
static bool rfBoard_adc_bandwidth(uint32_t freq, bool b_isRx)
{
    bool b_return = true;

    rfBoard_adc_sleep(false);
  
    rfBoard_fe_mtx(true);
    sprintf(rf_fe_ctl.str_buf, "%s", b_isRx ? "in_voltage_rf_bandwidth" : "out_voltage_rf_bandwidth");

    if((rf_fe_ctl.adc_dev != NULL) &&
    (iio_device_attr_write_longlong(rf_fe_ctl.adc_dev, rf_fe_ctl.str_buf, freq)))
    {
        ERR("can not write data to bandwidth!\n");
        b_return = false;
    }
    rfBoard_fe_mtx(false);

    return b_return;
}
static bool rfBoard_adc_sample_rate(uint32_t u32_freq, bool b_isRx)
{
    bool b_return = true;

    // rfBoard_adc_sleep(false);

    rfBoard_fe_mtx(true);
    rf_fe_ctl.adc_current_rate = u32_freq;
    sprintf(rf_fe_ctl.str_buf, "%s",b_isRx ? "in_voltage_sampling_frequency" : "out_voltage_sampling_frequency");

    if((rf_fe_ctl.adc_dev != NULL) &&
    (iio_device_attr_write_longlong(rf_fe_ctl.adc_dev, rf_fe_ctl.str_buf, u32_freq)))
    {
        ERR("can not write data to sample rate!\n");
        b_return = false;
    }
    rfBoard_fe_mtx(false); 
    return b_return;
}
static bool rfBoard_adc_trx_fir_en(bool is_enable)
{
    bool b_return = true;

    rfBoard_adc_sleep(false);

    rfBoard_fe_mtx(true);
	rf_fe_ctl.dig_fir_en = is_enable;

    if((rf_fe_ctl.adc_dev != NULL) &&
    (iio_device_attr_write_bool(rf_fe_ctl.adc_dev, "in_out_voltage_filter_fir_en", is_enable)))
    {
        ERR("can not set fir!\n");
        b_return = false;
    }
    rfBoard_fe_mtx(false);

    return b_return;
}
#define ADC_IODEALY_PATH "/sys/kernel/debug/iio/"
#define IO_DELAY_FILE    "digital_tune"
static void rfBoard_adc_iodelay(void)
{
    DIR *io_delay_dir = opendir(ADC_IODEALY_PATH);
    ASSERT(io_delay_dir);

    struct dirent *entry;
    char path_buf[100];
    int file = 0;
    while((entry = readdir(io_delay_dir)))
    {
        if(strcmp(entry->d_name, ".") ==  0 ||
           strcmp(entry->d_name, "..") == 0)
        {
            continue;
        }
        printf("dir: %s\n", entry->d_name);
        snprintf(path_buf, 100, "%s%s/%s", ADC_IODEALY_PATH, entry->d_name, IO_DELAY_FILE);

        printf("opening %s\n", path_buf);
        if((file = open(path_buf, O_WRONLY)) > 0)
        {
            printf("I have found file");
            break;
        }
    }
    if(file > 0)
    {
        snprintf(path_buf, 100, "%u 15", 40000000);
        write(file, path_buf, strlen(path_buf));
    }
}

static bool rfBoard_adc_fir_write(const char *buf, uint32_t len)
{
    bool b_return = true;

    rfBoard_adc_sleep(false);

    rfBoard_fe_mtx(true);
    if((rf_fe_ctl.adc_dev != NULL) &&
    (iio_device_attr_write_raw(rf_fe_ctl.adc_dev, "filter_fir_config", buf, len) < 0))
    {
        ERR("can not write fir!\n");
        b_return = false;
    }
    rfBoard_fe_mtx(false);    

    return b_return;
}
static bool rfBorad_adc_digital_fir(uint32_t rate, bool is_rx, int *dec_ret)
{
    static uint32_t tmp = UINT32_MAX;

    if(rf_fe_ctl.is_adc_sleep)
    {
        return false;
    }

    if(tmp == (rate + is_rx))
    {
        INFO("this samp rate has been set!\n");
        return true;
    }
    tmp = (rate + is_rx);

    mutex_get(&rf_fe_ctl.mtx_samp_rate);
#if USE_ADC_DIG_FIR    
	int dec, taps,  i,  len = 0;
	const int16_t *fir;
    static const int16_t *his_fir = NULL;
    bool reset_fir = false;

	if (rate <= 20000000UL) {
		dec = 4;
		taps = 128;
		fir = fir_128_4;
	} else if (rate <= 40000000UL) {
        dec = 2;
        taps = 128;
        fir = fir_128_2;
	} else if (rate <= 53333333UL) {
		dec = 2;
		fir = fir_96_2;
		taps = 96;
	} else {
		dec = 2;
		fir = fir_64_2;
		taps = 64;
	}

    if(dec_ret)
    {
        *dec_ret = dec;
    }

    if(his_fir != fir)
    {
        his_fir = fir;
        reset_fir = true;
    }

set_again:
;
	// INFO("set digital fir taps = %d,dec = %d\n",
	// taps, dec); 
	if(rf_fe_ctl.dig_fir_en == true)
	{
		if(rf_fe_ctl.adc_current_rate <= (25000000 / 12))
		{
			rfBoard_adc_sample_rate(3000000, is_rx);
		}
        if(reset_fir == true)
        {
            rfBoard_adc_trx_fir_en(false);
        }
	} 

    if(reset_fir == true)
    {
        len += snprintf(rf_fe_ctl.fir_buf + len, ADC_FIR_BUF_SIZE - len, "RX 3 GAIN -6 DEC %d\n", dec);
        len += snprintf(rf_fe_ctl.fir_buf + len, ADC_FIR_BUF_SIZE - len, "TX 3 GAIN %d INT %d\n", 
        fir == fir_128_2 ? -6 : 0,dec);

        for (i = 0; i < taps; i++)
            len += snprintf(rf_fe_ctl.fir_buf + len, ADC_FIR_BUF_SIZE - len, "%d,%d\n", fir[i], fir[i]);

        len += snprintf(rf_fe_ctl.fir_buf + len, ADC_FIR_BUF_SIZE - len, "\n");
        rfBoard_adc_fir_write(rf_fe_ctl.fir_buf, len);
    }

    bool ret = true;
	if (rate <= (25000000 / 12))  {

        if(reset_fir == true)
        {
            rfBoard_adc_trx_fir_en(true);
        }		
		ret = rfBoard_adc_sample_rate(rate, is_rx);
	} else {
		ret = rfBoard_adc_sample_rate(rate, is_rx);

        if(reset_fir == true)
        {
            rfBoard_adc_trx_fir_en(true);
        }
	}  
    if(ret == false)
    {
        rfBoard_adc_chip_reset();
        INFO("reinitialize ADC and calibrate delay again\n");
        goto set_again;        
    }
#else
    rfBoard_adc_sample_rate(rate, is_rx);
#endif
    // rfBoard_adc_iodelay();
    // rfBoard_adc_bandwidth(rate * 3 / 2, is_rx);
	// fpga.adc_interface_rst(rate);
   
    pthread_mutex_unlock(&rf_fe_ctl.mtx_samp_rate);

    return true;
}
static void rfBoard_temp_monitor(void)
{
    double val = 0;
    rfBoard_fe_mtx(true);
    if((rf_fe_ctl.adc_dev != NULL) &&
    (iio_device_attr_read_double(rf_fe_ctl.adc_dev, "in_temp0_input", &val)))
    {
        ERR("can not read adc temp!\n");
    }
    rf_fe_ctl.temp = val / 1000;
    rfBoard_fe_mtx(false);
}
static float rfBoard_rssi(bool is_port2)
{
    char *chan = is_port2 == true ? "in_voltage0_rssi" : "in_voltage1_rssi";

    if((rf_fe_ctl.version.hw >= RB_VER_4G) && 
        rf_fe_ctl.adc_channel_reverse){
            chan = "in_voltage0_rssi";
    }    

    double val = 0;
    rfBoard_fe_mtx(true);
    if((rf_fe_ctl.adc_dev != NULL) &&
    (iio_device_attr_read_double(rf_fe_ctl.adc_dev, chan, &val)))
    {
        ERR("can not read adc rssi!\n");
    }
    rfBoard_fe_mtx(false);
    
    return val;
}
static bool rfBoard_adc_temp(float* adc_temp, float *rb_temp)
{
    bool b_return = true;
    *adc_temp = rf_fe_ctl.temp;
    *rb_temp = rf_fe_ctl.version.temp;

    return b_return;
}
static bool rfBoard_adc_tx_hwgain(float gain, bool is_channel1)
{
    bool ret = true;
    char *channel = is_channel1 ? "out_voltage0_hardwaregain" : "out_voltage1_hardwaregain";

    rfBoard_fe_mtx(true);
    if((rf_fe_ctl.adc_dev != NULL) &&
    (iio_device_attr_write_double(rf_fe_ctl.adc_dev, channel, gain)))
    {
        ERR("can not set adc tx gain!\n");
        ret = false;
    }
    rfBoard_fe_mtx(false);

    return ret;
}
static bool rfBoard_adc_tx_gain(float f32_gain, bool is_channel1)
{
    bool b_return = true;

    rfBoard_adc_sleep(false);

    static float gain1_history = -255;
    static float gain2_history = -255;
    static bool  channel_history = false;
    float *gain_history = is_channel1 == true ? &gain1_history : &gain2_history;

    if((f32_gain < -ADC_TX_MINIMUM) ||
        (f32_gain > 0))
        {
            ERR("tx gain out of range (-89.75 ~ 0) : %f\n", f32_gain);
            return false;
        }
    float *adc_tx_gain = is_channel1 == true ? &rf_fe_ctl.adc_tx_p2_gain : &rf_fe_ctl.adc_tx_p1_gain;
    *adc_tx_gain = f32_gain + ADC_TX_MINIMUM;
    // DEBUG("tx gain = %f\n", f32_gain);
    if((*gain_history != f32_gain) ||
       (channel_history != is_channel1))
    {
        *gain_history = f32_gain;
        channel_history = is_channel1;

        b_return = rfBoard_adc_tx_hwgain(f32_gain, is_channel1);
    }

   return b_return;
}
static bool rfBoard_adc_rx_gain(float f32_gain,uint64_t freq, bool is_channel1)
{
    float adc_gain_minimum = -1;
    float adc_gain_maximum = 73;
    bool  reset_gain = false;
    static float gain1_history = -255;
    static float gain2_history = -255;
    static uint64_t freq_history = 0;
    bool b_return = true;
    float *gain_history = is_channel1 == true ? &gain1_history : &gain2_history;


    rfBoard_adc_sleep(false);
    
    if(freq == 0)
    {
        freq = freq_history;
    }

    if((freq > 1300ULL * MHZ) &&\
            (freq <= 4000ULL * MHZ))
    {
        uint64_t current_freq = 2ULL * GHZ;
        if(freq_history != current_freq)
        {
            freq_history = current_freq;
            reset_gain = true;
        }
        
        adc_gain_minimum = -3;
        adc_gain_maximum = 71;
    }
    else if(freq > 4000ULL * MHZ)
    {
        uint64_t current_freq = 5ULL * GHZ;
        if(freq_history != current_freq)
        {
            freq_history = current_freq;
            reset_gain = true;
        }

        adc_gain_minimum = -10;
        adc_gain_maximum = 62;

        // f32_gain += adc_gain_minimum;
    }
    else
    {
        uint64_t current_freq = 1ULL * GHZ;
        if(freq_history != current_freq)
        {
            freq_history = current_freq;
            reset_gain = true;
        }       
    }

    //limit the gain of ad9361
    adc_gain_maximum = 30;

    rfBoard_fe_mtx(true);
    if((f32_gain < adc_gain_minimum) || (f32_gain > adc_gain_maximum))
    {
        ERR("The value of RX gain is out of range![%lu -> %f] m = %f\n",
                freq, f32_gain, adc_gain_maximum);
        b_return = false;

        float *gain = is_channel1 == true ? &rf_fe_ctl.board_rx_p2_gain 
        : &rf_fe_ctl.board_rx_p1_gain;

        *gain +=  adc_gain_maximum - f32_gain;
        f32_gain = adc_gain_maximum;
    }

    if((reset_gain == true) ||
       (*gain_history != f32_gain))
    {
        *gain_history = f32_gain;
        // if(f32_gain < 50.0f)
        // {
        //     rfBoard_amp(false);
        // }
        // else
        // {
        //     rfBoard_amp(true);
        // }    

        rf_fe_ctl.adc_cmd.channel = is_channel1 ? 0 : 1;
        rf_fe_ctl.adc_cmd.val = f32_gain;

        if(ioctl(rf_fe_ctl.adc_fd, AD9361_CMD_GAIN_RX, &rf_fe_ctl.adc_cmd) < 0)
        {
            perror("can't write data to device ad9361:");
        }

        char *gain = is_channel1 ? "in_voltage0_hardwaregain" : "in_voltage1_hardwaregain";

        // #if __SIZEOF_POINTER__ == 4
        // INFO("gain -> %f, freq = %llu, channel = %s\n", f32_gain, freq, gain);
        // #endif

        // if((rf_fe_ctl.adc_dev != NULL) &&
        // (iio_device_attr_write_double(rf_fe_ctl.adc_dev, gain, f32_gain)))
        // {
        //     ERR("can not set adc rx gain!\n");
        //     b_return = false;
        // }
    }
    rfBoard_fe_mtx(false);
   

// quick_exit:
    return b_return;
}
static bool rfBoard_adc_txLo_freq_set(uint64_t u64_freq)
{
    bool b_return = true;

    rfBoard_fe_mtx(true);
    if((rf_fe_ctl.adc_dev != NULL) &&
    (iio_device_attr_write_longlong(rf_fe_ctl.adc_dev, "out_altvoltage1_TX_LO_frequency", u64_freq)))
    {
        ERR("can not set tx lo!\n");
        b_return = false;
    }
    rfBoard_fe_mtx(false);    
    uint8_t lock_status = 0;
    rfBoard_adc_reg_read(0x287, &lock_status);
    // INFO("tx lo status = %#x\n", lock_status);
    if((lock_status != 0x02) &&
       (lock_status != 0x42) &&
       (lock_status != 0x82))
    {
        b_return = false;
    }

   return b_return;
}
static bool rfBoard_adc_txLo_freq(uint64_t freq)
{
    if((freq < 70ULL * MHZ) ||\
       (freq > 6ULL * GHZ))
        return true;

    //由于发射本振会在接收机模式下被修改，所以需要直接刷新发射本振的频率
    // static int64_t freq_history = -1;

    rfBoard_adc_sleep(false);

    // if(freq_history != freq)
    // {
    //     freq_history = freq;
        if(rfBoard_adc_txLo_freq_set(freq) == false)
        {
            INFO("refresh tx VCO!\n");
            rfBoard_adc_txLo_freq_set(freq + MHZ);
            usleep(1000);
            return rfBoard_adc_txLo_freq_set(freq);
        }
    // }

    return true;
}
static bool rfBoard_adc_rxLo_freq_set(uint64_t u64_freq)
{
    bool b_return = true;

    rfBoard_fe_mtx(true);
    rf_fe_ctl.adc_cmd.channel = 0;
    rf_fe_ctl.adc_cmd.val = u64_freq;

    if(ioctl(rf_fe_ctl.adc_fd, AD9361_CMD_LO, &rf_fe_ctl.adc_cmd) < 0)
    {
        perror("can't write data to device ad9361:");
    }
    rfBoard_fe_mtx(false);

   return b_return;
}
static bool rfBoard_adc_rxLo_freq(uint64_t freq)
{
    if((freq < 70ULL * MHZ) ||\
       (freq > 6ULL * GHZ))
        return true;
    static int64_t freq_history = -1;        

    rfBoard_adc_sleep(false);

    if(freq_history != freq)
    {
        freq_history = freq;

        rf_fe_ctl.adc_rx_freq = freq;
        if(rfBoard_adc_rxLo_freq_set(freq) == false)
        {
            INFO("refresh rx VCO!\n");
            rfBoard_adc_rxLo_freq_set(freq + MHZ);
            usleep(1000);
            return rfBoard_adc_rxLo_freq_set(freq);
        }
        // rfBoard_adc_rxLo_cal_get();
    }
    return true;
}
static uint64_t rfBoard_adc_freq(void)
{
    return rf_fe_ctl.adc_rx_freq;
}
static bool rfBoard_adc_tx_power(bool is_poweroff)
{
    bool b_return = true;
    static bool temp = false;
    char *power_off = is_poweroff ? "1" : "0";

    rfBoard_adc_sleep(false);

    rfBoard_fe_mtx(true);
    if((rf_fe_ctl.adc_dev != NULL) && (temp != is_poweroff))
    {
        temp = is_poweroff;

        if((iio_device_attr_write(rf_fe_ctl.adc_dev, "out_altvoltage1_TX_LO_powerdown", power_off) < 0))
        {
            ERR("can not set tx power!\n");
            b_return = false;
        }        
    }
    rfBoard_fe_mtx(false);
 
   return b_return;
}
static bool rfBoard_adc_tx_port(bool is_port_a, bool is_channel2)
{
    bool b_return = true;

    rfBoard_adc_sleep(false);

    rfBoard_fe_mtx(true);
    if(is_channel2 == true)
    {
        sprintf(rf_fe_ctl.str_buf, "%s", "out_voltage1_rf_port_select");
    }
    else
    {
        sprintf(rf_fe_ctl.str_buf, "%s", "out_voltage0_rf_port_select");
    }
    char *port = is_port_a ? "A" : "B";
    if((rf_fe_ctl.adc_dev != NULL) &&
    (iio_device_attr_write(rf_fe_ctl.adc_dev, rf_fe_ctl.str_buf, port) < 0))
    {
        ERR("can not set tx port!\n");
        b_return = false;
    }
    rfBoard_fe_mtx(false);     

   return b_return;
}
static bool rfBoard_adc_rx_power(bool is_poweroff)
{
    bool b_return = true;
    char *power_off = is_poweroff ? "1" : "0";

    rfBoard_adc_sleep(false);

    rfBoard_fe_mtx(true);
    if((rf_fe_ctl.adc_dev != NULL) &&
    (iio_device_attr_write(rf_fe_ctl.adc_dev, "out_altvoltage0_RX_LO_powerdown", power_off) < 0))
    {
        ERR("can not set rx power!\n");
        b_return = false;
    }
    rfBoard_fe_mtx(false);     

   return b_return;
}
static void rfBoard_adc_sleep(bool is_sleep)
{
    char *sleep = is_sleep ? "sleep" : "fdd";
    static int his_val = -1;

    rfBoard_fe_mtx(true);
    rf_fe_ctl.is_adc_sleep = is_sleep;

    if(his_val != is_sleep)
    {
        // DEBUG("adc mode [%s]\n", sleep);
        his_val = is_sleep;

        if((rf_fe_ctl.adc_dev != NULL) &&
        (iio_device_attr_write(rf_fe_ctl.adc_dev, "ensm_mode", sleep) < 0))
        {
            ERR("can not set adc to sleep mode!\n");
        }          

        if(is_sleep == false)
        {
            fpga.reset_fir();
        }
    }
    rfBoard_fe_mtx(false);
}
static void rfBoard_fe_sleep(void)
{
    sweep_rx.protocol.is_port1 = false;
    sweep_rx.protocol.is_port2 = false;

    rfBoard_transfer_start(&sweep_rx.protocol);

    sweep_tx.protocol.is_port1 = false;
    sweep_tx.protocol.is_port2 = false;

    rfBoard_transfer_start(&sweep_tx.protocol);    

    rfBoard_adc_rx_power(true);
    rfBoard_adc_tx_power(true);
    rfBoard_adc_sleep(true);

    fpga.adc_rx_channel_select(0);
}
static bool rfBoard_adc_rx_Port(adcRxPort en_port, bool is_channel2)
{
    bool b_return = true;

    rfBoard_adc_sleep(false);

    rfBoard_fe_mtx(true);
    if(is_channel2 == true)
    {
        sprintf(rf_fe_ctl.str_buf, "%s", "in_voltage1_rf_port_select");
    }
    else
    {
        sprintf(rf_fe_ctl.str_buf, "%s", "in_voltage0_rf_port_select");
    }
    char port[20];
    switch(en_port)
    {
        case EN_A_BALANCE : snprintf(port,sizeof(port),"%s","A_BALANCED"); break;
        case EN_B_BALANCE : snprintf(port,sizeof(port),"%s","B_BALANCED"); break;
        case EN_C_BALANCE : snprintf(port,sizeof(port),"%s","C_BALANCED"); break;
        case EN_A_N       : snprintf(port,sizeof(port),"%s","A_N"); break;
        case EN_A_P       : snprintf(port,sizeof(port),"%s","A_P"); break;
        case EN_B_N       : snprintf(port,sizeof(port),"%s","B_N"); break;
        case EN_B_P       : snprintf(port,sizeof(port),"%s","B_P"); break;
        case EN_C_N       : snprintf(port,sizeof(port),"%s","C_N"); break;
        case EN_C_P       : snprintf(port,sizeof(port),"%s","C_P"); break;
        default:break;
    }

    if((rf_fe_ctl.adc_dev != NULL) &&
    (iio_device_attr_write(rf_fe_ctl.adc_dev,rf_fe_ctl.str_buf, port) < 0))
    {
        ERR("can not set rx port!\n");
        b_return = false;
    }
    rfBoard_fe_mtx(false);         

   return b_return;
}
static void rfBoard_adc_delay(uint8_t delay)
{
    //you can use 0x1 or 0x3 for delay set
    snprintf(rf_fe_ctl.str_buf, 100,
    "echo 0x6 %#x > %s", delay, rf_fe_ctl.adc_reg);

    system(rf_fe_ctl.str_buf);
    printf("system: %s\n", rf_fe_ctl.str_buf);
}
static void rfBoard_find_reg_access(void)
{
    struct stat st ;

    for(int i = 3; i > 0; i--)
    {
        snprintf(rf_fe_ctl.adc_reg, 100,
        "/sys/kernel/debug/iio/iio:device%d/direct_reg_access",
        i);

        if(stat(rf_fe_ctl.adc_reg, &st) != -1)
        {
            printf("I have found reg access: %s\n",
            rf_fe_ctl.adc_reg);

            break;
        }
    }
}
#if ADC_LOOPBACK_TEST
static void rfBoard_adc_looptest(void)
{
    rfBoard_adc_sleep(false);
    rfBoard_adc_tx_power(false);
    system("echo 1 > /sys/kernel/debug/iio/iio:device3/loopback");
    fpga.adc_tx_source_select(TX_EXT_IQ_ARM);

    #define TEST_NUM    (1000)
    fpga.adc_test_num_set(TEST_NUM);
    usleep(1000);
    fpga.adc_test_send_ctrl(1);

    usleep(10000);
    uint32_t status = 0;
    fpga.mdlt_status_get(&status);
    printf("status 1. = %d\n", status);

    for(int i = 0; i < TEST_NUM; i++)
    {
        fpga.adc_test_send_index_set(i);
        usleep(1000);
        fpga.adc_test_send_data_set(i);
        usleep(1000);
    }
    fpga.adc_test_send_ctrl(2);
    usleep(1000);
    fpga.mdlt_status_get(&status);
    printf("status 2. = %d\n", status);

    while(1);
}
#endif
static void rfBoard_freq_div(void)
{
    rf_fe_ctl.lf_div = P1_CHANNEL4_FREQ;
    if(rf_fe_ctl.version.hw == RB_VER_10P8G)
    {
        rf_fe_ctl.lf_div = P1_CHANNEL4_FREQ_2;
    }else if((rf_fe_ctl.version.hw >= RB_VER_4G) &&
    (rf_fe_ctl.version.hw <= RB_VER_6G)){
        rf_fe_ctl.lf_div = P1_CHANNEL4_FREQ_3;
    }

    if(rf_fe_ctl.version.hw >= RB_VER_18P6G1)
    {
        sweep_tx.protocol.p2_lo_lev = 63;
        if (rf_fe_ctl.version.hw >= RB_VER_43G) {
            sweep_tx.protocol.tx_lo_lev = 63;
        }
    }
}
static uint32_t rfBoard_lf_div_get(void)
{
    return rf_fe_ctl.lf_div;
}
static bool rfBoard_adcInit(void)
{
    struct iio_context * context;

    context = iio_create_local_context();
    ASSERT(context != NULL);    

    rf_fe_ctl.adc_dev = iio_context_find_device(context, "adc_9361");
    if(rf_fe_ctl.adc_dev == NULL)
    {
        ERR("can not find ad9361!\n");              
    }
    rfBoard_adc_sleep(false);
    rfBoard_adc_bandwidth(RF_DEFAULT_AN_FILTER, true);
    // rfBoard_find_reg_access();
    // rfBoard_adc_delay(0x1c);

#if ADC_LOOPBACK_TEST
    rfBoard_adc_looptest();
#endif
    //I have to read many times to get correct hw version.
    for(int i = 0; i < 3; i++)
    {
        rfBoard_read();
    }
    config.custom_init();    
    
    return true;
}

/*
* board control
*/

static void rfBoard_rx_sweep_init(void)
{
    memset(&sweep_rx.protocol, 0, sizeof(protocol_t));

    sweep_rx.p1.is_port1 = true;
    sweep_rx.p1.is_enable = false;
    sweep_rx.p2.is_port1 = false;
    sweep_rx.p2.is_enable = false;    

    sweep_rx.protocol.ctl_mode = RB_CTL;
    sweep_rx.protocol.p1_mode = 0x01;
    sweep_rx.protocol.p1_lo_lev = 63;
    sweep_rx.protocol.p2_mode = 0x01;
    sweep_rx.protocol.p2_lo_lev = 63;
    sweep_rx.protocol.is_ex_source = false;

    sweep_rx_ctl.is_rx = true;

    if(sem_init(&sweep_rx_ctl.next_point, 0, 0) != 0)
    {
        ERR("rx sem init error!\n");
    }

    rf_fe_ctl.p1 = &sweep_rx.p1;
    rf_fe_ctl.p2 = &sweep_rx.p2;
}
static void rfBoard_lo_lev(uint8_t lev)
{
    sweep_rx.protocol.p1_lo_lev = lev;
    sweep_rx.protocol.p2_lo_lev = lev;
    sweep_tx.protocol.p2_lo_lev = lev;

    rfBoard_rx_lo_freq(&sweep_rx,
    sweep_rx.protocol.p1_lo + 1);

    rfBoard_transfer_start(rf_fe_ctl.protocol);
}
static void rfBoard_tx_sweep_init(void)
{
    memset(&sweep_tx, 0, sizeof(sweep_tx));

    sweep_tx.p1.is_port1 = true;
    sweep_tx.p1.is_enable = false;
    sweep_tx.p2.is_port1 = false;
    sweep_tx.p2.is_enable = false;    

    sweep_tx.protocol.ctl_mode = RB_CTL;
    sweep_tx.protocol.p1_mode = 0x02;
    sweep_tx.protocol.p2_mode = 0x02;
    sweep_tx.protocol.tx_lo_lev = 3;
    sweep_tx.protocol.p2_lo_lev = 40;
    sweep_tx.protocol.p2_tx_lo = RF_DEFAULT_FREQ_LO;

    sweep_tx_ctl.is_rx = false; 
    if(sem_init(&sweep_tx_ctl.next_point, 0, 0) != 0)
    {
        ERR("tx sem init error!\n");
    }
}
static bool rfBoard_dataInit(void)
{
    bool b_return = true;

    const char * rf_ic = "/dev/spidev32765.0";
    uint32_t     mode = SPI_MODE;
    uint32_t     spi_speed = SPI_SPEED;
    rf_fe_ctl.rfic_fd = open(rf_ic, O_RDWR);

    if(rf_fe_ctl.rfic_fd < 0)
    {
        ERR("open RF device failed! error:%s\n",errorGet(errno));
        b_return = false;
        goto out;
    }

    rf_fe_ctl.adc_fd = open("/dev/ad9361", O_RDWR);
    if(rf_fe_ctl.adc_fd <= 0)
    {
        perror("can't open device ad9361:");
        b_return = false;
        goto out;
    }

    /*
     *spi mode
     */
    int ret = 0;

    ret = ioctl(rf_fe_ctl.rfic_fd, SPI_IOC_WR_MODE32, &mode);
    if(ret == -1)
    {
        ERR("set mode failed! error :%s\n",errorGet(errno));
        b_return = false;
        goto out;
    }
    ret = ioctl(rf_fe_ctl.rfic_fd, SPI_IOC_RD_MODE32, &mode);
    if(ret == -1)
    {
        ERR("get mode failed! error :%s\n",errorGet(errno));
        b_return = false;
        goto out;
    }

    /*
     *spi speed
     */
    ret = ioctl(rf_fe_ctl.rfic_fd, SPI_IOC_WR_MAX_SPEED_HZ, &spi_speed);
    if(ret == -1)
    {
        ERR("set speed failed! error :%s\n",errorGet(errno));
        b_return = false;
        goto out;
    }
    ret = ioctl(rf_fe_ctl.rfic_fd, SPI_IOC_RD_MAX_SPEED_HZ, &spi_speed);
    if(ret == -1)
    {
        ERR("get speed failed! error :%s\n",errorGet(errno));
        b_return = false;
        goto out;
    }
    //semaphore   
    //mutex
    pthread_mutexattr_t attr = mutex_robust();
    if(pthread_mutex_init(&rf_fe_ctl.mutex_data, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }
    //mutex
    if(pthread_mutex_init(&rf_fe_ctl.mutex_fe, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }    
    pthread_mutex_init(&rf_fe_ctl.mtx_samp_rate, &attr);
    pthread_mutex_init(&rf_fe_ctl.mtx_rx_str, &attr);

    rfBoard_rx_sweep_init();
    rfBoard_tx_sweep_init();

    rf_fe_ctl.protocol = &sweep_rx.protocol;

    //! which source is used to USB?
    fpga.adc_rx_source_select(USB_DATA_OUT_SOURCE_FIX);

    rf_fe_ctl.p1 = &sweep_rx.p1;

    rf_fe_ctl.is_limit_lfree = true; 
    rf_fe_ctl.is_limit_hfree = true;   
    sweep_rx_ctl.point = 1;
    sweep_tx_ctl.point = 1;
    rf_fe_ctl.normal = true;
    rf_fe_ctl.is_mcu_normal = true;
    rf_fe_ctl.is_rf_temp_normal = true;
out:
    return b_return;

}
static bool rfBoard_is_normal(void)
{
    return rf_fe_ctl.normal;
}
static bool rfBoard_rx_thread_start(void);
static void rfBoard_gain_limit(uint64_t freq, float *gain)
{
    if(freq <= P1_CHANNEL3_FREQ)
    {
        if(*gain <= 40)
        {
            *gain = 0;
        }
        else 
        {
            *gain = 10;
        }
    }
}
static void tx_gain_get(uint8_t request, uint8_t *att, uint8_t *adc)
{
    int8_t att_val = (RF_ADC_TX_MAXIMUM - RF_ADC_TX_STAGE1) + RF_FR_TX_ATT_MAXIMUM - request;
    if(att_val > RF_FR_TX_ATT_MAXIMUM)
    {
        att_val = RF_FR_TX_ATT_MAXIMUM;
    }
    else if(att_val < 0)
    {
        att_val = 0;
    }

    uint8_t adc_val = request + att_val - RF_FR_TX_ATT_MAXIMUM;
    if(adc_val > request)
    {
        adc_val = request;
    }

    *att = att_val;
    *adc = adc_val;
}

static void rfBoard_amp_set(bool is_tx, uint64_t actually_freq,
                            fe_port_t *port_obj, fe_sweep_t *sweep)
{
    if(port_obj->is_enable == false)
    {
        return;
    }

    int16_t amp_maximum = ADC_RX_GAIN_MAXIMUM + RF_FE_ATT_MAXIMUM;
    
    if(is_tx == true)
    {
        amp_maximum = RF_ADC_TX_MAXIMUM + RF_FR_TX_ATT_MAXIMUM;
    }
    if(port_obj->gain < 0)
    {
        port_obj->gain = 0;
    }
    else if(port_obj->gain > amp_maximum)
    {
        port_obj->gain = amp_maximum;
    }

    int8_t fe_att ;
    int8_t att_threshold = RF_FE_ATT_MAXIMUM;
    bool   is_channle1 = port_obj->is_port1 == false ? true : false;

    if((rf_fe_ctl.version.hw >= RB_VER_4G) && 
        (!is_tx) && 
        rf_fe_ctl.adc_channel_reverse){
        is_channle1 = !is_channle1;
    }
    float *rx_gain = port_obj->is_port1 == true ? &rf_fe_ctl.board_rx_p1_gain : &rf_fe_ctl.board_rx_p2_gain;
    float *tx_gain = port_obj->is_port1 == true ? &rf_fe_ctl.board_tx_p1_gain : &rf_fe_ctl.board_tx_p2_gain;
    float *adc_rx_gain = port_obj->is_port1 == true ? &rf_fe_ctl.adc_rx_p1_gain : &rf_fe_ctl.adc_rx_p2_gain;
    float adc_amp = 0;
    if((port_obj->is_auto_gain == true) && (is_tx))
    {
        if(is_tx)
        {
            int16_t adc_gain = 0;
            tx_gain_get(port_obj->gain, &fe_att, &adc_gain);

            adc_amp = adc_gain;
        }
        
        rfBoard_fe_att(&sweep->protocol, port_obj, fe_att);
        if(is_tx == true)
        {
            cal.adc_tx_lev(&adc_amp, actually_freq, port_obj->is_port1);
            float adc_tx_gain = adc_amp - ADC_TX_MINIMUM;
            if((adc_amp >= 0) && (adc_amp <= ADC_TX_MINIMUM))
            {
                // cal.tx_source_channel(&adc_amp, actually_freq);

                *tx_gain += adc_amp;
            }
            else
            {
                ERR("The value of TX gain is out of range![%f]\n", adc_amp - ADC_TX_MINIMUM);

                *tx_gain = (int)ADC_TX_MINIMUM;
                adc_tx_gain = *tx_gain - ADC_TX_MINIMUM;
            }
            rfBoard_adc_tx_gain(adc_tx_gain, is_channle1);
        }
        else
        {

        }
        INFO(" [%s] set fe att = %d, 9361 gain = %f, rx_gain = %f, req gain = %d\n", 
        is_tx ? "tx" : "rx" ,fe_att, adc_amp, *rx_gain, port_obj->gain);        
    }
    else
    {
        // ASSERT(port_obj->att_ext <= att_threshold);

        adc_amp = port_obj->gain_in;

        // if(fpga.adc_shift_val())
        // {
        //     rfBoard_gain_limit(port_obj->freq, &adc_amp);
        // }
         
        // INFO("manual att = %d, gain = %f\n", port_obj->att_ext, adc_amp);

        if((port_obj->gain_ext < 0) && (port_obj->freq > P1_CHANNEL6_FREQ))
        {
            port_obj->gain_ext = 0;
        }

        *rx_gain = adc_amp - port_obj->att_ext + port_obj->gain_ext * 20;

        // if(port_obj->gain_ext == false)
        // {
        //     if((port_obj->is_port1 == false) ||
        //     (
        //         (port_obj->is_port1 == true) &&
        //         (port_obj->freq <= P1_CHANNEL3_FREQ)
        //     ))
        //     {
        //         *rx_gain -= 20;
        //     }
        // }
        
        rfBoard_fe_att(&sweep->protocol, port_obj, port_obj->att_ext);

        if(is_tx == false)
        {
            adc_amp = adc_amp + cal.rx_basic_amp();

            *adc_rx_gain = adc_amp;

            rfBoard_adc_rx_gain(adc_amp, actually_freq, is_channle1);
        }
        else
        {
            rfBoard_adc_tx_gain(port_obj->gain_in - ADC_TX_MINIMUM, is_channle1);
        }

        // INFO(" [%s] set fe att = %d, 9361 gain = %f, rx_gain = %f, gain_ext = %d\n", 
        // is_tx ? "tx" : "rx" ,port_obj->att_ext, adc_amp, *rx_gain, port_obj->gain_ext);
    }
    rfBoard_fe_gain(&sweep->protocol, port_obj, port_obj->gain_ext);

    // INFO(" [%s] set fe att = %d, 9361 gain = %f\n", is_tx ? "tx" : "rx" ,fe_att, adc_amp);


    //uint8_t amp_set = (33 - (int8_t)pstr_freq->f32_amp) * 2;
    //fpga.fix_amp_set(1, amp_set);
}
/**
 * @brief: set default port of FPGA 
 */
static void rfBoard_rx_default_port(void)
{
    switch(sweep_rx.mode)
    {
        case P1_ONLY:   
        {
            fpga.adc_rx_channel_select(ADC_RX_CHANNEL_2_2);
        }break;
        case P2_ONLY:
        {
            fpga.adc_rx_channel_select(ADC_RX_CHANNEL_1_1);
        }break;
        case PORT_ALL:
        {
            if(interferometer.running())
            {
                axidma.data_control(false, false);
            }
            fpga.adc_rx_channel_select(ADC_RX_CHANNEL_1_2);
        }break;
        default:break;
    } 
}
static void rfBoard_adc_rx_portSelect(uint64_t u64_freq)
{
    adcRxPort   channel_sel = EN_B_BALANCE;
    uint64_t    p1_channel_freq = 0;
    uint64_t    p2_channel_freq = 0;
    static int8_t p0_channel_history = -1;
    static int8_t p1_channel_history = -1;

    rfBoard_rx_default_port();
    if(sweep_rx.p1.is_enable == true)
    {
        bool is_channel2 = true;
        p0_channel_history = -1;

        /**
         * @note:
         * 注意：需要考虑 center 大于分界点但是 stop 小于分界点的情况，这种情况下不应该跨段
         * 比如：
         * center = 740M,span = 20M
         * center = 5990M,span = 20M
        */
        if(((u64_freq > rf_fe_ctl.lf_div) && (u64_freq <= P1_CHANNEL6_FREQ)
        && (sweep_rx.range.stop > rf_fe_ctl.lf_div))
        || ((u64_freq > P1_CHANNEL6_FREQ) && (sweep_rx.range.stop <= P1_CHANNEL6_FREQ)))
        {
            channel_sel = EN_A_BALANCE;

            if (rf_fe_ctl.version.hw < RB_VER_43G) {
                if(u64_freq > ((rf_fe_ctl.version.hw == RB_VER_18P6G1 || rf_fe_ctl.version.hw == RB_VER_18P6G2)? 
                P1_CHANNEL5_FREQ_2 : P1_CHANNEL5_FREQ))
                {
                    if(rf_fe_ctl.version.hw < RB_VER_4G){
                        p1_channel_freq = P1_CHANNEL6_FREQ - 10 * MHZ;
                    }else{
                        p1_channel_freq = P1_CHANNEL5_FREQ_3 - 10 * MHZ;
                    }
                }
                else
                {
                    p1_channel_freq = P1_CHANNEL5_FREQ - 10 * MHZ;
                    if((rf_fe_ctl.version.hw == RB_VER_18P6G1) || ((rf_fe_ctl.version.hw == RB_VER_18P6G2)))
                    {
                        if(u64_freq > P1_CHANNEL5_FREQ_1)
                        {
                            p1_channel_freq = P1_CHANNEL5_FREQ_2 - 10 * MHZ;
                        }
                        else
                        {
                            p1_channel_freq = P1_CHANNEL5_FREQ_1 - 10 * MHZ;
                        }
                    }
                }
            } else {
                if (u64_freq <=  P1_CHANNEL4_FREQ_3) {
                    p1_channel_freq = P1_CHANNEL4_FREQ_3 - 10 * MHZ;
                } else if (u64_freq <= P1_CHANNEL5_FREQ_4) {
                    p1_channel_freq = P1_CHANNEL5_FREQ_4 - 10 * MHZ;
                } else if (u64_freq <= P1_CHANNEL5_FREQ_5) {
                    p1_channel_freq = P1_CHANNEL5_FREQ_5 - 10 * MHZ;
                } else {
                    p1_channel_freq = P1_CHANNEL6_FREQ - 10 * MHZ;
                }
            }


            rf_fe_ctl.adc_channel_reverse = false;

            if((rf_fe_ctl.version.hw >= RB_VER_4G) &&
                (rf_fe_ctl.version.hw <= RB_VER_6G)){
                fpga.adc_rx_channel_select(ADC_RX_CHANNEL_2_2);
            }            
        }
        else
        {
            channel_sel = EN_B_BALANCE;
            uint64_t channel1_freq = P1_CHANNEL1_FREQ;
            uint64_t channel2_freq = P1_CHANNEL2_FREQ;
            if (rf_fe_ctl.version.hw >= RB_VER_43G) {
                channel1_freq = P1_CHANNEL1_FREQ1;
                channel2_freq = P1_CHANNEL2_FREQ1;
            }

            if((u64_freq <= channel1_freq) || (sweep_rx.range.stop <= channel1_freq))
            {
                p1_channel_freq = channel1_freq - 10 * MHZ;
                //The channel of filter must be set to 0~40M when freq <= P1_CHANNEL1_FREQ0 in 4G module.
                if((rf_fe_ctl.version.hw >= RB_VER_4G) && (u64_freq <= P1_CHANNEL1_FREQ0)){
                    rfBoard_fe_lo_double(&sweep_rx, false);
                }else{
                    rfBoard_fe_lo_double(&sweep_rx, rf_fe_ctl.fe_lo_double_tmp);
                }                
            }
            else if((u64_freq > channel1_freq) && (u64_freq <= channel2_freq)
            && (sweep_rx.range.stop > channel1_freq))
            {
                p1_channel_freq = channel2_freq - 10 * MHZ;
            }
            else if((u64_freq > channel2_freq) && (u64_freq <= P1_CHANNEL3_FREQ)
            && (sweep_rx.range.stop > channel2_freq))
            {
                p1_channel_freq = P1_CHANNEL3_FREQ - 10 * MHZ;
            } 
            else if((u64_freq > P1_CHANNEL3_FREQ) && (u64_freq <= rf_fe_ctl.lf_div)
            && (sweep_rx.range.stop > P1_CHANNEL3_FREQ))
            {
                if(rf_fe_ctl.version.hw < RB_VER_4G){
                    p1_channel_freq = rf_fe_ctl.lf_div - 10 * MHZ;
                }else{
                    if((u64_freq > P1_CHANNEL4_FREQ) && (u64_freq <= rf_fe_ctl.lf_div)
                    && (sweep_rx.range.stop > P1_CHANNEL4_FREQ)){
                        p1_channel_freq = rf_fe_ctl.lf_div - 10 * MHZ;
                    }else{
                        p1_channel_freq = P1_CHANNEL4_FREQ - 10 * MHZ;
                    }
                }
            }
            else if((u64_freq > rf_fe_ctl.lf_div) && (sweep_rx.range.stop <= rf_fe_ctl.lf_div))
            {
                p1_channel_freq = rf_fe_ctl.lf_div - 10 * MHZ;
            }                         
            else 
            {
                if(sweep_rx.range.stop > P1_CHANNEL6_FREQ)
                {
                    p1_channel_freq = u64_freq;
                    if(rf_fe_ctl.version.hw >= RB_VER_18P6G1)
                    {
                        channel_sel = EN_C_BALANCE;
                    }

                    // if (rf_fe_ctl.version.hw >= RB_VER_43G) {
                    //     if (u64_freq <=  P1_CHANNEL7_FREQ) {
                    //         p1_channel_freq = P1_CHANNEL7_FREQ - 10 * MHZ;
                    //     } else if(u64_freq <= P1_CHANNEL8_FREQ) {
                    //         p1_channel_freq = P1_CHANNEL8_FREQ - 10 * MHZ;
                    //     } else {
                    //         p1_channel_freq = P1_CHANNEL8_FREQ + 10 * MHZ;
                    //     }
                    // }
                }
            }

            if((rf_fe_ctl.version.hw >= RB_VER_4G) &&
                (rf_fe_ctl.version.hw <= RB_VER_6G)){
                is_channel2 = false;
                rf_fe_ctl.adc_channel_reverse = true;
                fpga.adc_rx_channel_select(ADC_RX_CHANNEL_1_1);
            }
        }

        if((rf_fe_ctl.version.hw >= RB_VER_4G) &&
            (rf_fe_ctl.version.hw <= RB_VER_6G)){
            channel_sel = EN_A_BALANCE;
        }
        
        if(p1_channel_history != channel_sel)
        {
            p1_channel_history = channel_sel;
            rfBoard_adc_rx_Port(channel_sel, is_channel2);
        }
    }

    if(sweep_rx.p2.is_enable == true)
    {
        p1_channel_history = -1;
        if((u64_freq <= rf_fe_ctl.lf_div) || (sweep_rx.range.stop <= rf_fe_ctl.lf_div))
        {
            channel_sel = EN_B_BALANCE;
            p2_channel_freq = rf_fe_ctl.lf_div - 10 * MHZ;           
        }
        else
        {
            channel_sel = EN_A_BALANCE;
            p2_channel_freq = rf_fe_ctl.lf_div + 10 * MHZ;
        }

        if(p0_channel_history != channel_sel)
        {
            p0_channel_history = channel_sel;
            rfBoard_adc_rx_Port(channel_sel, false);
        }        
    }
    rfBoard_fe_freq(&sweep_rx, p1_channel_freq, p2_channel_freq);
}
static void sweep_lo_set(uint64_t rf, uint64_t *_if, uint64_t *_lo, bool is_shift);
static void rfBoard_adc_tx_freq_set(fe_sweep_t *sweep, uint64_t *tx_freq, uint64_t *lo_freq)
{

    bool is_mulit = false;
    uint64_t request_freq = *tx_freq;
    if(sweep_tx.p2.is_enable == true)
    {
        bool is_h_lo = false;
        if(*tx_freq <= 1ULL * GHZ)
        {
            if(rf_fe_ctl.version.hw < RB_VER_4G){
                *tx_freq = RF_DEFAULT_FREQ_LO - *tx_freq;

                *lo_freq = RF_DEFAULT_FREQ_LO;

                is_h_lo = true;
            }else{
                *lo_freq = ADC_DEFAULT_IF - *tx_freq;
                *tx_freq = ADC_DEFAULT_IF;
            }
        }
        else if(*tx_freq > 6ULL * GHZ)
        {
            uint64_t if_freq = RF_DEFAULT_TX_LO;

            if(rf_fe_ctl.version.hw >= RB_VER_BATE2)
            {
                if_freq = rf_fe_ctl.version.hw >= RB_VER_18P6G1 ? ADC_DEFAULT_IF_L6G : ADC_DEFAULT_IF;
            }

            if(rf_fe_ctl.version.hw >= RB_VER_18P6G1)
            {
                if(*tx_freq <= P1_MIX_DIV_FREQ3)
                {
                    *lo_freq = *tx_freq + if_freq;
                }
                else
                {
                    *lo_freq = *tx_freq - if_freq;
                }
            }
            else
            {
                *lo_freq = *tx_freq - if_freq;
            
                if(*tx_freq > 12000UL * MHZ)
                {
                    *lo_freq /= 2; 
                    is_mulit = true;
                }
            }

            sweep_lo_set(*tx_freq, &if_freq, lo_freq, fpga.adc_shift_val());

            if_freq = (*tx_freq) > (*lo_freq) ? (*tx_freq) - (*lo_freq) : (*lo_freq) - (*tx_freq);
            
            *tx_freq = if_freq;

            if (*tx_freq < *lo_freq) {
                is_h_lo = true;
            }

            rfBoard_adc_tx_port(true, false);
        }

        fpga.tx_source_iq_reverse(is_h_lo);

        if((rf_fe_ctl.version.hw >= RB_VER_4G) && 
        (rf_fe_ctl.version.hw <= RB_VER_6G) &&
        (request_freq > 1ULL * GHZ)){
            rfBoard_adc_tx_port(true, false);
        }
    }

    rfBoard_fe_lo_double(&sweep_tx, is_mulit);

    uint32_t shift = 0;
    fpga.dac_freq_shift(&shift);
    *tx_freq -= shift;
    if(*tx_freq  < 70UL * MHZ)
    {
        *tx_freq += 2 * shift;
    }
}

/**
 *  sweep control
 */
static void rfBoard_adc_tx_portSelect(uint64_t u64_freq)
{
    if((u64_freq > 10ULL * GHZ) && (rf_fe_ctl.version.hw < RB_VER_18P6G1))
    {
        u64_freq = 10ULL * GHZ;
    }
    rfBoard_tx_fe_freq(&sweep_tx, u64_freq, u64_freq);
}
static void *thread_tx(void *parameter)
{
#if __SIZEOF_POINTER__ == 8
    INFO("tx sweep: str = %lu, point = %d,step = %lu, delay = %d\r\n",
        sweep_tx.range.start, sweep_tx_ctl.point,
        sweep_tx_ctl.step, sweep_tx.range.delay);
#else
    INFO("tx sweep: str = %llu, point = %d,step = %llu, delay = %llu\r\n",
        sweep_tx.range.start, sweep_tx_ctl.point,
        sweep_tx_ctl.step, sweep_tx.range.delay);
#endif
    uint64_t sweep_freq = 0;
    uint64_t lo_freq = 0;

    if(sweep_tx.mode == P1_ONLY)
    {
        rfBoard_adc_tx_port(true, true);
    }
    else 
    {
        rfBoard_adc_tx_port(false, false);
    }
        
    for(uint16_t i = 0; i < sweep_tx_ctl.point; i++)
    {
        sweep_freq = sweep_tx.range.start + 
        sweep_tx_ctl.step * (uint64_t)i;  

        sweep_tx.p1.freq = sweep_freq;
        sweep_tx.p2.freq = sweep_freq;

        rfBoard_adc_tx_portSelect(sweep_freq);
        if(sweep_tx.p1.is_enable == true)
        {
            rfBoard_amp_set(true, sweep_freq, &sweep_tx.p1, &sweep_tx);
        }
        else
        {
            //channel output should be disable when it's not used.
            rfBoard_adc_tx_hwgain(-ADC_TX_MINIMUM, false);
        }
        
            
        if(sweep_tx.p2.is_enable == true)
        {
            rfBoard_amp_set(true, sweep_freq, &sweep_tx.p2, &sweep_tx);
        }
        else
        {
            rfBoard_adc_tx_hwgain(-ADC_TX_MINIMUM, true);
        }
                

        rfBoard_adc_tx_freq_set(&sweep_tx, &sweep_freq, &lo_freq);

        //避免在进行回环校准时，9361 在 FDD 模式下发射和接受同频
        sweep_freq += cal.tx_offset();

        rfBoard_adc_txLo_freq(sweep_freq);
        rfBoard_tx_lo_freq(&sweep_tx, lo_freq);

        DEBUG("adc freq is %llu, lo freq is %llu\n", sweep_freq, lo_freq);
        rfBoard_transfer_start(&sweep_tx.protocol);

        usleep(sweep_tx.range.delay);
    }

    sweep_tx_ctl.is_running = false;

    return 0;
}
static bool rfBoard_rx_tx_lo_check(uint64_t *tx_freq, uint64_t *rx_freq)
{
    bool ret = true;

    for(uint8_t i = 1; i < 10; i++)
    {
        float mult = (float)(*tx_freq * i) / (float)*rx_freq;
        mult = mult- (uint64_t)mult;
        if(((mult + 0.004f) >= 1) || 
           ((mult - 0.004f) <= 0))
        {
            ret = false;

// #if __SIZEOF_POINTER__ == 4
//             INFO("%llu  %d  %llu --> %f\n", *tx_freq, i, *rx_freq, mult);
// #else
//             INFO("%lu  %d  %lu --> %f\n", *tx_freq, i, *rx_freq, mult);
// #endif             
            break;
        }
    }

    return ret;
}

#define USE_NORMAL_MODE (0)
#define USE_OFFSET_MODE (0)

#if (!USE_NORMAL_MODE) && (!USE_OFFSET_MODE)
#define ADC_DEFAULT_IF (2650ULL * MHZ)
#define P1_MAXIMUM_FREQ  (22000ULL * MHZ)

#define rf_abs(x, y) ((x) > (y) ? ((x) - (y)) : ((y) - (x)))

static void sweep_lo_set(uint64_t rf, uint64_t *_if, uint64_t *_lo, bool is_shift)
{
    uint64_t div_freq = rf_fe_ctl.lf_div;
    uint64_t lo_shift = is_shift ? (rf_fe_ctl.adc_freq_shift) : 0;

    if((rf <= P1_CHANNEL6_FREQ) &&
    ((rf <= div_freq) || (sweep_rx.range.stop <= div_freq)))
    {
        if((rf_fe_ctl.version.hw < RB_VER_4G) || 
        (rf_fe_ctl.version.hw == RB_VER_43G)){
            *_lo = *_if + rf;

            *_lo += lo_shift;
        }else{
            *_lo = *_if - rf;

            *_lo -= lo_shift;
        }
    }
    else
    {
        bool dir = false;
        bool set_shift = true;
        if((rf_fe_ctl.version.hw < RB_VER_18P6G1))
        {
            *_lo = rf - *_if;    

            if(rf > P1_MIX_DIV_FREQ2)
            {
                *_lo -= lo_shift;
                *_lo /= 2;
                set_shift = false;
            }
            dir = false;
        }
        else
        {
            if(rf <= P1_MIX_DIV_FREQ3)
            {
                *_lo = rf + *_if;
                dir = true;
            }
            else
            {
                *_lo = rf - *_if;
                dir = false;
                if ((rf > P1_MIX_DIV_FREQ4) &&
                    (rf <= P1_MIX_DIV_FREQ5)) {
                        *_lo = rf + *_if + lo_shift;
                        *_lo /= 2;
                        set_shift = false;
                } else if (rf > P1_MIX_DIV_FREQ5) {
                    *_lo -= lo_shift;
                    *_lo /= 2;
                    set_shift = false;
                }
            }
        }

        if(set_shift)
        {
            if(!dir)
            {
                *_lo -= lo_shift;
            }
            else
            {
                *_lo += lo_shift;
            } 
        }
    }
}

static bool sweep_rfif(uint64_t rf, uint64_t *_if, uint64_t *_lo, bool is_shift)
{
    bool range = (rf > P1_CHANNEL6_FREQ) && (sweep_rx.range.stop > P1_CHANNEL6_FREQ);
    if(!range)
    {
        return false;
    }
    uint64_t lo_shift = is_shift ? (rf_fe_ctl.adc_freq_shift) : 0;

    sweep_lo_set(rf, _if, _lo, is_shift);
    //回环校准时，不进行偏移调整
    if(cal.tx_offset())
    {
        return false;
    }

    uint64_t tmp = 0;
    //当 rf 的 N 次谐波落在 IF 的带内，则需要移动中频
    for(uint64_t i = 1; i <= 4; ++i)
    {
        if((tmp = rf * i) <= (P1_MAXIMUM_FREQ))
        {
        	tmp %= (*_if);
            if(	(tmp <= (is_shift ? (lo_shift * 2) : (21ULL * MHZ))) ||
            	(rf_abs(rf_abs(*_if, tmp), lo_shift) <= (is_shift ? (lo_shift * 2) : (21ULL * MHZ)))
               )
            {
// #if __SIZEOF_POINTER__ == 4            	
//                 printf("[rfif] -> rf: %llu, if: %llu, lo: %llu, is invalid: %llu\n", 
//                 	rf / MHZ,
//                 	*_if / MHZ,
//                 	*_lo / MHZ,
//                 	rf_abs(*_if, tmp) > tmp ? 
//                 	tmp  / MHZ : rf_abs(*_if, tmp) / MHZ ) ; 
// #else
//                 printf("[rfif] -> rf: %lu, if: %lu, lo: %lu, is invalid: %lu\n", 
//                 	rf / MHZ,
//                 	*_if / MHZ,
//                 	*_lo / MHZ,
//                 	rf_abs(*_if, tmp)> tmp ? 
//                 	tmp  / MHZ : rf_abs(*_if, tmp) / MHZ )   ; 
// #endif                

                return true;
            }
        }
        else
        {
            break;
        }
    }


    return false;
}
static bool rfBoard_more_mix_get(uint64_t rf, uint64_t _if, int64_t* lo1, int64_t* lo2) {
    bool ret = false;
    if (rf > P1_CHANNEL8_FREQ) {
        static const int64_t if_1_array[] = {
            12500ULL * MHZ,
            14500ULL * MHZ,
            18500ULL * MHZ,
        };

        int64_t if_2_freq = _if;
        int64_t lo_1_freq = 0;
        int64_t lo_2_freq = 0;
        int64_t pll_freq = 0;
        int i = rf < (50ULL * GHZ) ? 0 : 1;
        for (; i < 3; ++i) {
            lo_1_freq = rf - if_1_array[i];
            pll_freq = lo_1_freq / 2;
            if ((llabs(pll_freq - if_1_array[i]) > (15ULL * MHZ)) &&
                (pll_freq <= PLL1_MAX_FREQ)) {
                lo_2_freq = if_1_array[i] - if_2_freq;
                break;
            }
        }

        if ((i == 2) && (lo_2_freq == 0)) {
            log_error("Lo value is illegal!\n");
        }

        *lo1 = pll_freq; 
        if (fpga.adc_shift_val()) {
            lo_2_freq -= rf_fe_ctl.adc_freq_shift;
        }

        *lo2 = lo_2_freq;

        ret = true;
    }

    return ret;
}
static bool MixResult(int64_t f0, int64_t f1, int64_t f2, int64_t fi) {
    bool ret = false;
    int64_t val = (f0 + f1 - f2);

    if ((val > 0) && (llabs(val - fi) < (20UL * MHZ))) {
        // printf("%ld\n", val);
        ret = true;
    }

    return ret;
}

static int64_t MixResult2(int64_t f0, int64_t f1, int64_t f2, int64_t fi) {
    bool ret = false;
    int64_t val = (f0 - f1 - f2);

    if ((val > 0) && (llabs(val - fi) < (20UL * MHZ))) {
        // printf("%ld\n", val);
        ret = true;
    }

    return ret;
}

static bool MultGet(int order, int64_t *f_buf) {
    int64_t f0, f1, f2;
   for (int i = 0; i <= order; ++i) {
       for (int j = 0; j <= order - i; ++j) {
           int k = order - j - i;

           for (int a = 0; a < 3; ++a) {
               int b = a + 1;
               if (b >= 3) {
                   b -= 3;
               }
               int c = b + 1;
               if (c >= 3) {
                   c -= 3;
               }

               f0 = f_buf[a] * i;
               f1 = f_buf[b] * j;
               f2 = f_buf[c] * k;

               if (MixResult(f0, f1, f2, f_buf[2])) {
                   return true;
               }
               if (MixResult(f0, f1, f2, f_buf[2])) {
                   return true;
               }

               f1 = f_buf[c] * j;
               f2 = f_buf[b] * k;

               if (MixResult(f0, f1, f2, f_buf[2])) {
                   return true;
               }
               if (MixResult2(f0, f1, f2, f_buf[2])) {
                   return true;
               }
           }
       }
   }

   return false;
}


static bool sweep_loif(uint64_t rf, uint64_t *_if, uint64_t *_lo, bool is_shift)
{
    uint64_t div_freq = rf_fe_ctl.lf_div;
    bool range = ((rf <= div_freq) || (sweep_rx.range.stop <= div_freq))
    ||((rf > P1_CHANNEL6_FREQ) && (sweep_rx.range.stop > P1_CHANNEL6_FREQ));

    if(!range)
    {
        return false;
    }

    uint64_t lo_shift = is_shift ? (rf_fe_ctl.adc_freq_shift * 2) : 0;

    sweep_lo_set(rf, _if, _lo, is_shift);
    //回环校准时，不进行偏移调整
    if(cal.tx_offset())
    {
        return false;
    }

    if(rf <= 25ULL * MHZ)
    {
        return false;
    }


    uint64_t tmp = 0;
    //当 lo 的 N 次谐波落在 IF 的带内，则需要移动中频
    for(uint64_t i = 1; i <= 10; ++i)
    {
        if((tmp = *_lo * i) <= (P1_MAXIMUM_FREQ))
        {
        	tmp %= (*_if);
            if(	(tmp <= (is_shift ? lo_shift : (21ULL * MHZ))) ||
            	(rf_abs(*_if, tmp) <= (is_shift ? lo_shift : (21ULL * MHZ))) || 
            ((i > 1) && (rf_abs(tmp, rf) <= (is_shift ? lo_shift : (21ULL * MHZ))))
               )
            {
// #if __SIZEOF_POINTER__ == 4            	
//                 printf("[loif] -> rf: %llu, if: %llu, lo: %llu, is invalid: %llu\n", 
//                 	rf / MHZ,
//                 	*_if / MHZ,
//                 	*_lo / MHZ,
//                 	rf_abs(*_if, tmp) > tmp ? 
//                 	tmp  / MHZ : rf_abs(*_if, tmp) / MHZ ) ; 
// #else
//                 printf("[loif] -> rf: %lu, if: %lu, lo: %lu, is invalid: %lu\n", 
//                 	rf / MHZ,
//                 	*_if / MHZ,
//                 	*_lo / MHZ,
//                 	rf_abs(*_if, tmp)> tmp ? 
//                 	tmp  / MHZ : rf_abs(*_if, tmp) / MHZ )   ; 
// #endif                

                return true;
            }
        }
        else
        {
            break;
        }
    }

    if (rf > P1_CHANNEL8_FREQ) {
        int64_t lo_1_freq = 0;
        int64_t lo_2_freq = 0;        
        rfBoard_more_mix_get(rf, *_if, &lo_1_freq, &lo_2_freq);

        int64_t f0 = lo_1_freq;
        int64_t f1 = lo_2_freq;
        int64_t f2 = *_if;

        int64_t f_buf[] = {f0, f1, f2};

        for (int i = 3; i < 17; i += 1) {
            if (MultGet(i, f_buf)) {
                log_debug("%d order get Intermodulation\n", i);

                return true;
            }
        }        
    }


    return false;
}
static void lo_change(uint64_t rf, uint64_t *_if, uint64_t *_lo, bool is_shift)
{
    *_if = (rf_fe_ctl.version.hw >= RB_VER_18P6G1 && rf > P1_CHANNEL6_FREQ) ? 
    ADC_DEFAULT_IF_L6G : ADC_DEFAULT_IF;

    if((rf_fe_ctl.version.hw >= RB_VER_4G ) &&
    (rf_fe_ctl.version.hw <= RB_VER_6G)
    && !cal.tx_offset()){
        *_if = ADC_DEFAULT_IF_4G;
    }
    for(int i = 0; i < 6; ++i)
    {
        if(
            (!sweep_rfif(rf, _if, _lo, is_shift)) &&
            (!sweep_loif(rf, _if, _lo, is_shift))
          )
        {
            break;
        }
        else
        {
            *_if -= 25ULL * MHZ;
            sweep_lo_set(rf, _if, _lo, is_shift);
        }
    }
}

#endif

/**
 * @brief : AD9361 的本振无法完全休眠，为了避免发射本振对接收机的干扰，
 * 所以需要动态的调整发射本振的频率
 */
static void rfBoard_change_tx_lo(const uint64_t *rx_freq)
{
    if(*rx_freq <= P1_CHANNEL6_FREQ)
    {
        return;
    }

    static uint64_t tmp = 0;

    if((rf_abs((*rx_freq) % TX_F_1 , TX_F_1) <= (rf_fe_ctl.adc_freq_shift)) ||
       (((*rx_freq) % TX_F_1) <= (rf_fe_ctl.adc_freq_shift)))
       {
           if(tmp != TX_F_2)
           {
               tmp = TX_F_2;
               rfBoard_adc_txLo_freq_set(tmp);
            //    printf("rx:%llu, change tx to %llu\n", *rx_freq, TX_F_2);
           }
       }
    else if((rf_abs((*rx_freq) % TX_F_2 , TX_F_2) <= (rf_fe_ctl.adc_freq_shift)) ||
       (((*rx_freq) % TX_F_2) <= (rf_fe_ctl.adc_freq_shift)))
       {
           if(tmp != TX_F_1)
           {
               tmp = TX_F_1;
               rfBoard_adc_txLo_freq_set(tmp);
            //    printf("rx:%llu, change tx to %llu\n", *rx_freq, TX_F_1);
           }
       }
}
static bool rfBoard_is_hold_low_lo(bool is_rx)
{
    return is_rx ? rf_fe_ctl.rx_hold_low_lo : rf_fe_ctl.tx_hold_low_lo;
}
static void rfBoard_fft_dds_wave_reverse(bool ext_mult, bool hi_lo, bool positive)
{
    if (fpga.adc_shift_val()) {
        if(ext_mult){
            if(hi_lo){
                if(positive){
                    rf_fe_ctl.fft_dds_reverse = false;
                    rf_fe_ctl.iq_reverse = true;
                }else{
                    rf_fe_ctl.fft_dds_reverse = true;
                    rf_fe_ctl.iq_reverse = true;
                }
            }else{
                if(positive){
                    rf_fe_ctl.fft_dds_reverse = true;
                    rf_fe_ctl.iq_reverse = false;
                }else{
                    rf_fe_ctl.fft_dds_reverse = false;
                    rf_fe_ctl.iq_reverse = false;
                }            
            }
        }else{
            if(positive){
                rf_fe_ctl.fft_dds_reverse = false;
                rf_fe_ctl.iq_reverse = false;
            }else{
                rf_fe_ctl.fft_dds_reverse = true;
                rf_fe_ctl.iq_reverse = false;
            }        
        }
    } else {
        if (ext_mult && hi_lo) {
            rf_fe_ctl.iq_reverse = true;
        } else {
            rf_fe_ctl.iq_reverse = false;
        }
    }

    fpga.iq_reverse();
}
/**
 * @brief We will use one more mix when RF is out if 34GHz
 * 
 * @param sweep : sweep object
 * @param if_ : input IF
 * @param rf : input RF
 */
static void rfBoard_more_mix_set(fe_sweep_t *sweep, uint64_t rf, uint64_t _if) {

    int64_t lo_1_freq = 0;
    int64_t lo_2_freq = 0;

    if (rfBoard_more_mix_get(rf, _if, &lo_1_freq, &lo_2_freq)) {
        sweep->protocol.p1_lo = lo_1_freq; 
        sweep->protocol.p2_rx_rf = lo_2_freq;

        log_debug("rf: %llu, set lo_1: %llu, lo_2: %llu\n", 
        rf, sweep->protocol.p1_lo, sweep->protocol.p2_rx_rf);
    }
}
static void rfBoard_adc_rx_freq_set(uint64_t *rx_freq, uint64_t *tx_freq)
{
    bool is_mulit = false;
    bool positive = false;
    uint64_t rx_tmp = 0;

    rf_fe_ctl.rx_hold_low_lo = false;
    rf_fe_ctl.is_mix = false;
    rfBoard_change_tx_lo(rx_freq);
    uint32_t div_freq = rf_fe_ctl.lf_div;
    if((*rx_freq <= div_freq) || (sweep_rx.range.stop <= div_freq))
    {
#if USE_OFFSET_MODE        
        uint64_t shift = 0;
        uint64_t rx_tmp = *rx_freq;
        uint8_t  overflow_cnt = 0;
        do{
            uint32_t base_tx_freq = ADC_DEFAULT_IF - shift - rx_tmp;
            if(fpga.adc_shift_val())
            {
                base_tx_freq += rf_fe_ctl.adc_freq_shift;
                rf_fe_ctl.is_rx_low_lo = true;
            }     
            *tx_freq =  base_tx_freq;
            *rx_freq = ADC_DEFAULT_IF - shift;   
            shift +=  20 * MHZ;   
        }
        while((rfBoard_rx_tx_lo_check(tx_freq, rx_freq) == false) &&
         (overflow_cnt++ < 5) && (rx_tmp > 20 * MHZ));
#elif USE_NORMAL_MODE
        rf_fe_ctl.is_rx_low_lo = true;
        *tx_freq =  ADC_DEFAULT_IF - *rx_freq + rf_fe_ctl.adc_freq_shift;
        *rx_freq = ADC_DEFAULT_IF; 
#else
        rf_fe_ctl.is_rx_low_lo = rf_fe_ctl.version.hw < RB_VER_4G ? false : true;
        rf_fe_ctl.rx_hold_low_lo = rf_fe_ctl.version.hw < RB_VER_4G ? true : false;
        rf_fe_ctl.is_mix = true;
        rx_tmp = *rx_freq;
        lo_change(rx_tmp, rx_freq, tx_freq, fpga.adc_shift_val());

        if (rf_fe_ctl.version.hw >= RB_VER_43G) {
            rf_fe_ctl.is_rx_low_lo = false;
        }
#endif        
    }
    else if((*rx_freq > P1_CHANNEL6_FREQ) && (sweep_rx.range.stop > P1_CHANNEL6_FREQ))
    {
#if USE_OFFSET_MODE        
        uint64_t shift = 0;
        uint64_t rx_tmp = *rx_freq;
        uint8_t  overflow_cnt = 0;
        do
        {
            uint64_t base_tx_freq = rx_tmp - (ADC_DEFAULT_IF - shift);

            rf_fe_ctl.is_rx_low_lo = true;
            // if((rx_tmp > P1_MIX_DIV_FREQ1) && (rx_tmp <= P1_MIX_DIV_FREQ2))
            // {
            //     base_tx_freq = rx_tmp + (ADC_DEFAULT_IF - shift);

            //     rf_fe_ctl.is_rx_low_lo = false;
            // }

            if(fpga.adc_shift_val())
            {
                base_tx_freq -= rf_fe_ctl.adc_freq_shift;  
            }

            if(rx_tmp <= P1_MIX_DIV_FREQ2)
            {
                *tx_freq = base_tx_freq;
            }
            else
            {
                *tx_freq = base_tx_freq / 2;
                is_mulit = true;
            }
            *rx_freq = ADC_DEFAULT_IF - shift;
            shift += 20 * MHZ;
        }
        while((rfBoard_rx_tx_lo_check(tx_freq, rx_freq) == false) &&
        (overflow_cnt++ < 5));
#elif USE_NORMAL_MODE
        rf_fe_ctl.is_rx_low_lo = true;
        *tx_freq =  *rx_freq - ADC_DEFAULT_IF - rf_fe_ctl.adc_freq_shift;

        if(*rx_freq > P1_MIX_DIV_FREQ2)
        {
            *tx_freq /= 2;
            is_mulit = true;
        }       

        *rx_freq = ADC_DEFAULT_IF; 
#else     
        rf_fe_ctl.is_rx_low_lo = true;
        rf_fe_ctl.is_mix = true;
        rx_tmp = *rx_freq;

        if(rf_fe_ctl.version.hw < RB_VER_18P6G1){
            if(*rx_freq > P1_MIX_DIV_FREQ2){
                is_mulit = true;
            }
        }else if(*rx_freq <= P1_MIX_DIV_FREQ3){
            rf_fe_ctl.is_rx_low_lo = false;
        }

        if (rf_fe_ctl.version.hw == RB_VER_43G) {
            if (*rx_freq > P1_MIX_DIV_FREQ4) {
                is_mulit = true;

                if (*rx_freq <= P1_MIX_DIV_FREQ5) {
                    rf_fe_ctl.is_rx_low_lo = false;
                }
            }
        }        
        lo_change(rx_tmp, rx_freq, tx_freq, fpga.adc_shift_val());
#endif        
    }
    if(rf_fe_ctl.version.hw < RB_VER_4G){
        rfBoard_fe_lo_double(&sweep_rx, is_mulit);
    }
    
    rfBoard_rx_lo_freq(&sweep_rx, *tx_freq);
    rfBoard_more_mix_set(&sweep_rx, rx_tmp, *rx_freq);

    if((fpga.adc_shift_val()) &&
       (*tx_freq == 0))
    {
        *rx_freq -= rf_fe_ctl.adc_freq_shift;
        rf_fe_ctl.is_rx_low_lo = true;
        if(*rx_freq < 70UL * MHZ)
        {
            *rx_freq += 2 * rf_fe_ctl.adc_freq_shift;
            rf_fe_ctl.is_rx_low_lo = false;
        }
    }

    //get mix freq is positive or negative.
    if(rf_fe_ctl.is_mix){
        int64_t real_lo = (*tx_freq) * (is_mulit ? 2 : 1);
        int64_t real_rf = rx_tmp;
        int64_t real_if = *rx_freq;
        int64_t diff = real_lo - real_rf;
        if(diff < 0){
            diff = -diff;
        }
        if(diff > real_if){
            positive = true;
        }

        // log_debug("lo = %lld, rf = %lld, if = %lld, diff = %lld, positive = %d\n",
        // real_lo, real_rf, real_if, diff, positive);
    }    

    rfBoard_fft_dds_wave_reverse(rf_fe_ctl.is_mix, !rf_fe_ctl.is_rx_low_lo, positive);

    static int8_t lo_tmp = -1;

    if((fpga.adc_shift_val()) &&
    (lo_tmp != rf_fe_ctl.is_rx_low_lo))
    {
        lo_tmp = rf_fe_ctl.is_rx_low_lo;
        fpga.change_dds_freq(rf_fe_ctl.adc_freq_shift);
    }

    if(*rx_freq % 2 != 0)
    {
        *rx_freq += 1;
    }    
}
static sweep_freq_t rfBoard_current_freq(bool is_rx)
{
    rfBoard.dma_mutex_get();
    sweep_freq_t freq = is_rx ? sweep_rx_ctl.current_freq : sweep_tx_ctl.current_freq;
    rfBoard.dma_mutex_release();

    return freq;
}
static float rfBoard_current_amp(bool is_rx, int is_p1)
{
    float board_gain = rf_fe_ctl.board_rx_p1_gain;

    if(is_p1 == 0)
    {
        is_p1 = rf_fe_ctl.p1->is_enable == true ? PORT_1 : PORT_2;
    }
    if(is_rx == true)
    {
        board_gain = is_p1 == PORT_1 ? rf_fe_ctl.board_rx_p1_gain : rf_fe_ctl.board_rx_p2_gain;
    }
    else 
    {
        board_gain = is_p1 == PORT_1 ? rf_fe_ctl.board_tx_p1_gain : rf_fe_ctl.board_tx_p2_gain;
    }

    // INFO("%s board gain = %f\n", is_p1 == 1 ? "p1" : "p2", board_gain);

    return board_gain;
}

static float rfBoard_adc_gain(bool is_rx, int is_p1)
{
    float board_gain = rf_fe_ctl.adc_rx_p1_gain;

    if(is_p1 == 0)
    {
        is_p1 = rf_fe_ctl.p1->is_enable == true ? PORT_1 : PORT_2;
    }
    if(is_rx == true)
    {
        board_gain = is_p1 == PORT_1 ? rf_fe_ctl.adc_rx_p1_gain : rf_fe_ctl.adc_rx_p2_gain;
    }
    else 
    {
        board_gain = is_p1 == PORT_1 ? rf_fe_ctl.adc_tx_p1_gain : rf_fe_ctl.adc_tx_p2_gain;
    }

    // INFO("%s adc gain = %f\n", is_p1 == 1 ? "p1" : "p2", board_gain);

    return board_gain;
}
static bool rfBoard_vco_lock_det(bool need_check)
{
    uint16_t cnt_delay = 1000;
    bool ret = true;

    rfBoard_read();
    if(need_check)
    {
        // log_debug("1. lock: %d\n", rf_fe_ctl.version.lock_status);
        while((rf_fe_ctl.version.lock_status & 0x03) && (--cnt_delay)) {
            usleep(220);
            rfBoard_read();             
            // log_debug("2. lock: %d\n", rf_fe_ctl.version.lock_status);
        }         
        if(cnt_delay == 0)
        {
            log_error("vco unlock!-> %x\n", rf_fe_ctl.version.lock_status);
            
            ret = false;
        }        
    }

    return ret;
}
#define G_TB_SIZE (11)
const real_gain_tb l500m_tb[G_TB_SIZE] = 
{
    {20,  -1,  0},//+20
    {20,  -1,  10},//+10
    {10,  -1,  10},//0
    {0,  -1,  10},//-10
    {10,  0,  10},//-20
    { 0,  0,  10},//-30
    { 0,  0,  20},//-40
    { 0,  0,  30},//-50
    { 0,  1,  20},//-60
    { 0,  1,  30},//-70
    { 0,  1,  30},//-80
};
const real_gain_tb mix4g_tb[G_TB_SIZE] = 
{
    {30,  -1,  0},//+20
    {20,  -1,  0},//+10
    {10,  -1,  0},//0
    {10,  -1,  10},//-10
    {10,  -1,  20},//-20
    { 0,  -1,  20},//-30
    { 0,  0,  10},//-40
    { 0,  0,  20},//-50
    { 0,  0,  30},//-60
    { 0,  1,  20},//-70
    { 0,  1,  30},//-80
};
const real_gain_tb th4g_tb[G_TB_SIZE] = 
{
    {30,  -1,  0},//+20
    {20,  -1,  0},//+10
    {10,  -1,  0},//0
    {10,  -1,  10},//-10
    {10,  -1,  20},//-20
    { 0,  -1,  20},//-30
    { 0,  0,  10},//-40
    { 0,  0,  20},//-50
    { 0,  0,  30},//-60
    { 0,  1,  20},//-70
    { 0,  1,  30},//-80
};
const real_gain_tb l6g_tb[G_TB_SIZE] = 
{
    {30,  -1,  0},//+20
    {20,  -1,  0},//+10
    {10,  -1,  0},//0
    {0,  -1,  0},//-10
    {10,  0,  0},//-20
    { 0,  0,  0},//-30
    { 0,  0,  10},//-40
    { 0,  0,  20},//-50
    { 0,  1,  10},//-60
    { 0,  1,  20},//-70
    { 0,  1,  30},//-80
};
const real_gain_tb g6g_tb[G_TB_SIZE] = 
{
    {30,  0,  0},//+20
    {20,  0,  0},//+10
    {10,  0,  0},//0
    { 0,  0,  0},//-10
    { 0,  0,  10},//-20
    { 0,  0,  20},//-30
    { 0,  0,  30},//-40
    { 0,  1,  20},//-50
    { 0,  1,  30},//-60
    { 0,  1,  30},//-70
    { 0,  1,  30},//-80
};
static void rfBoard_input_limit(input_limit_t *l)
{
    if(!rfBoard.gain_limit_stat())
    {
        return;
    }
    
    bool start = false;

    rf_fe_ctl.limit = *l;
    
    // printf("field.h = %d, l = %d,rssi.h = %d, l = %d, hfree = %d, lfree = %d\n", 
    // rf_fe_ctl.limit.field.h, rf_fe_ctl.limit.field.l,
    // rf_fe_ctl.limit.rssi.h, rf_fe_ctl.limit.rssi.l,
    // rf_fe_ctl.is_limit_hfree, rf_fe_ctl.is_limit_lfree);

#if EXT_AMP_AUTO
    //when input power is back to the range of field, we should check lna
    if((!sweep_rx.p1.is_gain_ext_manual) && 
    (rf_fe_ctl.full_auto_gain_tb.lna > (rfBoard.adc_freq() > P1_CHANNEL6_FREQ ? 0 : -1))
    && (rf_fe_ctl.limit.field.h))
    {
        rf_fe_ctl.is_limit_hfree = true;
    }
#endif    

    if((rf_fe_ctl.limit.field.h | rf_fe_ctl.limit.rssi.h) && rf_fe_ctl.is_limit_hfree)
    {
        start = true;
    }

    if((rf_fe_ctl.limit.field.l & rf_fe_ctl.limit.rssi.l) && rf_fe_ctl.is_limit_lfree)
    {
        start = true;
    }

    if(start)
    {
        rfBoard_rx_thread_start();
    }
}
static void rfBoard_refresh_limit_flag(void)
{
    rf_fe_ctl.is_limit_hfree = true;
    rf_fe_ctl.is_limit_lfree = true;
}
static bool rfBoard_gain_limit_stat(void)
{
    return sweep_rx.p1.is_auto_gain;
}
static void rx_index2tb(const uint64_t *cur_freq)
{
    // static bool exgain_manual2auto = false;
    // printf("is auto:%d\n", sweep_rx.p1.is_auto_gain);
    if(sweep_rx.p1.is_auto_gain == true)
    {
        // if(rf_fe_ctl.limit.rssi.h | rf_fe_ctl.limit.fft.h | rf_fe_ctl.limit.field.h)
        if(rf_fe_ctl.limit.field.h | rf_fe_ctl.limit.rssi.h)
        // if(rf_fe_ctl.limit.rssi.h)
        {

        #if EXT_AMP_AUTO
            if((!sweep_rx.p1.is_gain_ext_manual) && (rf_fe_ctl.full_auto_gain_tb.lna > ((*cur_freq) > P1_CHANNEL6_FREQ ? 0 : -1))
            && (rf_fe_ctl.limit.field.h))
            {
                rf_fe_ctl.full_auto_gain_tb.lna -= 1;
                rf_fe_ctl.is_limit_lfree = true;
            }
            else 
        #endif
        /**
         * @note : 当接受频率小于 15MHz 时，会出现本振泄漏。
         * 为了避免本振泄漏而导致 9361 误判，所以需要先减小 9361 增益而降低本振泄漏的严重程度
         */
            if((*cur_freq < (15 * MHZ)) &&
             (!sweep_rx.p1.is_gain_in_manual) &&
             (rf_fe_ctl.full_auto_gain_tb.adc_gain > 10))
            {
                rf_fe_ctl.full_auto_gain_tb.adc_gain -= 10;
                rf_fe_ctl.is_limit_lfree = true;
            }
            else if((!sweep_rx.p1.is_att_ext_manual) && 
            (rf_fe_ctl.full_auto_gain_tb.att < 30))
            {
                rf_fe_ctl.full_auto_gain_tb.att += 10;
                rf_fe_ctl.is_limit_lfree = true;
            }            
            else if((!sweep_rx.p1.is_gain_in_manual) && (rf_fe_ctl.full_auto_gain_tb.adc_gain > 0))
            {
                rf_fe_ctl.full_auto_gain_tb.adc_gain -= 10;
                rf_fe_ctl.is_limit_lfree = true;
            }            
            else
            {
                rf_fe_ctl.is_limit_hfree = false;
            }

            rf_fe_ctl.limit.rssi.h = false;
            rf_fe_ctl.limit.fft.h = false;
            rf_fe_ctl.limit.field.h = false;
        }
        else if(rf_fe_ctl.limit.field.l && rf_fe_ctl.limit.rssi.l)
        // else if(rf_fe_ctl.limit.rssi.l)
        {
            rf_fe_ctl.limit.rssi.l = false;
            rf_fe_ctl.limit.fft.l = false;
            rf_fe_ctl.limit.field.l = false;

            if( (*cur_freq < (15 * MHZ)) &&
                (!sweep_rx.p1.is_att_ext_manual) && 
            (rf_fe_ctl.full_auto_gain_tb.att > (sweep_rx.p1.is_limit ? sweep_rx.p1.att_limit : 0)) &&
               (rf_fe_ctl.full_auto_gain_tb.adc_gain >= 10))
            {
                rf_fe_ctl.full_auto_gain_tb.att -= 10;
                rf_fe_ctl.is_limit_hfree = true;
            }                    
            else if((!sweep_rx.p1.is_gain_in_manual) &&
            (rf_fe_ctl.full_auto_gain_tb.adc_gain < (sweep_rx.p1.is_limit ? sweep_rx.p1.gain_in_limit : 30)))
            {
                rf_fe_ctl.full_auto_gain_tb.adc_gain += 10;
                rf_fe_ctl.is_limit_hfree = true;
            }   
            else if((!sweep_rx.p1.is_att_ext_manual) && (rf_fe_ctl.full_auto_gain_tb.att > (sweep_rx.p1.is_limit ? sweep_rx.p1.att_limit : 0)))
            {
                rf_fe_ctl.full_auto_gain_tb.att -= 10;
                rf_fe_ctl.is_limit_hfree = true;
            }          
        #if EXT_AMP_AUTO
            /**
             * @note: 这里将增加 AMP 的值限制在 0,也就是说只能调整衰减器
             * 这是因为放大器的增益在部分频率很高，而 9361 rssi 动态范围又很低
             * 就会造成增益逻辑震荡（打开放大器过载，减少放大器又太弱，如此反复）
             */            
            else if((!sweep_rx.p1.is_gain_ext_manual) && 
            (rf_fe_ctl.full_auto_gain_tb.lna < (sweep_rx.p1.is_limit ? sweep_rx.p1.gain_ext_limit : 0)))
            {
                rf_fe_ctl.full_auto_gain_tb.lna += 1;
                rf_fe_ctl.is_limit_hfree = true;
            }
        #endif
            else
            {
                rf_fe_ctl.is_limit_lfree = false;
            }
        }

        rf_fe_ctl.cur_tb = rf_fe_ctl.full_auto_gain_tb;
    }
    else
    {
        if(sweep_rx.p1.gain > (G_TB_SIZE - 1))
        {
            sweep_rx.p1.gain = (G_TB_SIZE - 1);
        }
        else if(sweep_rx.p1.gain < 0)
        {
            sweep_rx.p1.gain = 0;
        }

        const real_gain_tb * tb = g6g_tb;
        if(*cur_freq <= P1_CHANNEL6_FREQ)
        {
            uint32_t div_freq = rf_fe_ctl.lf_div;
            if(*cur_freq <= div_freq)
            {
                tb = (rf_fe_ctl.version.hw >= RB_VER_4G) ? mix4g_tb : l500m_tb;
            }
            else
            {
                tb = (rf_fe_ctl.version.hw >= RB_VER_4G) ? th4g_tb : l6g_tb;
            }
        }

        rf_fe_ctl.cur_tb = tb[(int)sweep_rx.p1.gain];
    }

    if(!sweep_rx.p1.is_att_ext_manual)
    {
        sweep_rx.p1.att_ext = rf_fe_ctl.cur_tb.att;
        if((sweep_rx.p1.is_limit) && (sweep_rx.p1.att_ext < sweep_rx.p1.att_limit))
        {
            sweep_rx.p1.att_ext = sweep_rx.p1.att_limit;
        }
    }

    if(!sweep_rx.p1.is_gain_ext_manual)
    {
        //when manual preamp switch back to auto, preamp value should be checked
        //!bug: but this logic will made SPEC mode confuse.
        //for example: when REF is -80 dBm, preamp is set 40dB in manual mode,and then switch back to auto mode
        // the below logic will made preamp become 20dB.

        // if((rf_fe_ctl.cur_tb.lna > (sweep_rx.p1.is_limit ? sweep_rx.p1.gain_ext_limit : 0))
        // && exgain_manual2auto)
        // {
        //     exgain_manual2auto = false;
        //     rf_fe_ctl.cur_tb.lna = 0;
        // }
        sweep_rx.p1.gain_ext = rf_fe_ctl.cur_tb.lna;
        if(sweep_rx.p1.is_limit && (sweep_rx.p1.gain_ext > sweep_rx.p1.gain_ext_limit))
        {
            sweep_rx.p1.gain_ext = sweep_rx.p1.gain_ext_limit;
        }        
    }else{
        // exgain_manual2auto = true;
    }

    if(!sweep_rx.p1.is_gain_in_manual)
    {
        sweep_rx.p1.gain_in = rf_fe_ctl.cur_tb.adc_gain;
        if(sweep_rx.p1.is_limit && (sweep_rx.p1.gain_in > sweep_rx.p1.gain_in_limit))
        {
            sweep_rx.p1.gain_in = sweep_rx.p1.gain_in_limit;
        }        
    }

    if(((*cur_freq) > P1_CHANNEL6_FREQ) && (rf_fe_ctl.rx_request_gain < 0))
    {
        sweep_rx.p1.gain_ext = 0;
    }
    // 这段代码放在这里似乎没有什么作用，反而会导致前面对前置放大的错误控制
    // else
    // {
    //     sweep_rx.p1.gain_ext = rf_fe_ctl.rx_request_gain;
    // }

    if(!sweep_rx.p1.is_enable || !sweep_rx.p2.is_enable)
    {
        sweep_rx.p2.att_ext = sweep_rx.p1.att_ext;
        sweep_rx.p2.gain_ext = sweep_rx.p1.gain_ext;
        sweep_rx.p2.gain_in = sweep_rx.p1.gain_in;
    }


    rf_fe_ctl.cur_tb.att = sweep_rx.p1.att_ext;
    rf_fe_ctl.cur_tb.lna = sweep_rx.p1.gain_ext;
    rf_fe_ctl.cur_tb.adc_gain = sweep_rx.p1.gain_in;

    // printf("att:%d, lna = %d, gain = %d\n", rf_fe_ctl.cur_tb.att,
    // rf_fe_ctl.cur_tb.lna, rf_fe_ctl.cur_tb.adc_gain);
}

extern void fpga_dma_release(void);
static void *thread_rx(void *parameter)
{
#if ADC_LOCK_TIME_DBG
    struct timeval start;
    struct timeval end;
    uint8_t   time_count = 0;
    uint64_t    total_lock_time = 0;
    uint32_t    total_lock_cnt = 0;

    gettimeofday(&start, NULL);
#endif 
    uint16_t sweep_point = 1;
    while(1)
    { 
        #if ADC_LOCK_TIME_DBG
         unsigned long timer = 0; 
         gettimeofday(&start, NULL);
        #endif          
        rfBoard.dma_mutex_get();
        sweep_rx_ctl.is_changing = false;
        sweep_rx_ctl.current_freq.cur_freq = sweep_rx.range.start + 
        sweep_rx_ctl.step * (uint64_t)sweep_rx_ctl.cur_point;  
        sweep_point = sweep_rx_ctl.point;  
        rfBoard.dma_mutex_release();   

        sweep_rx.p1.freq = sweep_rx_ctl.current_freq.cur_freq;
        sweep_rx.p2.freq = sweep_rx_ctl.current_freq.cur_freq;     
        //stop data transfer
        axidma.data_control(true, false);

        rfBoard_adc_rx_portSelect(sweep_rx_ctl.current_freq.cur_freq);           
        
        uint64_t rx_freq = sweep_rx_ctl.current_freq.cur_freq;
        uint64_t tx_freq = 0;

        rfBoard_adc_rx_freq_set(&rx_freq, &tx_freq); 
      
        if(sweep_rx_ctl.is_changing == false)
        {
            INFO("str = %lld, stop = %lld, cur = %llu, lo = %llu, if = %llu\n", sweep_rx_ctl.current_freq.str, sweep_rx_ctl.current_freq.stop, 
            sweep_rx_ctl.current_freq.cur_freq, tx_freq, rx_freq);
        }

        rfBoard_transfer_start(&sweep_rx.protocol);
        if(rfBoard_adc_rxLo_freq(rx_freq) == true)
        {     
            fpga.change_dds_freq(0);
            sweep_rx_ctl.current_freq.cur_freq = sweep_rx_ctl.current_freq.cur_freq;

            rx_index2tb(&sweep_rx_ctl.current_freq.cur_freq);
            if(sweep_rx.p1.is_enable == true)
            {
                rfBoard_amp_set(false, rx_freq, &sweep_rx.p1, &sweep_rx);
            }
                
            if(sweep_rx.p2.is_enable == true)
            {
                rfBoard_amp_set(false, rx_freq, &sweep_rx.p2, &sweep_rx);
            }

            rfBoard_vco_lock_det(tx_freq);
            

            sweep_rx_ctl.has_locked = true;

            fpga.rst_cic();
            //start data transfer
            axidma.data_control(true, true);
            axidma.ref_time();
            fpga.ui_det_accumulate();
#if ADC_LOCK_TIME_DBG
            gettimeofday(&end, NULL);
            timer = 1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec;

            total_lock_cnt += 1;
            total_lock_time += timer;

            DEBUG("lock took %luus, avg = %llu\n", timer, total_lock_time / total_lock_cnt);
#endif                
        }
        else
        {
            ERR("ad9361 unlocked!\n");
        }

        rfBoard.dma_mutex_get();
        if((sweep_rx_ctl.is_changing == false) && 
           (++sweep_rx_ctl.cur_point > sweep_point - 1))
        {
            sweep_rx_ctl.cur_point = 0;
            if((sweep_rx_ctl.loop_cnt) && (--sweep_rx_ctl.loop_cnt == 0))
            {
                rfBoard.dma_mutex_release();
                break;
            }
        }  
        if(sweep_point <= 1)
        {
            rfBoard.dma_mutex_release();
            break;
        }
        rfBoard.dma_mutex_release();

        if(sem_wait(&sweep_rx_ctl.next_point) != 0)
        {
            ERR("sem wait error!\n");
        }
        sweep_rx_ctl.has_locked = false;
        usleep(sweep_rx.range.delay);
    }
    sweep_rx_ctl.is_running = false;

    int status = pthread_detach(sweep_rx_ctl.handle);
    ASSERT(status == 0);      
    
    return 0;
}
static void rfBoard_start_next_point(bool is_rx)
{
    sem_t *sem = is_rx ? &sweep_rx_ctl.next_point :
    &sweep_tx_ctl.next_point;

    if(sem_post(sem) != 0)
    {
        ERR("sem post error!\n");
    }
}
static uint16_t rfBoard_sweep_point_get(bool is_rx)
{
    if(!rfBoard.is_normal())
    {
        return 1;
    }
    return is_rx ? sweep_rx_ctl.point :
    sweep_tx_ctl.point;
}
static bool rfBoard_has_locked(bool is_rx)
{
    return is_rx ? sweep_rx_ctl.has_locked :
    sweep_tx_ctl.has_locked;
}
static bool rfBoard_is_changing(bool is_rx)
{
    return is_rx ? sweep_rx_ctl.is_changing : sweep_tx_ctl.is_changing;
}
static void rfBoard_lock_clear(bool is_rx)
{
    if(is_rx == true)
    {
        sweep_rx_ctl.has_locked = false;
    }
    else
    {
        sweep_tx_ctl.has_locked = false;
    }

}
static void rfBoard_sweep_mode_set(fe_sweep_t *sweep);
static void rfBoard_tx_thread_start(void)
{
    if(!rfBoard.is_normal())
    {
        return;
    }
    fpga.adc_tx_source_select(0xff);
    rfBoard_sweep_mode_set(&sweep_tx);
    if(sweep_tx_ctl.is_running == false)
    {
        rfBoard_adc_tx_power(false);
        sweep_tx_ctl.is_running = true;

        pm.hit_custom_up(true);
        if(pthread_create(&sweep_tx_ctl.handle,NULL,thread_tx,NULL) != 0)
        {
            ERR("create IQ child thread error!\n");
            ASSERT(0);
        }
        int status = pthread_detach(sweep_tx_ctl.handle);
        ASSERT(status == 0);

        
        sweep_tx_ctl.has_started = true;
    }
}
static void rfBoard_tx_thread_stop(void)
{
    rfBoard_fe_sleep();
    pm.hit_custom_up(false);
    sweep_tx_ctl.has_started = false;
    sweep_tx_ctl.is_running = false;
}
static void rfBoard_rx_thread_stop(void)
{
    INFO("running status = %d\n", sweep_rx_ctl.is_running);
    if(sweep_rx_ctl.is_running == true)
    {
        if(pthread_cancel(sweep_rx_ctl.handle) == 0)
        {
            void *res;
            INFO("waiting for rx thread exit...\n");
            if(pthread_join(sweep_rx_ctl.handle, &res))
            {
                perror("can not join rx sweep thread!");
            }
            INFO("waiting for rx thread exit done.\n");
        }
        else 
        {
            perror("can not cancel rx sweep thread!");
        }
       
        sweep_rx_ctl.is_running = false;
    }
    sweep_rx_ctl.has_started = false;
    rfBoard_fe_sleep();
}
static void rfBoard_rx_bw_refresh(void)
{
    rf_fe_ctl.p1 = &sweep_rx.p1;
    rf_fe_ctl.p2 = &sweep_rx.p2;
    rf_fe_ctl.protocol = &sweep_rx.protocol;    
    if(rf_fe_ctl.rx_bw_reset && !usb3.is_running())
    {
        rf_fe_ctl.rx_bw_reset = false;
        fpga.ui_bw_set(sweep_rx.bw);
    }    
}
static bool rfBoard_rx_thread_start(void)
{
    bool b_return = true;

    if(!rfBoard.is_normal())
    {
        return false;
    }
    rfBoard_adc_sleep(false);

    if (!usb3.is_running()) {
        fpga.adc_rx_rst();
    }
    
    // INFO("thread status = %d, addr = %p\n", sweep_rx_ctl.is_running, &sweep_rx_ctl.is_running);
    rfBoard_rx_bw_refresh();
    rfBoard_sweep_mode_set(&sweep_rx);
    mutex_get(&rf_fe_ctl.mtx_rx_str);
    if(sweep_rx_ctl.is_running == false)
    {
        // INFO("************start**************\n");
        rfBoard_adc_rx_power(false);
        int status = 0;
        sweep_rx_ctl.is_running = true;

        pthread_attr_t  attr;

        attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO - 2);

        if((status = pthread_create(&sweep_rx_ctl.handle, &attr, thread_rx, NULL)) != 0)
        {
            ERR("create IQ child thread error! -> %s\n", errorGet(status));
            ASSERT(0);
            b_return = false;
        }
        
        sweep_rx_ctl.has_started = true;
    }
    int ret = pthread_mutex_unlock(&rf_fe_ctl.mtx_rx_str);
    assert(!ret);

    return b_return;
}
static void rfBoard_dmamutex_get(void)
{
    mutex_get(&rf_fe_ctl.mutex_data);    
}
static void rfBoard_dmamutex_release(void)
{
    if(pthread_mutex_unlock(&rf_fe_ctl.mutex_data) != 0)
    {
        perror("unlock mutex failed!");
    }
}
static uint8_t rfBoard_fe_att_ref(uint8_t val,  bool is_set, bool is_p1)
{
    if(!rfBoard.is_normal())
    {
        return 0;
    }
    fe_port_t *port = is_p1 == true ? rf_fe_ctl.p1 : rf_fe_ctl.p2;
    protocol_t *protocol = &sweep_rx.protocol;

    uint8_t att_val = 0;
    if(is_set == false)
    {
        goto quick_exit;
    }
    int8_t att_threshold = RF_FE_ATT_MAXIMUM;
    
    if(val > att_threshold)
    {
        return 0;
    }
    port->att_ext = val;
    
    rfBoard_fe_att(protocol, port, val);
    rfBoard_transfer(protocol);

    if(protocol->p1_mode == RFIC_MODE_RX)
    {
        float *board_gain = is_p1 == true ? &rf_fe_ctl.board_rx_p1_gain : &rf_fe_ctl.board_rx_p2_gain;
        float *iner_gain = is_p1 == true ? &rf_fe_ctl.adc_rx_p1_gain : &rf_fe_ctl.adc_rx_p2_gain;

        *board_gain = *iner_gain - port->att_ext + port->gain_ext * 20;

        INFO("set fe att = %d, iner gain = %f\n", val, *iner_gain);
    }
    else 
    {
        float *board_gain = is_p1 == true ? &rf_fe_ctl.board_tx_p1_gain : &rf_fe_ctl.board_tx_p2_gain;
        float *iner_gain = is_p1 == true ? &rf_fe_ctl.adc_tx_p1_gain : &rf_fe_ctl.adc_tx_p2_gain;

        *board_gain = *iner_gain - port->att_ext;       
    }
    
quick_exit:
    att_val = is_p1 == true ? protocol->p1_att : protocol->p2_att;
  
    return att_val / 2;
}
static float rfBoard_fe_amp(uint8_t val,  bool is_set, bool is_p1)
{
    if(val > ADC_RX_GAIN_MAXIMUM)
    {
        return 0;
    }
    float gain;
    fe_port_t *port = is_p1 == true ? rf_fe_ctl.p1 : rf_fe_ctl.p2;
    bool is_channel1 = is_p1 == true ? false : true;
    // protocol_t *protocol = rf_fe_ctl.protocol;
    protocol_t *protocol = &sweep_rx.protocol;
    if(is_set == false)
    {
        goto quick_exit;
    } 

    int8_t att_threshold = RF_FE_ATT_MAXIMUM;
    uint8_t att = is_p1 == true ? protocol->p1_att : protocol->p2_att;

    att /= 2;

    if(protocol->p1_mode == RFIC_MODE_RX)
    {
        float *board_gain = is_p1 == true ? &rf_fe_ctl.board_rx_p1_gain : &rf_fe_ctl.board_rx_p2_gain;
        float *iner_gain = is_p1 == true ? &rf_fe_ctl.adc_rx_p1_gain : &rf_fe_ctl.adc_rx_p2_gain;

        val += cal.rx_basic_amp();        
        *iner_gain = val;
        rfBoard_adc_rx_gain(val, 0, is_channel1);

        *board_gain = *iner_gain - att + port->gain_ext * 20;

        INFO("set fe gain = %d, current gain = %f\n", 
        val, *board_gain);
    }
    else 
    {
        rfBoard_adc_tx_gain(val - ADC_TX_MINIMUM, is_channel1);
    }   

quick_exit:
    if(protocol->p1_mode == RFIC_MODE_RX)
    {
        float *iner_gain = is_p1 == true ? &rf_fe_ctl.adc_rx_p1_gain : &rf_fe_ctl.adc_rx_p2_gain;

        gain = *iner_gain;
    }
    else 
    {
        float *iner_gain = is_p1 == true ? &rf_fe_ctl.adc_tx_p1_gain : &rf_fe_ctl.adc_tx_p2_gain;
     
        gain = *iner_gain;
    }
    
    return gain;
}
static int8_t rfBoard_rx_ext_amp(int8_t val, bool is_set, uint8_t port)
{
    protocol_t *protocol =  rf_fe_ctl.protocol;
    if(is_set == false)
    {
        goto quick_exit;
    }
    rfBoard_fe_gain(protocol, NULL, val);
    rfBoard_transfer(protocol);

quick_exit:
    return port == PORT_1 ? rf_fe_ctl.rx_amp1_status : rf_fe_ctl.rx_amp2_status;
}
static uint8_t rfBorad_rx_port_get(void)
{
    return sweep_rx.mode;
}
static uint8_t rfBorad_tx_port_get(void)
{
    return sweep_tx.mode;
}

static void rfBoard_sweep_mode_set(fe_sweep_t *sweep)
{
    sweep->p1.is_enable = sweep->mode & P1_ONLY;
    sweep->p2.is_enable = sweep->mode & P2_ONLY;

    rfBoard_fe_port_en(sweep);

    // INFO("===> port1 is [%s], port2 is [%s]\n", 
    // sweep->p1.is_enable ? "enabled" : "disabled",
    // sweep->p2.is_enable ? "enabled" : "disabled");
}
static bool rfBoard_is_low_lo(bool is_rx)
{
    return is_rx ? rf_fe_ctl.is_rx_low_lo : rf_fe_ctl.is_tx_low_lo;
}
static void rfBoard_sweep_par_set(fe_sweep_t * sweep, sweep_ctl *ctl)
{
    rfBoard.dma_mutex_get();
    ctl->is_changing = true;
    ctl->point = 1;
    ctl->step = 0;
    ctl->cur_point = 0;
    ctl->current_freq.str = sweep->range.start;
    ctl->current_freq.stop = sweep->range.stop;
    ctl->loop_cnt = sweep->range.delay;

    if(sweep->range.stop > sweep->range.start)
    {
        uint64_t span = sweep->range.stop - sweep->range.start;

        ctl->point = span / sweep->bw;
        if(span % sweep->bw)
        {
            ctl->point += 1;
        }

        if(span > sweep->bw)
        {
            ctl->step = sweep->bw;
        }
        else
        {
            sweep->range.start += span / 2;
        }
    }

    if(ctl->point > 1)
    {
        sweep->range.start += sweep->bw / 2;
    }

    if((ctl->is_running == true) && (ctl->point == 1))
    {
        rfBoard.start_next_point(ctl->is_rx);
        ctl->is_changing = false;
        ctl->current_freq.cur_freq = sweep->range.start;
        // axidma.data_control(true, true);
    }
    rfBoard.dma_mutex_release();
}
static fft_buf_t * rfBoard_rx_sweep(fe_sweep_user_t *rx)
{
    fft_buf_t *buf_set;

    rfBoard_adc_sleep(false);


    sweep_rx.mode = rx->mode;
    sweep_rx.p1.is_auto_gain = rx->p1.is_auto_gain;
    sweep_rx.p1.att_ext = rx->p1.att_ext;
    sweep_rx.p1.gain_ext = rx->p1.gain_ext;
    rf_fe_ctl.rx_request_gain = rx->p1.gain_ext;
    sweep_rx.p1.gain_in = rx->p1.gain_in;
    sweep_rx.p1.gain = rx->p1.gain;
    sweep_rx.p1.is_att_ext_manual = rx->p1.is_att_ext_manual;
    sweep_rx.p1.is_gain_ext_manual = rx->p1.is_gain_ext_manual;
    sweep_rx.p1.is_gain_in_manual = rx->p1.is_gain_in_manual;
    sweep_rx.p1.is_limit = rx->p1.is_limit;
    sweep_rx.p1.att_limit = rx->p1.att_limit;
    sweep_rx.p1.gain_ext_limit = rx->p1.gain_ext_limit;
    sweep_rx.p1.gain_in_limit = rx->p1.gain_in_limit;

    sweep_rx.p2.is_auto_gain = rx->p2.is_auto_gain;
    sweep_rx.p2.att_ext = rx->p2.att_ext;
    sweep_rx.p2.gain_ext = rx->p2.gain_ext;
    sweep_rx.p2.gain_in = rx->p2.gain_in;
    sweep_rx.p2.gain = rx->p2.gain;   
    sweep_rx.p2.is_att_ext_manual = rx->p2.is_att_ext_manual;
    sweep_rx.p2.is_gain_ext_manual = rx->p2.is_gain_ext_manual;
    sweep_rx.p2.is_gain_in_manual = rx->p2.is_gain_in_manual;    
    sweep_rx.p2.is_limit = rx->p2.is_limit;
    sweep_rx.p2.att_limit = rx->p2.att_limit;
    sweep_rx.p2.gain_ext_limit = rx->p2.gain_ext_limit;
    sweep_rx.p2.gain_in_limit = rx->p2.gain_in_limit;    
    sweep_rx.bw = rx->bw;

    rfBoard_refresh_limit_flag();

    log_debug("sweep_rx.range.start = %lld, stop = %lld\n", sweep_rx.range.start, sweep_rx.range.stop);

    // fpga.rst_cic();

    if(!usb3.is_running())
    {
        buf_set = fpga.ui_bw_set(sweep_rx.bw);
    }
    else
    {
        fpga.ui_fir_set(1);
        rfBoard.sample_rate(sweep_rx.bw, true, NULL);
        rf_fe_ctl.rx_bw_reset = true;
    }
    
    if(interferometer.running())
    {
        usleep(1000);
        axidma.data_control(false, true);
    }     

    // sweep_rx.bw = buf_set->span;

    fpga.adc_freq_shift(&rf_fe_ctl.adc_freq_shift);
    fpga.change_dds_freq(rf_fe_ctl.adc_freq_shift);

    if((rx->range.start != sweep_rx_ctl.current_freq.str) ||
       (rx->range.stop != sweep_rx_ctl.current_freq.stop))
       {
           sweep_rx.range = rx->range,

           rfBoard_sweep_par_set(&sweep_rx, &sweep_rx_ctl);
       }

    if(sweep_rx_ctl.has_started == true)
    {
        rfBoard_rx_thread_start();
    }

    return buf_set;
}
static void rfBoard_tx_sweep(fe_sweep_user_t *tx)
{
    rfBoard_adc_sleep(false);

    sweep_tx.mode = tx->mode,
    sweep_tx.p1.is_auto_gain = tx->p1.is_auto_gain,
    sweep_tx.p1.att_ext = tx->p1.att_ext,
    sweep_tx.p1.gain_ext = tx->p1.gain_ext,
    sweep_tx.p1.gain_in = tx->p1.gain_in,
    sweep_tx.p1.gain = tx->p1.gain,

    sweep_tx.p2.is_auto_gain = tx->p2.is_auto_gain,
    sweep_tx.p2.att_ext = tx->p2.att_ext,
    sweep_tx.p2.gain_ext = tx->p2.gain_ext,
    sweep_tx.p2.gain_in = tx->p2.gain_in,
    sweep_tx.p2.gain = tx->p2.gain,   
    sweep_tx.bw = tx->bw,
    sweep_tx.range = tx->range,

    rf_fe_ctl.protocol = &sweep_tx.protocol;

    // printf("p1 auto gain = %d, att_ext = %d, gain_ext = %d, gain_in = %f, gain = %f\n",
    // sweep_tx.p1.is_auto_gain,
    // sweep_tx.p1.att_ext,
    // sweep_tx.p1.gain_ext,
    // sweep_tx.p1.gain_in,
    // sweep_tx.p1.gain);

    rf_fe_ctl.p1 = &sweep_tx.p1;
    rf_fe_ctl.p2 = &sweep_tx.p2;

    // sweep_tx.bw = fpga.ui_bw_set(sweep_tx.bw);
    if(usb3.is_running())
    {
        fpga.set_tx_samp_rate(sweep_tx.bw);
    }
    
    rf_fe_ctl.rx_bw_reset = true;

    fpga.adc_freq_shift(&rf_fe_ctl.adc_freq_shift);
    rfBoard_sweep_par_set(&sweep_tx, &sweep_tx_ctl);



    if(sweep_tx_ctl.has_started == true)
    {
        rfBoard_tx_thread_start();
    }
}
static void rfBoard_cur_gain(real_gain_tb *gain)
{
    *gain = rf_fe_ctl.cur_tb;
}
/**
 * @note ADC gain won't be changed in a real time sweep,
 * so we can't apply more calibration point.
 *  
 */
static bool rfBoard_adc_gain_fix(void) {
    int64_t adc_freq = rfBoard_adc_freq();
    int64_t gain_point[] = {1300ULL * MHZ, 4000ULL * MHZ}; 
    uint32_t window = 15ULL * MHZ;
    

    if ((llabs(adc_freq - gain_point[0]) < window) ||
         llabs(adc_freq - gain_point[1]) < window) {
            log_debug("adc: %llu, skip multiple points cal\n", adc_freq);

             return true;
         }

    return false;
}
static bool rfBoard_is_more_seg(uint64_t freq, uint32_t span)
{
    int64_t str = freq - span / 2;
    int64_t stop = str + span;
    bool ret = false;

    uint32_t div_freq = rf_fe_ctl.lf_div;
    uint64_t channel1_freq = P1_CHANNEL1_FREQ;
    uint64_t channel2_freq = P1_CHANNEL2_FREQ;
    if (rf_fe_ctl.version.hw >= RB_VER_43G) {
        channel1_freq = P1_CHANNEL1_FREQ1;
        channel2_freq = P1_CHANNEL2_FREQ1;
    }    
    if(freq <= channel1_freq)
    {
        if(stop > channel1_freq)
        {
            ret = true;
        }
    }
    else if(freq <= channel2_freq)
    {
        if((str <= channel1_freq) || (stop > channel2_freq))
        {
            ret = true;
        }
    }
    else if(freq <= P1_CHANNEL3_FREQ)
    {
        if((str <= channel2_freq) || (stop > P1_CHANNEL3_FREQ))
        {
            ret = true;
        }
    }
    else if(freq <= div_freq)
    {
        if(rf_fe_ctl.version.hw < RB_VER_4G){
            if((str <= P1_CHANNEL3_FREQ) || (stop > div_freq))
            {
                ret = true;
            }            
        }else{
            if((str <= P1_CHANNEL3_FREQ) || (stop > P1_CHANNEL4_FREQ))
            {
                ret = true;
            }else  if((str <= P1_CHANNEL4_FREQ) || (stop > div_freq))
            {
                ret = true;
            }
        }
    }
    else if(freq <= (rf_fe_ctl.version.hw >= RB_VER_18P6G1 ? P1_CHANNEL5_FREQ_2 : P1_CHANNEL5_FREQ))
    {
        if((str <= div_freq) || (stop > P1_CHANNEL5_FREQ))
        {
            ret = true;
        }

        if(rf_fe_ctl.version.hw >= RB_VER_18P6G1)
        {
            if((str <= div_freq) || (stop > P1_CHANNEL5_FREQ_1))
            {
                ret = true;
            }
            else if((str <= P1_CHANNEL5_FREQ_1) || (stop > P1_CHANNEL5_FREQ_2))
            {
                ret = true;
            }
        }
    }
    else if(freq <= P1_CHANNEL6_FREQ)
    {
        if((str <= (rf_fe_ctl.version.hw >= RB_VER_18P6G1 ? P1_CHANNEL5_FREQ_2 : P1_CHANNEL5_FREQ)) || (stop > P1_CHANNEL6_FREQ))
        {
            ret = true;
        }
    }
    else
    {
        if(str <= P1_CHANNEL6_FREQ)
        {
            ret = true;
        }
    }

    if(rf_fe_ctl.version.hw >= RB_VER_4G){
        if(rfBoard.use_receiver_filter() && 
        (freq <= P1_CHANNEL1_FREQ0) &&
        (stop > P1_CHANNEL1_FREQ0)){
            ret = true;
        }    
    }

    if (rfBoard_adc_gain_fix()) {
        ret = true;
    } 

    return ret;
}
static bool rfBoard_mcu_normal(void)
{
    return rf_fe_ctl.is_mcu_normal;
}
static bool rfBoard_rf_temp_normal(void)
{
    return rf_fe_ctl.is_rf_temp_normal;
}
static uint8_t rfBoard_vco_lock_status(void)
{
    return rf_fe_ctl.version.lock_status;
}
static bool rfBoard_mix(void)
{
    return rf_fe_ctl.is_mix;
}
static uint16_t update_checksum_gen(uint16_t *buf, uint32_t size)
{
    uint64_t sum = 0;
    while(size > 1)
    {
        sum += *buf;
        buf++;

        size -= 2;
    }

    if(size > 0)
    {
        uint8_t left_over[2] = {0};
        left_over[0] = *buf;
        sum += *((uint16_t *)left_over);
    }

    while(sum >> 16)
    {
        sum = (sum & 0xffff) + (sum >> 16);
    }

    return ~sum;
}
static uint8_t rfBoard_ver(void)
{
    return rf_fe_ctl.version.hw;
}
static void rfBoard_xtal_adj(int16_t offset)
{
    uint16_t xtal = cal.xtal_offset() + offset;

    DEBUG("set xtal: %d\n", xtal);

    rfBoard.xtal(xtal);
}
/**
 * @note: This function is only used for switch filter in 4G RF board.
 */
static void rfBoard_is_receiver(bool val)
{
    if(rf_fe_ctl.version.hw >= RB_VER_4G){
        rf_fe_ctl.fe_lo_double_tmp = val;
        rfBoard_fe_lo_double(&sweep_rx, val);
        rfBoard_transfer(&sweep_rx.protocol);
    }
}
static bool rfBoard_use_receiver_filter(void)
{
    return rf_fe_ctl.fe_lo_double_tmp;
}
static bool rfBoard_is_fft_dds_reverse(void)
{
    return rf_fe_ctl.fft_dds_reverse;
}
static bool rfBoard_is_iq_reverse(void)
{
    return rf_fe_ctl.iq_reverse;
}
void rfBoard_strInit(void)
{
    rfBoard.dataInit = rfBoard_dataInit;
    rfBoard.adcInit = rfBoard_adcInit;
    rfBoard.crc = cal_crc;
    rfBoard.sample_rate = rfBorad_adc_digital_fir;
    rfBoard.fe_att = rfBoard_fe_att_ref;
    rfBoard.has_locked = rfBoard_has_locked;
    rfBoard.start_next_point = rfBoard_start_next_point;    
    rfBoard.lock_clear = rfBoard_lock_clear;
    rfBoard.sweep_point_get = rfBoard_sweep_point_get;
    rfBoard.current_freq = rfBoard_current_freq;    
    rfBoard.current_gain = rfBoard_current_amp;  
    rfBoard.adc_gain = rfBoard_adc_gain;
    rfBoard.rx_port_get = rfBorad_rx_port_get;  
    rfBoard.rx_thread_stop = rfBoard_rx_thread_stop;
    rfBoard.rx_thread_start = rfBoard_rx_thread_start;
    rfBoard.dma_mutex_get = rfBoard_dmamutex_get;
    rfBoard.dma_mutex_release = rfBoard_dmamutex_release;  
    rfBoard.fe_amp = rfBoard_fe_amp; 
    rfBoard.rfTemp = rfBoard_adc_temp; 
    rfBoard.chip_write = rf_write;
    rfBoard.chip_read = rf_read;    
    rfBoard.xtal = rfBoard_fe_xtal_refresh;
    rfBoard.rx_ext_amp = rfBoard_rx_ext_amp;
    rfBoard.is_low_lo = rfBoard_is_low_lo;
    rfBoard.is_hold_low_lo = rfBoard_is_hold_low_lo;
    rfBoard.tx_thread_start = rfBoard_tx_thread_start;
    rfBoard.tx_thread_stop = rfBoard_tx_thread_stop;  
    rfBoard.tx_port_get = rfBorad_tx_port_get;
    rfBoard.temp_monitor = rfBoard_temp_monitor;  
    rfBoard.rssi = rfBoard_rssi;
    rfBoard.status = rfBoard_read;
    rfBoard.is_update = rfBoard_is_update;
    rfBoard.adc_freq = rfBoard_adc_freq;
    rfBoard.rf_id = rfBoard_rf_id;
    rfBoard.is_changing = rfBoard_is_changing;
    rfBoard.is_receiver = rfBoard_is_receiver;
    rfBoard.is_fft_dds_reverse = rfBoard_is_fft_dds_reverse;
    rfBoard.is_iq_reverse = rfBoard_is_iq_reverse;
    rfBoard.use_receiver_filter = rfBoard_use_receiver_filter;

    rfBoard.rx_sweep = rfBoard_rx_sweep;
    rfBoard.tx_sweep = rfBoard_tx_sweep;

    rfBoard.lo_lev = rfBoard_lo_lev;
    rfBoard.input_limit = rfBoard_input_limit;
    rfBoard.gain_limit_stat = rfBoard_gain_limit_stat;
    rfBoard.cur_gain = rfBoard_cur_gain;
    rfBoard.is_normal = rfBoard_is_normal;
    rfBoard.is_more_seg = rfBoard_is_more_seg;
    rfBoard.mcu_normal = rfBoard_mcu_normal;
    rfBoard.rb_temp_normal = rfBoard_rf_temp_normal;
    rfBoard.vco_lock_status = rfBoard_vco_lock_status;
    rfBoard.mix = rfBoard_mix;

    rfBoard.checksum = update_checksum_gen;
    rfBoard.xtal_adj = rfBoard_xtal_adj;
    rfBoard.lf_div_get = rfBoard_lf_div_get;

    rfBoard.ver = rfBoard_ver;
}
