#include "../debug.h"
#include "./fpgaCtl.h"
#include "./rfBoard.h"
#include "./axiDma.h"
#include "../sysCfg.h"
#include "../demo/demo.h"
#include "../demo/fir.h"
#include "../usb3_0/usb3_0.h"
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>
#include <sys/time.h>
#include "../interferometer/interferometer.h"
#include "../engine/engine.h"
#include "fpga_fir.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

#ifdef CONFIG_ENABLE_DEBUG
#define dbg(...)//printf
#else
#define dbg(...)
#endif
//#define USE_RBIO

#define WINDOW_MAXIMUM  4096
#define WINDOW_OUTPUT   0
#ifndef M_PI
#define M_PI 3.141592653
#endif

/// fpga config
#define FPGA_MODE_R2T2  0x00
#define FPGA_MODE_R1T1  0x03

#define FPGA_TX_SOURCE_D_DDS    (1000000)


#define FPGA_TX_CHANNEL_1       (0x01)
#define FPGA_TX_CHANNEL_2       (0x02)
#define FPGA_TX_CHANNEL_ALL     (0x03)

#define FPGA_USB30_BUF_LEN      (50 * 4)

#define DEFAULT_FIR          (1)
#define DEFAULT_DEMODU_FREQ  (96000)
#define DEFAULT_WIN         (WINDOW_GAUSSIAN)
#define DEFAULT_ACC         (256)
#define DEFAULT_DET_TYPE    (PEAK)
#define DEFAULT_UNIT        (false)//dbm
#define DEFAULT_CHANGE_DDS  (10000)
#define DEFAULT_FIX_BW      (10000000)
#define DEFAULT_DEMODU_BW   (8820)
#define DEFAULT_DEMODU_CHAN (DEMO_THROUGH)
#define DEFAULT_UI_SPEED    (50)
#define ADC_SHIFT           (8000000)//(9200000)

//these time should be tested, so we can ensure sweep time
#define ADC_LOCK_TIME       (1.2f)
#define CAL_TIME            (1.5f)
#define MINIMUM_SPEED       (5)

#define ACC_MINIMUM         (2)


#define RESET_DISABLE                          (0xffffffff)
#define RESET_ALL                              (0x0)
#define RESET_ADC_LOGIC                        (0x01)
#define RESET_WINDOW                           (0x02)
#define RESET_LCD                              (0x04)
#define RESET_ADC_CHIP                         (0x08)
#define RESET_LOGIC                            (0x10)
#define RESET_AUDIO_RX                         (0x20)
#define RESET_IQ_PKG                           (0x80)
#define RESET_IP_CORE_DMA                      (0x10)
#define RESET_CIC                              ( 1 << 6)
#define RESET_IQ_DMA_FIFO                       (0x200)
#define RESET_USB30_IP                          (1 << 10)
#define RESET_USB30_CHIP                        (1 << 11)

struct rbw_val
{
    float    final_lambda;
    uint32_t final_fftfs;
    int32_t  find_count;
    bool     is_manual;
    uint32_t real_rbw;
    float    level_offset;
};
struct tx_modu_val
{
    uint32_t samp_rate;
    bool     sw;
    uint32_t gen_bytes;
};
struct fpgaDataStr
{
    int    fpga_ctl_fd;
    uint16_t u16_fftPoint;
    uint32_t adc_rate;
    uint32_t dac_rate;
    uint16_t acc;
    windowTypeEnum win;
    detector_type det_type;
    bool      is_force_none;
    uint32_t fix_dds;
    uint32_t change_dds;
    uint32_t tx_dds;
    uint16_t  fix_fir;
    bool        adc_shift_sw;
    uint32_t adc_freq_shift;
    uint32_t dac_freq_shift;
    uint16_t change_fir;
    uint32_t fix_bw;
    uint32_t user_bw;
    fft_buf_t buf_set;
    float fir_input;
    bool     ui_unit_is_linear;
    float    speed;
    float    request_speed;
    float    gas_alpha;
    adc_tx_source_t tx_source;
    struct rbw_val rbw;
    uint32_t  rst;
    bool      win_rst;
    uint8_t   fft_trigger_cnt;
    uint8_t   adc_current_chan;
    uint8_t   fir_gain;
    uint8_t   cic_gain;
    uint16_t  fpga_current_gain;
    bool      is_waterfall;
    float     demo_compensate;
    bool      stable_wait;
    bool      adc_rx_rst;
    int       tx_inter;
    struct tx_modu_val tx_modu;
    pthread_mutex_t cmd_mtx;
    pthread_mutex_t data_mtx;
    bool      is_fft_dma_rst;
    bool      is_demo_dma_rst;
    uint32_t   change_dds_real;
    int32_t   demo_dds_offset;
    bool      demo_dds_reverse;
    bool      tx_iq_reverse;
    bool      tx_send_reverse;
    bool      tx_iq_interpolator;

    void (*bw_par_refresh)(void);
};

static struct fpgaDataStr str_fpga;
struct fpgaCtlFuncStr fpga;
static float pf32_window[WINDOW_MAXIMUM];
static int32_t pi32_window[WINDOW_MAXIMUM + 1];
static float fir_compensate[WINDOW_MAXIMUM];
static int32_t tx_modu_buf[WINDOW_MAXIMUM];

static char *frequency_get(uint32_t freq);
static void alpha_get(void);

static bool fpga_dataInit(void)
{
    bool b_return = true;

    str_fpga.fpga_ctl_fd = open("/dev/fpga",O_RDWR);
    str_fpga.adc_rate = DEFAULT_RATE;
    str_fpga.dac_rate = DEFAULT_RATE;
    str_fpga.tx_modu.samp_rate = DEFAULT_RATE / 10;
    str_fpga.acc = DEFAULT_ACC;
    str_fpga.u16_fftPoint = DEFAULT_FFT_P;
    str_fpga.rbw.final_fftfs = 22000000;
    str_fpga.win = DEFAULT_WIN;
    str_fpga.det_type = DEFAULT_DET_TYPE;
    str_fpga.fix_bw = DEFAULT_FIX_BW;
    str_fpga.speed = DEFAULT_UI_SPEED;
    str_fpga.gas_alpha = 8.5f;
    str_fpga.rst = RESET_DISABLE;
    str_fpga.fft_trigger_cnt = 1;
    str_fpga.fir_gain = 1;
    str_fpga.cic_gain = 1;
    str_fpga.is_waterfall = false;
    str_fpga.change_fir = 524;
    str_fpga.tx_inter = 1;
    str_fpga.tx_source = TX_DC;
    str_fpga.adc_shift_sw = true;
    str_fpga.request_speed = 10;
    str_fpga.buf_set.point = DEFAULT_FFT_P;
    str_fpga.buf_set.span = MHZ;
    if(str_fpga.fpga_ctl_fd < 1)
    {
        ERR("Unable to open fpga_ctrl  device  file!\n");
        b_return= false;
        goto out;
    }
    pthread_mutexattr_t attr = mutex_robust();
    int ret = pthread_mutex_init(&str_fpga.cmd_mtx, &attr);
    assert(ret == 0);

    ret = pthread_mutex_init(&str_fpga.data_mtx, &attr);
    assert(ret == 0);

out:
    return b_return;
}
static bool fpga_usbDataGet(uint32_t *pu32_buf)
{
    bool b_return = true;
    int count = 0;

    mutex_get(&str_fpga.data_mtx);
    if((count = read(str_fpga.fpga_ctl_fd, pu32_buf, FPGA_USB30_BUF_LEN)) != FPGA_USB30_BUF_LEN)
    {
        b_return = false;
    }
    pthread_mutex_unlock(&str_fpga.data_mtx);

    return b_return;
}

