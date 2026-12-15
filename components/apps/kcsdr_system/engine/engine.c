#include "../sysCfg.h"
#include <sys/msg.h>
#include <sys/ipc.h>
#include <sys/time.h>
#include <pthread.h>
#include "engine.h"
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#define __USE_GNU
#include <sched.h>
#include <sys/reboot.h>
#include <linux/reboot.h>
#include "../deviceDriver/axiDma.h"
#include "../deviceDriver/display.h"
#include "../deviceDriver/cb.h"
#include "../demo/demo.h"
#include "../demo/fir.h"
#include "../deviceDriver/pm.h"
#include "../update/update.h"
#include "../deviceDriver/audio.h"
#include "../config/config.h"
#include "../ds/rb.h"
#include "../ds/list.h"
#include "../cal/cal.h"
#include "../demo/field.h"
#include "../eth/server.h"
#include "../config/file_record.h"
#include "../usb3_0/usb3_0.h"
#include "posture.h"
#include "../demo/cdcss.h"
#include "../demo/ctcss.h"

#include "../debug.h"

#define USE_SEM_SYNC  0


DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

#define MSG_PERMISSION      (0600)


struct engineFuncStr engine;
engineValStr   str_engineVal;

typedef struct
{
    int32_t     i32_controlMsg;
    bool        b_runStatus;
    pthread_t   thread_pm_index;
    pthread_t   thread_init;
    pthread_t   thread_sdcard;
    bool        wait_cb;
    bool        wait_pm;
    bool        wait_rf;
    bool        wait_dma;
    bool        wait_audio;
    bool        wait_interferometer;
    bool        tx_str;
    uint32_t    tx_samp_rate;
    void (*timer_func)(void);
    tx_alloc_t  tx_alloc_level;
}engineStr;

static engineStr    str_engine;
static bool         is_engine_started;


static struct
{
#if USE_SEM_SYNC
    sem_t   rf_samp_rate;
#endif
    sem_t   usb30;
    sem_t   usb30_irq;
    sem_t   new_msg;
}str_engineSem;

static struct
{
    msgReturnEnum   rf_samp_rate;
    msgReturnEnum   usb30;
    msgReturnEnum   usb30_irq;
}str_engineReturn;

#if __SIZEOF_POINTER__ == 4
static void engine_free(void)
{
    config.free();
}
static void * thread_pm(void *parameter)
{
    bool led_status = true;
    uint8_t det_cnt = 0;
    while(1)
    {
        usleep(100000);
        // if(pm.is_poweroff() == true)
        // {
        //     cb.power_off_msg();
        // }

        pm.custom_light_refresh();

        if(++det_cnt >= 5)
        {
            det_cnt = 0;


            led_status = !led_status;
            cb.led0_switch(led_status);
            cb.led1_switch(led_status);

            rfBoard.temp_monitor();
            rfBoard.status();
            cb.refresh_monitor();
        }
        // __lsan_do_leak_check();
    }
    return 0;
}
#endif
static void * thread_sdcard(void *parameter)
{
    while(1)
    {
        usleep(500000);

        config.sdcard_det();
    }
    return 0;
}
extern void generate_dna(void);
static void *thread_init(void *parameter)
{
    system("hwclock -s");
#if __SIZEOF_POINTER__ == 4
    if(pthread_create(&str_engine.thread_pm_index,NULL,thread_pm,NULL) != 0)
    {
        ERR("create pm thread error!\n");
        ASSERT(0);
    }
#endif
    //use a independent thread to mount sdcard, avoid mount block thread when sdcard is abnormal.
    if(pthread_create(&str_engine.thread_sdcard,NULL,thread_sdcard,NULL) != 0)
    {
        ERR("create sdcard thread error!\n");
        ASSERT(0);
    }
}
static void engine_wait_cb(void)
{
    while(str_engine.wait_cb == false)
    {
        usleep(10000);
    }
}
static void engine_wait_pm(void)
{
    while(str_engine.wait_pm == false)
    {
        usleep(10000);
    }
}
static void engine_wait_dma(void)
{
    while(str_engine.wait_dma == false)
    {
        usleep(10000);
    }
}
static void engine_wait_rf(void)
{
    while(str_engine.wait_rf == false)
    {
        usleep(10000);
    }
}
static void engine_wait_audio(void)
{
    while(str_engine.wait_audio == false)
    {
        usleep(10000);
    }
}
static void engine_wait_compontent(bool *compontent)
{
    while((*compontent) == false)
    {
        usleep(10000);
    }
}
static bool engine_dataInit(void)
{
    bool b_return = true;

    //data structure
    list_str_init();

    fir_str_init();
    fir.init();    

    record_str_init();
    file_record.init();

    file_play_str_init();    
    /// initialize controller device.(ie. keyboard barometer...)
    cb_strInit();
    if(cb.dataInit() == false)
    {
        ERR("engine: keyboard initialize failed!\n");
    }
    posture_str_init();
    pose.init();
    
    rfBoard_strInit();
    //initialize  rfBoard
    if(rfBoard.dataInit() == false)
    {
        ERR("engine : rfboard initialize failed!\n");
    }    
    if(pthread_create(&str_engine.thread_init,NULL,thread_init,NULL) != 0)
    {
        ERR("create pm thread error!\n");
        ASSERT(0);
        b_return = false;
    }    
    pthread_detach(str_engine.thread_init);

    /// initialize interferometer function
    interferometer_str_init();
    interferometer.init();

    //initialize demodulation
    demo_strInit();
    if(demo.dataInit() == false)
    {
        ERR("engine : demolation initialize failed\n");
        b_return = false;
    }
    /// initialize update component
    update_strInit();
    update.dataInit();

    //initialize axidma
    axidma_strInit();
    if(axidma.dataInit() == false)
    {
        ERR("engine : axidma initialize failed!\n");
    }
    /// initialize audio function
    audio_str_init();
    audio.dataInit();

    aes_init();
    generate_dna();

    #if __SIZEOF_POINTER__ == 4
    rfBoard.adcInit();
    fpga.sysInit();
    #endif

    //calibration
    cal_strInit();
    cal.dataInit();

#ifdef USE_DISPLAY_DRV
    /// initialize display device
    display_strInit();
    if(display.dataInit() == false)
    {
        ERR("engine: display initialize failed!\n");
        b_return = false;
    }
#endif
    
    /// sem
#if USE_SEM_SYNC
    if(sem_init(&str_engineSem.transmitter, 0, 0) != 0)
    {
        ERR("initialize transmitter semaphore failed\n");
    }
#endif
    if(sem_init(&str_engineSem.new_msg, 0, 0) != 0)
    {
        ERR("initialize new semaphore failed\n");
    }

    is_engine_started = false;
    str_engine.i32_controlMsg = -1;
    str_engine.b_runStatus = true;
    str_engine.tx_samp_rate = DEFAULT_RATE;

    //create control message
    str_engine.i32_controlMsg = msgget(IPC_PRIVATE,IPC_CREAT | IPC_EXCL | MSG_PERMISSION);

    if(str_engine.i32_controlMsg == -1)
    {
        ERR("create control message failed!\n");
        b_return = false;
    }

    str_engine.wait_interferometer = true;    
    str_engine.wait_cb = true;
    str_engine.wait_pm = true;
    str_engine.wait_dma = true;    
    str_engine.wait_rf = true;    
    str_engine.wait_audio = true;

    return b_return;
}
static void engine_set_timer(uint64_t microsecond)
{
    struct itimerval its;
    its.it_value.tv_sec = microsecond / 1000000;
    its.it_value.tv_usec = microsecond % 1000000;
    its.it_interval.tv_sec = its.it_value.tv_sec;
    its.it_interval.tv_usec = its.it_value.tv_usec;

    if (setitimer(ITIMER_REAL, &its, NULL) == -1){
        perror("setitimer failed: ");

        exit(1);
    }
}
static void engine_timer_start(uint64_t microsecond, void(*func)(void))
{
    log_debug("%s\n", __func__);
    str_engine.timer_func = func;

    engine_set_timer(microsecond);
}
static void engine_timer_stop(void)
{
    log_debug("%s\n", __func__);
    engine_set_timer(0);
}
static void engine_timer_handler(int sig)
{
    if(str_engine.timer_func){
        str_engine.timer_func();
    }
}
static void engine_thread_started(void)
{
    is_engine_started = true;
    //set main thread to FIFO policy,it can provide RT timer thread
    struct sched_param param;
    int policy = SCHED_FIFO;
    param.sched_priority = KCSDR_RT_THREAD_MAXIMUM_PRIO - 2;
    if(pthread_setschedparam(pthread_self(), policy, &param) != 0){
        log_error("Can't set main thread to RT policy!\n");

        exit(1);
    }

    if(signal(SIGALRM, engine_timer_handler) == SIG_ERR){
        perror("can't bind signal!\n");

        exit(1);
    }
}
static bool engine_is_engine_started(void)
{
    return is_engine_started;
}
static bool engine_startInputScan(void)
{
    bool b_return = true;

    engine_wait_cb();
    if((b_return = cb.startKeyScan()) == false)
    {
        ERR("engine : can not start key scan!\n");
    }

    return b_return;
}
static int32_t engine_controlMsg_idGet(void)
{
    return str_engine.i32_controlMsg;
}
static bool engine_rf_samp_rate_deal(void)
{
    typedef struct __attribute__((__packed__))
    {
        long   type;
        rfBwStr samp_rate;
    }rf_samp_rate_t;

    rf_samp_rate_t rf_samp_rate;

    ssize_t rcvSize = msgrcv(str_engine.i32_controlMsg,&rf_samp_rate,sizeof(rfBwStr),MSG_RF_SAMP_RATE,IPC_NOWAIT);
    if(rcvSize != -1)
    {
        engine_wait_rf();
        str_engineReturn.rf_samp_rate = rfBoard.sample_rate(rf_samp_rate.samp_rate.u32_freq,
                rf_samp_rate.samp_rate.b_isRx, NULL);
#if USE_SEM_SYNC
        sem_post(&str_engineSem.rf_samp_rate);
#endif
    }
    return true;
}
static bool engine_fpga_msgDealLed(void)
{
    bool b_return = true;
    typedef struct
    {
        long   type;
        struct fpgaCtl_cmd cmd;
    }fpgaMsgStr;

    fpgaMsgStr str_fpga;
    ssize_t rcvSize = msgrcv(str_engine.i32_controlMsg,&str_fpga,sizeof(struct fpgaCtl_cmd),MSG_FPGA_LED,IPC_NOWAIT);
    if(rcvSize != -1)
    {

        fpga.cmd(&str_fpga.cmd);
    }
    return b_return;
}

