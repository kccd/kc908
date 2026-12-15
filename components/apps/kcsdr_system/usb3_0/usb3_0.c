#include "../sysCfg.h"
#include "usb3_0.h"
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include "../debug.h"
#include "../engine/engine.h"
#include "../deviceDriver/rfBoard.h"
#include "package.h"
#include "../config/config.h"
#include "../cal/cal.h"
#include "../eth/eth.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

static pthread_t   str_threadUsb3;
struct usb3FuncStr usb3;
#define USB30_BUF_SIZE (50)
#define CMD_SIZE        (50)
#define DISPLAY_DATA 0
static uint32_t    usb_buf[USB30_BUF_SIZE];
static uint32_t    usb_cmd[CMD_SIZE];
#define BW_MINIMUM      (2000000)
#define BW_MAXIMUM      (40000000)

typedef struct
{
    package_header header;
    uint32_t     cmd;
    uint32_t     *data;
}package_val;

static package_val pkg;
static fe_sweep_user_t control_rx;
static fe_sweep_user_t control_tx;
struct 
{
    bool is_running;
}usb3_val;

typedef enum
{
    DEV_RUNNING,
    DEV_DISCONNECTED,
}dev_status;
bool usb3_init(void)
{
    bool b_return = true;

    control_rx.mode = P1_ONLY;
    control_rx.p1.is_auto_gain = false;
    control_rx.p1.is_limit = false;
    control_rx.p1.is_att_ext_manual = true;
    control_rx.p1.is_gain_ext_manual = true;
    control_rx.p1.is_gain_in_manual = true;
    control_rx.p1.att_ext = 0;
    control_rx.p1.gain_ext = 0;
    control_rx.p1.gain_in = 0;

    control_rx.p2 = control_rx.p1;
    control_rx.bw = 1000000;
    control_rx.range.start = 1000000000;

    control_tx.mode = P1_ONLY;
    control_tx.p1.is_auto_gain = false;
    control_tx.p1.att_ext = 0;
    control_tx.p1.gain_ext = 0;
    control_tx.p1.gain_in = 0;

    control_tx.p2 = control_rx.p1;
    control_tx.bw = 40000000;
    control_tx.range.start = 1000000000;    

    package_str_init();

    return b_return;
}
static void usb3_rx_local_stop(void)
{
    fft_trigger trigger = 
    {
        false,
        false,
    };
    if(usb3_val.is_running)
    {
        eth.fft_channel_trigger(&trigger);
        engine.demo_stop();
    }
}
static void usb3_rx_handle(void)
{
    bool is_receiver_sweep_cmd = false;
    switch(pkg.cmd)
    {
        case KC908_RX_CMD_PORT_SET:
        {
            control_rx.mode = *(uint8_t *)pkg.data;
            control_rx.mode = control_rx.mode == P1_ONLY ? P2_ONLY : P1_ONLY;
            INFO("====> get port set = %d\n", control_rx.mode);
            is_receiver_sweep_cmd = true;
        }break;
        case KC908_RX_CMD_CENT_FREQ_SET:
        {
            control_rx.range.start = *((uint64_t *)pkg.data);
            control_rx.range.stop = control_rx.range.start;
            INFO("====> get freq set = %llu\n", control_rx.range.start);
            is_receiver_sweep_cmd = true;
        }break;
        case KC908_RX_CMD_GAIN_SET:
        {
            control_rx.p1.gain_in = *((uint8_t *)pkg.data);
            INFO("====>get gain set = %d\n", control_rx.p1.gain_in);
            is_receiver_sweep_cmd = true;
        }break;
        case KC908_RX_CMD_AMP:
        {
            control_rx.p1.gain_ext = *((int8_t *)pkg.data);
            INFO("====>get amp set = %d\n", control_rx.p1.gain_ext);
            is_receiver_sweep_cmd = true;
        }break;
        case KC908_RX_CMD_START:
        {
            INFO("====> get start IQ!\n");
            usb3_val.is_running = true;
            engine.adc_shift(false);
            engine.rx_sweep_trigger(true);
            goto exit;
        }break;
        case KC908_RX_CMD_STOP:
        {
            INFO("====> get stop IQ!\n");
            usb3_rx_local_stop();
            goto exit;
        }break;
        case KC908_RX_CMD_ATT_SET:
        {
            control_rx.p1.att_ext = *(uint8_t *)pkg.data;
            INFO("====>get att set = %d\n", control_rx.p1.att_ext);
            is_receiver_sweep_cmd = true;
        }break;
        case KC908_RX_CMD_BANDWIDTH_SET:
        {
            control_rx.bw = *pkg.data;

            if(control_rx.bw < BW_MINIMUM)
            {
                control_rx.bw = BW_MINIMUM;
            }
            else if(control_rx.bw > BW_MAXIMUM)
            {
                control_rx.bw = BW_MAXIMUM;
            }
            is_receiver_sweep_cmd = true;
            INFO("====>get bw set = %u\n", control_rx.bw);
        }break;
        case KC908_CMD_ID:
        {
            char serial[20] = {0};
            config.serial_num_get(serial, sizeof(serial));

            INFO("=====> return serial number = %s\n",  serial);

            package.cmd(KC908_CMD_ID, serial, sizeof(serial),
            usb_buf, sizeof(usb_buf));
            engine.usb_data_write(usb_buf, sizeof(usb_buf));
        }break;
        case KC908_CMD_PAR:
        {
            struct user_custom range;

            config.freq_range_get(&range);

            INFO("=====> return range p1:%d ~ %d\n",  range.p1rx.str, range.p1rx.stop);
            INFO("=====> return range p2:%d ~ %d\n",  range.p2rx.str, range.p2rx.stop);

            package.cmd(KC908_CMD_ID, &range, sizeof(range),
            usb_buf, sizeof(usb_buf));
            engine.usb_data_write(usb_buf, sizeof(usb_buf));            
        }break;  

        case KC908_RX_CONNECT:
        {
            INFO("usb30 connected!\n");
            usb3_val.is_running = true;
            // usb3_rx_local_stop();
            engine.adc_shift(false);
        }break;
        case KC908_RX_DISCONNECT:
        {
            INFO("usb30 disconnected!\n");
            usb3_val.is_running = false;
            engine.adc_shift(true);
            fpga.set_tx_samp_rate(DEFAULT_RATE);
        }break;     
        default:
        {
            goto exit;
        }
    }
    if((is_receiver_sweep_cmd == true) && (usb3_val.is_running))
    {
        control_rx.p2 = control_rx.p1;
        engine.rx_sweep_ctl(&control_rx);
    }
exit:
    return;
}
static void usb3_tx_handle(void)
{
    bool is_transmitter_sweep_cmd = false;
    switch(pkg.cmd)
    {
        case KC908_TX_CMD_PORT_SET:
        {
            control_tx.mode = *(uint8_t *)pkg.data;
            control_tx.mode = control_tx.mode == P1_ONLY ? P2_ONLY : P1_ONLY;
            INFO("====> get tx port set = %d\n", control_tx.mode);
            is_transmitter_sweep_cmd = true;
        }break;
        case KC908_TX_CMD_CENT_FREQ_SET:
        {
            control_tx.range.start = *((uint64_t *)pkg.data);
            control_tx.range.stop = control_tx.range.start;
            INFO("====> get tx freq set = %llu\n", control_tx.range.start);
            is_transmitter_sweep_cmd = true;
        }break;
        case KC908_TX_CMD_GAIN_SET:
        {
            control_tx.p1.gain_in = *((uint8_t *)pkg.data);
            INFO("====>get tx gain set = %d\n", control_tx.p1.gain_in);
            is_transmitter_sweep_cmd = true;
        }break;
        case KC908_TX_CMD_START:
        {
            INFO("====> get tx start IQ!\n");

            usb3_val.is_running = true;

            rf_source_val val = 
            {
                .type = MODU_OFF
            };
            engine.rf_source(&val);
            engine.tx_control(true);
            goto exit;
        }break;
        case KC908_TX_CMD_STOP:
        {
            INFO("====> get tx stop IQ!\n");

            engine.tx_control(false);
            goto exit;
        }break;
        case KC908_TX_CMD_ATT_SET:
        {
            control_tx.p1.att_ext = *(uint8_t *)pkg.data;
            INFO("====>get tx att set = %d\n", control_tx.p1.att_ext);
            is_transmitter_sweep_cmd = true;
        }break;
        case KC908_TX_CMD_BANDWIDTH_SET:
        {
            control_tx.bw = *(uint32_t *)pkg.data;
            if(control_tx.bw < BW_MINIMUM)
            {
                control_tx.bw = BW_MINIMUM;
            }
            else if(control_tx.bw > BW_MAXIMUM)
            {
                control_tx.bw = BW_MAXIMUM;
            }            
            INFO("====>set tx samp rate = %u\n", control_tx.bw);
            is_transmitter_sweep_cmd = true;
        }break;
        default:
        {
            goto exit;
        }
    }
    if(is_transmitter_sweep_cmd == true)
    {
        control_tx.p2 = control_tx.p1;
        engine.tx_sweep_ctl(&control_tx);
    }
exit:
    return;
}
static void usb3_handle(void)
{
#if DISPLAY_DATA
    INFO("the data from usb3.0 is:\n");
    for(uint8_t i= 0; i < USB30_BUF_SIZE; i++)
    {
        PRINT("%x\n", usb_buf[i]);
    }
#endif
    package.unpackge(usb_buf, usb_cmd, &pkg.header);
    pkg.cmd = usb_cmd[0];
    pkg.data = usb_cmd + 1;

    INFO("cmd = %#x\n", pkg.cmd);

    if((pkg.cmd >= KC908_TX_CMD_PORT_SET) &&
       (pkg.cmd < KC908_TX_CMD_TAIL))
    {
        usb3_tx_handle();
    }
    else
    {
        usb3_rx_handle();
    }
}
static void usb3_disconnect(void)
{
    pkg.cmd = KC908_RX_DISCONNECT;
    usb3_rx_handle();

    //send disconnect message to host
    // dev_status status = DEV_DISCONNECTED;
    // package.cmd(KC908_RESERVED_SLOT_7, &status, sizeof(status),
    // usb_buf, sizeof(usb_buf));
    // engine.usb_data_write(usb_buf, sizeof(usb_buf));
}