#define USB_BUF_SIZE (4096)
#define USB_ONE_FRAME_SIZE (32 * 4)
#define USB_SEND_COUNT (USB_BUF_SIZE / USB_ONE_FRAME_SIZE)
static uint8_t usb_buf[USB_BUF_SIZE];
static void fpga_usb_data_write(uint32_t *buf, uint32_t size)
{
    mutex_get(&str_fpga.data_mtx);
    memset(usb_buf, 0, USB_BUF_SIZE);
    memcpy(usb_buf, buf, size);

    for(uint32_t i = 0; i < USB_SEND_COUNT; i++)
    {
        write(str_fpga.fpga_ctl_fd, usb_buf + i * USB_ONE_FRAME_SIZE, USB_ONE_FRAME_SIZE);
    }
    pthread_mutex_unlock(&str_fpga.data_mtx);
}
static float fpga_maxGet(void)
{
    float f32_max = fabs(pf32_window[0]);

    for(uint16_t i = 1; i < str_fpga.u16_fftPoint; i++)
    {
        if(f32_max < fabs(pf32_window[i]))
        {
            f32_max = fabs(pf32_window[i]);
        }
    }
    return f32_max;
}
static void fpga_windowGet(void)
{
    uint16_t u16_point = str_fpga.u16_fftPoint;
    float f32_max = fpga_maxGet();

    pi32_window[0] = u16_point;
    for(uint16_t i = 0; i < u16_point; i++)
    {
        pi32_window[i + 1] = pf32_window[i] / f32_max * 2147483647 ;
        // pi32_window[i + 1] = pf32_window[i] / f32_max * 8388607 ;
    }

}
static void fpga_window_rectangle(void)
{
    // INFO("create rectangle window, point = %d\n",str_fpga.u16_fftPoint);
    uint16_t u16_point = str_fpga.u16_fftPoint;
    for(uint16_t i = 0; i < u16_point; i++)
    {
        pf32_window[i] = 1;
    }
    fpga_windowGet();
}
static void fpga_window_triangular(void)
{
    // INFO("create triangular window, point = %d\n",str_fpga.u16_fftPoint);
    uint16_t u16_point = str_fpga.u16_fftPoint;
    if(u16_point % 2 == 1)
    {
        for(uint16_t i = 0; i < (u16_point - 1) / 2; i++)
        {
            pf32_window[i] = 2 * (float)(i + 1) / (float)(u16_point + 1);
        }
        for(uint16_t i = (u16_point - 1) / 2; i < u16_point; i++)
        {
            pf32_window[i] = 2 * (float)(u16_point - 1) / (float)(u16_point + 1);
        }
    }
    else
    {
        for(uint16_t i = 0; i < u16_point/ 2; i++)
        {
            pf32_window[i] = (2 * i + 1) * (float)1 / u16_point;
        }
        for(uint16_t i = u16_point / 2; i < u16_point; i++)
        {
            pf32_window[i] = pf32_window[u16_point -1 - i];
        }
    }
    fpga_windowGet();
}
static void fpga_window_blackMan(void)
{
    // INFO("create blackman window, point = %d\n",str_fpga.u16_fftPoint);
    uint16_t u16_point = str_fpga.u16_fftPoint;
    for(uint16_t i = 0; i < u16_point; i++)
    {
        pf32_window[i] = 0.42 - 0.5 * cos(2 * M_PI * (float)i / (u16_point - 1)) + 0.08 * cos(4 * M_PI * (double)i / (u16_point - 1));
    }
    fpga_windowGet();
}
static void fpga_window_kaiser(void)
{
    // INFO("create kaiser window, point = %d\n",str_fpga.u16_fftPoint);
    uint16_t u16_point = str_fpga.u16_fftPoint;
    double f64_theta;
    double f64_beta = 5;
#if WINDOW_OUTPUT
    printf("\n**********************************\n");
#endif
    for(uint16_t i = 0; i < u16_point; i++)
    {
        f64_theta = f64_beta * sqrt(1 - pow((2 * (double)i / (u16_point - 1) - 1), 2));
        pf32_window[i] = (double)j1(f64_theta);
#if WINDOW_OUTPUT
        printf("%8.5f,", pf32_window[i]);
        if((i + 1) % 5 == 0)
        {
            printf("\n");
        }
#endif
    }
#if WINDOW_OUTPUT
    printf("\n**********************************\n");
#endif
    fpga_windowGet();
}
static void fpga_window_hanning(void)
{
    // INFO("create hanning window, point = %d\n",str_fpga.u16_fftPoint);
    uint16_t u16_point = str_fpga.u16_fftPoint;
    for(uint16_t i = 0; i < u16_point; i++)
    {
        pf32_window[i] = 0.5 * (1 - cos(2 * M_PI * (float)i / (u16_point - 1)));
    }
    fpga_windowGet();
}
static void fpga_window_hamming(void)
{
    // INFO("create hamming window, point = %d\n",str_fpga.u16_fftPoint);
    uint16_t u16_point = str_fpga.u16_fftPoint;
    for(uint16_t i = 0; i < u16_point; i++)
    {
        pf32_window[i] = 0.54 - 0.46 * cos(2 * M_PI * (float)i / (u16_point - 1));
    }
    fpga_windowGet();
}
static void fpga_window_flatTop(void)
{
    // INFO("create flattop window, point = %d\n",str_fpga.u16_fftPoint);
    uint16_t u16_point = str_fpga.u16_fftPoint;
    for(uint16_t i = 0; i < u16_point; i++)
    {
        pf32_window[i] = 0.21557895 - 0.41663158 * cos(2 * M_PI * (double)i / (u16_point - 1)) + \
                         0.277263158 * cos(4 * M_PI * (double)i / (u16_point - 1)) - \
                         0.083578947 * cos(6 * M_PI * (double)i / (u16_point - 1)) + \
                         0.006947368 * cos(8 * M_PI * (double)i / (u16_point - 1));
    }
    fpga_windowGet();
}
static void fpga_gas_alpha_set(float alpha)
{
    str_fpga.gas_alpha = alpha;
}
static void fpga_window_gaussian(void)
{
    fir.window_gaussian(pf32_window, str_fpga.u16_fftPoint, str_fpga.gas_alpha);
    fpga_windowGet();
}
static void fpga_windowsGen(windowTypeEnum en_window)
{
    switch(en_window)
    {
        case WINDOW_RECTANGULAR : fpga_window_rectangle(); break;
        case WINDOW_HAMMING     : fpga_window_hamming();  break;
        case WINDOW_HANNING     : fpga_window_hanning(); break;
        case WINDOW_BLACKMAN    : fpga_window_blackMan(); break;
        case WINDOW_TRIANGULAR  : fpga_window_triangular(); break;
        case WINDOW_KAISER      : fpga_window_kaiser(); break;
        case WINDOW_FLATTOP     : fpga_window_flatTop(); break;
        case WINDOW_GAUSSIAN    : fpga_window_gaussian();break;
        default:break;
    }
}
static bool cmd(struct fpgaCtl_cmd *cmd_val)
{
    bool b_return = true;

    mutex_get(&str_fpga.cmd_mtx);
    switch(cmd_val->en_class)
    {
        case CMD_CLASS_FFT:
        {
            uint32_t u32_data = 0xaaa80002;
            uint32_t u32_fftPoint = 0;
            str_fpga.u16_fftPoint = cmd_val->u32_data;
            switch(cmd_val->u32_data & 0xffff)
            {
                case 8      : u32_fftPoint = 3;    break;
                case 16     : u32_fftPoint = 4;    break;
                case 32     : u32_fftPoint = 5;    break;
                case 64     : u32_fftPoint = 6;    break;
                case 128    : u32_fftPoint = 7;    break;
                case 256    : u32_fftPoint = 8;    break;
                case 512    : u32_fftPoint = 9;    break;
                case 1024   : u32_fftPoint = 10;   break;
                case 2048   : u32_fftPoint = 11;   break;
                case 4096   : u32_fftPoint = 12;   break;
                default     : u32_fftPoint = 10;   break;

            }
            uint32_t fft_point = u32_fftPoint << 2;
            uint32_t frame = (cmd_val->u32_data >> 16) << 7;
            cmd_val->u32_data = u32_data | fft_point | frame;
            // cmd_val.u32_data = u32_data | fft_point;
        }break;
        case CMD_CLASS_DET:
        {
            //INFO("det data = %#x\n",cmd_val->u32_data);
        }break;
        case CMD_CLASS_DDS:
        {
            // INFO("dds data = %#x\n",cmd_val->u32_data);
        }break;
        case CMD_CLASS_MODU_STATUS:
        {
            //INFO("set fpga misc, %x\n", cmd_val->u32_data);
        }break;
        case CMD_CLASS_WINDOW:
        {
           if(cmd_val->en_dir == CMD_DIR_SET)
           {
                fpga_windowsGen(cmd_val->u32_data);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpointer-to-int-cast"
                cmd_val->u32_data = (uint32_t)pi32_window;
                //INFO("buffer address = %x\n", cmd_val.u32_data);
#pragma GCC diagnostic pop
           }
        }break;
        case CMD_CLASS_RBIO:
        {
            //INFO("write data = %d\n", cmd_val.u32_data);
        }break;
        case CMD_CLASS_UI_FIR:
        {
            //INFO("set ui fir = %d\n", cmd_val.u32_data);
        }break;
        case CMD_CLASS_DET_TYPE:
        {
            // char * type = NULL;
            // switch(cmd_val.u32_data)
            // {
            //     case PEAK: type = "peak";break;
            //     case NPEAK: type = "npeak";break;
            //     case AVERAGE: type = "average";break;
            //     case RMS: type = "rms";break;
            //     case NONE: type = "none";break;
            //     case AUTO: type = "auto";break;
            //     case SAMPLE: type = "sample";break;
            //     default: type = "error";return false;
            // }
        }break;
        case CMD_CLASS_DET_UNIT:
        {

        }break;
        case CMD_CLASS_FIX_DDS:
        {

        }break;
        case CMD_CLASS_RST:
        {
            // INFO("fpga reset value is %#x\n", cmd->u32_data);
        }break;
        default:
        {

        }break;
    }

    if(ioctl(str_fpga.fpga_ctl_fd , cmd_val->en_class, cmd_val) != 0)
    {
        //ERR(" control error!\n");
        goto out;
    }
    if(cmd_val->en_class == CMD_CLASS_RBIO)
    {
        INFO("read data = %d\n", cmd_val->u32_data);
    }
out:
    pthread_mutex_unlock(&str_fpga.cmd_mtx);
    return b_return;
}
static void fpgaCtl_shift_fix_dds_get(bool use_shift)
{
    // str_fpga.adc_freq_shift = (float)str_fpga.adc_rate / (float)str_fpga.fix_fir * 
    // 15.0f / 64.0f + 0.5f;
    if(use_shift)
    {
        str_fpga.adc_freq_shift = ADC_SHIFT; 
    }
    else
    {
        str_fpga.adc_freq_shift = 0;
    }
       
    str_fpga.fix_dds = str_fpga.adc_freq_shift;

    // INFO("get adc freq shift = %u, fix dds = %u\n", str_fpga.adc_freq_shift,
    //         str_fpga.fix_dds);
}
#define ADC_SAMPLE_RATE_MINIMUM (2083333)
// #define ADC_SAMPLE_RATE_MAXIMUM (61440000)
// #define ADC_SAMPLE_RATE_MAXIMUM (40000000)
#define ADC_SAMPLE_RATE_MAXIMUM (35000000)

static void fpgaCtl_fir_compensate_handle(uint16_t fir, uint16_t point)
{
    static int16_t his_fir = -1, his_point = -1;

    if((his_fir == fir) && (his_point == point))
    {
        return;
    }
    his_fir = fir;
    his_point = point;

    if(fir > 2)
    {
        uint16_t cic = fir / 2;
        float step = 0.5f / ((uint32_t)str_fpga.u16_fftPoint * (uint32_t)cic);

        float numerator, denominator;
        uint16_t j = 0;
        // for(int16_t i = point; i > 0; i--, j++)
        for(int16_t i = 1; i <= point; i++, j++)
        {
            numerator = sinf(M_PI * cic * step * i);
            denominator = sinf(M_PI * step * i);
            fir_compensate[j + point] = powf(numerator / denominator, 6);
            fir_compensate[j + point] = 20 * log10(fir_compensate[j + point]);          
        }

        float temp = fir_compensate[2 * point - 1];
        for(uint16_t i = 0; i < point;i++)
        {
            fir_compensate[i + point] -= temp;
            fir_compensate[point - i - 1] = fir_compensate[i + point];
        }
    }
    else
    {
        memset(fir_compensate, 0, sizeof(fir_compensate));
    }
}

static uint16_t fpgaCtl_current_fix_fir(void)
{
    return str_fpga.fix_fir;
}
static detector_type fpgaCtl_current_det(void)
{
    return str_fpga.det_type;
}

