#include <stdlib.h>
#include <assert.h>
#include <pthread.h>
#include <string.h>
#include <sys/time.h>
#include <math.h>
#include <signal.h>
#include <unistd.h>
#include <liquid/liquid.h>
#include "./interferometer.h"
#include "../deviceDriver/fpgaCtl.h"
#include "../deviceDriver/axiDma.h"
#include "../debug.h"
#include "../eth/eth.h"
#include "../demo/fir.h"
#include "../cal/cal.h"
#include "../ds/rb.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

#define DEFAULT_PKG_LEN     (2048UL)
#define IQ_BUF_LEN          (DEFAULT_PKG_LEN * 2)
#define FFT_LEN             (DEFAULT_PKG_LEN)
#define DEFAULT_PKG_FRAME   (4)
#define FRAME_TRIGGER_LEV_MAXIMUM	(0x7fffffff)
#define DEFAULT_TRIGGER_LEV (2)
#define RING_BUFFER_CNT     (3000)
#define IQ_TYPE             int32_t

#define INT_2_FLOAT(val)         ((float) (val / (1.0 * 0x80000000)))

struct interferometer_api interferometer;

typedef struct
{
    fftplan q;
    float complex *in;
    float complex *out;
    float *result;
    float *send;
}sweep_fft_t;
static struct
{
    int32_t     *chan1_iq_pair;
    int32_t     *chan2_iq_pair;
    pthread_t   t_handle;
    pthread_t   t_receive;
    bool        is_ref_chan1;
    bool        is_running;
    ret_data    single_data;
    struct ring_buffer  *single_p1_rb;
    struct ring_buffer  *single_p2_rb;
    uint16_t    rb_save_size;
    uint16_t    frame_point;
    uint16_t    avg_cnt;
    uint16_t    read_cnt;
    uint64_t    p1_iq_sum;
    uint64_t    p2_iq_sum;
    int64_t     c_i;
    int64_t     c_q;
    float       trigger_lev;
    bool        is_single_mode;
    float       *iq_data_tmp;
    sweep_fft_t fft_p1;
    sweep_fft_t fft_p2;
    float       win_alpha;
    uint16_t    fft_grep_point;
    pthread_mutex_t     mutex_data;
    sem_t       data_trigger;
    bool        handle_break;
    rbw_t       rbw;
    float       gas_win[FFT_LEN];
    float       compensate[FFT_LEN];
    fft_buf_t    buf_set;
    uint16_t    fft_start_index;
    int_trigger_t fft_tg;
    float        fir_offset;
}interferometer_val;

