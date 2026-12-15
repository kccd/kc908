#include <math.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <assert.h>
#include "cal.h"
#include "../engine/engine.h"
#include "../config/config.h"
#include "../ds/list.h"
#include "../eth/eth.h"
#include "../sysCfg.h"
#include "../demo/fir.h"
#include "../debug.h"
#include "../eth/server.h"
#include "../usb3_0/usb3_0.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

#define DEFAULT_CAL_UI_BW       (100UL * KHZ)
#define DEFAULT_CAL_FFT_POINT   (4096)
#define DEFAULT_CAL_RBW         (400)
#define DEFAULT_CAL_ATT         (0)
#define DEFAULT_CAL_AMP         (10)

#define ONE_FRAME_SPEED         (60)

#define DEFAULT_CAL_MINIMUM     (10)

#define WAITING_STABLE_TIME     (ONE_FRAME_SPEED * 1000 * 3)
#define WAITI_RF_CONTROL_TIME   (10000)

#define RETURN_BUF_SIZE         (200)

#define HAVE_SLOPE_DATA         (0x01)
#define HAVE_SPEC_P1_DATA       (0x02)
#define HAVE_SPEC_P2_DATA       (0x04)
#define HAVE_SOURCE_DATA        (0x08)
#define HAVE_XTAL_DATA          (0x10)

#define CAL_DETECTOR            (0)

#define DBG_RX_FFT              (0)

#define TH_FIELD_H              (-33)
#define TH_RSSI_H               (13)

#define TH_PERIOD               (20000)

#define CAL_FILTER_LEN          (5)

#define UNCAL_OFFSET_THROUGH    (-60)
#define UNCAL_OFFSET_MIX        (-50)

static struct
{
    int32_t  linear_val;
    char     ret_buf[RETURN_BUF_SIZE];
}cal_raw_data;

struct linear_equation
{
    float  x;
    float  y;
};
static struct
{
    struct linear_equation  xy1;
    struct linear_equation  xy2;
}slope_temp_data;

#if CAL_DETECTOR
struct detector_offset
{
    float peak;
    float npeak;
    float avg;
    float through;
    float auto_peak;
    float sample_peak;
};
#endif
struct freq_res_rxval
{
    float att[CAL_ATT_STEP];
    float amp[CAL_IN_AMP_STEP];
    float offset;
    uint64_t freq;
    float ext_amp[CAL_EXT_AMP_STEP];
    float rssi_limit;
    float field_limit;
};
struct freq_res_rxport
{
    struct freq_res_rxval *res;
    uint16_t            count;
};

struct freq_res_txval
{
    float maximum_lev;
    uint64_t freq;
    int8_t overload_point;
    float table[RF_ADC_TX_STAGE1];
};
struct freq_res_txport
{
    struct freq_res_txval *res;
    uint16_t              count;
};


struct freq_att_impedance_offset {
    uint64_t freq;
    float att20_offset;
    float att30_offset;
};

struct freq_att_impedance_node
{
    struct freq_att_impedance_offset  freq_res;
    struct list_node            node;
};

struct freq_att_impedance_port
{
    struct freq_att_impedance_offset  *res;
    uint16_t count;
}cal_att_impedance_data;

static struct
{
    uint16_t                xtal;
    //rf frontend
    struct slope_data       slope;
#if CAL_DETECTOR
    struct detector_offset  det;
#endif
    struct freq_res_rxport      rx_p1;
    struct freq_res_rxport      rx_p2;

    struct freq_res_txport      tx_p1;
    struct freq_res_txport      tx_p2;
    //flag
    uint16_t                    have_data;

    float                       cal_offset;
    float                       cur_field;
    float                       cal_field_offset;
}cal_data;

struct freq_res_node
{
    struct freq_res_rxval       freq_res;
    struct list_node            node;
};
struct freq_txres_node
{
    struct freq_res_txval       freq_res;
    struct list_node            node;
};

struct freq_rcv_filter_val
{
    uint64_t                    freq;
    float                       offset;
    float                       att[CAL_ATT_STEP];
    float                       ext_amp[CAL_EXT_AMP_STEP];
    float                       amp[CAL_IN_AMP_STEP];
};
struct freq_rcv_filter_node
{
    struct freq_rcv_filter_val  freq_res;
    struct list_node            node;
};
struct freq_rcv_filter_port
{
    struct freq_rcv_filter_val  *res;
    uint16_t count;
}cal_rcv_filter_data;

static struct
{
    struct list_node            head;
    // This head is used for calibrating (3, 30] MHz filter in 4G mode.
    struct list_node            receiver_head;
    struct list_node            att_impedance_head;
    float                       *rx_compensate;
    float                       rx_fir_compensate;
    fe_sweep_user_t             tx_sweep;
    fe_sweep_user_t             rx_sweep;
    struct freq_res_rxport      *rx_port;
    struct freq_res_txport      *tx_port;
    uint16_t                    count;
    uint16_t                    receiver_filter_count;
    uint16_t                    att_impedance_count;
    sem_t                       data_trigger;
    bool                        overLoad;
    pthread_mutex_t             linear_mtx;
    int32_t                     tx_offset;
    cable_loss                  tx_cable_loss;
    bool                        tx_is_cal;
}cal_control;

struct cal_func cal;

typedef struct 
{
    float h;
    float l;
}limit_t;
typedef struct 
{
    limit_t rssi;
    limit_t fft;
    limit_t field;
    input_limit_t input;
    uint8_t range;
}load_limit_t;

static load_limit_t load_limit;

static void cal_limit_rss_set(float h, float r)
{
    load_limit.rssi.h = h;
    load_limit.rssi.l = h - r;

    // printf("rssi h:%f, l:%f\n"
    //     "fft h:%f, l:%f\n"
    //     "field h:%f, l:%f\n",
    //     load_limit.rssi.h,
    //     load_limit.rssi.l,
    //     load_limit.fft.h,
    //     load_limit.fft.l,
    //     load_limit.field.h,
    //     load_limit.field.l);
}
static void cal_limit_fft_set(float h, float r)
{
    load_limit.fft.h = h;
    load_limit.fft.l = h - r;

    // printf("rssi h:%f, l:%f\n"
    //     "fft h:%f, l:%f\n"
    //     "field h:%f, l:%f\n",
    //     load_limit.rssi.h,
    //     load_limit.rssi.l,
    //     load_limit.fft.h,
    //     load_limit.fft.l,
    //     load_limit.field.h,
    //     load_limit.field.l);    
}
static void cal_limit_field_set(float h, float r)
{
    load_limit.field.h = h;
    load_limit.field.l = h - r;

    // printf("rssi h:%f, l:%f\n"
    //     "fft h:%f, l:%f\n"
    //     "field h:%f, l:%f\n",
    //     load_limit.rssi.h,
    //     load_limit.rssi.l,
    //     load_limit.fft.h,
    //     load_limit.fft.l,
    //     load_limit.field.h,
    //     load_limit.field.l);    
}


static float cal_linear_2_db(float linear)
{
    if(linear <= 0)
    {
        linear = 1e-10f;
    }

    return LINEAR_2_DB(linear);
}
static bool cal_read(cal_type_t type);
static bool cal_read_rxport(struct freq_res_rxport *port, cal_type_t type)
{
    bool ret = false;
    if((port->count > 0) && (port->count <= 20000))
    {
        port->res = NULL;
        port->res = (struct freq_res_rxval *)realloc(
            port->res,
            sizeof(struct freq_res_rxval) * port->count
        );
        INFO("rx port read spec calibration data, data count = %d\n",
        port->count);

        ret = cal_read(type);
        if(!ret)
        {
            free(port->res);
            port->res = NULL;

            goto quick_exit;
        }

        for(uint16_t i = 0; i < port->count; i++)
        {

#if DBG_RX_FFT
#if __SIZEOF_POINTER__ == 4
            printf("-----> [%llu]\n", port->res[i].freq);
#endif
            printf("att: %f,%f,%f\n",port->res[i].att[0],
            port->res[i].att[1], port->res[i].att[2]);
            printf("amp:%f,%f,%f,%f,%f,%f\n",port->res[i].amp[0],
            port->res[i].amp[1],port->res[i].amp[2],port->res[i].amp[3],
            port->res[i].amp[4],port->res[i].amp[5]);
            printf("offset = %f\n", port->res[i].offset);
#endif            
        }
    }
quick_exit:
    return ret;
}
static void cal_read_recv_filter_data(void)
{
    if(rfBoard.ver() >= RB_VER_4G){
        if(!cal_read(RCV_FILTER_META)){
            return;
        }
        if(cal_rcv_filter_data.count > 0 && cal_rcv_filter_data.count < 100){
            cal_rcv_filter_data.res = NULL;
            cal_rcv_filter_data.res = (struct freq_rcv_filter_val *)realloc(
                cal_rcv_filter_data.res,
                sizeof(struct freq_rcv_filter_val) * cal_rcv_filter_data.count
            );
        }

        if(cal_read(RCV_FILTER_DATA)){
            // log_debug("read receiver filter data:\n");
            // for(int i = 0; i < cal_rcv_filter_data.count; ++i){
            //     log_debug("%f\n", cal_rcv_filter_data.res[i].offset);
            // }
        }else{
            cal_rcv_filter_data.count = 0;
            log_warn("can't read calibration data for receiver filter!\n");
        }
    }
}