static bool engine_fpga_msgDealFft(void)
{
    bool b_return = true;
    typedef struct
    {
        long   type;
        struct fpgaCtl_cmd cmd;
    }fpgaMsgStr;

    fpgaMsgStr str_fpga;
    ssize_t rcvSize = msgrcv(str_engine.i32_controlMsg,&str_fpga,sizeof(struct fpgaCtl_cmd),MSG_FPGA_FFT,IPC_NOWAIT);
    if(rcvSize != -1)
    {

        fpga.cmd(&str_fpga.cmd);
    }
    return b_return;
}
static bool engine_fpga_msgDealDds(void)
{
    bool b_return = true;
    typedef struct
    {
        long   type;
        struct fpgaCtl_cmd cmd;
    }fpgaMsgStr;

    fpgaMsgStr str_fpga;
    ssize_t rcvSize = msgrcv(str_engine.i32_controlMsg,&str_fpga,sizeof(struct fpgaCtl_cmd),MSG_FPGA_DDS,IPC_NOWAIT);
    if(rcvSize != -1)
    {

        fpga.cmd(&str_fpga.cmd);
    }
    return b_return;
}
static bool engine_fpga_msgDealFpgaWindow(void)
{
    bool b_return = true;
    typedef struct
    {
        long   type;
        struct fpgaCtl_cmd cmd;
    }fpgaMsgStr;

    fpgaMsgStr str_fpga;
    ssize_t rcvSize = msgrcv(str_engine.i32_controlMsg,&str_fpga,sizeof(struct fpgaCtl_cmd),MSG_FPGA_WINDOW,IPC_NOWAIT);
    if(rcvSize != -1)
    {
        fpga.cmd(&str_fpga.cmd);
    }
    return b_return;
}
static bool engine_rbio_msgDeal(void)
{
    bool b_return = true;
    typedef struct __attribute__((__packed__))
    {
        long   type;
        gpioStr str_gpio;
    }rfIoStr;

    rfIoStr str_io;

    ssize_t rcvSize = msgrcv(str_engine.i32_controlMsg,&str_io,sizeof(gpioStr),MSG_RF_IO,IPC_NOWAIT);
    if(rcvSize != -1)
    {
        struct fpgaCtl_cmd cmd;

        cmd.en_class = CMD_CLASS_RBIO;
        if(str_io.str_gpio.en_gpio == IO_WRITE)
        {
            cmd.en_dir = CMD_DIR_SET;
            cmd.u32_data = str_io.str_gpio.u32_data;
        }
        else
        {
            cmd.en_dir = CMD_DIR_GET;
        }

        fpga.cmd(&cmd);
    }
    return b_return;
}
static bool engine_rbUpdate_msgDeal(void)
{
    bool b_return = true;
    typedef struct __attribute__((__packed__))
    {
        long   type;
        updateFileStr str_updateFil;
    }updateStr;

    updateStr str_update;

    ssize_t rcvSize = msgrcv(str_engine.i32_controlMsg,&str_update,sizeof(updateFileStr),MSG_RF_UPDATE,IPC_NOWAIT);
    if(rcvSize != -1)
    {
    }
    return b_return;
}
static bool engine_msgDeal_fpga_usb_irq_clear(void)
{
    bool status = true;
    typedef struct __attribute__((__packed__))
    {
        long   type;
    }usb_irq;

    usb_irq usb_irq_flag;
    ssize_t rcvSize = msgrcv(str_engine.i32_controlMsg,&usb_irq_flag, 0,MSG_FPGA_USB_IRQ_CLEAR,IPC_NOWAIT);
    if(rcvSize != -1)
    {
        str_engineReturn.usb30_irq = fpga.irq_flag_clear();
        if(sem_post(&str_engineSem.usb30_irq) != 0)
        {
            ERR("can't post usbirq sem\n");
        }
    }
    return status;
}
static bool engine_msg_deal_buz(void)
{
    typedef struct __attribute__((__packed__))
    {
        long   type;
        bool   is_run;
    }sys_buz;

    sys_buz buz;
    ssize_t rcvSize = msgrcv(str_engine.i32_controlMsg,&buz, sizeof(bool),MSG_BUZ,IPC_NOWAIT);
    if(rcvSize != -1)
    {
        engine_wait_cb();
        cb.buz_switch(buz.is_run);
    }

    return true;
}
static bool engine_msg_deal_change_dds(void)
{
    typedef struct __attribute__((__packed__))
    {
        long   type;
        uint32_t val;
    }change_dds;

    change_dds dds;
    ssize_t rcvSize = msgrcv(str_engine.i32_controlMsg,&dds, sizeof(uint32_t),MSG_RF_CHANGE_DDS,IPC_NOWAIT);
    if(rcvSize != -1)
    {
        fpga.change_dds_freq(dds.val);
    }
    return true;
}
static bool engine_send_separate_thread_deal(void)
{
    typedef struct
    {
        long   type;
        void (*handle)(void);
    }sep_thread_t;

    sep_thread_t sep_thread;

    ssize_t rcvSize = msgrcv(str_engine.i32_controlMsg,&sep_thread, sizeof(int),
    MSG_SPEARATE_THREAD,IPC_NOWAIT);
    if(rcvSize != -1)
    {
        sep_thread.handle();
    }    

    return true;
}
typedef bool (*p_msg_deal)(void);