static void rbw_limit(uint32_t *rbw, float tmp, float *lambda)
{
    uint32_t rbw_adj_step = 0;

    if((*rbw > 10000) && (*rbw < 100000)) {rbw_adj_step = 10;}
    else if((*rbw > 100000) && (*rbw < 1000000)) {rbw_adj_step = 100;}
    else if((*rbw > 1000000) && (*rbw < 10000000)) {rbw_adj_step = 1000;}

    if((rbw_adj_step) && (*rbw % rbw_adj_step))
    {
        *rbw = (*rbw / rbw_adj_step + 1) * rbw_adj_step;
        *lambda = (float) *rbw / tmp;
        if(*lambda > lambda_buf[ALPHA_BUF_SIZE - 1])
        {
            *rbw -= rbw_adj_step;
            *lambda = (float) *rbw / tmp;
        }
    }
}
static bool lambda_get_manual(uint32_t rbw);
static bool lambda_get_auto(void)
{
    bool ret = true;
    float tmp = (float)str_fpga.rbw.final_fftfs / (float)str_fpga.u16_fftPoint;

    float lambda = lambda_buf[0];
    float rbw_val = tmp * lambda;
    uint32_t rbw_int = rbw_val;
    if(rbw_int == 0)
    {
        rbw_int = 1;
    }

    rbw_limit(&rbw_int, tmp, &lambda);

    dbg("\n=====>get auto rbw = %d, lambda = %f\n", rbw_int, lambda);
    // dbg("\n---------------------------\n");
    str_fpga.rbw.final_lambda = lambda;
    str_fpga.rbw.real_rbw = rbw_int;
    alpha_get();

    return ret;
}
static bool lambda_get_manual(uint32_t rbw)
{
    bool ret = true;

    dbg("--user -> rbw = %s\n", frequency_get(rbw));  

    float lambda = 0;
    int32_t fft_fs = str_fpga.rbw.final_fftfs;
    float tmp = (float)fft_fs / (float)str_fpga.u16_fftPoint;

    lambda = rbw / tmp;

    bool lambda_rst = false;
    if(lambda < lambda_buf[0])
    {
        dbg("\nrbw is too small!\n");
        lambda = lambda_buf[0];
        lambda_rst = true;
    }
    else if(lambda > lambda_buf[ALPHA_BUF_SIZE - 1])
    {
        dbg("\nrbw is too large!\n");
        lambda = lambda_buf[ALPHA_BUF_SIZE - 1];
        lambda_rst = true;
    }
    if(lambda_rst == true)
    {
        float rbw_val = tmp * lambda;
        rbw = rbw_val;
        if(rbw == 0)
        {
            rbw = 1;
        }
    }

    rbw_limit(&rbw, tmp, &lambda);

    dbg("\n=====>get manual rbw = %d, lambda = %f\n", rbw, lambda);

    str_fpga.rbw.real_rbw = rbw;
    str_fpga.rbw.final_lambda = lambda;
    alpha_get();

    return ret;
}
static void fpgaCtl_rbw_is_manual(bool set)
{
    str_fpga.rbw.is_manual = set;
    if(set == false)
    {
        lambda_get_auto();
    }
    dbg("rbw is %s mode\n", set ? "manual" : "auto");
}
static void fpgaCtl_real_rbw(uint32_t *rbw, bool is_set)
{
    if(is_set == true)
    {
        lambda_get_manual(*rbw);
    }
    *rbw = str_fpga.rbw.real_rbw;
    dbg("%s rbw value = %u\n", is_set ? "set":"get", *rbw);
}
static float *fpgaCtl_fir_compensate_get(void)
{
    return fir_compensate;
}
static void fpgaCtl_reset_fix_dds(void)
{
    fpgaCtl_shift_fix_dds_get(str_fpga.adc_shift_sw);
}
static void fpgaCtl_fir_val_rst(void)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_UI_FIR;

    mutex_get(&str_fpga.data_mtx);
    cmd_val.u32_data = str_fpga.fix_fir;
    pthread_mutex_unlock(&str_fpga.data_mtx);

    cmd(&cmd_val);

    cmd_val.en_class = CMD_CLASS_DEMODU_FIR;

    mutex_get(&str_fpga.data_mtx);
    cmd_val.u32_data = str_fpga.change_fir;
    pthread_mutex_unlock(&str_fpga.data_mtx);

    cmd(&cmd_val);    
}
static void fpgaCtl_ui_fir_set(uint16_t fir)
{
    struct fpgaCtl_cmd cmd_val;

    mutex_get(&str_fpga.data_mtx);
    str_fpga.fix_fir = fir;
    pthread_mutex_unlock(&str_fpga.data_mtx);

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_UI_FIR;
    cmd_val.u32_data = fir;
    if(interferometer.running && interferometer.running())
    {
        axidma.data_control(false, false);
    }     
    cmd(&cmd_val);
    if(interferometer.running && interferometer.running())
    {
        usleep(1000);
        axidma.data_control(false, true);
    }    
    

    fpgaCtl_reset_fix_dds();
}
static void fpgaCtl_fft_trigger(bool is_start)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_FFT_TRIGGER;
    cmd_val.u32_data = is_start;
    INFO("fft trigger %s\n", is_start ? "on" : "off");
    cmd(&cmd_val);
}
static uint32_t fpgaCtl_usb_irq_status(void)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_GET;
    cmd_val.en_class = CMD_CLASS_USB;
    cmd_val.u32_data = 7 * 4;
    cmd(&cmd_val);
    INFO("get usb [fsm now status] = %d\n", cmd_val.u32_data);
    cmd_val.u32_data = 13 * 4;
    cmd(&cmd_val);
    INFO("get usb [rx o status] = %d\n", cmd_val.u32_data);

    return cmd_val.u32_data;
}

static bool fpgaCtl_irq_flag_clear(void)
{
    struct fpgaCtl_cmd cmd_val;
    INFO("user space: clear irq flag\n");
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_IRQ_FLAG_CLEAR;
    cmd(&cmd_val);

    return true;
}
static bool fpgaCtl_mdlt_status_get(uint32_t *status)
{
    struct fpgaCtl_cmd cmd_val;
    cmd_val.en_dir = CMD_DIR_GET;
    cmd_val.en_class = CMD_CLASS_MODU_STATUS;
    cmd(&cmd_val);

    *status = cmd_val.u32_data;

    return true;
}
static void fpgaCtl_audio_record_channel(bool is_hand)
{
    struct fpgaCtl_cmd cmd_val;
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_RX_AUDIO_RECORD_CHAN;
    cmd_val.u32_data = is_hand;
    cmd(&cmd_val);
}
static bool fpgaCtl_adc_test_num_set(uint32_t test_num)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_ADC_TEST_NUM;
    cmd_val.u32_data = test_num;
    cmd(&cmd_val);

    return true;
}
static bool fpgaCtl_adc_test_send_index_set(uint32_t index)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_ADC_TEST_SEND_INDEX;
    cmd_val.u32_data = index;
    cmd(&cmd_val);

    return true;
}
static bool fpgaCtl_adc_test_send_data_set(uint32_t data)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_ADC_TEST_SEND_DATA;
    cmd_val.u32_data = data;
    cmd(&cmd_val);

    return true;
}
static bool fpgaCtl_adc_test_send_ctrl(uint8_t state)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_ADC_TEST_SEND_CTRL;
    cmd_val.u32_data = state;
    cmd(&cmd_val);

    return true;
}
static bool fpgaCtl_adc_test_rst_ctrl(bool is_rst)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_ADC_TEST_RST_CTRL;
    cmd_val.u32_data = is_rst ? 0 : 1;
    cmd(&cmd_val);

    return true;
}
static bool fpgaCtl_adc_test_read_ctrl(bool is_start)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_ADC_TEST_READ_CTRL;
    cmd_val.u32_data = is_start ? 1 : 3;
    cmd(&cmd_val);

    return true;
}
static bool fpgaCtl_adc_test_read_status_get(uint32_t *status)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_GET;
    cmd_val.en_class = CMD_CLASS_ADC_TEST_READ_STATUS;
    cmd(&cmd_val);

    *status = cmd_val.u32_data;

    return true;
}
static void fpga_reset_cic(void);
static void fpgaCtl_demodu_channel_reset(void);
static void fpgaCtl_dds_is_double(bool set)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_DDS_IS_DOUBLE;
    cmd_val.u32_data = set;
    cmd(&cmd_val);

    fpga_reset_cic();
    fpgaCtl_demodu_channel_reset();
}
static bool fpgaCtl_adc_test_read_index_set(uint32_t index)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_ADC_TEST_READ_INDEX;
    cmd_val.u32_data = index;
    cmd(&cmd_val);

    return true;
}
static bool fpgaCtl_adc_rx_channel_select(uint8_t chan)
{
    static int his_chan = ADC_RX_CHANNEL_2_2;
    if(chan == 0)
    {
        chan = his_chan;
    }

    his_chan = chan;

    mutex_get(&str_fpga.data_mtx);
    str_fpga.adc_current_chan = chan;
    pthread_mutex_unlock(&str_fpga.data_mtx);
    // if(his_chan != chan)
    // {
    //     his_chan = chan;

        struct fpgaCtl_cmd cmd_val;

        cmd_val.en_dir = CMD_DIR_SET;
        cmd_val.en_class = CMD_CLASS_RX_CHANNEL_SELECT;
        cmd_val.u32_data = chan;
        cmd(&cmd_val);        
    // }
    
    return true;
}
static void fpgaCtl_adc_iq_reverse(void)
{
    if(rfBoard.is_iq_reverse()){
        struct fpgaCtl_cmd cmd_val;

        // log_debug("IQ Reverse!\n");

        mutex_get(&str_fpga.data_mtx);
        switch(str_fpga.adc_current_chan){
            case ADC_RX_CHANNEL_1_1:{
                cmd_val.u32_data = ADC_RX_CHANNEL_1_1_R;
            }break;
            case ADC_RX_CHANNEL_1_2:{
                cmd_val.u32_data = ADC_RX_CHANNEL_1_2_R;
            }break;
            case ADC_RX_CHANNEL_2_1:{
                cmd_val.u32_data = ADC_RX_CHANNEL_2_1_R;
            }break;
            case ADC_RX_CHANNEL_2_2:{
                cmd_val.u32_data = ADC_RX_CHANNEL_2_2_R;
            }break;
            default:break;                                    
        }

        // log_debug("current %#x, change to %#x\n", 
        // str_fpga.adc_current_chan,
        // cmd_val.u32_data);
        pthread_mutex_unlock(&str_fpga.data_mtx);
        
        cmd_val.en_dir = CMD_DIR_SET;
        cmd_val.en_class = CMD_CLASS_RX_CHANNEL_SELECT;
        cmd(&cmd_val);         
    }
}
static bool fpgaCtl_adc_tx_channel_select(bool is_channel2)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_TX_CHANNEL_SELECT;
    cmd_val.u32_data = is_channel2;
    cmd(&cmd_val);

    return true;
}
bool fpgaCtl_adc_tx_source_select(adc_tx_source_t source)
{
    struct fpgaCtl_cmd cmd_val;
    static adc_tx_source_t temp = TX_DC;
    if(source == 0xff)
    {
        source = temp;
    }
    temp = source;

    mutex_get(&str_fpga.data_mtx);
    str_fpga.tx_source = source;
    pthread_mutex_unlock(&str_fpga.data_mtx);

    if ((source == TX_DMA) || (source == TX_DMA_REVERSE) || \
    (source == TX_DMA_INTER_REVERSE) || (source == TX_DMA_INTER)) {
        source = (str_fpga.tx_iq_reverse ^ str_fpga.tx_send_reverse) ? TX_DMA_REVERSE : TX_DMA;

        if (str_fpga.tx_iq_interpolator) {
            source = (str_fpga.tx_iq_reverse ^ str_fpga.tx_send_reverse) ? TX_DMA_INTER_REVERSE : TX_DMA_INTER;
        }

    } else if ((source == TX_EXT_IQ_PC) || (source == TX_EXT_IQ_PC_REVERSE)) {
        source = str_fpga.tx_iq_reverse ? TX_EXT_IQ_PC_REVERSE : TX_EXT_IQ_PC;

    }        

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_TX_SOURCE_SELECT;
    uint8_t data = 0x05;
    switch(source)
    {
        case TX_DMA:        data = 0x05; break;
        case TX_DMA_REVERSE: data = 0x07; break;
        case TX_DMA_INTER: data = 0x06; break;
        case TX_DMA_INTER_REVERSE: data = 0x04; break;
        case TX_DC:         data = 0x00; break;
        case TX_EXT_IQ_PC:  data = 0x0a; break;
        case TX_EXT_IQ_PC_REVERSE: data = 0x0b; break;
        case TX_EXT_IQ_ARM: data = 0x0f; break;
        case TX_CAL_CHANNEL1: data = 0x03; break;
        case TX_CAL_CHANNEL2: data = 0x0c; break;
        default:            data = 0x05; break;
    }
    log_debug("set tx_source: %#x\n", data);

    cmd_val.u32_data = data;
    cmd(&cmd_val);

    fpga.reset_fir();

    return true;
}

