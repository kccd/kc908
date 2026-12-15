#include <pthread.h>
#include <stdio.h>
#include <semaphore.h>
#include <math.h>
#include <unistd.h>
#include <sys/time.h>

#include "zeroSpan.h"
#include "timeFifo.h"
#include "../deviceDriver/axiDma.h"
#include "../deviceDriver/fpgaCtl.h"
#include "../engine/engine.h"
#include "../demo/fir.h"
#include "../cal/cal.h"
#include "../eth/eth.h"
#include "../debug.h"
#include "../sysCfg.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

struct zerospan_api zerospan;

#define IQ_PAIR_COUNT           (2000)
#define MAX_ONE_PACKAGE_LEN     (IQ_PAIR_COUNT * 8)
#define DISPLAY_BUF_LEN         (MAX_ONE_PACKAGE_LEN * 11)
#define TIME_DEBUG              (0)
#define ONE_POINT_SIZE          (sizeof(int32_t) * 2)

#define ZERO_FIR_MINIMUM        (100)

#define FILE_DATA_DEBUG         (0)

#if FILE_DATA_DEBUG
#define ZERO_SPAN_NAME          "/home/root/zero_span"
FILE                            *fp_zero;
float                           zero_buf[IQ_PAIR_COUNT * 2];
pthread_mutex_t                 zero_mtx;
#endif
static struct
{
    fifo_obj *fifo;
    bool is_data_running;
    bool is_handle_running;
    pthread_t   t_data;
    pthread_t   t_handle;
    // sem_t       handle_trigger;
    uint32_t    package_size;
    bool is_level_trigger;
    float    trigger_lev;
    int32_t  shift;
    int32_t  iqbuf[SPEC_ZERO_SPAN_P * 2];
    float    iqf[IQ_PAIR_COUNT * 2];
    float    disbuf[SPEC_ZERO_SPAN_P];
    int32_t  triggerBuf[IQ_PAIR_COUNT * 2];
    uint32_t sweep_time;
    bool     is_clear;
}val;
static void zerospan_set_sweep_time(float time);
static bool zerospan_init(void)
{
    timefifo_api_init();

    val.fifo = timefifo.create(DISPLAY_BUF_LEN);

    // sem_init(&val.handle_trigger, 0, 0);

    val.package_size = MAX_ONE_PACKAGE_LEN;

    val.sweep_time = 2;

#if FILE_DATA_DEBUG
    pthread_mutexattr_t attr = mutex_robust();
    pthread_mutex_init(&zero_mtx, &attr);
#endif    
}
static void *t_zerospan_data(void *par)
{
    dmaData         str_dma;
    int32_t         *iqbuf;   
    
#if TIME_DEBUG
    struct timeval start;
    struct timeval end;
    gettimeofday(&start, NULL);
    unsigned long timer = 0;
    unsigned long total = 0;
    uint16_t cnt = 0;
#endif    
    while(1)
    {
#if TIME_DEBUG        
        gettimeofday(&start, NULL);
#endif        
#if __SIZEOF_POINTER__ == 4         
        if(sem_wait(axidma.once(false)) != 0)
        {
            ERR("demo sem wait error!\n");
        }
#endif 
#if TIME_DEBUG
        gettimeofday(&end, NULL);
        timer = (1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec);

        total += timer;
        if(++cnt >= 5)
        {
            cnt = 0;
            total /= 5;
            DEBUG("zt %lu\n", total);

            total = 0;
        }

        
#endif
        str_dma = axidma.buf_get(false);
        if(str_dma.pbuf == NULL)
        {
            continue;
        }
        if(val.is_clear)
        {
            val.is_clear = false;
            timefifo.clear(val.fifo);
            axidma.data_control(false, false);
            usleep(1000);
            axidma.data_control(false, true);
            continue;
        }               
        //get data from dma
        iqbuf = (int32_t *)str_dma.pbuf;
#if FILE_DATA_DEBUG
        mutex_get(&zero_mtx);
        if(fp_zero)
        {
            fir.int2_float(iqbuf, zero_buf, IQ_PAIR_COUNT * 2);
            for(int i = 0; i < IQ_PAIR_COUNT; i++)
            {
                zero_buf[i] = 10 * log10f(zero_buf[2 * i] * zero_buf[2 * i] + 
                zero_buf[2 * i + 1] * zero_buf[2 * i + 1]);
            }
            fwrite(zero_buf,4,IQ_PAIR_COUNT, fp_zero);
        }
        pthread_mutex_unlock(&zero_mtx);
#endif         
        //save data to fifo
        timefifo.write(val.fifo, iqbuf, val.package_size);
        //start handle
        // sem_post(&val.handle_trigger);
    }
    val.is_data_running = false;

    return (void *)0;
}
static uint32_t zerospan_str_get(void)
{
    uint32_t num = timefifo.contents_num(val.fifo);
    if(num)
    {
        if(!val.is_level_trigger)
        {
            num -= sizeof(val.iqbuf);
        }
        else
        {
            num -= MAX_ONE_PACKAGE_LEN;
        }
    }

    return num;
}
static void zerospan_iq2dBm(void)
{
    for(int i = 0; i < SPEC_ZERO_SPAN_P; i++)
    {
        val.disbuf[i] = 10 * log10f(val.iqf[2 * i] * val.iqf[2 * i] + 
        val.iqf[2 * i + 1] * val.iqf[2 * i + 1]);
    }
}
static void zerospan_cal(void)
{
    for(int i = 0; i < SPEC_ZERO_SPAN_P; i++)
    {
        cal.rx_demo_channel(val.disbuf + i);
    }
}
static void zerospan_trigger_iq2dBm(void)
{
    for(int i = 0; i < IQ_PAIR_COUNT; i++)
    {
        val.iqf[i] = 10 * log10f(val.iqf[2 * i] * val.iqf[2 * i] + 
        val.iqf[2 * i + 1] * val.iqf[2 * i + 1]);
    }
}
static void zerospan_trigger_cal(void)
{
    for(int i = 0; i < IQ_PAIR_COUNT; i++)
    {
        cal.rx_demo_channel(val.iqf + i);
    }
}
static void *t_zerospan_handle(void *par)
{
    int32_t offset = 0;
    int32_t index = 0;
    shm_flag flag = 
    {
        .is_flag = true,
        .is_block = false,
    };
#if TIME_DEBUG
    struct timeval start;
    struct timeval end;
    gettimeofday(&start, NULL);
    unsigned long timer = 0;
    unsigned long total = 0;
    uint16_t cnt = 0;
#endif    
    while(1)
    {
        // sem_wait(&val.handle_trigger);
        //handle
#if TIME_DEBUG        
        gettimeofday(&start, NULL);
#endif        
        offset = zerospan_str_get();

        bool is_trigger_p = false;
        bool send_buf = false;
        if(val.is_level_trigger)
        {
            if(timefifo.read(val.fifo, val.triggerBuf, sizeof(val.triggerBuf), offset, &index))
            {
                fir.int2_float(val.triggerBuf, val.iqf, sizeof(val.triggerBuf) / sizeof(val.triggerBuf[0]));
                zerospan_trigger_iq2dBm();
                zerospan_trigger_cal();

                float minimum = val.iqf[0];
                for(int i = 0; i < IQ_PAIR_COUNT; i++)
                {
                    if((i) && (val.iqf[i] > val.trigger_lev) && (val.iqf[i - 1] < val.trigger_lev))
                    {
                        is_trigger_p = true;
                    }

                    if(is_trigger_p)
                    {
                        index = index + (i - SPEC_ZERO_SPAN_P / 2)* ONE_POINT_SIZE;
                        timefifo.read_idx(val.fifo, val.iqbuf, sizeof(val.iqbuf), index);
                        send_buf = true;
                        break;
                    }

                    if(minimum > val.iqf[i])
                    {
                        minimum = val.iqf[i];
                    }
                }
                if(minimum > val.trigger_lev)
                {
                    if(timefifo.read(val.fifo, val.iqbuf, sizeof(val.iqbuf), offset, &index))
                    {
                        send_buf = true;
                    }
                }
            }
        }
        else
        {
            if(timefifo.read(val.fifo, val.iqbuf, sizeof(val.iqbuf), offset, &index))
            {
                send_buf = true;
            }
        }

        if(send_buf)
        {
            fir.int2_float(val.iqbuf, val.iqf, sizeof(val.iqbuf) / sizeof(val.iqbuf[0]));

            zerospan_iq2dBm();
            zerospan_cal();

            sweep_freq_t freq = rfBoard.current_freq(true);

            flag.data = freq;

            eth.shm_send_fast(val.disbuf, sizeof(val.disbuf), &flag);            
        }

#if TIME_DEBUG
        gettimeofday(&end, NULL);
        timer = (1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec);

        total += timer;
        if(++cnt >= 30)
        {
            cnt = 0;
            total /= 30;
            DEBUG("h %lu\n", total);

            total = 0;
        }
#endif
        usleep(40000);
    }
    val.is_handle_running = false;

    return (void *)0;
}
static bool zerospan_start(void)
{
    bool ret = true;
    if(!val.is_data_running)
    {
        val.is_data_running = true;
        // fpga.demo_fir_set(100);
        zerospan_set_sweep_time(val.sweep_time);
        axidma.period_set(false, MAX_ONE_PACKAGE_LEN / 4);
        fpga.demodulate_channel(DEMO_THROUGH); 

        pthread_attr_t  attr;

        attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO - 3);       
        if(pthread_create(&val.t_data, &attr, t_zerospan_data, NULL))
        {
            perror("can't create zero span thread for getting data:");
            ret = false;
        }
        engine.msg_dma_start(false);
    }
    if(!val.is_handle_running)
    {
        val.is_handle_running = true;
        pthread_attr_t  attr;

        attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO - 4);         
        if(pthread_create(&val.t_handle, &attr, t_zerospan_handle, NULL))
        {
            perror("can't create zero span thread for handling data:");
            ret = false;
        }
    }

    return ret;
}
static uint32_t zerospan_get_sweep_time(void)
{
    zerospan_set_sweep_time(val.sweep_time);
    
    uint16_t fir = fpga.change_fir_get();
    uint32_t bw = 0;
    fpga.rx_bw_get(&bw);

    uint32_t time = (uint64_t)fir * SPEC_ZERO_SPAN_P * 1000 / bw;

    INFO("return fir: %d, bw : %u, time: %u\n",
    fir, bw, time);

    return time;
}
static bool zerospan_stop(void)
{
    bool ret = true;
    if(val.is_data_running)
    {
        engine.msg_dma_stop(false);
        if(!pthread_cancel(val.t_data))
        {
            pthread_join(val.t_data, NULL);
        }

        val.is_data_running = false;
    }
    if(val.is_handle_running)
    {
        if(!pthread_cancel(val.t_handle))
        {
            pthread_join(val.t_handle, NULL);
        }

        val.is_handle_running = false;
    }  

#if FILE_DATA_DEBUG
    mutex_get(&zero_mtx);
    if(fp_zero)
    {
        fclose(fp_zero);
        fp_zero = NULL;
    }
    pthread_mutex_unlock(&zero_mtx);
#endif   

    return ret;
}
static void zerospan_set_sweep_time(float time)
{
    uint32_t bw = 0;
    fpga.rx_bw_get(&bw);

    val.sweep_time = time;

    INFO("set sweep time: %f\n", time);

    uint16_t fir = time * bw / (SPEC_ZERO_SPAN_P * 1000);

    if(fir < ZERO_FIR_MINIMUM)
    {
        fir = ZERO_FIR_MINIMUM;
    }
    else if(fir > FIR_MAXIMUM)
    {
        fir = FIR_MAXIMUM;
    }
    if(fir % 2)
    {
        fir = fir + 1;
    }

    fpga.demo_fir_set(fir);

    val.is_clear = true;
#if FILE_DATA_DEBUG
    mutex_get(&zero_mtx);
    if(fp_zero)
    {
        fclose(fp_zero);
        fp_zero = NULL;
    }
    fp_zero = fopen(ZERO_SPAN_NAME, "w");
    ASSERT(fp_zero);
    pthread_mutex_unlock(&zero_mtx);
#endif    
}
void zero_span_set_trig_lev(const trig_t * trig)
{
    val.trigger_lev = trig->lev;
    val.is_level_trigger = trig->is_trig;
}
void zerospan_str_init(void)
{
    zerospan.init = zerospan_init;
    zerospan.start = zerospan_start;
    zerospan.stop = zerospan_stop;
    zerospan.get_sweep_time = zerospan_get_sweep_time;
    zerospan.set_sweep_time = zerospan_set_sweep_time;
    zerospan.set_trig_lev = zero_span_set_trig_lev;
}