static p_msg_deal pfunc_msgDeal [] =
{
    engine_rf_samp_rate_deal,
    engine_msgDeal_fpga_usb_irq_clear,
    engine_msg_deal_buz,

    engine_fpga_msgDealLed,
    engine_fpga_msgDealFft,
    engine_fpga_msgDealDds,
    engine_fpga_msgDealFpgaWindow,
    engine_rbio_msgDeal,
    engine_rbUpdate_msgDeal,
    engine_msg_deal_change_dds,
    engine_send_separate_thread_deal,
};

static void engine_stop(void)
{
    sem_post(&str_engineSem.new_msg);
    str_engine.b_runStatus = false;
}
static bool engine_dealWithMsg(void)
{
    bool b_return = true;
    if(sem_wait(&str_engineSem.new_msg))
    {
        perror("wait new sem failed:");
    }
    for(size_t i = 0; i < sizeof(pfunc_msgDeal) / sizeof(pfunc_msgDeal[0]); ++i)
    {
        b_return = pfunc_msgDeal[i]();
    }
    if(str_engine.b_runStatus == false)
    {
        b_return = false;
    }

    return b_return;
}

static bool engine_msgSend(const void *ptr,uint16_t size)
{
    bool b_return = true;

    if(msgsnd(str_engine.i32_controlMsg,ptr,size,IPC_NOWAIT) == -1)
    {
        b_return = false;
        perror("send message to engine failed!\n");
    }
    sem_post(&str_engineSem.new_msg);

    return b_return;
}