static void fpgaCtl_tx_source_iq_reverse(bool is_reverse) {
    str_fpga.tx_iq_reverse = is_reverse;

    fpgaCtl_adc_tx_source_select(0xff);
}

static void fpgaCtl_tx_source_iq_interpolator(bool enable) {
    str_fpga.tx_iq_interpolator = enable;

    fpgaCtl_adc_tx_source_select(0xff);
}

static void fpgaCtl_tx_source_send_reverse(bool is_reverse) {
    str_fpga.tx_send_reverse = is_reverse;

    fpgaCtl_adc_tx_source_select(0xff);
}

static bool fpgaCtl_adc_clk_cfg(void)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_ADC_CLK_CFG;
    cmd(&cmd_val);
    return true;
}
static void fpgaCtl_adc_rx_source_select(uint8_t source)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_RX_SOURCE_SELECT;
    cmd_val.u32_data = source;
    cmd(&cmd_val);
}
static void fpgaCtl_spi_cs(uint8_t u8_val)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_CS;
    cmd_val.u32_data = u8_val;
    cmd(&cmd_val);
}
static void fpgaCtl_spi_sck(uint8_t u8_val)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_SCK;
    cmd_val.u32_data = u8_val;
    cmd(&cmd_val);
}
static void fpgaCtl_spi_sdo(uint8_t u8_val)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_SDO;
    cmd_val.u32_data = u8_val;
    cmd(&cmd_val);
}
static void fpgaCtl_rst_cmd(uint32_t data)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_RST;
    cmd_val.u32_data = data;
    cmd(&cmd_val);
}
static void fpgaCtl_rst_hold(uint32_t data)
{
    mutex_get(&str_fpga.data_mtx);
    str_fpga.rst &= ~data;
    fpgaCtl_rst_cmd(str_fpga.rst);
    pthread_mutex_unlock(&str_fpga.data_mtx);
}
static void fpgaCtl_rst_release(uint32_t data)
{
    mutex_get(&str_fpga.data_mtx);
    str_fpga.rst |= data;
    fpgaCtl_rst_cmd(str_fpga.rst);
    pthread_mutex_unlock(&str_fpga.data_mtx);
}
static void fpgaCtl_components_rst(uint32_t data)
{
    fpgaCtl_rst_hold(data);
    fpgaCtl_rst_release(data);
}
static void fpgaCtl_audio_rx_reset(bool is_reset)
{
    if(is_reset == true)
    {
        fpgaCtl_rst_hold(RESET_AUDIO_RX);
        // fpgaCtl_rst_hold(RESET_IQ_DMA_FIFO);
    }
    else
    {
        // fpgaCtl_rst_release(RESET_IQ_DMA_FIFO);
        fpgaCtl_rst_release(RESET_AUDIO_RX);
    }
}
static void fpgaCtl_usb30_ip_rst(bool is_reset)
{
    if(is_reset == true)
    {
        fpgaCtl_rst_hold(RESET_USB30_IP);
    }
    else
    {
        fpgaCtl_rst_release(RESET_USB30_IP);
    }
}
static void fpgaCtl_usb30_chip_rst(bool is_reset)
{
    if(is_reset == true)
    {
        fpgaCtl_rst_hold(RESET_USB30_CHIP);
    }
    else
    {
        fpgaCtl_rst_release(RESET_USB30_CHIP);
    }
}
static void fpgaCtl_usb30_rst(bool is_ip, bool is_rst)
{
    if(is_ip)
    {
        fpgaCtl_usb30_ip_rst(is_rst);
    }
    else
    {
        fpgaCtl_usb30_chip_rst(is_rst);
    }
    
}
static void fpgaCtl_fft_channel_rst(bool is_rst)
{
    // INFO("fft channel rst : %s\n", is_rst ? "rst" : "disable");
    if(is_rst == true)
    {
        fpgaCtl_rst_hold(RESET_LOGIC);
    }
    else
    {
        fpgaCtl_rst_release(RESET_LOGIC);
    }
}
static void fpgaCtl_dma_rst(bool is_rst, bool is_fft)
{
    if(is_fft)
    {
        str_fpga.is_fft_dma_rst = is_rst;
    }
    else
    {
        str_fpga.is_demo_dma_rst = is_rst;
    }
    
    if(is_rst == true)
    {
        fpgaCtl_rst_hold(is_fft ? RESET_IP_CORE_DMA : RESET_IQ_DMA_FIFO);
    }
    else
    {
        fpgaCtl_rst_release(is_fft ? RESET_IP_CORE_DMA : RESET_IQ_DMA_FIFO);

        // usleep(1000);
    }
}
static bool fpgaCtl_is_dma_rst(bool is_fft)
{
    return is_fft ? str_fpga.is_fft_dma_rst : str_fpga.is_demo_dma_rst;
}
static void fpgaCtl_lcd_byte(uint8_t u8_byte)
{
    for(uint8_t i = 0; i < 8; i++)
    {
        fpgaCtl_spi_sck(0);
        usleep(10);
        if(u8_byte & 0x80)
        {
            fpgaCtl_spi_sdo(1);
        }
        else
        {
            fpgaCtl_spi_sdo(0);
        }
        usleep(10);
        fpgaCtl_spi_sck(1);
        usleep(10);
        u8_byte <<= 1;
    }
    fpgaCtl_spi_sck(0);
    usleep(10);
}
static void fpgaCtl_lcd_cmd(uint8_t u8_cmd)
{
    fpgaCtl_spi_cs(0);
    usleep(100);
    fpgaCtl_spi_sck(0);
    usleep(10);
    fpgaCtl_spi_sdo(0);
    usleep(5);
    fpgaCtl_spi_sck(1);
    usleep(10);
    fpgaCtl_lcd_byte(u8_cmd);
    usleep(100);
    fpgaCtl_spi_cs(1);
    usleep(100);
}
static void fpgaCtl_lcd_data(uint8_t u8_data)
{
    fpgaCtl_spi_cs(0);
    usleep(100);
    fpgaCtl_spi_sck(0);
    usleep(10);
    fpgaCtl_spi_sdo(1);
    usleep(5);
    fpgaCtl_spi_sck(1);
    usleep(10);
    fpgaCtl_lcd_byte(u8_data);
    usleep(100);
    fpgaCtl_spi_cs(1);
    usleep(100);
}
void SPI_WriteComm_1(unsigned short CMD)
{
	fpgaCtl_spi_cs(0);
	usleep(100);
	fpgaCtl_lcd_byte(0x70);
	fpgaCtl_lcd_byte(CMD);
	usleep(100);
	fpgaCtl_spi_cs(1);
	usleep(100);
}
void SPI_WriteData_1(unsigned short tem_data)
{
	fpgaCtl_spi_cs(0);
	usleep(100);
	fpgaCtl_lcd_byte(0x72);
	fpgaCtl_lcd_byte(tem_data);
	usleep(100);
	fpgaCtl_spi_cs(1);
	usleep(100);
}
static void fpgaCtl_lcd_write(uint8_t u8_cmd, uint8_t u8_data)
{
    fpgaCtl_lcd_cmd(u8_cmd);
    fpgaCtl_lcd_data(u8_data);
}
static void fpgaCtl_lcd_light(uint8_t light)
{
    uint8_t ver;
    pm.ver_get(&ver);

    if(ver >= 1)
    {
        if (pm.is_new_lcd()) {
            light = 100 - light;
        }

        pm.lcd_light(light);
    }
    else
    {
        uint16_t data = 0xff;
        data = (float)light / 100 * data;

        if(pm.is_new_lcd())
        {           
            SPI_WriteComm_1(0x51); 
            SPI_WriteData_1(data);
        }
        else
        {
            fpgaCtl_lcd_write(0xb9, 0x01);
            fpgaCtl_lcd_data(data & 0xff);
        }
    }
        

}
static void fpgaCtl_lcd_init(void)
{
    fpgaCtl_spi_cs(1);
    usleep(100);
    fpgaCtl_spi_cs(0);
    fpgaCtl_components_rst(RESET_LCD);

    fpgaCtl_lcd_cmd(0x29);
    fpgaCtl_lcd_cmd(0x11);
    usleep(120000);
    fpgaCtl_lcd_write(0x36, 0x00);
    fpgaCtl_lcd_write(0x3a, 0x70);
    fpgaCtl_lcd_write(0xb0, 0x00);
    fpgaCtl_lcd_write(0xb8, 0x00);
    fpgaCtl_lcd_write(0xb9, 0x01);
    fpgaCtl_lcd_data(0x7f);
    fpgaCtl_lcd_write(0xb0, 0x03);
}
static void fpgaCtl_window_reset(windowTypeEnum win)
{
    struct fpgaCtl_cmd cmd_val;

    //! window reset
    fpgaCtl_components_rst(RESET_WINDOW);
    //! window set
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_WINDOW;
    cmd_val.u32_data = win;
    cmd(&cmd_val);
}
static void fpgaCtl_ui_det_type(detector_type type);
static void fpgaCtl_ui_det_accumulate();
static void fpgaCtl_ui_window_acc(windowTypeEnum win, uint32_t point,
        detector_type type, uint16_t acc)
{
    struct fpgaCtl_cmd cmd_val;

    
    //! FFT configuration
    cmd_val.en_class = CMD_CLASS_FFT;
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.u32_data = point;
    cmd(&cmd_val);

    mutex_get(&str_fpga.data_mtx);
    str_fpga.win = win;
    pthread_mutex_unlock(&str_fpga.data_mtx);

    fpgaCtl_window_reset(win);
    //detector type
    mutex_get(&str_fpga.data_mtx);
    str_fpga.det_type = type;
    pthread_mutex_unlock(&str_fpga.data_mtx);
    fpgaCtl_ui_det_type(str_fpga.det_type);

    //acc
    mutex_get(&str_fpga.data_mtx);
    str_fpga.acc = acc;
    pthread_mutex_unlock(&str_fpga.data_mtx);
    fpgaCtl_ui_det_accumulate();
    //reset dma
    axidma.period_set(true, point);

}