static void * thread_usb3_recv(void *parameter)
{
    while(1)
    {
        if(engine.usb_data_get(usb_buf) == true)
        {
            usb3_handle();
        }
        usleep(50000);
    }
    DEBUG("free\n");
    return ((void *)0);
}
bool usb3_threadCreate(void)
{
    bool b_return = true;

    if(pthread_create(&str_threadUsb3,NULL,thread_usb3_recv,NULL) != 0)
    {
        b_return = false;
    }
    return  b_return;
}
static bool usb3_is_running(void)
{
    return usb3_val.is_running;
}
static void usb3_sw(bool on)
{
    if(on)
    {
        INFO("open usb3.0\n");
        fpga.usb30_rst(false, false);
        // fpga.usb30_rst(true, false);
    }
    else
    {
        INFO("close usb3.0\n");
        usb3_val.is_running = false;

        fpga.usb30_rst(false, true);
        usb3_rx_local_stop();
        engine.adc_shift(true);
        engine.tx_control(false);
        fpga.set_tx_samp_rate(DEFAULT_RATE);
        // fpga.usb30_rst(true, true);
    }
}
void usb3_strInit(void)
{
    usb3.dataInit = usb3_init;
    usb3.threadCreate = usb3_threadCreate;
    usb3.is_running = usb3_is_running;
    usb3.disconnect = usb3_disconnect;
    usb3.sw = usb3_sw;
}