static void engine_msg_dma_start(bool is_fft)
{
    if(!rfBoard.is_normal())
    {
        return;
    }
    engine_wait_dma();
    if(axidma.start(is_fft) == true)
    {
    }

    fpga.audio_rx_reset(false);
}
static void engine_msg_dma_stop(bool is_fft)
{
    engine_wait_dma();
    axidma.stop(is_fft);
    fpga.audio_rx_reset(true);
}
static void engine_demo_type(demoTypeEnum en_type)
{
    if(!rfBoard.is_normal())
    {
        return;
    }    
    demo.demodulate(en_type);
}
static void engine_demo_start(void)
{
    if(!rfBoard.is_normal())
    {
        return;
    }
    engine.msg_dma_start(false);
    demo.start();
}
static void engine_demo_stop(void)
{
    if(!rfBoard.is_normal())
    {
        return;
    }
    demo.stop();
    engine.msg_dma_stop(false);    
}
static void engine_demo_audio_chan(audio_attach attach)
{
    demo.audio_attach_set(attach);
}
static void engine_msgSendFpgaLed(uint8_t u8_status)
{
    typedef struct
    {
        long   type;
        struct fpgaCtl_cmd  str_cmd;
    }fpgaMsgStr;

    fpgaMsgStr str_fpga;

    str_fpga.type = MSG_FPGA_LED;
    str_fpga.str_cmd.en_class = CMD_CLASS_USB;
    str_fpga.str_cmd.en_dir = CMD_DIR_SET;
    str_fpga.str_cmd.u32_data = u8_status;
    engine.msgSend((void *)&str_fpga, sizeof(struct fpgaCtl_cmd));
}
static void engine_msgSendFpgaFft(uint32_t u32_data)
{
    typedef struct
    {
        long   type;
        struct fpgaCtl_cmd  str_cmd;
    }fpgaMsgStr;

    fpgaMsgStr str_fpga;

    str_fpga.type = MSG_FPGA_FFT;
    str_fpga.str_cmd.en_class = CMD_CLASS_FFT;
    str_fpga.str_cmd.en_dir = CMD_DIR_SET;
    str_fpga.str_cmd.u32_data = u32_data;
    engine.msgSend((void *)&str_fpga, sizeof(struct fpgaCtl_cmd));
}
static void engine_send_separate_thread(void (*thread)(void))
{
    typedef struct
    {
        long   type;
        void (*handle)(void);
    }sep_thread_t;

    sep_thread_t sep_thread;

    sep_thread.type = MSG_SPEARATE_THREAD;
    sep_thread.handle = thread;
    engine.msgSend((void *)&sep_thread, sizeof(int));
}
static void engine_msgSendFpgaDds(uint32_t u32_data)
{
    typedef struct
    {
        long   type;
        struct fpgaCtl_cmd  str_cmd;
    }fpgaMsgStr;

    fpgaMsgStr str_fpga;

    str_fpga.type = MSG_FPGA_DDS;
    str_fpga.str_cmd.en_class = CMD_CLASS_DDS;
    str_fpga.str_cmd.en_dir = CMD_DIR_SET;
    str_fpga.str_cmd.u32_data = u32_data;
    engine.msgSend((void *)&str_fpga, sizeof(struct fpgaCtl_cmd));
}
static void engine_msgSendFpgaWindow(windowTypeEnum en_window)
{
    typedef struct
    {
        long   type;
        struct fpgaCtl_cmd  str_cmd;
    }fpgaMsgStr;

    fpgaMsgStr str_fpga;

    str_fpga.type = MSG_FPGA_WINDOW;
    str_fpga.str_cmd.en_class = CMD_CLASS_WINDOW;
    str_fpga.str_cmd.en_dir = CMD_DIR_SET;
    str_fpga.str_cmd.u32_data = en_window;
    engine.msgSend((void *)&str_fpga, sizeof(struct fpgaCtl_cmd));
}
static pthread_attr_t engine_rtThreadSet(uint8_t u8_prio)
{
    struct sched_param str_param;
    pthread_attr_t  attr;

    pthread_attr_init(&attr);
    str_param.sched_priority = u8_prio;
    pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
    pthread_attr_setschedparam(&attr, &str_param);
    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);


    return attr;
}
static void engine_msgSendRfIO(gpioEnum en_gpio, uint32_t u32_val)
{
    typedef struct __attribute__((__packed__))
    {
        long   type;
        gpioStr str_gpio;
    }rfIoStr;

    rfIoStr str_io;

    str_io.type = MSG_RF_IO;
    str_io.str_gpio.en_gpio = en_gpio;
    str_io.str_gpio.u32_data = u32_val;
    engine.msgSend((void *)&str_io, sizeof(gpioStr));
}
static void engine_msgSendRbUpdate(updateFileStr *pstr_update)
{
    typedef struct __attribute__((__packed__))
    {
        long   type;
        updateFileStr str_updateFil;
    }updateStr;

    updateStr str_update;
    str_update.str_updateFil = *pstr_update;

    str_update.type = MSG_RF_UPDATE;
    engine.msgSend((void *)&str_update,sizeof(updateFileStr));
}
static msgReturnEnum engine_msgSendBarometerGet(barometerStr *pstr_barometer)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    engine_wait_cb();
    en_return = cb.barometer(&pstr_barometer->f32_temp,
                        &pstr_barometer->f32_pressure,
                        &pstr_barometer->f32_elevation,
                        &pstr_barometer->cpu_temp);
    return en_return;
}
static msgReturnEnum engine_msgSendRfTempGet(float* adc_temp, float *rb_temp)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    engine_wait_rf();
    en_return = rfBoard.rfTemp(adc_temp, rb_temp);

    return en_return;
}
static void engine_rx_sweep_trigger(bool is_start);
static msgReturnEnum engine_msgSendRfBw(const rfBwStr *pstr_bw)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    if(pstr_bw->b_isRx == true)
    {
        fpga.ui_bw_set(pstr_bw->u32_freq);
        engine_rx_sweep_trigger(true);
    }

    return en_return;
}
static msgReturnEnum engine_msg_send_rf_sample_rate(const rfBwStr *sample_rate)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;
    typedef struct __attribute__((__packed__))
    {
        long   type;
        rfBwStr samp_rate;
    }samp_rate_t;

    samp_rate_t msg_samp_rate;
    msg_samp_rate.type = MSG_RF_SAMP_RATE;
    msg_samp_rate.samp_rate = *sample_rate;

    engine.msgSend((void *)&msg_samp_rate, sizeof(rfBwStr));
#if USE_SEM_SYNC
    sem_wait(&str_engineSem.rf_samp_rate);