static void fpgaCtl_ui_window(windowTypeEnum win)
{
    static int8_t win_history = -1;

    if(win_history != win)
    {
        win_history = win;
        fpgaCtl_ui_window_acc(win, str_fpga.u16_fftPoint,
            str_fpga.det_type, str_fpga.acc);
    }

}
static void fpgaCtl_ui_det_accumulate(void)
{
    struct fpgaCtl_cmd cmd_val;
    static int16_t tmp = -1;
    bool is_set = false;

    mutex_get(&str_fpga.data_mtx);
    if(tmp != str_fpga.acc)
    {
        tmp = str_fpga.acc;
        is_set = true;
    }   
    pthread_mutex_unlock(&str_fpga.data_mtx);

    if(is_set)
    {
        //! detection configuration
        cmd_val.en_class = CMD_CLASS_DET;
        cmd_val.en_dir = CMD_DIR_SET;
        cmd_val.u32_data = tmp;
        cmd(&cmd_val);
    }
}
static void fpgaCtl_ui_det_type(detector_type type)
{
    int8_t type_history = -1;
    struct fpgaCtl_cmd cmd_val;

    if(type < PEAK)
    {
        type = PEAK;
    }
    if(type_history != type)
    {
        if(str_fpga.is_force_none == true)
        {
            type = NONE;
        }
        type_history = type;
        
        mutex_get(&str_fpga.data_mtx);
        str_fpga.det_type = type;
        pthread_mutex_unlock(&str_fpga.data_mtx);

        cmd_val.en_class = CMD_CLASS_DET_TYPE;
        cmd_val.en_dir = CMD_DIR_SET;
        cmd_val.u32_data = type;
        cmd(&cmd_val);
        

        if(str_fpga.det_type == AUTO)
        {
            if(str_fpga.rbw.is_manual == true)
            {
                lambda_get_manual(str_fpga.rbw.real_rbw);
            }
            else
            {
                lambda_get_auto();
            }
        }
    }
}
static void fpgaCtl_ui_det_unit(bool is_linear)
{
    str_fpga.ui_unit_is_linear = is_linear;
}
static void fpgaCtl_ui_fft_point(uint32_t point)
{
    static int32_t point_history = -1;

    if(point_history != point)
    {
        point_history = point;
        fpgaCtl_ui_window_acc(str_fpga.win, point,
            str_fpga.det_type, str_fpga.acc);
    }
}
static void fpga_demo_compensate(uint16_t fir)
{
    uint16_t cic = fir;
    bool cal = false;

    do
    {
        if(fir % 2)
        {
            cal = true;
        }

        fir /= 2;
        if(fir <= 1)
        {
            break;
        }
    }while(cal == false);

    if(cal == true)
    {
        float step = 0.5f / ((uint32_t)str_fpga.u16_fftPoint * (uint32_t)cic);
        float numerator, denominator;

        numerator = sinf(M_PI * cic * step);
        denominator = sinf(M_PI * step);

        double gain = powf(numerator / denominator, 6);

        gain = 20 * log10(gain);
        double actually = gain * 0.1660964047444;

        if(actually != (int)actually)
        {
            actually = (int)actually + 1;
        }

        actually = actually * 6.0205999132796;

        str_fpga.demo_compensate = actually - gain;
    }
    else 
    {
        str_fpga.demo_compensate = 0;
    }

    // printf("compensate = %f\n", str_fpga.demo_compensate);
}
static float fpga_demo_compensate_get(void)
{
    return str_fpga.demo_compensate;
}
static uint16_t fpga_change_fir_get(void)
{
    return str_fpga.change_fir;
}
static void fpga_demo_fir_set(uint16_t fir)
{
    struct fpgaCtl_cmd cmd_val;

    mutex_get(&str_fpga.data_mtx);
    str_fpga.change_fir = fir;
    pthread_mutex_unlock(&str_fpga.data_mtx);

    INFO("------------->demo fir: %d\n", str_fpga.change_fir);
    cmd_val.en_class = CMD_CLASS_DEMODU_FIR;
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.u32_data = fir;
    if(interferometer.running && interferometer.running())
    {
        axidma.data_control(false, false);
    }    
    cmd(&cmd_val);
    if(interferometer.running && interferometer.running())
    {
        usleep(1000);
        axidma.data_control(false, true);
    }
    fpga.rst_cic();    

    fpga_demo_compensate(fir);
}
static float fpgaCtl_demodulate_freq(uint32_t freq)
{
    // static uint32_t his_freq = UINT32_MAX;

    // if(his_freq == freq)
    // {
    //     goto quick_out;
    // }

    // his_freq = freq;

    freq /= 0.86f;

    float image_fir = str_fpga.adc_rate / freq;
    uint16_t real_fir = (uint16_t)(image_fir / 2) * 2;
    // uint16_t tmp_fir = (uint16_t)(image_fir / 2) * 2;
    // uint16_t real_fir = 1;

    // do
    // {
    //     real_fir *= 2;
    // }while(real_fir <= tmp_fir);

    // real_fir /= 2;

    if((real_fir != 1) && (real_fir < 8))
    {
        real_fir = 1;
    }
    if(real_fir > FIR_MAXIMUM)
    {
        real_fir = FIR_MAXIMUM;
    }

    str_fpga.fir_input = (float)str_fpga.adc_rate / real_fir;
    

    // INFO("request freq = %d, image fir = %f, real_fir = %d, real fir input rate = %f\n",
    //     freq, image_fir, real_fir, str_fpga.fir_input);
    // INFO("request freq = %d, image fir = %f, tmp_fir = %d, real_fir = %d, real fir input rate = %f\n",
    //         freq, image_fir, tmp_fir, real_fir, str_fpga.fir_input);

    fpga_demo_fir_set(real_fir);

quick_out:
    return str_fpga.fir_input;
}
static uint32_t fpgaCtl_change_bw_get(void)
{
    return str_fpga.fir_input;
}
static void fpgaCtl_demodulate_channel(demo_chan chan)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_class = CMD_CLASS_DEMODU_CHAN;
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.u32_data = chan;
    cmd(&cmd_val);
}
static void fpgaCtl_interferometer_pkg_lev(uint16_t lev)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_class = CMD_CLASS_INTERFEROMETER_PKG_LEV;
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.u32_data = lev;
    cmd(&cmd_val);
}
static void fpgaCtl_interferometer_pkg_frame(uint16_t frame)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_class = CMD_CLASS_INTERFEROMETER_PKG_FRAME;
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.u32_data = frame;

    if(cmd_val.u32_data < 2)
    {
        cmd_val.u32_data = 2;
    }
    if(interferometer.running && interferometer.running())
    {
        axidma.data_control(false, false);
    } 
    cmd(&cmd_val);
    if(interferometer.running && interferometer.running())
    {
        usleep(1000);
        axidma.data_control(false, true);
    }    
}
static void fpgaCtl_interferometer_pkg_mode(bool is_single_mode)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_class = CMD_CLASS_INTERFEROMETER_PKG_MODE;
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.u32_data = is_single_mode;
    if(interferometer.running && interferometer.running())
    {
        axidma.data_control(false, false);
    }    
    cmd(&cmd_val);  
    if(interferometer.running && interferometer.running())
    {
        usleep(1000);
        axidma.data_control(false, true);
    }     
}
static void fpgaCtl_interferometer_pkg_ref(bool is_port2)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_class = CMD_CLASS_INTERFEROMETER_PKG_REF;
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.u32_data = is_port2;
    cmd(&cmd_val);   
}
static uint32_t fpgaCtl_dna_get(void)
{
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_class = CMD_CLASS_DNA_GET;
    cmd_val.en_dir = CMD_DIR_GET;
    cmd(&cmd_val);
    
    return cmd_val.u32_data; 
}
static bool fpgaCtl_interferometer_trigger_wait(uint64_t prep_time)
{
    axidma.data_control(false, true);
    // printf("wait = %d\n", prep_time);
    if(prep_time < 70000)
    {
        prep_time = 70000;
    }
    for(uint8_t i = 0; i < prep_time / 1000000; i++)
    {
        usleep(1000000);
    }
    usleep(prep_time % 1000000);
    axidma.data_control(false, false);

    return true;
}
static void fpgaCtl_demo_dds_offset_reverse(bool is_reverse)
{
    str_fpga.demo_dds_reverse = is_reverse;
}
static void fpgaCtl_demo_dds_offset(int32_t offset)
{
    str_fpga.demo_dds_offset = offset;

    int32_t base_freq = str_fpga.change_dds_real;

    // printf("dds reverse: %d\n", str_fpga.demo_dds_reverse);

    uint64_t result = base_freq - offset; 

    // log_debug("demodu dds offset = %llu\n", result);    

    struct fpgaCtl_cmd cmd_val;

    uint64_t temp = result * 1073741824;
    uint32_t reg_val = temp / (uint64_t)str_fpga.adc_rate;

    // INFO("set demo dds offset = %d, fft dds shift = %u, result = %llu,reg_val = %#x\n", 
    // offset, base_freq, result, reg_val);

    cmd_val.en_class = CMD_CLASS_DDS_DEMODU;
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.u32_data = reg_val;  

    cmd(&cmd_val);
}
static void fpgaCtl_change_dds_freq(uint32_t freq)
{
    struct fpgaCtl_cmd cmd_val;

    if((freq == 0) && (str_fpga.adc_shift_sw))
    {
        freq = str_fpga.change_dds;
    }
    uint64_t base_freq = freq;

    if(str_fpga.adc_shift_sw && rfBoard.is_fft_dds_reverse())
    {   
        base_freq = str_fpga.adc_rate - freq;
    }

    // log_debug("dds freq = %llu\n", base_freq);

    str_fpga.change_dds_real = base_freq;

    uint64_t temp = base_freq * 1073741824;
    uint32_t reg_val = temp / (uint64_t)str_fpga.adc_rate;

    // static uint32_t his_val = UINT32_MAX;

    // if(reg_val != his_val)
    // {
    //     his_val = reg_val;

        cmd_val.en_class = CMD_CLASS_DDS;
        cmd_val.en_dir = CMD_DIR_SET;
        cmd_val.u32_data = reg_val;
        if(interferometer.running && interferometer.running())
        {
            axidma.data_control(false, false);
        }        
        cmd(&cmd_val);
        if(interferometer.running && interferometer.running())
        {
            usleep(1000);
            axidma.data_control(false, true);
        } 
        if(str_fpga.adc_shift_sw)
        {   
            str_fpga.change_dds = freq;
        }
    // }
}
static void fpgaCtl_tx_dds_freq(uint32_t freq)
{
    struct fpgaCtl_cmd cmd_val;
    uint32_t reg_val = (uint64_t)freq * 65536 / str_fpga.dac_rate;
    str_fpga.dac_freq_shift = freq;

    cmd_val.en_class = CMD_CLASS_TX_DDS_FREQ;
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.u32_data = reg_val;
    cmd(&cmd_val);
}
static void fpgaCtl_rx_bw(uint32_t *bw)
{
    *bw = str_fpga.adc_rate;
}
static bool find_value(int32_t low, int32_t high, float request_value, int32_t *index)
{
        int32_t find_index = (low + high) / 2;

        if(low <= high)
        {
                // printf("low: <%3d>  high: <%3d> index: <%3d>  = <%f> ,count: <%3d>\n",
                //        low, high, find_index,lambda_buf[find_index], str_fpga.rbw.find_count);
                if(lambda_buf[find_index] == request_value)
                {
                        *index = find_index;
                        return true;
                }
                else if(lambda_buf[find_index] < request_value)
                {
                        low = find_index + 1;
                        str_fpga.rbw.find_count++;
                        return find_value(low, high, request_value, index);
                }
                else if(lambda_buf[find_index] > request_value)
                {
                        high = find_index - 1;
                        str_fpga.rbw.find_count++;
                        return find_value(low, high, request_value, index);
                }
        }
        *index = high;
        return true;
}
static float linear_interpolation(float x, float x0, float x1,float y0, float y1)
{
    float result = 0;
    if(x1 != x0)
    {
        result = (y0 + (y1 - y0) * (x - x0)/(x1 - x0));
    }
    else
    {
        result = y0;
    }

    return result;
}