static void cal_read_att_impedance_data(void) {
    if(!cal_read(RCV_ATT_IMPEDANCE_META)){
        return;
    }
    if(cal_att_impedance_data.count > 0 && cal_att_impedance_data.count < 20000){
        cal_att_impedance_data.res = NULL;
        cal_att_impedance_data.res = (struct freq_att_impedance_offset *)realloc(
            cal_att_impedance_data.res,
            sizeof(struct freq_att_impedance_offset) * cal_att_impedance_data.count
        );
    }

    if(cal_read(RCV_ATT_IMPEDANCE_DATA)){
        log_debug("read att impedance data:\n");
        for(int i = 0; i < cal_att_impedance_data.count; ++i){
            log_debug("%llu, %f, %f\n", 
            cal_att_impedance_data.res[i].freq,
            cal_att_impedance_data.res[i].att20_offset,
            cal_att_impedance_data.res[i].att30_offset);
        }
    }else{
        cal_att_impedance_data.count = 0;
        log_warn("can't read calibration data for att impedance!\n");
    }
}

static bool cal_read_txport(struct freq_res_txport *port, cal_type_t type)
{
    bool ret = false;
    if((port->count > 0) && (port->count <= 20000))
    {
        port->res = NULL;
        port->res = (struct freq_res_txval *)realloc(
            port->res,
            sizeof(struct freq_res_txval) * port->count
        );
        INFO("rx port read source calibration data, data count = %d\n",
        port->count);
        ret = cal_read(type);
// #ifdef CONFIG_ENABLE_DEBUG
//         if(ret)
//         for(uint16_t i = 0; i < port->count; i++)
//         {

// #if __SIZEOF_POINTER__ == 4
//             printf("-----> [%llu]\n", port->res[i].freq);
// #endif
//             printf("maximum lev = %f\n", port->res[i].maximum_lev);
//         }
// #endif        
    }
    return ret;
}
typedef bool (*operation)(uint8_t *buf, uint32_t size, cal_type_t type);
static bool cal_op(operation op, cal_type_t type)
{
    bool ret = true;

    switch(type)
    {
        case FLAG:
        {
            ret = op((uint8_t *)&cal_data,
            sizeof(cal_data), type);

            if(op == config.cal_get)
            {
                cal_data.rx_p1.res = NULL;
                cal_data.rx_p2.res = NULL;
                cal_data.tx_p1.res = NULL;
                cal_data.tx_p2.res = NULL;
            }
        }break;
        case XTAL:
        {
            ret = op((uint8_t *)&cal_data.xtal,
            sizeof(cal_data.xtal), type);
        }break;
        case SLOPE:
        {
            ret = op((uint8_t *)&cal_data.slope,
            sizeof(cal_data.slope), type);
        }break;
        case RX_FREQ_RES_P1:
        {
            ret = op((uint8_t *)cal_data.rx_p1.res,
            sizeof(struct freq_res_rxval) * cal_data.rx_p1.count,
            type);
        }break;
        case RX_FREQ_RES_P2:
        {
            ret = op((uint8_t *)cal_data.rx_p2.res,
            sizeof(struct freq_res_rxval) * cal_data.rx_p2.count,
            type);
        }break;
        case TX_FREQ_RES_P1:
        {
            ret = op((uint8_t *)cal_data.tx_p1.res,
            sizeof(struct freq_res_txval) * cal_data.tx_p1.count,
            type);
        }break;
        case TX_FREQ_RES_P2:
        {
            ret = op((uint8_t *)cal_data.tx_p2.res,
            sizeof(struct freq_res_txval) * cal_data.tx_p2.count,
            type);
        }break;
        case RCV_FILTER_META:
        {
            ret = op((uint8_t *)&cal_rcv_filter_data,
            sizeof(struct freq_rcv_filter_port),
            type);
        }break;
        case RCV_FILTER_DATA:
        {
            ret = op((uint8_t *)cal_rcv_filter_data.res,
            sizeof(struct freq_rcv_filter_val) * cal_rcv_filter_data.count,
            type);            
        }break;
        case RCV_ATT_IMPEDANCE_META: {
            ret = op((uint8_t *)&cal_att_impedance_data,
            sizeof(struct freq_att_impedance_port),
            type);
        }break;
        case RCV_ATT_IMPEDANCE_DATA: {
            ret = op((uint8_t *)cal_att_impedance_data.res,
            sizeof(struct freq_att_impedance_offset) * cal_att_impedance_data.count,
            type);             
        }break;
        default:
        {
            ret = false;
        }
    }

    return ret;
}

static bool cal_save(cal_type_t type)
{
    bool ret = true;

    ret = cal_op(config.cal_save, type);

    system("sync");
    return ret;
}
static bool cal_read(cal_type_t type)
{
    bool ret = true;

    ret = cal_op(config.cal_get, type);

    return ret;
}