#endif
    en_return = str_engineReturn.rf_samp_rate;

    return en_return;
}
static void engine_reset(void)
{
    pm.reset();
}
static bool engine_usb_data_get(uint32_t *pu32_buf)
{
    bool ret = fpga.usbDataRead(pu32_buf);

    return ret;
}
static msgReturnEnum engine_msgSendFpga_usb_irq_clear(void)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;
    typedef struct __attribute__((__packed__))
    {
        long   type;
    }usb_irq;

    usb_irq usb_irq_flag;
    usb_irq_flag.type = MSG_FPGA_USB_IRQ_CLEAR;

    engine.msgSend((void *)&usb_irq_flag, 0);
    sem_wait(&str_engineSem.usb30_irq);
    en_return = str_engineReturn.usb30_irq;

    return en_return;
}
static msgReturnEnum engine_msg_send_rf_xtal(uint16_t xtal)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    rfBoard.xtal(xtal);

    return en_return;
}
static msgReturnEnum engine_msgSend_update(char *buf)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    update.process(buf);

    return en_return;
}
static msgReturnEnum engine_msg_send_voltage(struct voltage *vol)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    engine_wait_pm();
    en_return = pm.voltage_get(vol);

    return en_return;
}
static msgReturnEnum engine_msg_send_buz(bool is_on)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;
    typedef struct __attribute__((__packed__))
    {
        long   type;
        bool   is_run;
    }sys_buz;

    sys_buz buz;
    buz.type = MSG_BUZ;
    buz.is_run = is_on;

    engine.msgSend((void *)&buz, sizeof(bool));

    return en_return;
}
static msgReturnEnum engine_msgFpga_ui_fir(uint16_t fir)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    fpga.ui_fir_set(fir);
    return en_return;
}
static msgReturnEnum engine_msgFpga_ui_fft_point(uint16_t point)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    fpga.ui_fft_point(point);
    return en_return;
}
static msgReturnEnum engine_msgFpga_ui_det_accumulate(uint16_t val)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    fpga.ui_det_accumulate();

    return en_return;
}
static msgReturnEnum engine_msgFpga_det_unit(bool is_linear)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    fpga.ui_det_unit(is_linear);
    return en_return;
}
static msgReturnEnum engine_msgFpga_det_type(detector_type type)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    fpga.ui_det_type(type);
    return en_return;
}
static msgReturnEnum engine_msgFpga_ui_win(windowTypeEnum win)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    fpga.ui_window(win);
    return en_return;
}
static msgReturnEnum engine_msgFpga_change_dds(uint32_t freq)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;
    typedef struct __attribute__((__packed__))
    {
        long   type;
        uint32_t val;
    }change_dds;

    change_dds dds;
    dds.type = MSG_RF_CHANGE_DDS;
    dds.val = freq;

    engine.msgSend((void *)&dds, sizeof(uint32_t));

    return en_return;
}
static msgReturnEnum engine_msgFpga_demodu_fir(uint16_t fir)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    // fpga.demodulate_fir(fir);
    return en_return;
}
static msgReturnEnum engine_msgFpga_demodu_chan(demo_chan chan)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    fpga.demodulate_channel(chan == DEMO_AGC ? DEMO_AGC : DEMO_THROUGH);
    return en_return;
}
static msgReturnEnum engine_msg_send_warn(int warn)
{
    msgReturnEnum en_return = STATE_SUCCEEDED;

    engine_wait_cb();
    cb.beep_warn_on(warn);

    return en_return;
}
engineValStr * engine_valGet(void)
{
    return &str_engineVal;
}
static bool engine_rx_fe_att(uint8_t val, bool is_p1)
{
    rfBoard.fe_att(val, true, is_p1);

    return true;
}
static bool engine_fe_amp(uint8_t val, bool is_p1)
{
    rfBoard.fe_amp(val, true, is_p1);

    return true;
}
static bool engine_tx_control(bool is_start)
{
    pm.hit_run(is_start);
    if(!rfBoard.is_normal())
    {
        return false;
    }

    str_engine.tx_str = is_start;

    if(is_start == true)
    {
        // fpga.set_tx_samp_rate(4000000);
        rfBoard.tx_thread_start();
        engine.rf_source(NULL);

        if(!usb3.is_running())
        {
            engine.rst_tx_samp_rate();
        }
    }
    else
    {
        file_play.stop();
        axidma.send_stop();
        rfBoard.tx_thread_stop();
    }
    return true;
}
static void engine_rbw_is_manual(bool set)
{
    fpga.rbw_is_manual(set);
}
static void engine_real_rbw(uint32_t *rbw, bool is_set)
{
    fpga.real_rbw(rbw, is_set);
}
static void engine_rbw_offset(float *offset)
{
    fpga.rbw_offset(offset);
}
static uint32_t engine_demodulation_bw(uint32_t bw)
{
    if(bw > 100000)
    {
        bw /= 0.88f;
    }
    uint32_t real_bw = fir.out_bw(bw);
    
    return real_bw;
}
static void engine_fir_bw_limit(void)
{
    fir.bw_limit(AUDIO_RATE);
}
static void engine_audio_volume(uint8_t volume)
{
    engine_wait_audio();
    audio.speaker_vol(volume);
}
static uint32_t engine_audio_bw(uint32_t bw)
{
    return fir.set_audio_bw(bw);
}
static void engine_rx_level_tone(float val)
{
    field.level_tone(val);
}
static void engine_audio_channel(uint8_t channel)
{
    demo.audio_attach_set(channel);
}
static void engine_audio_device(uint8_t dev)
{
    engine_wait_audio();
    audio.out_device(dev);
}
static void engine_audio_record_channel(bool is_hand)
{
    fpga.audio_record_chan(is_hand);
}
static uint8_t engine_rx_port_get(void)
{
    fe_sweep_mode_t mode = rfBoard.rx_port_get();


    return mode == P2_ONLY ? PORT_2 : PORT_1;
}
static uint8_t engine_tx_port_get(void)
{
    return rfBoard.tx_port_get();
}
static void engine_rx_sweep_trigger(bool is_start)
{
    if(!rfBoard.is_normal())
    {
        return;
    }    
    engine_wait_rf();
    if(is_start)
    {
        rfBoard.rx_thread_start();
    }
    else
    {
        rfBoard.rx_thread_stop();
    }
    
}
static void engine_interferometer_start(void)
{
    if(!rfBoard.is_normal())
    {
        return;
    }
    engine_wait_compontent(&str_engine.wait_interferometer);    
    interferometer.start();
    engine.msg_dma_start(false);
    engine_rx_sweep_trigger(true);
}
static void engine_interferometer_stop(void)
{
    if(!rfBoard.is_normal())
    {
        return;
    }
    engine_wait_compontent(&str_engine.wait_interferometer);    
    interferometer.stop();
    engine.msg_dma_stop(false);
    engine.msg_dma_stop(true);
    engine_rx_sweep_trigger(false);
}
static void engine_interferometer_ref_set(bool is_chan1)
{
    engine_wait_compontent(&str_engine.wait_interferometer);
    interferometer.ref_set(is_chan1);
}
static void engine_tx_sweep_ctl(fe_sweep_user_t *tx)
{
    if(!rfBoard.is_normal())
    {
        return;
    }     
    rfBoard.tx_sweep(tx);
}
#define LOOPBACK_TEST 0
static fft_buf_t * engine_rx_sweep_ctl(fe_sweep_user_t *rx)
{
    static fe_sweep_user_t his_rx = {0};
    static fft_buf_t his_buf = 
    {
        .point = 1024,
        .span = 1000000,
    };
    if(!rfBoard.is_normal())
    {
        goto quick_exit;
    }
    engine_wait_compontent(&str_engine.wait_interferometer);

    // fpga.adc_rx_rst();
    if(memcmp(&his_rx, rx, sizeof(fe_sweep_user_t)) != 0)
    {        
        his_rx = *rx;
        engine_wait_rf();
        his_buf = *rfBoard.rx_sweep(rx);
#if LOOPBACK_TEST
        usleep(50000);
        uint64_t center = rx->range.start + (rx->range.stop - rx->range.start) / 2;
        engine.adc_shift(true);        
        fe_sweep_user_t             tx_sweep = {0};
        tx_sweep.p1.is_auto_gain = true;
        tx_sweep.mode = rx->mode == P1_ONLY ? P2_ONLY : P1_ONLY;
        tx_sweep.range.start = center;
        cal.set_tx_offset(0);
        

        tx_sweep.p1.gain = 120;
        tx_sweep.p2 = tx_sweep.p1;
        engine.tx_sweep_ctl(&tx_sweep);

        rf_source_val off = 
        {
            .type = MODU_OFF,
        };

        engine.rf_source(&off);
        engine.tx_control(true);
#endif            
    }

quick_exit:
    return &his_buf;
}
static void engine_interferometer_avg_cnt(uint16_t cnt)
{
    engine_wait_compontent(&str_engine.wait_interferometer);
    interferometer.avg_cnt(cnt);
}
static void engine_interferometer_trigger_lev(float lev)
{
    engine_wait_compontent(&str_engine.wait_interferometer);
    interferometer.trigger_lev(lev);
}
static void engine_interferometer_mode_set(bool is_single)
{
    engine_wait_compontent(&str_engine.wait_interferometer);
    interferometer.mode_set(is_single);
}
static void engine_interferometer_fft_grep(uint16_t grep_point, uint8_t *buf)
{
    engine_wait_compontent(&str_engine.wait_interferometer);
    interferometer.fft_grep(grep_point, buf);
}
static void engine_interferometer_rbw_mode(bool manual)
{
    engine_wait_compontent(&str_engine.wait_interferometer);
    interferometer.rbw_mode(manual);
}
static uint32_t engine_interferometer_rbw_value(uint32_t val)
{
    engine_wait_compontent(&str_engine.wait_interferometer);
    val = interferometer.rbw_value(val);

    return val;
}
static void engine_interferometer_sweep_trigger(int_trigger_t *trigger)
{
    if(!rfBoard.is_normal())
    {
        return;
    }
    engine_wait_compontent(&str_engine.wait_interferometer);
    interferometer.sweep_trigger(trigger);
}
static void engine_kb_light(uint8_t percent)
{
    engine_wait_cb();
    cb.key_light(percent);
}
static bool engine_thread_cancel(pthread_t th)
{
    void *res = NULL;
    bool ret = true;

    if(pthread_cancel(th) != 0)
    {
        ERR("can not stop thread\n");
        ret = false;
        goto quick_exit;
    }
    
    if(pthread_join(th, &res))
    {
        perror("can not join thread!");
        ret = false;
    }
quick_exit:
    return ret;
}
static float engine_rx_field(void)
{
    return demo.field_get();
}
static void engine_field_det_type(detector_type type)
{
    field.det_type(type);
}
static void engine_rx_squelch(const squelch *sql)
{
    demo.rx_squelch(sql);
}
static void engine_demo_cw_freq(float freq)
{
    demo.cw_freq(freq);
}
static void engine_demo_nc(bool is_on)
{
    demo.nc(is_on);
}
static void engine_demo_sound_mute(bool is_on)
{
    demo.mute(is_on);
}
static void engine_audio_sql(bool is_on)
{
    demo.audio_sql(is_on);
}
static void engine_demo_audio_hpf(bool is_on)
{
    fir.audio_hpf(is_on);
}
static uint8_t engine_fft_trigger_cnt(void)
{
    return fpga.fft_trigger_cnt();
}
static void engine_demo_agc(uint8_t agc_level)
{
    demo.demodu_agc(agc_level);
}
static void engine_waterfall_switch(bool is_on)
{
    fpga.waterfall_switch(is_on);
}
static void engine_lcd_light(uint8_t percent)
{
    fpga.lcd_light(percent);
}
static void engine_force_poweroff(void)
{
    while(1)
    {
        system("echo 1 > /proc/sys/kernel/sysrq");
        system("echo s > /proc/sysrq-trigger");
        system("echo u > /proc/sysrq-trigger");
        system("echo o > /proc/sysrq-trigger");
        sleep(2);
        printf("do shut down again!\n");
        if(reboot(LINUX_REBOOT_CMD_POWER_OFF))
        {
            perror("power off failed:");
        }
        printf("poweroff command!\n");
        sleep(2);
        pm.poweroff();
    }
}
static void engine_power_off(void)
{
    log_close();
    engine.demo_stop();
    engine.msg_dma_stop(true);
    engine.rx_sweep_trigger(false);    
    pm.pw_dect(false);
    pm.iic_lock(true);
    engine_free();
    sync();
    engine_force_poweroff();
}
static void engine_interferometer_stream_data(ret_data *data)
{
    interferometer.stream_data(data);
}
static void engine_usb_data_write(uint32_t *buf, uint32_t size)
{
    fpga.usb30_write(buf, size);
}
static bool engine_is_charging(void)
{
    engine_wait_pm();
    return pm.is_charging();
}
static mpu_val engine_accel_get(void)
{
    return cb.accel_get();
}
static mpu_val engine_angle_get(void)
{
    return cb.angle_get();
}
static mpu_val engine_result_get(void)
{
    struct timeval last;
    struct timeval now;

    gettimeofday(&last, NULL);
    pm.iic_lock(true);
    mpu_val acc = cb.accel_get();
    mpu_val ang = cb.angle_get();
    mpu_val mag = cb.mag_get();
    pm.iic_lock(false);

    gettimeofday(&now, NULL);
    unsigned long elapse = (1000000 * (now.tv_sec - last.tv_sec) + now.tv_usec - last.tv_usec);

    // printf("read mpu9250 cost : %lu\n", elapse);

    gettimeofday(&last, NULL);
    // pose.filter(acc.x, acc.y, acc.z,
    //             ang.x, ang.y, ang.z,
    //             mag.x, mag.y, mag.z);
    pose.filter_6axis(acc.x, acc.y, acc.z,
                ang.x, ang.y, ang.z);

    // printf("accel x = %f, y = %f, z = %f,angle x = %f, y = %f, z = %f\n", 
    // acc.x, acc.y, acc.z,
    // ang.x, ang.y, ang.z
    // );                
    gettimeofday(&now, NULL);

    elapse = (1000000 * (now.tv_sec - last.tv_sec) + now.tv_usec - last.tv_usec);

    // printf("filter cost : %lu\n", elapse);

    mpu_val ret;

    gettimeofday(&last, NULL);
    pose.result(&ret.x, &ret.y, &ret.z);
    gettimeofday(&now, NULL);

    elapse = (1000000 * (now.tv_sec - last.tv_sec) + now.tv_usec - last.tv_usec);

    // printf("result cost : %lu\n", elapse);

    return ret;                
}
static uint8_t engine_user_key(void)
{
    return cb.is_key_dash_on() | cb.is_key_ptt_on() << 1;
}
static void engine_record_op(uint8_t op)
{
    switch(op)
    {
        case 0:
        {
            audio.record_op(true, CLEAR);
            audio.record_op(false, CLEAR);
        }break;
        case 1:
        {
            audio.record_op(true, START);
        }break;
        case 2:
        {
            audio.record_op(true, PLAY);
        }break;
        case 3:
        {
            audio.record_op(false, START);
        }break;
        case 4:
        {
            audio.record_op(false, PLAY);
        }break;  
        case 5:
        {
            audio.record_op(false, STOP);
        }break;      
    }
}
static void engine_reset_tx_samp_rate(void)
{
    fpga.set_tx_samp_rate(str_engine.tx_samp_rate);
    fpga.refresh_tx_data();
    file_play.start();
}
static int8_t engine_tx_send_process(void) {
    return file_play.tx_progress();
}
static bool engine_tx_load_finished(void) {
    return file_play.is_load_finished();
}
static uint32_t engine_rf_source(rf_source_val *val)
{
    static rf_source_val tmp =
    {
        .type = MODU_OFF
    };

    if(val)
    {
        if ((unsigned)val->type > MODU_IQ) return 0;
        tmp = *val;
    }
    uint32_t real_deviation = 0;

    if((tmp.type == MODU_OFF) || ((tmp.type != MODU_IQ) && (tmp.freq == 0)))
    {
        adc_tx_source_t source = TX_DC;
        if(usb3.is_running())
        {
            source = TX_EXT_IQ_PC;
            INFO("set source of tx is PC!\n");
        }
        fpga.adc_tx_source_select(source);
    }
    else
    {
        fpga.adc_tx_source_select(TX_DMA);
        uint32_t rx_bw;

        fpga.rx_bw_get(&rx_bw);
        if(tmp.freq <= 100UL)
        {
            str_engine.tx_samp_rate = 4UL * MHZ;
        }
        else
        {
            str_engine.tx_samp_rate = rx_bw;
        }

        switch(tmp.type)
        {
            case MODU_AM:
            {
                fpga.tx_am(tmp.freq, tmp.deviation, str_engine.tx_str, str_engine.tx_samp_rate);
            }break;
            case MODU_FM:
            {
                real_deviation = fpga.tx_fm(tmp.freq, tmp.deviation, str_engine.tx_str, str_engine.tx_samp_rate);
            }break;
            case MODU_PM:
            {
                real_deviation = fpga.tx_pm(tmp.freq, tmp.deviation, str_engine.tx_str, str_engine.tx_samp_rate);
            }break;
            case MODU_IQ: {
                str_engine.tx_samp_rate = file_play.send_rate();
                fpga.tx_iq(str_engine.tx_str);
            }break;
            default:break;
        }
    }

    if (tmp.type != MODU_IQ) {
        file_play.clear_flag();
        fpga.tx_source_iq_interpolator(false);
    }

    // printf("return real deviation = %u\n", real_deviation);
    return real_deviation;
}
static bool engine_sdcard_det(void)
{
    return config.have_sdcard();
}
static uint32_t engine_spec_sweep_time(void)
{
    return fpga.sweep_time();
}
static void engine_adc_shift(bool is_on)
{
    fpga.adc_shift_en(is_on);
}
static void engine_rx_cur_gain(real_gain_tb *gain)
{
    rfBoard.cur_gain(gain);
}
static void enigne_cb_examp(bool is_on)
{
    cb.audio_amp_ctl(is_on);
}
static bool engine_board_version(void)
{
    return pm.is_new_board();
}
static void engine_demo_dds_offset(int32_t offset)
{
    // INT32_MAX suspends audio while the marker is outside the valid range.
    if(offset == INT32_MAX){
        demo.demodu_skip(true);
    }else{
        demo.demodu_skip(false);
        fpga.demo_dds_offset(offset);
    }
}
static void eninge_speaker_mute(bool mute)
{
    cb.speaker_mute_set(mute);
}
static void engine_rb_xtal_adj(int16_t offset)
{
    rfBoard.xtal_adj(offset);
}
static const ctcss_list_t engine_ctcss_ret(cs_type_t type)
{
    return type == CS_CTC ?
    *ctcss.result() : *dcs.result();
}
static void engine_ctcss_type(const cs_control_t *ctl)
{
    demo.ctcss_sql(ctl);
}
static void engine_ctcss_analyze(const cs_analyze_t *analyze)
{
    demo.ctcss_analyze(analyze);
}
static bool engine_demodu_spk_stat(void)
{
    return demo.is_speaker_on();
}
static void engine_update_version(char* buf)
{
    update.update_version(buf);
}