static void alpha_get(void)
{
    int32_t low_index = 0;
    int32_t high_index = ALPHA_BUF_SIZE - 1;
    int32_t index;
    if(find_value(low_index, high_index, str_fpga.rbw.final_lambda, &index) == true)
    {
            // dbg("The index of value [%f] is <%d>\n", str_fpga.rbw.final_lambda, index);
    }
    else
    {
            dbg("Sorry, the list doesn't include this value.\n");
    }
    float x = str_fpga.rbw.final_lambda;
    uint16_t start = index;
    uint16_t stop = index + 1;
    if(stop > high_index)
    {
        stop = high_index;
    }
    float x0 = lambda_buf[start];
    float x1 = lambda_buf[stop];
    float y0 = alpha_buf[start];
    float y1 = alpha_buf[stop];

    // dbg("get lambda x0 = %f, x = %f, x1 = %f\n", x0, x, x1);
    float alpha = linear_interpolation(x, x0, x1, y0, y1);
    // dbg("get alpha y0 = %f, y1 = %f, alpha = %f\n", y0, y1, alpha);
    fpga_gas_alpha_set(alpha);
    str_fpga.win_rst = true;
    fpgaCtl_window_reset(WINDOW_GAUSSIAN);

    y0 = amp_buf[start];
    y1 = amp_buf[stop];
    float amp = linear_interpolation(x, x0, x1, y0, y1);
    str_fpga.rbw.level_offset = amp - amp_buf[0] + RBW_OFFSET;
    dbg("get amp y0 = %f, y1 = %f, amp = %f, offset = %f\n", y0, y1, amp,
    str_fpga.rbw.level_offset);
}
static void fpgaCtl_reset_win_only(void)
{
    if(str_fpga.win_rst == true)
    {
        str_fpga.win_rst = false;

        fpgaCtl_window_reset(WINDOW_GAUSSIAN);
    }
}
static void fpgaCtl_rbw_offset(float *offset)
{
    *offset = str_fpga.rbw.level_offset;
}
static void unit_get(float *value, char *unit)
{
    if((*value) < KHZ)
    {
        *unit = ' ';
    }
    else if((*value >= KHZ) && (*value < MHZ))
    {
        *value /= KHZ;
        *unit = 'K';
    }
    else if((*value >= MHZ) && (*value < GHZ))
    {
        *value /= MHZ;
        *unit = 'M';
    }
    else
    {
        *value /= GHZ;
        *unit = 'G';
    }

}
#define FREQ_BUF_SIZE 50
static char freq_buf[FREQ_BUF_SIZE];
static char *frequency_get(uint32_t freq)
{
    float rate = freq;
    char unit = 0; 
    unit_get(&rate, &unit);
    snprintf(freq_buf, FREQ_BUF_SIZE, "%f%cHz", rate, unit);

    return freq_buf;
}
static float fpgaCtl_ui_data_speed(float speed);
static float fpgaCtl_acc_set(void);