static bool cal_dataInit(void)
{
    bool ret = true;
    if(cal_read(FLAG))
    {
        if(cal_data.have_data & HAVE_XTAL_DATA)
        {
            if(cal_read(XTAL))
            {
                if(cal_data.have_data & HAVE_SLOPE_DATA)
                {
                    if(!cal_read(SLOPE))
                    {
                        cal_data.have_data &= ~HAVE_SLOPE_DATA;
                        cal_data.have_data &= ~HAVE_SPEC_P1_DATA;
                        cal_data.have_data &= ~HAVE_SPEC_P2_DATA;
                    }
                    else 
                    {

                        cal_data.rx_p1.res = NULL;
                        cal_data.rx_p2.res = NULL;                        
                        if((cal_data.have_data & HAVE_SPEC_P1_DATA) && 
                        (!cal_read_rxport(&cal_data.rx_p1, RX_FREQ_RES_P1)))
                        {
                            cal_data.have_data &= ~HAVE_SPEC_P1_DATA;
                        }

                        if((cal_data.have_data & HAVE_SPEC_P2_DATA) && 
                        (!cal_read_rxport(&cal_data.rx_p2, RX_FREQ_RES_P2)))
                        {
                            cal_data.have_data &= ~HAVE_SPEC_P2_DATA;
                        }

                        cal_read_recv_filter_data();
                        cal_read_att_impedance_data();
                    }
                }
                // else
                // {
                //     cal_data.have_data = 0;
                // }

                cal_data.tx_p1.res = NULL;
                cal_data.tx_p2.res = NULL;
                if(cal_data.have_data & HAVE_SOURCE_DATA)
                {
                    if(rfBoard.ver() >= RB_VER_4G){
                        if(!cal_read_txport(&cal_data.tx_p2, TX_FREQ_RES_P2))
                        {
                            cal_data.have_data &= ~HAVE_SOURCE_DATA;
                        }
                    }else{
                        if((!cal_read_txport(&cal_data.tx_p1, TX_FREQ_RES_P1)) ||
                        (!cal_read_txport(&cal_data.tx_p2, TX_FREQ_RES_P2)))
                        {
                            cal_data.have_data &= ~HAVE_SOURCE_DATA;
                        }
                    }
                }
            }
            else
            {
                cal_data.have_data = 0;
                ERR("open xtal file failed!\n");
            }
        }
        else
        {
            cal_data.have_data = 0;
        }
    }

    rfBoard.xtal(cal.xtal_offset());

    cal_control.rx_compensate = fpga.rx_fir_compensate_get();
    list.init_obj(&cal_control.head);
    list.init_obj(&cal_control.receiver_head);
    list.init_obj(&cal_control.att_impedance_head);

    cal_control.rx_port = NULL;
    cal_control.tx_port = NULL;

    load_limit.range = 40;
    load_limit.field.h = TH_FIELD_H - 5;
    load_limit.field.l = load_limit.field.h - load_limit.range;

    load_limit.rssi.l = TH_RSSI_H + 5;
    load_limit.rssi.h = load_limit.rssi.l + 25;

    sem_init(&cal_control.data_trigger, 0, 0);

    pthread_mutexattr_t attr = mutex_robust();
    if(pthread_mutex_init(&cal_control.linear_mtx, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }


    return ret;
}
static int32_t cal_get_maximum_data(int32_t *buf, uint16_t size)
{
    uint16_t str_index = size / 2 - 160;
    int32_t maximum = buf[str_index];
    for(uint16_t i = str_index; i < str_index + 320; i++)
    {
        if(maximum < buf[i])
        {
            maximum = buf[i];
            cal_control.rx_fir_compensate = cal_control.rx_compensate[size - 1 - i];
        }
    }

    return maximum;
}
static int32_t cal_filter[CAL_FILTER_LEN];
static void cal_filter_push(const int32_t val)
{
    mutex_get(&cal_control.linear_mtx);

    for(int i = 1; i < CAL_FILTER_LEN; i++)
    {
        cal_filter[i - 1] = cal_filter[i];
    }
    cal_filter[CAL_FILTER_LEN - 1] = val;

    pthread_mutex_unlock(&cal_control.linear_mtx);  
}
static void cal_filter_handle(void)
{
    mutex_get(&cal_control.linear_mtx);    

    int32_t sum = cal_filter[0];
    for(int i = 1; i < CAL_FILTER_LEN; i++)
    {
        sum += cal_filter[i];
    }
    cal_raw_data.linear_val =  sum / CAL_FILTER_LEN;

    pthread_mutex_unlock(&cal_control.linear_mtx);  
}
static void cal_raw_data_get(int32_t *buf, uint16_t size)
{
    // cal_raw_data.linear_val = cal_get_maximum_data(buf, size);
    int32_t val = cal_get_maximum_data(buf, size);
    cal_filter_push(val);

    // log_debug("maximum inear val = %d\n", val);
    sem_post(&cal_control.data_trigger);
}
static void cal_raw_data_wait(int wait_cnt)
{
    while(!sem_trywait(&cal_control.data_trigger));
    for(int i = 0; i < wait_cnt; i++)
    {
        sem_wait(&cal_control.data_trigger);
    }
    cal_filter_handle();
}
static float cal_linear_data_exec(float input)
{
    // return (input * cal_data.slope.a + cal_data.slope.b);
    return (input * cal_data.slope.a);
}
static void cal_rx_freq(cal_cmd *cmd,uint8_t att, int8_t extamp, uint8_t ifgain, bool is_auto_gain)
{
    cal_control.rx_sweep.mode = cmd->port == PORT_2 ? P2_ONLY : P1_ONLY;
    cal_control.rx_sweep.range.start = cmd->freq;
    cal_control.rx_sweep.range.stop = cmd->freq;
    cal_control.rx_sweep.p1.is_auto_gain = is_auto_gain;
    cal_control.rx_sweep.p1.is_limit = false;

    if(!is_auto_gain)
    {
        cal_control.rx_sweep.p1.att_ext = att;
        cal_control.rx_sweep.p1.gain_ext = extamp;
        cal_control.rx_sweep.p1.gain_in = ifgain;
        cal_control.rx_sweep.p1.is_att_ext_manual = true;
        cal_control.rx_sweep.p1.is_gain_ext_manual = true;
        cal_control.rx_sweep.p1.is_gain_in_manual = true;
    }
    else
    {
        cal_control.rx_sweep.p1.is_att_ext_manual = false;
        cal_control.rx_sweep.p1.is_gain_ext_manual = false;
        cal_control.rx_sweep.p1.is_gain_in_manual = false;
    }
        

    uint32_t rbw = DEFAULT_CAL_RBW;
    cal_control.rx_sweep.bw = DEFAULT_CAL_UI_BW;
    float speed = ONE_FRAME_SPEED;
    
    if(cmd->freq < (50UL * KHZ))
    {
        cal_control.rx_sweep.bw /= 10;
        rbw = 100;
    }
    else if(cmd->freq >= (2UL * MHZ))
    {
        cal_control.rx_sweep.bw *= 10;
        rbw *= 100;
        speed = 10;
    }
    engine.rbw_is_manual(true);
    engine.real_rbw(&rbw, true);

    cal_control.rx_sweep.p2 = cal_control.rx_sweep.p1;

    engine.rx_sweep_ctl(&cal_control.rx_sweep);
#if __SIZEOF_POINTER__ == 8
    DEBUG("set rx port = %d, freq = %lu\n", cmd->port, cmd->freq);
#else
    DEBUG("set rx port = %d, freq = %llu\n", cmd->port, cmd->freq);
#endif
    fpga.ui_data_speed(speed);
    cal_raw_data_wait(10);
}
static void cal_rx_fft_prepare(cal_cmd *cmd)
{

    DEBUG("rx prepare to calibrate\n");

    //window
    engine.msgFpga_ui_win(WINDOW_GAUSSIAN);
    //fft point
    eth.set_actually_fft_point(DEFAULT_CAL_FFT_POINT);
    //detecter
    engine.msgFpga_ui_det_type(PEAK);
    //fpga value detector
    eth.cal_det(true);
    fpga.stable_wait_sw(false);
    fpga.ui_data_speed(ONE_FRAME_SPEED);
    //starting rx
#if __SIZEOF_POINTER__ == 4

    fft_trigger trigger;

    trigger.is_start = true;
    trigger.is_double_chan = true;
    eth.fft_channel_trigger(&trigger);

    cal_rx_freq(cmd, 0, 0, 0, false);
#endif
}
static void cal_tx_freq(cal_cmd *cmd, bool wait, int16_t gain)
{
    cal_control.tx_sweep.p1.is_auto_gain = true;
    cal_control.tx_sweep.mode = cmd->port;
    cal_control.tx_sweep.range.start = cmd->freq;

    cal_control.tx_sweep.p1.gain = gain;
    cal_control.tx_sweep.p2 = cal_control.tx_sweep.p1;
    cal_control.tx_sweep.p2 = cal_control.tx_sweep.p1;
    engine.tx_sweep_ctl(&cal_control.tx_sweep);
#if __SIZEOF_POINTER__ == 8
    DEBUG("set tx port = %d, freq = %lu\n", cmd->port, cmd->freq);
#else
    DEBUG("set tx port = %d, freq = %llu\n", cmd->port, cmd->freq);
#endif
    if(wait)
    {
        cal_raw_data_wait(5);
    }
}
static void cal_tx_prepare(cal_cmd *cmd)
{
    cal_control.tx_sweep.p1.is_auto_gain = true;
    cal_control.tx_sweep.bw = DEFAULT_CAL_UI_BW;
    cal_control.tx_sweep.range.stop = 0;
#if __SIZEOF_POINTER__ == 4
    cal_tx_freq(cmd, false, cmd->lev);

    rf_source_val off = 
    {
        .type = MODU_OFF,
    };

    engine.rf_source(&off);
    engine.tx_control(true);
#endif
}

static void cal_status_return(char *str)
{
    if(!server.remote()){
        server.misc_send(CAL_STATUS_REPLY, str, strlen(str) + 1);
    }
}

static uint16_t cal_xtal_offset(void)
{
    INFO("get xtal offset = %d\n", cal_data.xtal);
    return (cal_data.have_data & HAVE_XTAL_DATA) ? cal_data.xtal: 2722;
}


static float cal_fir_offset_get(void);
static float rssi_current(void);

/**
 * @brief  get offset of (3 ~ 30]MHz filter in 4G Mode
 * @par ref : reference of [0 ~ 40]MHz filter level
 * @par cmd : control command
 * @par offset: calibration offset
 */

/**
 * @brief Get impedance offset when att = 20/30 and extamp = -1
 * 
 * @param ref 
 * @param cmd 
 * @note only port2 should be calibrated.
 */

static void refresh_tx_source(void);
static void cal_rx_fft_channel_point(int32_t *in, float *out, uint64_t freq);
static float cal_tx_current_lev(const cal_cmd *cmd, int16_t gain)
{
    cal_tx_freq(cmd, true, gain);
    refresh_tx_source();
    cal_raw_data_wait(10);
    //get the maximum output level
    float lev;
    cal_rx_fft_channel_point(&cal_raw_data.linear_val,
    &lev, cmd->freq);

    return lev;
}
static bool cal_tx_overload(const cal_cmd *cmd, int16_t *gain, float *basic_lev)
{
    bool ret = false;

    int16_t gain_offset = 10;
    float current_lev = *basic_lev + gain_offset;
    int16_t current_gain = *gain + gain_offset;

    DEBUG("basic_gain = %d\n", *gain);
    //estimate with rough
    do
    {
        float trace_lev = cal_tx_current_lev(cmd, current_gain);
        INFO("rough lev : %f, current_lev : %f\n", trace_lev, current_lev);
        if(fabs(trace_lev - current_lev) > 1.0f)
        {
            ret = true;
            break;
        }
        gain_offset += 10;
        current_lev = *basic_lev + gain_offset;
        current_gain = *gain + gain_offset;
        if(current_gain > RF_TX_MAXIMUM)
        {
            DEBUG("Can't find over load point in rough mode!\n");
            break;
        }        
    }while(!ret);

    //estimate with precise
    if(ret)
    {
        gain_offset -= 10;
        current_lev = *basic_lev + gain_offset;
        current_gain = *gain + gain_offset;
        do
        {
            float trace_lev = cal_tx_current_lev(cmd, current_gain);
            INFO("precise lev : %f, current_lev : %f\n", trace_lev, current_lev);
            if(fabs(trace_lev - current_lev) > 0.5f)
            {
                break;
            }
            gain_offset += 1;
            current_lev = *basic_lev + gain_offset;
            current_gain = *gain + gain_offset;
            if(current_gain > RF_TX_MAXIMUM)
            {
                ret = false;
                break;
            }                        
        } while (1);
        
    }

    //get result
    if(ret)
    {
        *gain = current_gain - 1;
        *basic_lev = current_lev;
        INFO("over load point: %d\n", *gain);
    }

    return ret;
}
static float cal_tx_overload_table(const cal_cmd *cmd, int16_t gain, float *tab, float basic_lev)
{
    int16_t gain_offset = 0;
    float current_lev = basic_lev;
    int16_t current_gain = gain + gain_offset;
    float trace_lev = 0;
    int i = 0;

    //estimate with rough
    do
    {
        trace_lev = cal_tx_current_lev(cmd, current_gain);
        //The first trace(i = 0) is used for get basic level
        if(i)
        {
            tab[i - 1] = trace_lev - current_lev;
        }
        
        INFO("rough lev : %f, current_lev : %f\n", trace_lev, current_lev);
        current_lev = trace_lev;

        gain_offset += 1;
        i += 1;
        current_gain = gain + gain_offset;
        if(current_gain > RF_TX_MAXIMUM)
        {
            break;
        }        
    }while(current_gain <= RF_TX_MAXIMUM);

#ifdef CONFIG_ENABLE_DEBUG
    log_info("table:\n");
    for(int k = 0; k < i; k++)
    {
        log_info("%f\n", tab[k]);
    }
#endif    

    return trace_lev;
}
static bool cal_freq_txres_statue(cal_cmd *cmd)
{
    bool ret = true;

    switch(cmd->status)
    {
        case 0:
        {
            cal_control.tx_is_cal = true;
            cal_cmd rx_cmd = *cmd;
            rx_cmd.port = cmd->port == PORT_2 ? PORT_1 : PORT_2;
            cal_rx_fft_prepare(&rx_cmd);
            engine.field_det_type(PEAK);
            engine.demodulation_bw(200000);
            engine.demo_type(EN_NONE);
            engine.demo_audio_chan(ATTACH_NONE);
            engine.demo_start();
            usleep(50000);
            cal_tx_prepare(cmd);
            usleep(50000);
            cal_status_return("");
            // usb3.sw(true);

            cal_control.tx_port = (cmd->port == PORT_2) ? &cal_data.tx_p2 : &cal_data.tx_p1;
            cal_control.tx_port->count = 0;
            cal_data.have_data &= ~HAVE_SOURCE_DATA;
        }break;
        case 1:
        {
            //prepare
            cal_cmd rx_cmd = *cmd;
            rx_cmd.port = cmd->port == PORT_2 ? PORT_1 : PORT_2;

            engine.adc_shift(true);

            if(cmd->freq > P1_CHANNEL6_FREQ)
            {
                cal_control.tx_offset = -10;
            }else if((rfBoard.ver() >= RB_VER_4G) && 
                     (rfBoard.mix())){
                //RX and TX have same LO, so the frequency can't be same in FDD mode.
                cal_control.tx_offset = -2000;
                engine.adc_shift(false);
            }

            cal_rx_freq(&rx_cmd, 0, 0, 0, true);

            //step1: get the level of tx in linear scope
            int16_t basic_gain = RF_TX_MAXIMUM - RF_ADC_TX_STAGE1;

            float basic_lev = cal_tx_current_lev(cmd, basic_gain);
#if __SIZEOF_POINTER__ == 4
            log_info("at freq [%llu] the maximum ouput lev is %f dBm\n", cmd->freq,
            basic_lev);
#endif
            //step2: get overload point
            bool has_overload = cal_tx_overload(cmd, &basic_gain, &basic_lev);
            //step3: generate overload table
            float table[RF_ADC_TX_STAGE1] = {0};
            basic_lev = cal_tx_overload_table(cmd, basic_gain, table, basic_lev);

            struct freq_txres_node *cur_node = NULL;
            bool    is_new_freq = true;

            if(list.is_empty(&cal_control.head) == false)
            {
                list_for_each_entry_reverse(cur_node, &cal_control.head,
                struct freq_txres_node, node)
                {
                    if(cmd->freq == cur_node->freq_res.freq)
                    {
                        is_new_freq = false;
                    #if __SIZEOF_POINTER__ == 8
                        INFO("recal freq: %lu\n", cmd->freq);
                    #else
                        INFO("recal freq: %llu\n", cmd->freq);
                    #endif
                        break;
                    }
                }
            }

            if(is_new_freq == true)
            {
                cur_node = (struct freq_txres_node *)malloc(sizeof(struct freq_txres_node));
                ASSERT(cur_node != NULL);
                list.add_before(&cur_node->node, &cal_control.head);
                cal_control.tx_port->count += 1;
            }

            cur_node->freq_res.freq = cmd->freq;
            cur_node->freq_res.maximum_lev = basic_lev;
            memcpy(cur_node->freq_res.table, table, sizeof(table));
            cur_node->freq_res.overload_point = basic_gain - RF_FR_TX_ATT_MAXIMUM;

            INFO("over load point is %d\n", cur_node->freq_res.overload_point);

            char ret_str[40] = {'\0'};
            if(cur_node->freq_res.maximum_lev < -80)
            {
                snprintf(ret_str, sizeof(ret_str),
                "%lluMHz : %5.1fdBm", cmd->freq, basic_lev);
            }

            INFO("*************** count = %d\n", cal_control.tx_port->count);

            cal_status_return(ret_str);
        }break;
        case 2:
        {
            cal_control.tx_port->res = (struct freq_res_txval *)realloc(
                cal_control.tx_port->res,
                sizeof(struct freq_res_txval) * cal_control.tx_port->count
            );
            ASSERT(cal_control.tx_port->res != NULL);

            log_info("list:\n");
            struct freq_txres_node *cur_node = NULL;
            for(uint16_t i = 0; i < cal_control.tx_port->count; i++)
            {
                cur_node = list_first_entry(&cal_control.head,
                struct freq_txres_node, node);

                list.del(&cur_node->node);
                cal_control.tx_port->res[i] = cur_node->freq_res;

#if __SIZEOF_POINTER__ == 8
                log_info("%lu\n", cal_control.tx_port->res[i].freq);
#else
                log_info("%llu, %f\n", cal_control.tx_port->res[i].freq, cal_control.tx_port->res[i].maximum_lev);
#endif                

                free(cur_node);
            }
            log_info("\n");
            if(list.is_empty(&cal_control.head) == true)
            {
                log_info("spec calibrate succedded!\n");
            }
            //saving
            cal_save(cmd->port == PORT_2 ? TX_FREQ_RES_P2 : TX_FREQ_RES_P1);
            cal_data.have_data |= HAVE_SOURCE_DATA;
            cal_save(FLAG);
            cal_status_return("");
        }break;
        case 0xff:
        {
            struct freq_txres_node *cur_node = NULL;
            if(list.is_empty(&cal_control.head) == false)
            {
                for(uint16_t i = 0; i < cal_control.tx_port->count; i++)
                {
                    cur_node = list_first_entry(&cal_control.head,
                    struct freq_txres_node, node);

                    INFO("free: %llu\n", cur_node->freq_res.freq);

                    list.del(&cur_node->node);
                    free(cur_node);
                }
            }            
        #if __SIZEOF_POINTER__ == 4
            engine.demo_stop();
            fft_trigger trigger;

            trigger.is_start = false;
            eth.fft_channel_trigger(&trigger);
        #endif
            engine.tx_control(false);
            engine.adc_shift(true);
            DEBUG("exit spec calibration\n");
            cal_status_return("");
            cal_control.tx_offset = 0;
            ret = false;
            cal_control.tx_is_cal = false;
        }break;
        default:
        {
            cal_control.tx_is_cal = false;
        }break;
    }

    return ret;
}
static bool cal_is_tx_cal(void)
{
    return cal_control.tx_is_cal;
}
static int32_t cal_tx_offset(void)
{
    return cal_control.tx_offset;
}
static void cal_set_tx_offset(int32_t offset)
{
    cal_control.tx_offset = offset;
}

#define FIR_TAB_SIZE    (12)
static const struct fir_offset_tab fir_tab[] = 
{
    {8   , 11.18},
    {16  , 11.44},
    {32  , 11.51},
    {64  , 11.52},
    {128 , 11.53},
    {256 , 11.53},
    {512 , 11.53},
    {1024, 11.53},
    {2048, 11.53},
    {4096, 11.53},
    {8192, 11.53},
    {16384,11.53}
};
static float cal_fir_offset_get(void)
{
    float val = 0;
    uint16_t fir = fpga.current_fix_fir();

    for(int i = 0; i < FIR_TAB_SIZE; i++)
    {
        if(fir == fir_tab[i].fir)
        {
            val = fir_tab[i].offset;
            break;
        }
    }

    return val;
}
static void find_rx_freq_res(uint64_t request_value, int32_t *index)
{
        int32_t low = 0;
        int32_t high = cal_control.rx_port->count - 1;
        int32_t mid = 0;

        while(low <= high)
        {
            mid = (low + high) / 2;
            if(cal_control.rx_port->res[mid].freq > request_value)
            {
                high = mid - 1;
            }
            else
            {
                if((mid == (cal_control.rx_port->count - 1)) || (cal_control.rx_port->res[mid + 1].freq > request_value))
                {
                    *index = mid;
                    break;
                }
                low = mid + 1;
            }
        }
        *index = mid;
}
static void find_freq_txres(uint64_t request_value, int32_t *index)
{
        int32_t low = 0;
        int32_t high = cal_control.tx_port->count - 1;
        int32_t mid = 0;

        while(low <= high)
        {
            mid = (low + high) / 2;
            if(cal_control.tx_port->res[mid].freq > request_value)
            {
                high = mid - 1;
            }
            else
            {
                if((mid == (cal_control.tx_port->count - 1)) || (cal_control.tx_port->res[mid + 1].freq > request_value))
                {
                    *index = mid;
                    break;
                }
                low = mid + 1;
            }
        }
        *index = mid;
}
static float linear_interpolation(uint64_t x, uint64_t x0, uint64_t x1,float y0, float y1)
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

static void find_att_impendance_res(uint64_t request_value, int32_t *index)
{
        int32_t low = 0;
        int32_t high = cal_att_impedance_data.count - 1;
        int32_t mid = 0;

        while(low <= high) {
            mid = (low + high) / 2;

            if(cal_att_impedance_data.res[mid].freq > request_value) {
                high = mid - 1;
            }
            else {
                if((cal_att_impedance_data.res[mid].freq == request_value)
                || (cal_att_impedance_data.res[mid + 1].freq > request_value)
                || (mid == (cal_att_impedance_data.count - 1)))
                {
                    *index = mid;
                    break;
                }
                low = mid + 1;
            }
        }
        *index = mid;
}

static float cal_freq_att_impendance_offset_get(uint64_t freq, uint8_t att, int8_t extamp) {
    if (engine.rx_port_get() != PORT_2) {
        return 0;
    }

    if ((att < 20) || (extamp != -1)) {
        return 0;
    }

    if (!cal_att_impedance_data.count) {
        return 0;
    }

    if (freq < cal_att_impedance_data.res[0].freq) {
        return 0;
    }

    int32_t index = 0;

    find_att_impendance_res(freq, &index);    

    if (index >= cal_att_impedance_data.count) {
        index = cal_att_impedance_data.count -1;
    }

    float ret = cal_att_impedance_data.res[index].att20_offset;

    if (att == 30) {
        ret = cal_att_impedance_data.res[index].att30_offset;
    }

    log_debug("index = %d, return att impedance offset = %f\n", index, ret);

    return ret;
}
static float cal_freq_res_offset_get(uint64_t freq, int8_t port)
{
    float val = 0;

    uint16_t spec_data = (engine.rx_port_get() == PORT_2) ? 
            (HAVE_SPEC_P2_DATA): (HAVE_SPEC_P1_DATA);
    if((cal_data.have_data & spec_data) == 0)
    {
        goto quick_exit;
    }

    cal_control.rx_port = port == PORT_2 ? &cal_data.rx_p2 : &cal_data.rx_p1;
    

    if(cal_control.rx_port->count == 0)
    {
        goto quick_exit;
    }


    int32_t index = 0;
    find_rx_freq_res(freq, &index);

    uint64_t x = freq;
    if(x < cal_control.rx_port->res[0].freq)
    {
        x = cal_control.rx_port->res[0].freq;
    }
    else if(x > cal_control.rx_port->res[cal_control.rx_port->count - 1].freq)
    {
        x = cal_control.rx_port->res[cal_control.rx_port->count - 1].freq;
    }
    uint16_t start = index;
    uint16_t stop = index + 1;
    if(stop > cal_control.rx_port->count - 1)
    {
        stop = cal_control.rx_port->count - 1;
    }
    uint64_t x0 = cal_control.rx_port->res[start].freq;
    uint64_t x1 = cal_control.rx_port->res[stop].freq;
    float    y0 = cal_control.rx_port->res[start].offset;
    float    y1 = cal_control.rx_port->res[stop].offset;

    val = linear_interpolation(x, x0, x1, y0, y1);

#if DBG_RX_FFT
    printf("freq x0 = %llu, x1 = %llu\n", x0, x1);
    printf("offset y0 = %f, y1 = %f,interpolation = %f\n", y0, y1, val);
#endif


    uint8_t att_val = rfBoard.fe_att(0, false, port == PORT_2 ? false : true);

    if(att_val >= 10)
    {
        uint8_t att_index = att_val / 10 - 1;
        y0 = cal_control.rx_port->res[start].att[att_index];
        y1 = cal_control.rx_port->res[stop].att[att_index];

#if DBG_RX_FFT
        printf("att -> %d, y0 = %f, y1 = %f,interpolation = %f\n", att_val,y0, y1,
        linear_interpolation(x, x0, x1, y0, y1));
#endif
        float real_att = linear_interpolation(x, x0, x1, y0, y1);
        val += real_att;
    }

    float amp_val = rfBoard.fe_amp(0, false, port == PORT_2 ? false : true);

    amp_val -= cal.rx_basic_amp();
    if(amp_val >= 10)
    {
        uint8_t amp_index = amp_val / 10 - 1;
        y0 = cal_control.rx_port->res[start].amp[amp_index];
        y1 = cal_control.rx_port->res[stop].amp[amp_index];

#if DBG_RX_FFT
        printf("amp-> %f , y0 = %f, y1 = %f,interpolation = %f\n", amp_val, y0, y1,
        linear_interpolation(x, x0, x1, y0, y1));
#endif
        amp_val = linear_interpolation(x, x0, x1, y0, y1);

        if((port == PORT_1) && (x0 <= rfBoard.lf_div_get()) && (x1 > rfBoard.lf_div_get()))
        {
            amp_val = y0;
        }

        val -= amp_val;
    }

    index = rfBoard.rx_ext_amp(0, false, port);
    if(index)
    {
        y0 = cal_control.rx_port->res[start].ext_amp[index == -1 ? 0 : 1];
        y1 = cal_control.rx_port->res[stop].ext_amp[index == -1 ? 0 : 1];

#if DBG_RX_FFT
        printf("ext amp-> %d , y0 = %f, y1 = %f,interpolation = %f\n", index, y0, y1,
        linear_interpolation(x, x0, x1, y0, y1));
#endif
        float real_amp = linear_interpolation(x, x0, x1, y0, y1);
        val -= real_amp;
    }

    val -= cal_freq_att_impendance_offset_get(freq, att_val, index);


quick_exit:
    return val;
}
static bool cal_filter_offset_get(uint64_t freq, float *ret_val);
static void cal_rx_fft_channel_point(int32_t *in, float *out, uint64_t freq)
{
    float rbw_offset = 0;
    engine.rbw_offset(&rbw_offset);

    if(cal_data.have_data & HAVE_SLOPE_DATA)
    {
        float fir_offset_val = cal_fir_offset_get();
        float freq_res_offset_val = 0;

        if(!cal_filter_offset_get(freq, &freq_res_offset_val)){
            freq_res_offset_val = cal_freq_res_offset_get(freq, engine.rx_port_get());
        }

        *out = cal_linear_data_exec((float)(*in));

        *out = cal_linear_2_db(*out) + fir_offset_val
                    + freq_res_offset_val - rbw_offset \
                    - cal_control.rx_fir_compensate;
    }
}
static void cal_gain_limit_check(float lev, limit_t *th, assertl_t *assertl)
{
    if(rfBoard.gain_limit_stat())
    {
        if(lev > th->h)
        {
            assertl->h = true;
            assertl->l = false;
        }
        else if(lev < th->l)
        {
            assertl->l = true;
            assertl->h = false;
        }
        else
        {
            assertl->h = false;
            assertl->l = false;
        }
        if(assertl == &load_limit.input.rssi)
        {
            bool tmp = assertl->h;
            assertl->h = assertl->l;
            assertl->l = tmp;
        }
    }
}
static void find_rx_filter_res(uint64_t request_value, int32_t *index)
{
    int32_t low = 0;
    int32_t high = cal_rcv_filter_data.count - 1;
    int32_t mid = 0;

    while(low <= high)
    {
        mid = (low + high) / 2;
        if(cal_rcv_filter_data.res[mid].freq > request_value)
        {
            high = mid - 1;
        }
        else
        {
            if((mid == (cal_rcv_filter_data.count - 1)) || (cal_rcv_filter_data.res[mid + 1].freq > request_value))
            {
                *index = mid;
                break;
            }
            low = mid + 1;
        }
    }
    *index = mid;    
}
static bool cal_filter_offset_get(uint64_t freq, float *ret_val)
{
    bool use_cal = false;
    float ret = 0;

    if((rfBoard.ver() >= RB_VER_4G) &&
    rfBoard.use_receiver_filter() &&
    (freq > P1_CHANNEL1_FREQ0) && 
    (freq <= P1_CHANNEL1_FREQ) &&
    (cal_rcv_filter_data.count)){
        int32_t index = 0;
        find_rx_filter_res(freq, &index);
        
        uint64_t x = freq;
        if(x < cal_rcv_filter_data.res[0].freq)
        {
            x = cal_rcv_filter_data.res[0].freq;
        }
        else if(x > cal_rcv_filter_data.res[cal_rcv_filter_data.count - 1].freq)
        {
            x = cal_rcv_filter_data.res[cal_rcv_filter_data.count - 1].freq;
        }
        uint16_t start = index;
        uint16_t stop = index + 1;
        if(stop > cal_rcv_filter_data.count - 1)
        {
            stop = cal_rcv_filter_data.count - 1;
        }
        uint64_t x0 = cal_rcv_filter_data.res[start].freq;
        uint64_t x1 = cal_rcv_filter_data.res[stop].freq;
        float    y0 = cal_rcv_filter_data.res[start].offset;
        float    y1 = cal_rcv_filter_data.res[stop].offset;

        ret = linear_interpolation(x, x0, x1, y0, y1);

        // log_debug("x = %llu, x0 = %llu, x1 = %llu\n", x, x0, x1);
        // log_debug("offset: %f, y0 = %f, y1 = %f\n", ret, y0, y1);

        uint8_t att_val = rfBoard.fe_att(0, false, true);
        if(att_val >= 10){
            uint8_t att_index = att_val / 10 - 1;
            y0 = cal_rcv_filter_data.res[start].att[att_index];
            y1 = cal_rcv_filter_data.res[stop].att[att_index];

            float real_att = linear_interpolation(x, x0, x1, y0, y1);

            // log_debug("att: %f, y0 = %f, y1 = %f\n", real_att, y0, y1);
            ret += real_att;
        }
        float amp_val = rfBoard.fe_amp(0, false, true);

        amp_val -= cal.rx_basic_amp();
        if(amp_val >= 10){
            uint8_t amp_index = amp_val / 10 - 1;
            y0 = cal_rcv_filter_data.res[start].amp[amp_index];
            y1 = cal_rcv_filter_data.res[stop].amp[amp_index];

            amp_val = linear_interpolation(x, x0, x1, y0, y1);

            ret -= amp_val;
        }

        index = rfBoard.rx_ext_amp(0, false, PORT_1);
        if(index){
            y0 = cal_rcv_filter_data.res[start].ext_amp[index == -1 ? 0 : 1];
            y1 = cal_rcv_filter_data.res[stop].ext_amp[index == -1 ? 0 : 1];

            float real_amp = linear_interpolation(x, x0, x1, y0, y1);
            // log_debug("extamp: %f, y0 = %f, y1 = %f\n", real_amp, y0, y1);
            ret -= real_amp;
        }

        use_cal = true;                       
    }

    *ret_val = ret;

    return use_cal;
}
static bool cal_rx_fft_channel(int32_t *in, float *out, uint16_t size, uint64_t freq, uint32_t span)
{
    bool ret = true;

    float rbw_offset = 0;
    engine.rbw_offset(&rbw_offset);
    float fir_offset_val = cal_fir_offset_get();
    float offset = 0;
    float det_offset = fpga.current_det() == RMS ? 1.4142135623731f : 1;

    uint16_t spec_data = (engine.rx_port_get() == PORT_2) ? 
        (HAVE_SPEC_P2_DATA): (HAVE_SPEC_P1_DATA);

    float step = 0;
    int64_t str = 0;
    bool is_seg = false;
    if((cal_data.have_data & HAVE_SLOPE_DATA) &&
       (cal_data.have_data & spec_data))
    {
        is_seg = rfBoard.is_more_seg(freq, span);

        if(is_seg)
        {
            if(!cal_filter_offset_get(freq, &cal_data.cal_offset)){
                cal_data.cal_offset = cal_freq_res_offset_get(freq, engine.rx_port_get());
            }
            cal_data.cal_field_offset = cal_data.cal_offset;

            offset = fir_offset_val + cal_data.cal_offset - rbw_offset;

            for(uint16_t i = 0; i < size; i++)
            {             
                out[i] = cal_linear_data_exec((float)in[i] * det_offset);
                out[i] = cal_linear_2_db(out[i]) + offset - cal_control.rx_compensate[i];                  
            }
        }
        else
        {
            step = (float)span / size;
            str = freq - span / 2;

            uint8_t rx_port = engine.rx_port_get();

            cal_control.rx_port = rx_port == PORT_2 ? &cal_data.rx_p2 : &cal_data.rx_p1;
            uint8_t att_val = rfBoard.fe_att(0, false, rx_port == PORT_2 ? false : true);
            int8_t att_index = att_val / 10 - 1;

            float amp_val = rfBoard.fe_amp(0, false, rx_port == PORT_2 ? false : true);
            int8_t amp_index = amp_val / 10 - 1;

            int ext_amp_index = rfBoard.rx_ext_amp(0, false, rx_port);

            float att_impendance_offset = cal_freq_att_impendance_offset_get(freq, att_val, ext_amp_index);

            int64_t cur_freq = str;
            int32_t index = 0;
            uint64_t x = 0;
            uint16_t start = 0;
            uint16_t stop = 0;
            uint64_t x0 = 0;
            uint64_t x1 = 0;
            float    y0 = 0;
            float    y1 = 0;
            float    val = 0;

            for(uint16_t i = 0; i < size; i++)
            {
                cur_freq = str + step * i;
                if(cur_freq < 0)
                {
                    cur_freq = -cur_freq;
                }
                if(!cal_filter_offset_get(cur_freq, &cal_data.cal_offset)){
                    find_rx_freq_res(cur_freq, &index);


                    while((index < cal_control.rx_port->count - 1) && (cal_control.rx_port->res[index + 1].freq < cur_freq))
                    {
                        index++;
                    }
                    
                    x = cur_freq;
                    if(x < cal_control.rx_port->res[0].freq)
                    {
                        x = cal_control.rx_port->res[0].freq;
                    }
                    else if(x > cal_control.rx_port->res[cal_control.rx_port->count - 1].freq)
                    {
                        x = cal_control.rx_port->res[cal_control.rx_port->count - 1].freq;
                    }
                    start = index;
                    stop = index + 1;
                    if(stop > cal_control.rx_port->count - 1)
                    {
                        stop = cal_control.rx_port->count - 1;
                    }
                    x0 = cal_control.rx_port->res[start].freq;
                    x1 = cal_control.rx_port->res[stop].freq;
                    y0 = cal_control.rx_port->res[start].offset;
                    y1 = cal_control.rx_port->res[stop].offset;

                    val = linear_interpolation(x, x0, x1, y0, y1);

                    if(att_index >= 0)
                    {
                        y0 = cal_control.rx_port->res[start].att[att_index];
                        y1 = cal_control.rx_port->res[stop].att[att_index];
                        val += linear_interpolation(x, x0, x1, y0, y1);
                    }

                    if(amp_index >= 0)
                    {
                        if((rx_port == PORT_1) && (x0 <= rfBoard.lf_div_get()) && (x1 > rfBoard.lf_div_get()))
                        {
                            val -= y0;
                        }
                        else
                        {
                            y0 = cal_control.rx_port->res[start].amp[amp_index];
                            y1 = cal_control.rx_port->res[stop].amp[amp_index];

                            val -= linear_interpolation(x, x0, x1, y0, y1);
                        }   
                    }

                    if(ext_amp_index)
                    {
                        y0 = cal_control.rx_port->res[start].ext_amp[ext_amp_index == -1 ? 0 : 1];
                        y1 = cal_control.rx_port->res[stop].ext_amp[ext_amp_index == -1 ? 0 : 1];
                        val -= linear_interpolation(x, x0, x1, y0, y1);
                    }
                    // printf("[%d]cur = %lld\n", i, cur_freq);
                    cal_data.cal_offset = val - att_impendance_offset;
                }
                offset = fir_offset_val + cal_data.cal_offset - rbw_offset;
                out[i] = cal_linear_data_exec((float)in[i] * det_offset);
                out[i] = cal_linear_2_db(out[i]) + offset - cal_control.rx_compensate[i];

                if(i == size / 2){
                    cal_data.cal_field_offset = cal_data.cal_offset;
                }
            }            
        }
    }
    else
    {
        uint64_t stop = freq + span / 2;
        uint32_t div_freq = rfBoard.lf_div_get();
        float fix_offset = ((freq < div_freq) || (stop <= div_freq)) ? 
        UNCAL_OFFSET_MIX : UNCAL_OFFSET_THROUGH;

        if (rfBoard.ver() >= RB_VER_43G) {
            if (freq > P1_CHANNEL8_FREQ) {
                fix_offset = -40;
            } else if (freq > P1_CHANNEL6_FREQ) {
                fix_offset = -50;
            } else if (freq > P1_CHANNEL4_FREQ) {
                fix_offset = -50;
            } else if (freq > P1_CHANNEL1_FREQ1) {
                fix_offset = -40;                
            } else {
                fix_offset = -35;
            }
        }

        float amp_adj = rfBoard.current_gain(true, engine.rx_port_get() == PORT_1);

        offset = fix_offset + fir_offset_val - rbw_offset - amp_adj; 

        for(uint16_t i = 0; i < size; i++)
        {
            out[i] = cal_linear_2_db((float)in[i] * det_offset) + offset - cal_control.rx_compensate[i];                                                     
        }
    }

    return ret;
}
static float rssi_current(void)
{
    float rssi = rfBoard.rssi(engine.rx_port_get() == PORT_2);

    // DEBUG("9361 rssi = %f, gain offset: %f\n", rssi, rssi - rfBoard.adc_gain(true, engine.rx_port_get()));

    rssi -= rfBoard.adc_gain(true, engine.rx_port_get());

    return rssi;
}
static void cal_rx_rssi_overload_ck(uint64_t freq, uint64_t time_elapse)
{
    static uint8_t overload_cnt = 0;

    float current_rssi = rssi_current();

    uint16_t spec_data = (engine.rx_port_get() == PORT_2) ? 
    (HAVE_SPEC_P2_DATA): (HAVE_SPEC_P1_DATA);
    if(cal_data.have_data & spec_data)
    {
        cal_control.rx_port = engine.rx_port_get() == PORT_2 ? &cal_data.rx_p2 : &cal_data.rx_p1;

        if(cal_control.rx_port->count == 0)
        {
            return;
        }
        
        int32_t index = 0;
        find_rx_freq_res(freq, &index);

        load_limit.rssi.l = cal_control.rx_port->res[index].rssi_limit + 5;
        load_limit.field.h = cal_control.rx_port->res[index].field_limit - 5;
#if DBG_RX_FFT
        printf("rssi limit = %f\n", cal_control.rx_port->res[index].rssi_limit);
        printf("field_limit = %f\n", cal_control.rx_port->res[index].field_limit);
#endif        
    }

    if(current_rssi <= load_limit.rssi.l)
    {
        if(++overload_cnt >= (500000ULL / time_elapse))
        {
            overload_cnt = 0;

            cal_control.overLoad = true;
        }
        // printf("current rssi = %f, cal rssi = %f\n", 
        // current_rssi, rssi);
        
    }
    else
    {
        overload_cnt = 0;
        cal_control.overLoad = false;
    }
    load_limit.field.l = load_limit.field.h - load_limit.range;

    // DEBUG("rssi: %f, rssi_h = %f, rssi_l = %f\n", current_rssi, load_limit.rssi.h, load_limit.rssi.l);
    if(UINT64_MAX != time_elapse)
    {
        cal_gain_limit_check(current_rssi, &load_limit.rssi, &load_limit.input.rssi);
    }
}
static bool cal_rx_rssi_overload(void)
{
    return cal_control.overLoad;
}
static float cal_tx_cable_offset(uint64_t cur_freq, uint64_t cable_freq, float loss)
{
    if(cable_freq == 0)
    {
        cable_freq = 1;
    }
    float freq_div = (double)cur_freq / (double)cable_freq;
    float freq_sqrt = sqrtf(freq_div);
    float offset = freq_sqrt * loss;

    INFO("freq: %llu, cable offset: %f, cable_freq: %llu, loss: %f\n", cur_freq, offset, cable_freq, loss);

    return offset;
}
static void cal_tx_source_channel(tx_cal *cal, const tx_lev *lev)
{
    uint64_t freq = (uint64_t)lev->freq1 * MHZ + lev->freq2;
    uint64_t limit = 0;

    cal_control.tx_port = lev->port == P1_ONLY ? &cal_data.tx_p2 : &cal_data.tx_p1;

    if(cal_control.tx_port->res)
    {
        limit = cal_control.tx_port->res[cal_control.tx_port->count - 1].freq;
    }

    if((cal_data.have_data & HAVE_SOURCE_DATA) && (freq <= limit))
    {
        cal_control.tx_port = lev->port == P1_ONLY ? &cal_data.tx_p2 : &cal_data.tx_p1;

        if(cal_control.tx_port->count == 0)
        {
            return;
        }
        int32_t index = 0;
        find_freq_txres(freq, &index);

        cal->linear = cal_control.tx_port->res[index].maximum_lev;
        cal->maximum = cal->linear + cal_tx_cable_offset(freq, 
        (uint64_t)cal_control.tx_cable_loss.freq * MHZ, 
        cal_control.tx_cable_loss.loss);
        cal->have_cal = true;

        INFO("ret %llu -> maximum = %f, linear = %f, index = %d\n", 
        freq, cal->maximum, cal->linear, index);
    }
    else
    {
        cal->have_cal = false;
    }
    
}
static void cal_adc_tx_lev(float *request, uint64_t freq, bool is_p1)
{
    INFO("User requests adc gain: %f\n", *request);
    if(cal_data.have_data & HAVE_SOURCE_DATA)
    {
        cal_control.tx_port = is_p1 ? &cal_data.tx_p1 : &cal_data.tx_p2;

        if(cal_control.tx_port->count == 0)
        {
            return;
        }
        int32_t index = 0;
        find_freq_txres(freq, &index);
        float request_gain = *request;
        float non_linear_sum = 0;
        // printf("non liner table:\n");
        for(int i = 0; i < RF_ADC_TX_STAGE1; ++i)
        {
            non_linear_sum += cal_control.tx_port->res[index].table[i];
            // printf("%f\n", cal_control.tx_port->res[index].table[i]);
        }
        // printf("\n");
        int8_t att = RF_ADC_TX_MAXIMUM - request_gain;

        // printf("att = %d\n", att);

        if(att < non_linear_sum)
        {
            int i = RF_ADC_TX_MAXIMUM - cal_control.tx_port->res[index].overload_point - 1;
            // printf("before i = %d\n", i);
            float non_linear_att = 0;
            for(; i > 0; i--)
            {
                // printf("non_linear_att = %f\n", non_linear_att);
                non_linear_att += cal_control.tx_port->res[index].table[i];
                if(non_linear_att >= att)
                {
                    break;
                }
            }
            // printf("i = %d\n", i);
            *request = cal_control.tx_port->res[index].overload_point + i + 1;
        }
        else
        {
            *request = cal_control.tx_port->res[index].overload_point - (att - (int)non_linear_sum);
        }

        INFO("adc actually gain : %f, non_linear_sum = %f\n", *request, non_linear_sum);
    } 
}

#define INTERFEROMETER_SINGLE_OFFSET (-144.258604f)
#define INTERFEROMETER_UNCAL_OFFSET (167.7f)
static void cal_interferometer_single(float *p1_lev, float *p2_lev)
{    
    if(((cal_data.have_data & HAVE_SPEC_P1_DATA) == 0) || 
       ((cal_data.have_data & HAVE_SPEC_P2_DATA) == 0))
    {
        *p1_lev = *p1_lev - rfBoard.current_gain(true, PORT_2) - INTERFEROMETER_UNCAL_OFFSET;
        *p2_lev = *p2_lev - rfBoard.current_gain(true, PORT_1) - INTERFEROMETER_UNCAL_OFFSET;
    }
    else 
    {
        float p2_offset = cal_freq_res_offset_get(rfBoard.current_freq(true).cur_freq, PORT_1);
        float p1_offset = cal_freq_res_offset_get(rfBoard.current_freq(true).cur_freq, PORT_2);

        // printf("p1 = %f, p2 = %f, offset1 = %f, offset2 = %f\n", 
        // *p1_lev, *p2_lev, p1_offset, p2_offset);

        *p1_lev = *p1_lev + p1_offset + INTERFEROMETER_SINGLE_OFFSET;

        *p2_lev = *p2_lev + p2_offset + INTERFEROMETER_SINGLE_OFFSET;
    }
}
static uint8_t cal_rx_basic_amp_get(void)
{
    // uint64_t freq = rfBoard.current_freq(true).cur_freq;
    // uint8_t  ret = 0;

    // if(freq > P1_CHANNEL2_FREQ)
    // {
    //     ret = DEFAULT_CAL_AMP;
    // }

    return 0;
}

#define CAL_DEMO_OFFSET     (35.88f)
#define SPEC_ZERO_SPAN_OFFSET   (-1.66f)
static void cal_rx_demo_chan(float *inout)
{
    float amp_adj = 0;

    uint16_t spec_data = (engine.rx_port_get() == PORT_2) ? 
        (HAVE_SPEC_P2_DATA): (HAVE_SPEC_P1_DATA);
    if((cal_data.have_data & spec_data) == 0)
    {
        amp_adj = 0 - rfBoard.current_gain(true, engine.rx_port_get() == PORT_1) + 9;
    }
    else 
    {
        amp_adj = cal_data.cal_field_offset + CAL_DEMO_OFFSET;
    }

    amp_adj += fpga.demo_compensate_get();
    amp_adj += eth.sweep_mode() == SWEEP ? fir.offset() : SPEC_ZERO_SPAN_OFFSET;

    static struct timeval before = {0};
    struct timeval now;

    gettimeofday(&now, 0);
    uint64_t time_elapse = (now.tv_sec - before.tv_sec) * 1000000 +
    (now.tv_usec - before.tv_usec);

    cal_data.cur_field = *inout + fpga.demo_compensate_get() +
    (eth.sweep_mode() == SWEEP ? fir.offset() : SPEC_ZERO_SPAN_OFFSET);
    
    if(time_elapse > TH_PERIOD)
    {
        gettimeofday(&before, 0);

        cal_rx_rssi_overload_ck(rfBoard.adc_freq(), time_elapse);
        cal_gain_limit_check(cal_data.cur_field, &load_limit.field, &load_limit.input.field);

        //extamp should be adjusted when overload
        if(cal_control.overLoad){
            load_limit.input.field.h = true;
        }
        rfBoard.input_limit(&load_limit.input);
    }    


    *inout = *inout + amp_adj;
}

#define INTERFEROMETER_FFT_OFFSET (-12.59f)
#define INTERFEROMETER_FFT_UNCAL_OFFSET (-35.9f)
static void cal_rx_interferometer_channel(float *p1_inout, float *p2_inout)
{
    float amp_adj_p1 = 0;
    float amp_adj_p2 = 0;

    if(((cal_data.have_data & HAVE_SPEC_P1_DATA) == 0) || 
       ((cal_data.have_data & HAVE_SPEC_P2_DATA) == 0))
    {
        amp_adj_p1 = INTERFEROMETER_FFT_UNCAL_OFFSET - rfBoard.current_gain(true, 2);
        amp_adj_p2 = INTERFEROMETER_FFT_UNCAL_OFFSET - rfBoard.current_gain(true, 1);
    }
    else 
    {
        amp_adj_p1 = cal_freq_res_offset_get(rfBoard.current_freq(true).cur_freq, PORT_2) + 
        INTERFEROMETER_FFT_OFFSET;
        amp_adj_p2 = cal_freq_res_offset_get(rfBoard.current_freq(true).cur_freq, PORT_1) + 
        INTERFEROMETER_FFT_OFFSET;
    }

    // printf("p1 adj = %f p2 adj = %f\n", amp_adj_p1, amp_adj_p2);
    for(int i = 0; i < 2048; i++)
    {
        p1_inout[i] = p1_inout[i] + amp_adj_p1;
        p2_inout[i] = p2_inout[i] + amp_adj_p2;
    }

}
static void cal_set_limit_range(uint8_t range)
{
    load_limit.range = range;
    load_limit.field.l = load_limit.field.h - load_limit.range;
}
static bool cal_have_cal(void)
{
    bool ret = false;

    if(rfBoard.ver() < RB_VER_4G){
        if((cal_data.have_data & HAVE_SLOPE_DATA) &&
        (cal_data.have_data & HAVE_SPEC_P1_DATA) &&
        (cal_data.have_data & HAVE_SPEC_P2_DATA))
        {
            ret = true;
        }
    }else{
        if((cal_data.have_data & HAVE_SLOPE_DATA) &&
        (cal_data.have_data & HAVE_SPEC_P1_DATA))
        {
            ret = true;
        }        
    }

    
    return ret;
}

static void refresh_tx_source(void)
{
    rf_source_val off = 
    {
        .type = MODU_OFF,
    };

    engine.rf_source(&off);
}

static void cal_set_cable_loss(const cable_loss *loss)
{
    cal_control.tx_cable_loss = *loss;
}
void cal_strInit(void)
{
    cal.dataInit = cal_dataInit;
    cal.raw_data_get = cal_raw_data_get;
    cal.rx_fft_channel = cal_rx_fft_channel;
    cal.rx_basic_amp = cal_rx_basic_amp_get;
    cal.freq_txres_statue = cal_freq_txres_statue;
    cal.tx_source_channel = cal_tx_source_channel;
    cal.xtal_offset = cal_xtal_offset;
    cal.interferometer_single = cal_interferometer_single;
    cal.rx_demo_channel = cal_rx_demo_chan;
    cal.rx_interferometer_channel = cal_rx_interferometer_channel;
    cal.rx_rssi_overload = cal_rx_rssi_overload;
    cal.rssi_ck = cal_rx_rssi_overload_ck;
    cal.tx_offset = cal_tx_offset;
    cal.set_tx_offset = cal_set_tx_offset;
    cal.set_cable_loss = cal_set_cable_loss;

    cal.limit_rssi_set = cal_limit_rss_set;
    cal.limit_fft_set = cal_limit_fft_set;
    cal.limit_field_set = cal_limit_field_set;
    cal.set_limit_range = cal_set_limit_range;
    cal.have_cal = cal_have_cal;
    cal.adc_tx_lev = cal_adc_tx_lev;
    cal.is_tx_cal = cal_is_tx_cal;
}