static void engine_tx_mode_status(bool inout) {
    if (inout) {
        str_engine.tx_alloc_level = TX_ALLOC_ANALOG;
    } else {
        str_engine.tx_alloc_level = TX_ALLOC_FREE;
    }
    file_play.send_buffer_prepare(false);
    axidma.tx_mem(str_engine.tx_alloc_level);
}
static void engine_memory_compact(void) {
    // system("echo 3 > /proc/sys/vm/drop_caches");
    system("echo 1 > /proc/sys/vm/compact_memory");
}
static uint8_t engine_tx_file_open(file_load* load_par) {
    if (str_engine.tx_alloc_level != TX_ALLOC_FILE) {
        // we need to unmap first
        axidma.tx_mem(TX_ALLOC_FREE);
        
        engine_memory_compact();
        str_engine.tx_alloc_level = TX_ALLOC_FILE;
        if (axidma.tx_mem(str_engine.tx_alloc_level)) {
            file_play.send_buffer_prepare(true);
        } else {
            str_engine.tx_alloc_level = TX_ALLOC_ANALOG;
            // keep memory is not empty
            axidma.tx_mem(str_engine.tx_alloc_level);
            return 5;
        }
    }

    uint8_t stat = file_play.open(load_par, 
    axidma.send_buf(),
    fpga.reset_tx_bytes);

    if (stat == 0) {
        fpga.tx_source_iq_interpolator(file_play.use_interpolator());
        str_engine.tx_samp_rate = file_play.send_rate();
        file_play.separate_handle();
    }

    return stat;
}