static void fpga_fir_gain(void)
{
    int gain = 1;
    if(str_fpga.fix_fir >= 8)
    {
        int n = log2f(str_fpga.fix_fir / 8) / 2;
        gain = powf(2, n + 1);
    } 

    if(gain > 16)
    {
        gain = 16;
    }

    uint8_t cic_gain = 1;
    uint8_t fir_gain = gain;

    if(fir_gain > 8)
    {
        fir_gain = 8;
        cic_gain = gain / fir_gain;
        
        if(cic_gain > 64)
        {
            cic_gain = 64;
            fir_gain = cic_gain / 64;
        }
    }

    // printf("set cic gain = %d, fir gain = %d\n",
    // cic_gain, fir_gain);

    fpga.fix_change_amp_set(fir_gain, 
    cic_gain, true);
}
static const fft_buf_t * fpgaCtl_user_bw(uint32_t bw)
{
    if(bw < 400)
    {
        goto quick_exit;
    }
    str_fpga.user_bw = bw;

    uint32_t actually_bw = 0;
    // uint32_t fft_in_bw = bw * 16 / 7;
    uint32_t fft_in_bw = !str_fpga.adc_shift_sw ? bw : bw / 0.86f;
    uint16_t fir_val = 1;
    uint16_t factor = 1;

     while((fft_in_bw < str_fpga.adc_rate / fir_val) &&
    (fir_val <= FIR_MAXIMUM))
    {
        factor = 2;
        if(fir_val * factor == 4)
        {
            factor = 4;
        }
       fir_val *= factor;
    }

    if((str_fpga.adc_rate / fir_val != fft_in_bw) && (fir_val >= 2))
    {
        fir_val /= 2;
        if(fir_val == 4)
        {
            fir_val = 2;
        }
    }


    // if((bw > 4000000) && (bw <= 8000000))
    // {
    //     fir_val = 4;
    // }
    // else if (bw <= 4000000)
    // {
    //     fir_val = 8;
    //     while((fft_in_bw < str_fpga.adc_rate / fir_val) &&
    //     (fir_val <= 8192))
    //     {
    //         fir_val *= factor;
    //     }

    //     if(str_fpga.adc_rate / fir_val != fft_in_bw)
    //     {
    //         fir_val /= 2;
    //     }
    // }

    actually_bw = str_fpga.adc_rate / fir_val;

    str_fpga.fix_bw = actually_bw;
    str_fpga.rbw.final_fftfs = actually_bw;

    float step = (float)str_fpga.fix_bw / (float)str_fpga.u16_fftPoint;
    uint16_t p = bw / step;
    if(bw / step != p)
    {
        p += 1;
    }

    if(p % 2 != 0)
    {
        p += 1;
    }

    str_fpga.buf_set.point = p;
    str_fpga.buf_set.span = p * step;

    log_debug("adc rate = %u, fir_val = %d, actually_bw = %u, p = %d, span = %d\n",
    str_fpga.adc_rate, fir_val, actually_bw, p, str_fpga.buf_set.span);   

    fpgaCtl_components_rst(RESET_ADC_LOGIC);
    if(str_fpga.adc_current_chan == ADC_RX_CHANNEL_1_1 ||
       str_fpga.adc_current_chan == ADC_RX_CHANNEL_2_2)
    {
        // fir.out_bw(0);
    }  

    fpgaCtl_ui_fir_set(fir_val);
    fpgaCtl_acc_set();
    fpgaCtl_demodu_channel_reset();
    // fpga_fir_gain();
    

    if(str_fpga.rbw.is_manual == true)
    {
        lambda_get_manual(str_fpga.rbw.real_rbw);
    }
    else
    {
        lambda_get_auto();
    }    
    fpgaCtl_fir_compensate_handle(fir_val, WINDOW_MAXIMUM / 2);

    if(str_fpga.bw_par_refresh)
    {
        str_fpga.bw_par_refresh();
    }
quick_exit:
    return &str_fpga.buf_set;
}
static void fpgaCtl_bw_par_refresh_callback(void (*cb) (void))
{
    str_fpga.bw_par_refresh = cb;
}
static void fpgaCtl_fft_ret_par(uint16_t *p, uint32_t *span)
{
    *p = str_fpga.buf_set.point;
    *span = str_fpga.buf_set.span;
}
static bool fpgaCtl_sysInit(void)
{
    bool b_return = true;

#ifdef USE_RBIO    
    struct fpgaCtl_cmd cmd_val;

    cmd_val.en_dir = CMD_DIR_SET;
#endif    
    /// initialization lcd,this function is used at ramdisk
    // fpgaCtl_lcd_init();
    fpgaCtl_ui_window(DEFAULT_WIN);
    fpgaCtl_ui_fft_point(DEFAULT_FFT_P);
    fpgaCtl_ui_fir_set(DEFAULT_FIR);
    fpgaCtl_ui_det_type(DEFAULT_DET_TYPE);
    fpgaCtl_ui_det_accumulate();
    fpgaCtl_ui_det_unit(DEFAULT_UNIT);
    fpgaCtl_change_dds_freq(str_fpga.adc_freq_shift);
    fpgaCtl_demodulate_channel(DEFAULT_DEMODU_CHAN);
    fpgaCtl_demodulate_freq(DEFAULT_DEMODU_FREQ);
    fpgaCtl_ui_data_speed(str_fpga.speed);
    fpga_demo_fir_set(524);

    rfBoard.sample_rate(str_fpga.adc_rate, true, NULL);
    fpgaCtl_components_rst(RESET_ADC_LOGIC);
    fpgaCtl_tx_dds_freq(FPGA_TX_SOURCE_D_DDS);
    fpga.fix_change_amp_set(1, 1, false);

    // fpga.audio_rx_reset(true);
#ifdef USE_RBIO
    //! rbio set
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.en_class = CMD_CLASS_RBIO;
    cmd_val.u32_data = 0;
    cmd(&cmd_val);
#endif
    // fpga.usb30_rst(true, true);
    fpga.usb30_rst(false, true);

    return b_return;
}
static void fpgaCtl_demodu_channel_reset(void)
{
    fpgaCtl_change_dds_freq(str_fpga.adc_freq_shift);
    fpgaCtl_demo_dds_offset(str_fpga.demo_dds_offset);
}
static float fpgaCtl_acc_set(void)
{
    static bool is_reset_det = false;
    static uint8_t det_buf = 0;
    float speed = (double)str_fpga.u16_fftPoint * 1000 / str_fpga.fix_bw;
    uint16_t acc = str_fpga.speed / speed;
    // INFO("one frame speed is %f ms, acc set to %d, one frame time = %fms\n", speed, acc,
    // str_fpga.speed);
    // INFO("usb3.0 speed = %fms\n", (double)str_fpga.fix_fir * 1000 / (double)str_fpga.adc_rate );

    float real_speed = str_fpga.speed;
    if(acc >= ACC_MINIMUM)
    {
        mutex_get(&str_fpga.data_mtx);
        str_fpga.acc = acc;
        pthread_mutex_unlock(&str_fpga.data_mtx);

        str_fpga.is_force_none = false;
        fpgaCtl_ui_det_accumulate();
        if(is_reset_det == true)
        {
            is_reset_det = false;
            fpgaCtl_ui_det_type(det_buf);
        }
        det_buf = str_fpga.det_type;
    }
    else
    {
        real_speed = speed;
        fpgaCtl_ui_det_type(NONE);
        is_reset_det = true;
        str_fpga.is_force_none = true;
    }

    real_speed += CAL_TIME;

    str_fpga.fft_trigger_cnt = 50 / real_speed + 0.5f;

    if(str_fpga.fft_trigger_cnt == 0)
    {
        str_fpga.fft_trigger_cnt = 1;
    }

    // INFO("get fft_trigger_cnt = %d\n", str_fpga.fft_trigger_cnt);

    return real_speed;

}
static uint16_t fpgaCtl_gain_dealy_get(void)
{
    uint16_t gain_delay = 1;

    if((str_fpga.fix_fir >= 8) && (str_fpga.fix_fir <= 16))
    {
        gain_delay = 10;
    }
    else if((str_fpga.fix_fir > 16) && (str_fpga.fix_fir <= 64))
    {
        gain_delay = 6;
    }
    else if((str_fpga.fix_fir > 64) && (str_fpga.fix_fir <= 2048))
    {
        gain_delay = 3;
    }

    return gain_delay;
}
static float fpgaCtl_ui_data_speed(float speed)
{
    str_fpga.request_speed = 10;
    if(speed == 0)
    {
        speed = str_fpga.request_speed;
    }

    if(speed < MINIMUM_SPEED)
    {
        speed = MINIMUM_SPEED;
    }

    str_fpga.request_speed = speed;

    static float speed_history = -1;
    
    speed -= CAL_TIME;
    //sweep mode
    if(rfBoard.sweep_point_get(true) > 1)
    {
        speed -= ADC_LOCK_TIME;
        speed /= (fpga.dma_stable_cnt() + 1);
    } 

    if(speed_history != speed)
    {
        speed_history = speed;
        str_fpga.speed = speed;
        speed = fpgaCtl_acc_set();
    }

    return speed;
}
//this function can only be used in spec mode
static uint32_t fpgaCtl_sweep_time(void)
{
    uint32_t time = rfBoard.sweep_point_get(true) * str_fpga.request_speed;

    return time;
}
static void fpgaCtl_adc_interface_rst(uint32_t sample_rate)
{
    str_fpga.adc_rate = sample_rate;
    fpgaCtl_components_rst(RESET_ADC_LOGIC);
    fpgaCtl_acc_set();
    fpgaCtl_ui_fir_set(str_fpga.fix_fir);
    fpgaCtl_demodu_channel_reset();
    //reset demodulation bw
    fir.out_bw(0);
}
static void fpgaCtl_gain_set(int gain)
{
    if((gain == 0) || (gain % 2 != 0))
    {
        return;
    }

    if(gain > 0)
    {
        if(str_fpga.fpga_current_gain * gain <= 4096)
        {
            str_fpga.fpga_current_gain *= gain;
        }
        else 
        {
            str_fpga.fpga_current_gain = 4096;
        }
    }
    else if(gain < 0)
    {
        gain = -gain;
        if(str_fpga.fpga_current_gain / gain >= 1)
        {
            str_fpga.fpga_current_gain /= gain;
        }
        else 
        {
            str_fpga.fpga_current_gain = 1;
        }
    }

    // printf("gain = %d, current gain = %d\n", gain, str_fpga.fpga_current_gain);
    uint8_t cic_gain = str_fpga.fpga_current_gain;
    uint8_t fir_gain = 1;

    if(str_fpga.fpga_current_gain > 64)
    {
        cic_gain = 64;
        fir_gain = str_fpga.fpga_current_gain / 64;
    }

    fpga.fix_change_amp_set(fir_gain, 
    cic_gain, true);
}
static void fpgaCtl_fix_change_amp_set(uint8_t fir_amp, uint8_t cic_amp, bool is_tx)
{
    struct fpgaCtl_cmd cmd_val;

    // printf("fir gain is %d, cic gain is %d\n", fir_amp, cic_amp);

    if(fir_amp > 64)
    {
        fir_amp = 64;
    }

    if(cic_amp > 64)
    {
        cic_amp = 64;
    }

    cmd_val.en_class = CMD_CLASS_FIX_AMP;
    cmd_val.en_dir = CMD_DIR_SET;
    cmd_val.u32_data = fir_amp | (uint16_t)cic_amp << 8 | (uint32_t)is_tx << 16;
    cmd(&cmd_val);

    str_fpga.fir_gain = fir_amp;
    str_fpga.cic_gain = cic_amp;
}
static uint16_t fpga_current_gain_get(void)
{
    str_fpga.fpga_current_gain = str_fpga.fir_gain * str_fpga.cic_gain;

    if(str_fpga.fix_fir < 8)
    {
        return 1;
    }

    return str_fpga.fpga_current_gain;
}
static void fpga_adc_freq_shift(uint32_t *shift)
{
    *shift = str_fpga.adc_freq_shift;
}
static void fpga_dac_freq_shift(uint32_t *shift)
{
    switch(str_fpga.tx_source)
    {
        case TX_DC : *shift = 0;break;
        // case TX_DDS:*shift = str_fpga.dac_freq_shift;break;
        default:break;
    }
}
static uint32_t fpga_ui_bw_get(void)
{
    //返回真实带宽，以求得真实的步进
    return str_fpga.fix_bw;
}
static bool fpga_ui_unit_is_linear(void)
{
    return str_fpga.ui_unit_is_linear;
}
static void fpga_reset_iq_package(void)
{
    fpgaCtl_components_rst(RESET_IQ_PKG);
}
static uint8_t fpga_fft_trigger_cnt(void)
{
    return str_fpga.is_waterfall ? 1 : str_fpga.fft_trigger_cnt;
}
static void fpga_waterfall_switch(bool is_on)
{
    str_fpga.is_waterfall = is_on;
}
static uint16_t fpga_fft_point_get(void)
{
    return str_fpga.u16_fftPoint;
}
static void fpga_reset_fir(void)
{
    fpgaCtl_components_rst(RESET_ADC_LOGIC);
}
static void fpga_reset_cic(void)
{
    fpga_reset_fir();
    fpgaCtl_components_rst(RESET_CIC);
    fpgaCtl_fir_val_rst();
    if((str_fpga.adc_current_chan == ADC_RX_CHANNEL_1_2 ||
       str_fpga.adc_current_chan == ADC_RX_CHANNEL_2_1) &&
       (interferometer.running()))
       {
           axidma.data_control(false, false);
           usleep(1000);
           axidma.data_control(false, true);
       }    
}
static void fpga_stable_wait_sw(bool is_on)
{
    str_fpga.stable_wait = is_on;

    //it's in spec mode,i should set speed myself
    if(is_on)
    {
        float speed = DEFAULT_UI_SPEED / rfBoard.sweep_point_get(true);

        if(speed < MINIMUM_SPEED)
        {
            speed = MINIMUM_SPEED;
        }
        fpga.ui_data_speed(speed);
    }
    else
    {
        fpga.ui_data_speed(10);
    }
}
static void fpga_tx_source_gen(int32_t *buf, uint16_t size, bool sw)
{
    fpga.adc_test_send_ctrl(3);
    usleep(1000);
    if(sw == true)
    {
        uint32_t status = 0;
        fpga.mdlt_status_get(&status);
        fpga.adc_test_num_set(size);
        usleep(1000);
        fpga.adc_test_send_ctrl(1);
        usleep(1000);
        fpga.mdlt_status_get(&status);

        for(int i = 0; i < size; i++)
        {
            fpga.adc_test_send_index_set(i);
            fpga.adc_test_send_data_set(buf[i]);
        }
        fpga.adc_test_send_ctrl(2);
        usleep(1000);
        fpga.mdlt_status_get(&status);
    }
}
#define TX_MODU_LEV_MAX     (2047)
#define TX_MAXIMUM_POINT    (4096)
static void fpga_tx_samp_rate_set(void)
{
    rfBoard.sample_rate(str_fpga.tx_modu.samp_rate, false, NULL);
}
static void fpga_tx_samprate(uint32_t samp_rate)
{
    str_fpga.tx_modu.samp_rate = samp_rate;

    DEBUG("tx samp rate -> <%u>\n", str_fpga.tx_modu.samp_rate);

    str_fpga.tx_inter = str_fpga.tx_modu.samp_rate <= 20000000UL ? 4 : 2;


    fpga_tx_samp_rate_set();
    // engine.separate_thread(fpga_tx_samp_rate_set);

    str_fpga.adc_rx_rst = true;
}
static void fpga_rx_samp_rate_rst(void)
{
    rfBoard.sample_rate(str_fpga.adc_rate, true, NULL);
}
/*
* 注意：当将 TX 调制修改为通过 PS 端 DMA 驱动时，这个机制便不再被需要了
*/
static void fpga_adc_rx_rst(void)
{
    if(str_fpga.adc_rx_rst == true)
    {
        str_fpga.adc_rx_rst = false;

        DEBUG("reset rx samp rate\n");

        // engine.separate_thread(fpga_rx_samp_rate_rst);
        // sleep(1);
        fpga_rx_samp_rate_rst();
    }
}
static uint32_t fpga_real_demodu_freq(uint32_t freq)
{
    // 0.1Hz step
    float real_freq = (float)freq / 10;

    uint32_t gen_size = str_fpga.tx_modu.samp_rate / real_freq + 0.5f;

    log_debug("freq = %f, get gen size = %u\n", real_freq, gen_size);

    return gen_size;
}
static void fpga_tx_am(uint32_t freq, uint8_t deep, bool sw, uint32_t samp_rate)
{
    str_fpga.tx_modu.samp_rate = samp_rate;
    uint32_t gen_size = fpga_real_demodu_freq(freq);
    float real_freq = (double)str_fpga.tx_modu.samp_rate / (double)gen_size;
    uint32_t gen_bytes = gen_size * sizeof(float);
    float tmp = 2 * M_PI * (float)real_freq / (float)str_fpga.tx_modu.samp_rate;
    int32_t *send_buf = axidma.send_buf();
    gen_bytes = axidma.tx_size(gen_bytes);
    gen_size = gen_bytes / sizeof(float);

    str_fpga.tx_modu.sw = sw;

    log_debug("gen bytes: %u\n", gen_bytes);
    log_debug("real freq = %f, samp rate = %"PRIu32"\n", real_freq, str_fpga.tx_modu.samp_rate);

    struct timeval begin;
    struct timeval end;

    if(sw == true)
    {
        float f_deep = (float)deep / 100;
        float n = TX_MODU_LEV_MAX / (1 + f_deep);

        gettimeofday(&begin, NULL);
        for(int i = 0; i < gen_size; i++)
        {
            send_buf[i] =  (1 + f_deep * cosf(tmp * i)) * n;
            send_buf[i] <<= 4;
            send_buf[i] &= 0xffff;

            // int i_val = cos(tmp * i) * TX_MODU_LEV_MAX;
            // int q_val = sin(tmp * i) * TX_MODU_LEV_MAX;

            // send_buf[i] = (q_val << 20) | ((i_val << 4) & 0xffff);
        }
        gettimeofday(&end, NULL);
        unsigned long timer = (1000000 * (end.tv_sec - begin.tv_sec) + end.tv_usec - begin.tv_usec);
        log_debug("generate am cost: %luus\n", timer);
        str_fpga.tx_modu.gen_bytes = gen_bytes;
    }
}
static uint32_t fpga_maximum_deviation(bool is_fm, uint32_t freq)
{
    float real_freq = (float)freq / 10;
    if(is_fm)
    {
        return (str_fpga.tx_modu.samp_rate / 4 - real_freq);
    }

    return (str_fpga.tx_modu.samp_rate / (4 * real_freq) - M_PI / 2) * 180 / M_PI;
    // return ((double)str_fpga.tx_modu.samp_rate / (4 * freq)) * 180.0 / M_PI;
}
static uint32_t fpga_tx_fm(uint32_t freq, uint32_t deviation, bool sw, uint32_t samp_rate)
{
    str_fpga.tx_modu.samp_rate = samp_rate;
    uint32_t real_deviation = fpga_maximum_deviation(true, freq);
    if(deviation > real_deviation)
    {
        deviation = real_deviation;
    }

    uint32_t gen_size = fpga_real_demodu_freq(freq);
    float real_freq = (double)str_fpga.tx_modu.samp_rate / (double)gen_size;
    uint32_t gen_bytes = gen_size * sizeof(float);
    float kf = (float)deviation / (float)real_freq;
    float tmp = 2 * M_PI * (float)real_freq / (float)str_fpga.tx_modu.samp_rate;
    int32_t *send_buf = axidma.send_buf();
    gen_bytes = axidma.tx_size(gen_bytes);
    gen_size = gen_bytes / sizeof(float);

    DEBUG("fm modulation: freq = %f, deviation = %u\n", real_freq, deviation);

    str_fpga.tx_modu.sw = sw;

    int32_t i = 0;
    int32_t q = 0;
    float val = 0;

    struct timeval begin;
    struct timeval end;
    if(sw == true)
    {
        gettimeofday(&begin, NULL);
        for(int k = 0; k < gen_size; k++)
        {
            val = sin(tmp * k);

            i = cos(kf * val) * TX_MODU_LEV_MAX;
            q = -sin(kf * val) * TX_MODU_LEV_MAX;

            send_buf[k] = ((uint32_t)q << 20) | (((uint32_t)i << 4) & 0xffff);
        }
        gettimeofday(&end, NULL);
        unsigned long timer = (1000000 * (end.tv_sec - begin.tv_sec) + end.tv_usec - begin.tv_usec);
        log_debug("generate fm cost: %luus\n", timer);

        str_fpga.tx_modu.gen_bytes = gen_bytes;
    }

    return real_deviation;
}
static uint32_t fpga_tx_pm(uint32_t freq, uint32_t deviation, bool sw, uint32_t samp_rate)
{
    str_fpga.tx_modu.samp_rate = samp_rate;
    uint32_t real_deviation = fpga_maximum_deviation(false, freq);
    if(deviation > real_deviation)
    {
        deviation = real_deviation;
    }

    uint32_t gen_size = fpga_real_demodu_freq(freq);
    float real_freq = (double)str_fpga.tx_modu.samp_rate / (double)gen_size;
    uint32_t gen_bytes = gen_size * sizeof(float);

    float kp = (float)deviation * M_PI / 180.0f;
    float tmp = 2 * M_PI * (float)real_freq / (float)str_fpga.tx_modu.samp_rate;
    int32_t *send_buf = axidma.send_buf();
    int32_t i = 0;
    int32_t q = 0;
    float val = 0;

    gen_bytes = axidma.tx_size(gen_bytes);
    gen_size = gen_bytes / sizeof(float);

    str_fpga.tx_modu.sw = sw;

    struct timeval begin;
    struct timeval end;

    if(sw == true)
    {
        gettimeofday(&begin, NULL);
        for(int k = 0; k < gen_size; k++)
        {
            val = cos(tmp * k);

            i = cos(kp * val) * TX_MODU_LEV_MAX;
            q = -sin(kp * val) * TX_MODU_LEV_MAX;

            send_buf[k] = ((uint32_t)q << 20) | (((uint32_t)i << 4) & 0xffff);
        }
        gettimeofday(&end, NULL);
        unsigned long timer = (1000000 * (end.tv_sec - begin.tv_sec) + end.tv_usec - begin.tv_usec);
        log_debug("generate pm cost: %luus\n", timer);
        str_fpga.tx_modu.gen_bytes = gen_bytes;
    }

    return real_deviation;
}