static void interferometer_val_clear(void)
{
    interferometer_val.read_cnt = 0;
    interferometer_val.p1_iq_sum = 0;
    interferometer_val.p2_iq_sum = 0;
    interferometer_val.c_i = 0;
    interferometer_val.c_q = 0;    
}
static void interferometer_ref_set(bool is_chan1)
{
    interferometer_val.is_ref_chan1 = is_chan1;
}
static void interferometer_trigger_lev(float lev)
{
    interferometer_val.trigger_lev = lev;
}
static void interferometer_avg_cnt(uint16_t cnt)
{
    interferometer_val.avg_cnt = cnt;
}
static void interferometer_fft_buf_get(sweep_fft_t *fft)
{
    fft->in = (float complex *)malloc(FFT_LEN * sizeof(float complex));
    assert(fft->in);
    fft->out = (float complex *)malloc(FFT_LEN * sizeof(float complex));
    assert(fft->out);
    fft->q = fft_create_plan(FFT_LEN, fft->in, fft->out, LIQUID_FFT_FORWARD, 0);
    fft->result = (float *)malloc(FFT_LEN * sizeof(float));
    assert(fft->result);
    fft->send = (float *)malloc(FFT_LEN * sizeof(float));
    assert(fft->send);    
}
static float interferometer_get_maximum(const float *buf)
{
    const float *str = buf + interferometer_val.fft_start_index;
    float maximum = str[0];
    for(int i = 1; i < interferometer_val.buf_set.point; i++)
    {
        if(maximum < str[i])
        {
            maximum = str[i];
        }
    }

    return maximum;
}
static bool interferometer_init(void)
{
    bool ret = true;
    pthread_mutexattr_t attr = mutex_robust();
    if(pthread_mutex_init(&interferometer_val.mutex_data, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }  
    if(sem_init(&interferometer_val.data_trigger, 0, 0) != 0)
    {
        ERR("interferometer_val trigger sem init error! \n");
    } 
    interferometer_val.chan1_iq_pair = (IQ_TYPE *)malloc(sizeof(IQ_TYPE) * IQ_BUF_LEN);
    assert(interferometer_val.chan1_iq_pair);
    interferometer_val.chan2_iq_pair = (IQ_TYPE *)malloc(sizeof(IQ_TYPE) * (IQ_BUF_LEN + 2));
    assert(interferometer_val.chan2_iq_pair);
    interferometer_val.iq_data_tmp = (float *)malloc(sizeof(IQ_TYPE) * IQ_BUF_LEN);
    assert(interferometer_val.iq_data_tmp);

    interferometer_fft_buf_get(&interferometer_val.fft_p1);
    interferometer_fft_buf_get(&interferometer_val.fft_p2);


    interferometer_val.avg_cnt = 1;
    interferometer_val.is_single_mode = true;
    return ret;
}
#define DATA_PLAY 0
#define SIMULATE  0
#if DATA_PLAY
static FILE *fp_chan1_i;
static FILE *fp_chan1_q;

static FILE *fp_chan2_i;
static FILE *fp_chan2_q;
static bool is_play = false;
static uint16_t dis_cnt = 0;
#endif
#define DELAY_CNT (10)

#define PI (3.141592653)
static float rel_phase_get(float c_i, float c_q)
{
    if(c_i == 0)
    {
        return 0;
    }
    float phase = atan(c_q / c_i);

    phase = phase * 180 / PI;

    if((c_i < 0) && (c_q > 0))
    {
        phase += 180;
    }
    else if((c_i < 0) && (c_q < 0))
    {
        phase -= 180;
    }

    return phase;
}
static bool data_get(ret_data *data)
{
    bool finished = false;

    if(interferometer_val.is_single_mode == true)
    {
        int32_t *p1_iq = interferometer_val.chan1_iq_pair;
        int32_t *p2_iq = interferometer_val.chan2_iq_pair;

        for(uint32_t i = 0; i < DEFAULT_PKG_LEN; i++)
        {
            interferometer_val.p2_iq_sum += sqrt((int64_t)p2_iq[2 * i] * (int64_t)p2_iq[2 * i] +
            (int64_t)p2_iq[2 * i + 1] * (int64_t)p2_iq[2 * i + 1]);

    #if DATA_PLAY
            if(is_play == true)
            {
                fwrite(&p2_iq[2 * i],4,1, fp_chan2_i);
                fwrite(&p2_iq[2 * i + 1],4,1, fp_chan2_q);
            }
    #endif

            interferometer_val.p1_iq_sum += sqrt((int64_t)p1_iq[2 * i] * (int64_t)p1_iq[2 * i] +
            (int64_t)p1_iq[2 * i + 1] * (int64_t)p1_iq[2 * i + 1]);

            interferometer_val.c_q += (int64_t)p1_iq[2 * i] * (int64_t)p2_iq[2 * i]  +
            (int64_t)p1_iq[2 * i + 1] * (int64_t)p2_iq[2 * i + 1];
            interferometer_val.c_i += (int64_t)p1_iq[2 * i] * (int64_t)p2_iq[2 * i + 1] -
            (int64_t)p1_iq[2 * i + 1] * (int64_t)p2_iq[2 * i];
        }
        if(++interferometer_val.read_cnt >= interferometer_val.avg_cnt)
        {
            interferometer_val.read_cnt = 0;

            mutex_get(&interferometer_val.mutex_data);
            data->p1_lev = (float)interferometer_val.p1_iq_sum / (DEFAULT_PKG_LEN * (uint32_t)interferometer_val.avg_cnt);
            data->p2_lev = (float)interferometer_val.p2_iq_sum / (DEFAULT_PKG_LEN * (uint32_t)interferometer_val.avg_cnt);

            data->p1_lev = 20 * log10(data->p1_lev);
            data->p2_lev = 20 * log10(data->p2_lev);            

            cal.interferometer_single(&data->p1_lev, &data->p2_lev);

            bool refersh_phase = false;
            if(interferometer_val.is_ref_chan1 == true)
            {
                if(data->p1_lev > interferometer_val.trigger_lev)
                {
                    data->lev_rel = data->p1_lev - data->p2_lev;
                    refersh_phase = true;
                }
            }
            else
            {
                if(data->p2_lev > interferometer_val.trigger_lev)
                {
                    data->lev_rel = data->p2_lev - data->p1_lev;
                    refersh_phase = true;
                }
            }

            if(refersh_phase == true)
            {
                data->phase_rel = rel_phase_get(interferometer_val.c_i
                , interferometer_val.c_q);

                if(interferometer_val.is_ref_chan1 == false)
                {
                    data->phase_rel = -data->phase_rel;
                }
            }
            pthread_mutex_unlock(&interferometer_val.mutex_data);

            interferometer_val_clear();
            finished = true;
        }
    }
    else
    {
        uint16_t p = FFT_LEN / 2 + interferometer_val.fft_grep_point;
        if(p >= FFT_LEN)
        {
            p -= FFT_LEN;
        }

        mutex_get(&interferometer_val.mutex_data);

        float f_i1 = crealf(interferometer_val.fft_p1.out[p]);
        float f_q1 = cimagf(interferometer_val.fft_p1.out[p]);
        float f_i2 = crealf(interferometer_val.fft_p2.out[p]);
        float f_q2 = cimagf(interferometer_val.fft_p2.out[p]);
        data->p1_lev = interferometer_val.fft_p2.result[interferometer_val.fft_grep_point];
        data->p2_lev = interferometer_val.fft_p1.result[interferometer_val.fft_grep_point];
        pthread_mutex_unlock(&interferometer_val.mutex_data);

        float c_q = f_i1 * f_i2  + f_q1 * f_q2;
        float c_i = f_i1 * f_q2 - f_q1 * f_i2;
        data->phase_rel = rel_phase_get(c_i, c_q);

        if(interferometer_val.is_ref_chan1 == true)
        {
            data->lev_rel = data->p1_lev - data->p2_lev;
        }
        else
        {
            data->lev_rel = data->p2_lev - data->p1_lev;
            data->phase_rel = -data->phase_rel;
        }
    }

    return finished;
}
#define TIME_DEBUG 0
static void * thread_data_get(void *parameter)
{
#if __SIZEOF_POINTER__ == 4    
    dmaData         str_dma;
#endif    
    IQ_TYPE         *iq_buf = NULL;
#if TIME_DEBUG
    struct timeval start;
    struct timeval end;
    unsigned long timer = 0;
#endif
    nice(-20);
    while(1)
    {
#if TIME_DEBUG
        //1000 * 2048 / bw(kHz) = n(us)
        //when bw = 10MHz ,trigger time = 204.8us
        gettimeofday(&start, NULL);
#endif
        if(sem_wait(axidma.once(false)) != 0)
        {
            ERR("data sem wait error!\n");
        }
#if TIME_DEBUG
        gettimeofday(&end, NULL);
        timer = 1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec;
        printf("t%lu\n", timer);
#endif
#if __SIZEOF_POINTER__ == 4
        if(rfBoard.has_locked(true) == false)
        {
            continue;
        }
        str_dma = axidma.buf_get(false);
        if(str_dma.pbuf == NULL)
        {
            continue;
        }        
        iq_buf = (IQ_TYPE *)str_dma.pbuf;
#endif

#if SIMULATE
        #define PI      (3.141592653f)
        float f = 600.0f;
        unsigned int rate = 44100;
        double temp = 2 * PI * f / (double)rate;
        double phase = 20 * PI /180;
        float noise = 0.01;
        float noise1 = 0.005;
        for(uint32_t i = 0; i < DEFAULT_PKG_LEN; i++)
        {
            float nphase = noise * ((float)rand() / RAND_MAX);

            int32_t temp1 = (cos(i * temp) + nphase) * 0x2000000;
            int32_t temp2 = (sin(i * temp) + nphase) * 0x2000000;
            iq_buf[2 *i] = temp1 ;
            iq_buf[2 *i + 1] = temp2;

            nphase = noise1 * ((float)rand() / RAND_MAX);
             temp1 = (cos(i * temp + phase) + nphase) * 0x2000000;
             temp2 = (sin(i * temp + phase) + nphase) * 0x2000000;
            iq_buf[2 *i + 1024] = temp1 ;
            iq_buf[2 *i + 1 + 1024] = temp2;
        }
#endif
#if DATA_PLAY
        if(++dis_cnt >= DELAY_CNT)
        {
            dis_cnt = 0;
            is_play = true;
        }

        if(is_play == true)
        {
            for(uint32_t i = 0; i < DEFAULT_PKG_LEN; i++)
            {
                // fwrite(&iq_buf[2 * i + 1024],4,1, fp_chan1_i);
                // fwrite(&iq_buf[2 * i + 1 + 1024],4,1, fp_chan1_q);
                fwrite(&iq_buf[2 * i],4,1, fp_chan1_i);
                fwrite(&iq_buf[2 * i + 1],4,1, fp_chan1_q);
            }
        }
#endif
        if(rb.write(interferometer_val.single_p1_rb, IQ_BUF_LEN * sizeof(IQ_TYPE),
        (uint8_t *)iq_buf) == false)
        {
            INFO("flush buffer...\n");
            rb.flush(interferometer_val.single_p1_rb,
            (uint32_t)IQ_BUF_LEN * sizeof(IQ_TYPE) * interferometer_val.frame_point,
            (uint8_t *)interferometer_val.chan1_iq_pair);
            rb.flush(interferometer_val.single_p2_rb,
            (uint32_t)interferometer_val.rb_save_size * interferometer_val.frame_point,
            (uint8_t *)interferometer_val.chan2_iq_pair);
            rb.write(interferometer_val.single_p1_rb, IQ_BUF_LEN * sizeof(IQ_TYPE), (uint8_t *)iq_buf);
        }

        rb.write(interferometer_val.single_p2_rb, interferometer_val.rb_save_size,
        (uint8_t *)(iq_buf + IQ_BUF_LEN));

        if(sem_post(&interferometer_val.data_trigger) != 0)
        {
            ERR("sem post error!\n");
        } 
        if(interferometer_val.is_running == false)
        {
            break;
        }
    }
    INFO("thread_data_get exit\n");
    return (void *)0;
}
static void fft_handle(sweep_fft_t *fft, int32_t *buf)
{
    fir.int2_float(buf, interferometer_val.iq_data_tmp, IQ_BUF_LEN);

    bool iq_reverse = rfBoard.mix();
    for(int i = 0, j = 0; i < FFT_LEN; i++, ++j)
    {
        fft->in[i] = interferometer_val.iq_data_tmp[2 * i + iq_reverse] * interferometer_val.gas_win[j] +
        interferometer_val.iq_data_tmp[2 * i + !iq_reverse] * interferometer_val.gas_win[j] * I;
    }
    fft_execute(fft->q);

    for(int i = 0, j = FFT_LEN / 2; i < FFT_LEN; i++)
    {
        // fft->result[i] = sqrtf(crealf(fft->out[j] * crealf(fft->out[j])) +
        // cimagf(fft->out[j]) * cimagf(fft->out[j]));

        fft->result[i] = crealf(fft->out[j] * crealf(fft->out[j])) +
        cimagf(fft->out[j]) * cimagf(fft->out[j]);
        if(++j >= FFT_LEN)
        {
            j = 0;
        }

        fft->result[i] = 10 * log10(fft->result[i]);

        fft->result[i] -= interferometer_val.compensate[i];
        fft->result[i] -= interferometer_val.rbw.level_offset;
        fft->result[i] -= interferometer_val.fir_offset;
    }
}
static void interferometer_clear_rb(void)
{
    rb.flush(interferometer_val.single_p1_rb,
    sizeof(IQ_TYPE) * IQ_BUF_LEN * RING_BUFFER_CNT,
    (uint8_t *)interferometer_val.chan1_iq_pair);
    rb.flush(interferometer_val.single_p2_rb,
    sizeof(IQ_TYPE) * IQ_BUF_LEN * RING_BUFFER_CNT,
    (uint8_t *)interferometer_val.chan2_iq_pair);    
}
static void * thread_data_handle(void *parameter)
{
#if TIME_DEBUG
    struct timeval start;
    struct timeval end;
    unsigned long timer = 0;
#endif
    int ret;
    
    INFO("thread_data_handle running\n");
    while(1)
    {
        if(interferometer_val.handle_break == true)
        {
            break;
        } 
        if(sem_wait(&interferometer_val.data_trigger) != 0)
        {
        }
        if(interferometer_val.is_single_mode == true)
        {
#if TIME_DEBUG
        gettimeofday(&start, NULL);
#endif                       
            rb.read(interferometer_val.single_p1_rb,
            sizeof(IQ_TYPE) * IQ_BUF_LEN, (uint8_t *)interferometer_val.chan1_iq_pair);
            ret = rb.read(interferometer_val.single_p2_rb,
            sizeof(IQ_TYPE) * IQ_BUF_LEN, (uint8_t *)interferometer_val.chan2_iq_pair);


            if(ret == true)
            {
                data_get(&interferometer_val.single_data);
            }
        }
        else
        {     
#if TIME_DEBUG
        gettimeofday(&start, NULL);
#endif                     

            rb.read(interferometer_val.single_p1_rb,
            IQ_BUF_LEN * sizeof(IQ_TYPE), (uint8_t *)interferometer_val.chan1_iq_pair);
            rb.read(interferometer_val.single_p2_rb,
            interferometer_val.rb_save_size, (uint8_t *)interferometer_val.chan2_iq_pair);


            mutex_get(&interferometer_val.mutex_data);

            fft_handle(&interferometer_val.fft_p1, interferometer_val.chan1_iq_pair);
            fft_handle(&interferometer_val.fft_p2, interferometer_val.chan2_iq_pair);
            
            cal.rx_interferometer_channel(interferometer_val.fft_p2.result, 
                interferometer_val.fft_p1.result);

            pthread_mutex_unlock(&interferometer_val.mutex_data);

            bool refresh_p1_buf = true;
            bool refresh_p2_buf = true;
            if(interferometer_val.fft_tg.port > 0)
            {
                if(interferometer_val.fft_tg.port == 2)
                {
                    if(interferometer_get_maximum(interferometer_val.fft_p1.result) < interferometer_val.fft_tg.lev)
                    {
                        refresh_p1_buf = false;
                        refresh_p2_buf = false;
                    }
                }
                else if(interferometer_val.fft_tg.port == 1)
                {
                    if(interferometer_get_maximum(interferometer_val.fft_p2.result) < interferometer_val.fft_tg.lev)
                    {
                        refresh_p2_buf = false;
                        refresh_p1_buf = false;
                    }
                }                
            }

            if(refresh_p1_buf)
            {
                memcpy(interferometer_val.fft_p1.send, 
                interferometer_val.fft_p1.result + interferometer_val.fft_start_index,
                sizeof(float) * interferometer_val.buf_set.point);
            }
            if(refresh_p2_buf)
            {
                memcpy(interferometer_val.fft_p2.send, 
                interferometer_val.fft_p2.result + interferometer_val.fft_start_index, 
                sizeof(float) * interferometer_val.buf_set.point);
            }            
        
            memcpy(interferometer_val.iq_data_tmp,
            interferometer_val.fft_p2.send, 
            sizeof(float) * interferometer_val.buf_set.point);
            memcpy(interferometer_val.iq_data_tmp + interferometer_val.buf_set.point,
            interferometer_val.fft_p1.send, 
            sizeof(float) * interferometer_val.buf_set.point);         

    #if DATA_PLAY
        if(is_play == true)
        {
            fwrite(interferometer_val.iq_data_tmp,4,FFT_LEN, fp_chan2_i);
        }
    #endif

            eth.shm_send((uint8_t *)interferometer_val.iq_data_tmp,
            sizeof(IQ_TYPE) * interferometer_val.buf_set.point * 2, NULL);
        }

#if TIME_DEBUG
        gettimeofday(&end, NULL);
        timer = 1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec;
        printf("h%lu\n", timer);
#endif
    }
    INFO("thread_data_hanlde exit\n");
    interferometer_val.handle_break = false;
    return (void *)0;
}
static void interferometer_win_normalize(void)
{
    float maximum = fabsf(interferometer_val.gas_win[0]);
    for(int i = 1; i < FFT_LEN; i++)
    {
        if(maximum < fabsf(interferometer_val.gas_win[i]))
        {
            maximum = fabsf(interferometer_val.gas_win[i]);
        }
    }

    for(int i = 0; i < FFT_LEN; i++)
    {
        interferometer_val.gas_win[i] /= maximum;
    }
}
static uint16_t interferometer_pkg_frame_get(uint32_t bw)
{
    static uint32_t his_bw = UINT32_MAX;

    uint32_t change_bw = fpga.change_bw_get();

    // if(his_bw == change_bw)
    // {
    //     goto quick_exit;
    // }

    his_bw = change_bw;

    interferometer_val.rbw.final_fftfs = change_bw;
    fir.rbw_set(&interferometer_val.rbw,
    FFT_LEN, interferometer_val.gas_win);

    interferometer_win_normalize();

    float trigger_time = DEFAULT_PKG_LEN * 1000000 / (float)change_bw;
    uint16_t acc = 50000 / trigger_time;

    fpga.interferometer_pkg_frame(acc);

    float step = (float)change_bw / FFT_LEN;
    uint16_t p = bw / step;
    if(bw / step != p)
    {
        p += 1;
    }

    if(p % 2 != 0)
    {
        p += 1;
    } 

    interferometer_val.buf_set.point = p;
    interferometer_val.buf_set.span = p *step;

    interferometer_val.fft_start_index = (FFT_LEN - p) / 2;

    INFO("interferometer trigger time = %f us, acc = %d\n", trigger_time, acc);
    INFO("interferometer fft point = %d, real span = %u, start = %d\n",
    interferometer_val.buf_set.point,
    interferometer_val.buf_set.span,
    interferometer_val.fft_start_index);
quick_exit:    
    return 10;
}
static void interferometer_frame_point_refresh(uint32_t bw)
{
    interferometer_val.frame_point = interferometer_pkg_frame_get(bw);

    interferometer_val.fir_offset = fir.compensate_handle(fpga.change_fir_get(), FFT_LEN, interferometer_val.compensate);
    //频谱通道与干涉通道的差值
    interferometer_val.fir_offset += 3;
}
static void interferometer_start_init(void)
{
    uint16_t chan2_size = IQ_BUF_LEN * sizeof(IQ_TYPE);

    interferometer_val.rb_save_size = chan2_size;


    interferometer_clear_rb();

    interferometer_val_clear();
}
static void interferometer_start_datahandle_thread(void)
{
    if(pthread_create(&interferometer_val.t_handle,NULL,thread_data_handle,NULL) != 0)
    {
        ERR("create handle data thread failed -> %s\n", errorGet(errno));
    }
}
static bool interferometer_running(void)
{
    return interferometer_val.is_running;
}
static void interferometer_mem_alloc(void) {
    if (!interferometer_val.single_p1_rb) {
        // 47M
        interferometer_val.single_p1_rb = rb.create(
            sizeof(IQ_TYPE) * IQ_BUF_LEN * RING_BUFFER_CNT);
    }

    if (!interferometer_val.single_p2_rb) {
        // 47M    
        interferometer_val.single_p2_rb = rb.create(
            sizeof(IQ_TYPE) * IQ_BUF_LEN * RING_BUFFER_CNT);
    }
}

static void interferometer_mem_free(void) {
    rb.destory(interferometer_val.single_p1_rb);
    rb.destory(interferometer_val.single_p2_rb);

    interferometer_val.single_p1_rb = NULL;
    interferometer_val.single_p2_rb = NULL;
}
static bool interferometer_start(void)
{
    bool ret = true;

    DEBUG("interferometer start! --> %d\n", interferometer_val.is_running);
    if((interferometer_val.is_running == false) && (rfBoard.is_normal()))
    {
        interferometer_mem_alloc();
        axidma.period_set(false, IQ_BUF_LEN * 2 + 2);

        interferometer_val.is_running = true;

        interferometer_start_init();

        #if DATA_PLAY
        fp_chan1_i = fopen("/home/root/chan1_i", "w");
        ASSERT(fp_chan1_i != NULL);
        fp_chan1_q = fopen("/home/root/chan1_q", "w");
        ASSERT(fp_chan1_q != NULL);

        fp_chan2_i = fopen("/home/root/chan2_i", "w");
        ASSERT(fp_chan2_i != NULL);
        fp_chan2_q = fopen("/home/root/chan2_q", "w");
        ASSERT(fp_chan2_q != NULL);
        #endif
        if(pthread_create(&interferometer_val.t_receive,NULL,thread_data_get,NULL) != 0)
        {
            ERR("create get data thread failed -> %s\n", errorGet(errno));
            ret = false;
            goto quick_out;
        }
        interferometer_start_datahandle_thread();
    }

quick_out:
    return ret;
}
static void interferometer_stop_datahandle_thread(void)
{
    void *res;

    interferometer_val.handle_break = true;
    if(pthread_cancel(interferometer_val.t_handle) != 0)
    {
        ERR("can not stop handle thread\n");
    }
    if(pthread_join(interferometer_val.t_handle, &res))
    {
        perror("can not join handle thread!");
    }
    INFO("waiting for handle thread exit done.\n");
    pthread_mutex_unlock(&interferometer_val.mutex_data);
    interferometer_val.handle_break = false;    
}
static bool interferometer_stop(void)
{
    bool ret = true;

    DEBUG("interferometer stop!, --> %d\n", interferometer_val.is_running);
    if(interferometer_val.is_running == true)
    {   
        interferometer_val.is_running = false;    
        interferometer_stop_datahandle_thread();

        if(pthread_cancel(interferometer_val.t_receive) != 0)
        {
            ERR("can not stop data thread\n");
        }
        void *res;
        if(pthread_join(interferometer_val.t_receive, &res))
        {
            perror("can not join data thread!");
        }
        INFO("waiting for data thread exit done.\n");
        
         #if DATA_PLAY
         fclose(fp_chan1_i);
         fclose(fp_chan1_q);
         fclose(fp_chan2_i);
         fclose(fp_chan2_q);
         is_play = false;
         dis_cnt = 0;
         #endif
         interferometer_mem_free();
    }

    return ret;
}
static void interferometer_mode_set(bool is_single)
{
    interferometer_val.is_single_mode = is_single;
    fpga.interferometer_pkg_mode(is_single);
    INFO("is single mode ? [%s]\n", is_single ? "true": "false");

    interferometer_start_init();
}
static void interferometer_fft_grep(uint16_t point, uint8_t *buf)
{
    interferometer_val.fft_grep_point = point + interferometer_val.fft_start_index;
    if(interferometer_val.fft_grep_point >= FFT_LEN)
    {
        interferometer_val.fft_grep_point = FFT_LEN - 1;
    }
    data_get(&interferometer_val.single_data);

    memcpy(buf, (uint8_t *)&interferometer_val.single_data, sizeof(interferometer_val.single_data));
}
static void interferometer_rbw_mode(bool is_manual)
{
    interferometer_val.rbw.is_manual = is_manual;

    INFO("rbw mode is [%s]\n", is_manual ? "manual" : "auto");
}
static uint32_t interferometer_rbw_value(uint32_t rbw_val)
{
    INFO("set rbw = %d\n", rbw_val);
    interferometer_val.rbw.real_rbw = rbw_val;

    rbw_val = fir.rbw_set(&interferometer_val.rbw,
    FFT_LEN, interferometer_val.gas_win);

    interferometer_win_normalize();

    return rbw_val;
}
static void interferometer_sweep_trigger(int_trigger_t *trigger)
{
    interferometer_val.fft_tg = *trigger;
}
static void interferometer_stream_data(ret_data *data)
{
    mutex_get(&interferometer_val.mutex_data);
    *data = interferometer_val.single_data;
    pthread_mutex_unlock(&interferometer_val.mutex_data);
}
static const fft_buf_t *interferometer_buf_set_get(void)
{
    return &interferometer_val.buf_set;
}
void interferometer_str_init(void)
{
    interferometer.init = interferometer_init;
    interferometer.start = interferometer_start;
    interferometer.stop = interferometer_stop;
    interferometer.ref_set = interferometer_ref_set;
    interferometer.avg_cnt = interferometer_avg_cnt;
    interferometer.trigger_lev =  interferometer_trigger_lev;
    interferometer.mode_set = interferometer_mode_set;
    interferometer.fft_grep = interferometer_fft_grep;
    interferometer.frame_point_refresh = interferometer_frame_point_refresh;
    interferometer.rbw_mode = interferometer_rbw_mode;
    interferometer.rbw_value = interferometer_rbw_value;
    interferometer.sweep_trigger = interferometer_sweep_trigger;
    interferometer.stream_data = interferometer_stream_data;
    interferometer.buf_set_get = interferometer_buf_set_get;
    interferometer.running = interferometer_running;
}