static int8_t engine_tx_file_load_process(void) {
    return file_play.progress();
}

static void engine_tx_file_data_reverse(bool reverse) {
    fpga.tx_source_send_reverse(reverse);
}

static void engine_wave_file_play(const audio_file_info* info) {
    audio.wave_file_play(info);
}

static void engine_wave_file_offset(float offset) {
    audio.wave_file_offset(offset);
}

static float engine_wave_file_process(void) {
    return audio.wave_file_process();
}

void engine_strInit(void)
{
    engine.dataInit = engine_dataInit;
    engine.dealWithMsg = engine_dealWithMsg;
    engine.msgSend = engine_msgSend;
    engine.stop = engine_stop;
    engine.thread_started = engine_thread_started;
    engine.is_engine_started = engine_is_engine_started;

    engine.msgGetBarometer = engine_msgSendBarometerGet;
    engine.msgGetRfTemp = engine_msgSendRfTempGet;
    engine.msgSendRfBw = engine_msgSendRfBw;
    engine.msgSend_rf_sample_rate = engine_msg_send_rf_sample_rate;
    engine.msgSend_rf_xtal = engine_msg_send_rf_xtal;

    engine.usb_data_get = engine_usb_data_get;
    engine.msgFpga_usb_irq_clear = engine_msgSendFpga_usb_irq_clear;
    engine.msgFpga_ui_fir = engine_msgFpga_ui_fir;
    engine.msgFpga_ui_fft_point = engine_msgFpga_ui_fft_point;
    engine.msgFpga_ui_det_accumulate = engine_msgFpga_ui_det_accumulate;
    engine.msgFpga_ui_det_unit = engine_msgFpga_det_unit;
    engine.msgFpga_ui_det_type = engine_msgFpga_det_type;
    engine.msgFpga_ui_win = engine_msgFpga_ui_win;

    engine.msg_dma_start = engine_msg_dma_start;
    engine.msg_dma_stop = engine_msg_dma_stop;
    engine.rtThreadSet = engine_rtThreadSet;
    engine.timer_start = engine_timer_start;
    engine.timer_stop = engine_timer_stop;
    engine.demo_type = engine_demo_type;
    engine.msgFpgaLed = engine_msgSendFpgaLed;
    engine.msgFpgaFft = engine_msgSendFpgaFft;
    engine.engineValGet = engine_valGet;
    engine.msgFpgaDds = engine_msgSendFpgaDds;
    engine.msgFpgaWindow = engine_msgSendFpgaWindow;
    engine.msgRfIo = engine_msgSendRfIO;
    engine.msgRbUpdate = engine_msgSendRbUpdate;
    engine.startInputScan = engine_startInputScan;
    engine.controlMsg_idGet = engine_controlMsg_idGet;
    engine.msg_send_update = engine_msgSend_update;
    engine.msg_send_voltage = engine_msg_send_voltage;
    engine.msg_send_buz = engine_msg_send_buz;
    engine.msg_send_warn = engine_msg_send_warn;
    engine.msgFpga_change_dds = engine_msgFpga_change_dds;
    engine.msgFpga_demodu_fir = engine_msgFpga_demodu_fir;
    engine.msgFpga_demodu_chan = engine_msgFpga_demodu_chan;

    engine.fe_amp = engine_fe_amp;
    engine.fe_att = engine_rx_fe_att;
    engine.tx_control = engine_tx_control;
    engine.rbw_is_manual = engine_rbw_is_manual;
    engine.real_rbw = engine_real_rbw;
    engine.rbw_offset = engine_rbw_offset;
    engine.demodulation_bw = engine_demodulation_bw;
    engine.audio_volume = engine_audio_volume;
    engine.audio_bw = engine_audio_bw;
    engine.rx_level_tone = engine_rx_level_tone;
    engine.audio_device = engine_audio_device;
    engine.audio_record_channel = engine_audio_record_channel;
    engine.rx_port_get = engine_rx_port_get;
    engine.tx_port_get = engine_tx_port_get;
    engine.interferometer_start = engine_interferometer_start;
    engine.interferometer_stop = engine_interferometer_stop;
    engine.interferometer_ref_set = engine_interferometer_ref_set;
    engine.interferometer_avg_cnt = engine_interferometer_avg_cnt;
    engine.interferometer_trigger_lev = engine_interferometer_trigger_lev;
    engine.interferometer_mode_set = engine_interferometer_mode_set;
    engine.interferometer_fft_grep = engine_interferometer_fft_grep;
    engine.interferometer_rbw_mode = engine_interferometer_rbw_mode;
    engine.interferometer_rbw_value = engine_interferometer_rbw_value;
    engine.interferometer_sweep_trigger = engine_interferometer_sweep_trigger;
    engine.interferometer_stream_data = engine_interferometer_stream_data;
    engine.kb_light = engine_kb_light;
    engine.rx_sweep_trigger = engine_rx_sweep_trigger;
    engine.rx_field = engine_rx_field;
    engine.field_det_type = engine_field_det_type;
    engine.rx_squelch = engine_rx_squelch;
    engine.demo_cw_freq = engine_demo_cw_freq;
    engine.demo_nc = engine_demo_nc;
    engine.sound_mute = engine_demo_sound_mute;
    engine.demo_agc = engine_demo_agc;
    engine.demo_audio_sql = engine_audio_sql;
    engine.demo_audio_hpf = engine_demo_audio_hpf;
    engine.lcd_light = engine_lcd_light;
    engine.power_off = engine_power_off;

    engine.rx_sweep_ctl = engine_rx_sweep_ctl;
    engine.tx_sweep_ctl = engine_tx_sweep_ctl;

    engine.thread_cancel = engine_thread_cancel;
    engine.demo_type = engine_demo_type;
    engine.demo_start = engine_demo_start;
    engine.demo_stop = engine_demo_stop;
    engine.demo_audio_chan = engine_demo_audio_chan;

    engine.fft_trigger_cnt = engine_fft_trigger_cnt;
    engine.usb_data_write = engine_usb_data_write;
    engine.is_charging = engine_is_charging;
    engine.waterfall_switch = engine_waterfall_switch;
    engine.separate_thread = engine_send_separate_thread;
    engine.accel_get = engine_accel_get;
    engine.angle_get = engine_angle_get;
    engine.result_get = engine_result_get;
    engine.user_key = engine_user_key;
    engine.record_op = engine_record_op;
    engine.sdcard_det = engine_sdcard_det;
    engine.adc_shift = engine_adc_shift;
    engine.reset = engine_reset;
    engine.ctcss_ret = engine_ctcss_ret;
    engine.ctcss_type = engine_ctcss_type;

    engine.rf_source = engine_rf_source;
    engine.spec_sweep_time = engine_spec_sweep_time;
    engine.rx_cur_gain = engine_rx_cur_gain;
    engine.cb_examp = enigne_cb_examp;
    engine.rst_tx_samp_rate =engine_reset_tx_samp_rate;
    engine.board_version = engine_board_version;
    engine.demo_dds_offset = engine_demo_dds_offset;
    engine.speaker_mute = eninge_speaker_mute;
    engine.rb_xtal_adj = engine_rb_xtal_adj;
    engine.ctcss_analyze = engine_ctcss_analyze;
    engine.demodu_spk_stat = engine_demodu_spk_stat;
    engine.fir_bw_limit = engine_fir_bw_limit;
    engine.update_version = engine_update_version;
    engine.tx_mode_status = engine_tx_mode_status;
    engine.tx_file_open = engine_tx_file_open;
    engine.tx_file_load_process = engine_tx_file_load_process;
    engine.tx_send_process = engine_tx_send_process;
    engine.tx_load_finished = engine_tx_load_finished;
    engine.tx_file_data_reverse = engine_tx_file_data_reverse;
    engine.wave_file_play = engine_wave_file_play;
    engine.wave_file_offset = engine_wave_file_offset;
    engine.wave_file_process = engine_wave_file_process;
}