static void fpga_tx_iq(bool sw) {
    str_fpga.tx_modu.sw = sw;
}

static void fpga_refresh_tx_data(void)
{
    if(str_fpga.tx_modu.sw == true)
    {
        axidma.send_str(str_fpga.tx_modu.gen_bytes);
    }
    else
    {
        axidma.send_stop();
    }
}
static void fpga_reset_tx_bytes(uint32_t bytes) {
    str_fpga.tx_modu.gen_bytes = bytes;

    log_debug("set tx bytes: %u\n", bytes);
}
static void fpga_adc_shift_en(bool is_on)
{
    str_fpga.adc_shift_sw = is_on;
}
static bool fpga_adc_shift_val(void)
{
    return str_fpga.adc_shift_sw;
}
static uint8_t fpga_dma_stable_cnt(void)
{
    return WAIT_DMA_STABLE_CNT * 
    (str_fpga.det_type == AUTO ? 2 : 1);
}
void fpga_strInit(void)
{
    fpga.dataInit = fpga_dataInit;
    fpga.cmd = cmd;
    fpga.sysInit = fpgaCtl_sysInit;
    fpga.adc_rx_source_select = fpgaCtl_adc_rx_source_select;
    fpga.displayInit = fpgaCtl_lcd_init;
    fpga.usb_irq_status = fpgaCtl_usb_irq_status;
    fpga.usbDataRead = fpga_usbDataGet;
    fpga.mdlt_status_get = fpgaCtl_mdlt_status_get;
    fpga.adc_test_num_set = fpgaCtl_adc_test_num_set;
    fpga.adc_test_send_index_set = fpgaCtl_adc_test_send_index_set;
    fpga.adc_test_send_data_set = fpgaCtl_adc_test_send_data_set;
    fpga.adc_test_send_ctrl = fpgaCtl_adc_test_send_ctrl;
    fpga.adc_test_rst_ctrl = fpgaCtl_adc_test_rst_ctrl;
    fpga.adc_test_read_ctrl = fpgaCtl_adc_test_read_ctrl;
    fpga.adc_test_read_status_get = fpgaCtl_adc_test_read_status_get;
    fpga.adc_test_read_index_set = fpgaCtl_adc_test_read_index_set;
    fpga.adc_clk_cfg = fpgaCtl_adc_clk_cfg;
    fpga.adc_rx_channel_select = fpgaCtl_adc_rx_channel_select;
    fpga.adc_tx_channel_select = fpgaCtl_adc_tx_channel_select;
    fpga.adc_tx_source_select = fpgaCtl_adc_tx_source_select;
    fpga.irq_flag_clear = fpgaCtl_irq_flag_clear;
    fpga.lcd_light = fpgaCtl_lcd_light;
    fpga.ui_fir_set = fpgaCtl_ui_fir_set;
    fpga.ui_window = fpgaCtl_ui_window;
    fpga.ui_fft_point = fpgaCtl_ui_fft_point;
    fpga.ui_det_accumulate = fpgaCtl_ui_det_accumulate;
    fpga.ui_det_type = fpgaCtl_ui_det_type;
    fpga.ui_det_unit = fpgaCtl_ui_det_unit;
    fpga.rx_bw_get = fpgaCtl_rx_bw;
    fpga.change_dds_freq = fpgaCtl_change_dds_freq;
    fpga.demodulate_freq = fpgaCtl_demodulate_freq;
    fpga.demodulate_channel = fpgaCtl_demodulate_channel;
    fpga.adc_interface_rst = fpgaCtl_adc_interface_rst;
    fpga.adc_freq_shift = fpga_adc_freq_shift;
    fpga.ui_bw_set = fpgaCtl_user_bw;
    fpga.fix_change_amp_set = fpgaCtl_fix_change_amp_set;
    fpga.ui_bw_get = fpga_ui_bw_get;
    fpga.ui_unit_is_linear = fpga_ui_unit_is_linear;
    fpga.ui_data_speed = fpgaCtl_ui_data_speed;
    fpga.fft_trigger = fpgaCtl_fft_trigger;
    fpga.gas_alpha_set = fpga_gas_alpha_set;
    fpga.fft_channel_rst = fpgaCtl_fft_channel_rst;
    fpga.dac_freq_shift = fpga_dac_freq_shift;
    fpga.rx_fir_compensate_get = fpgaCtl_fir_compensate_get;
    fpga.rbw_is_manual = fpgaCtl_rbw_is_manual;
    fpga.real_rbw = fpgaCtl_real_rbw;
    fpga.rbw_offset = fpgaCtl_rbw_offset;
    fpga.audio_rx_reset = fpgaCtl_audio_rx_reset;
    fpga.audio_record_chan = fpgaCtl_audio_record_channel;
    fpga.current_fix_fir = fpgaCtl_current_fix_fir;
    fpga.current_det =  fpgaCtl_current_det;
    fpga.interferometer_pkg_frame = fpgaCtl_interferometer_pkg_frame;
    fpga.interferometer_pkg_lev = fpgaCtl_interferometer_pkg_lev;
    fpga.interferometer_pkg_mode = fpgaCtl_interferometer_pkg_mode;
    fpga.interferometer_pkg_ref = fpgaCtl_interferometer_pkg_ref;
    fpga.dna_get = fpgaCtl_dna_get;
    fpga.interferometer_trigger_wait = fpgaCtl_interferometer_trigger_wait;
    fpga.reset_win_only = fpgaCtl_reset_win_only;
    fpga.reset_iq_package = fpga_reset_iq_package;
    fpga.change_bw_get = fpgaCtl_change_bw_get;
    fpga.fft_trigger_cnt = fpga_fft_trigger_cnt;
    fpga.fft_point_get = fpga_fft_point_get;
    fpga.usb30_write = fpga_usb_data_write;
    fpga.fft_ret_par =fpgaCtl_fft_ret_par;
    fpga.fpga_gain_set = fpgaCtl_gain_set;
    fpga.fpga_cur_gain = fpga_current_gain_get;
    fpga.waterfall_switch = fpga_waterfall_switch;
    fpga.gain_delay_get = fpgaCtl_gain_dealy_get;
    fpga.reset_fir = fpga_reset_fir;
    fpga.demo_compensate_get = fpga_demo_compensate_get;
    fpga.stable_wait_sw = fpga_stable_wait_sw;
    fpga.change_fir_get = fpga_change_fir_get;
    fpga.dma_rst = fpgaCtl_dma_rst;
    fpga.rst_cic = fpga_reset_cic;
    fpga.tx_am = fpga_tx_am;
    fpga.tx_fm = fpga_tx_fm;
    fpga.tx_pm = fpga_tx_pm;
    fpga.adc_rx_rst = fpga_adc_rx_rst;
    fpga.sweep_time = fpgaCtl_sweep_time;
    fpga.adc_shift_en = fpga_adc_shift_en;
    fpga.adc_shift_val = fpga_adc_shift_val;
    fpga.dma_stable_cnt = fpga_dma_stable_cnt;
    fpga.bw_par_refresh_callback = fpgaCtl_bw_par_refresh_callback;
    fpga.usb30_rst = fpgaCtl_usb30_rst;
    fpga.demo_fir_set = fpga_demo_fir_set;
    fpga.set_tx_samp_rate = fpga_tx_samprate;
    fpga.dma_status = fpgaCtl_is_dma_rst;
    fpga.refresh_tx_data = fpga_refresh_tx_data;
    fpga.reset_tx_bytes = fpga_reset_tx_bytes;
    fpga.demo_dds_offset = fpgaCtl_demo_dds_offset;
    fpga.dds_is_double = fpgaCtl_dds_is_double;
    fpga.demo_dds_offset_reverse = fpgaCtl_demo_dds_offset_reverse;
    fpga.iq_reverse = fpgaCtl_adc_iq_reverse;
    fpga.tx_iq = fpga_tx_iq;
    fpga.tx_source_iq_reverse = fpgaCtl_tx_source_iq_reverse;
    fpga.tx_source_send_reverse = fpgaCtl_tx_source_send_reverse;
    fpga.tx_source_iq_interpolator = fpgaCtl_tx_source_iq_interpolator;
}

