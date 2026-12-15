#define __USE_UNIX98
#define __USE_MISC
#define _XOPEN_SOURCE   600
#define _SVID_SOURCE
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <unistd.h>
#include <time.h>
#include <assert.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/stat.h>
#include <sys/fcntl.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>
#include "./eth.h"
#include "../engine/engine.h"
#include "../deviceDriver/axiDma.h"
#include "../sysCfg.h"
#include "../deviceDriver/display.h"
#include "../cal/cal.h"
#include "../ds/rb.h"
#include "../usb3_0/usb3_0.h"
#include "./server.h"
#include "../deviceDriver/rfBoard.h"

#define USE_POSIX_SEM   (1)

#define USE_ZERO_SPAN   (1)

#include "../debug.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

#define BUF_CNT             (80)
#define SHM_BYTES           (4097 * 4 * BUF_CNT)
#define CHUNK_SIZE          (SHM_BYTES / BUF_CNT)

#define SHM_KEY_PATH        "/home/root/shm_key"
#define SHM_PROJ_ID         'm'

#if !USE_POSIX_SEM
#define SEM_KEY_PATH        "/home/root/sem_key"
#define SEM_PROJ_ID         's'
#endif

#define Q_SHM_KEY_PATH      "/home/root/q_shm_key"
#define Q_SHM_PROJ_ID       'n'

#if !USE_POSIX_SEM
#define Q_SEM_KEY_PATH      "/home/root/q_sem_key"
#define Q_SEM_PROJ_ID       't'
#endif


#if !USE_POSIX_SEM
#define SEM_FULL_INDEX      0
#define SEM_EMPTY_INDEX     1
#endif

#define DBG_FFT_DATA        0

#if DBG_FFT_DATA
#define FFT_FILE            "/home/root/fft"
static FILE                 *fp_fft;
struct ring_buffer          *fft_rb;
#endif

#define FAST_HANDLE_LEN     (20)

#if !USE_POSIX_SEM
union semun{
    int val; //Value for SETVAL
    struct semid_ds *buf;//Buffer for IPC_STAT, IPC_SET
    unsigned short *array;//Array for GETALL,SETALL
    struct seminfo *__buf;//Buffer for IPC_INFO
};
#endif

typedef struct
{
    struct sockaddr     str_addr;
    socklen_t           len;
    int                 progress_fd;
    int                 log_fd;
#if DBG_STREAM_SEND && STREAM_PROTOCOL_ETH  
    int                 stream_fd;
#endif    
}clientStr;
typedef struct
{
    int                 id;
    key_t               key;
    uint8_t             *buf;
    uint8_t             wr_index;
    char                *path;
    char                proj_id;
#if USE_POSIX_SEM
    sem_t               *sem_full;
    sem_t               *sem_empty;
#endif        
}ipc_str;
typedef struct
{
#if DBG_STREAM_SEND && STREAM_PROTOCOL_ETH   
    int             stream_fd;
    int (*stream_send)(void);
#endif    
    uint32_t        u32_sendSize;
    bool            fft_thread_run ;
    bool            fft_thread_exit;
    bool            fast_thread_running;
    ipc_str         shm;
    ipc_str         sem;
    ipc_str         q_shm;
    ipc_str         q_sem;    
    struct ring_buffer *linear_buf;
    bool            linear_buf_rst;
    sem_t           fast_trigger;
    float           fast_handle_buf[FAST_HANDLE_LEN][4096];
    float           rms_buf[4096];
    detector_type   det;
    fft_trigger     trigger;
    float           fft_linear_buf[4096];
    spec_mode       spec_sweep;
}netStr;

static netStr       str_net;

struct ui_set 
{
    uint16_t        fft_point;
    uint32_t        bufsize;
    uint16_t        start_index;
    uint16_t        send_point;
    uint32_t        span;
    float *         compensate;
};
struct cal_set 
{
    bool            is_cal;
};
struct
{
    struct ui_set     ui;
    struct cal_set    cal;
}user_set;

static pthread_t str_threadEth;
#if DBG_STREAM_SEND && STREAM_PROTOCOL_ETH
static pthread_t thread_stream;
#endif
static pthread_t thread_fft;
static pthread_t thread_fast_channel;
struct ethFuncStr eth;

static void eth_fft_channel_trigger(fft_trigger *trigger);
#if USE_POSIX_SEM 
static int eth_shm_sem_create(ipc_str *sem, ipc_str *shm, bool is_quick)
#else
static int eth_shm_sem_create(ipc_str *sem, ipc_str *shm)
#endif
{
    int ret = 0;
    /**
     * create semaphore
     */
#if USE_POSIX_SEM
    const char *full_name = is_quick ? "/qmem_sem_full" : "/mem_sem_full";
    const char *empty_name = is_quick ? "/qmem_sem_empty" : "/mem_sem_empty";

	sem->sem_full = sem_open(full_name, O_CREAT, S_IRWXU, 0);
	if(sem->sem_full == SEM_FAILED)
	{
		perror("can't create semaphore:");
		
		goto quick_out;
	}
	
	sem->sem_empty = sem_open(empty_name, O_CREAT, S_IRWXU, BUF_CNT);
	if(sem->sem_empty == SEM_FAILED)
	{
		perror("can't create semaphore:");
		
		goto quick_out;
	}    
#else    
    if((ret = creat(sem->path, S_IRUSR | S_IWUSR)) == -1)
    {
        perror("Can not create semaphore file!");
        goto quick_out;
    }
    if((sem->key = ftok(sem->path, sem->proj_id)) == -1)
    {
        perror("Can not create semaphore key!");
        goto quick_out;
    }
    if((sem->id = semget(sem->key, 2, IPC_CREAT | S_IRUSR | S_IWUSR)) == -1)
    {
        DEBUG("Can not get semaphore id!");
        goto quick_out;
    }
    //initialize semaphore(full flag)
    union semun semct;
    semct.val = 0;
    if((ret = semctl(sem->id, SEM_FULL_INDEX, SETVAL, semct)) == -1)
    {
        perror("Can not initialize full semaphore!");
        goto quick_out;
    }
    //initialize semaphore(empty flag)
    semct.val = BUF_CNT;
    if((ret = semctl(sem->id, SEM_EMPTY_INDEX, SETVAL, semct)) == -1)
    {
        perror("Can not initialize empty semaphore!");
        goto quick_out;
    }
#endif    
    /**
     * create share memory
     */
    if((ret = creat(shm->path, S_IRUSR | S_IWUSR)) == -1)
    {
        perror("Can not create share memory file!");
        goto quick_out;
    }
    if((shm->key = ftok(shm->path, shm->proj_id)) == -1)
    {
        perror("Can not create share memory key!");
        goto quick_out;
    }
    if((shm->id = shmget(shm->key, SHM_BYTES, IPC_CREAT | S_IRUSR | S_IWUSR)) == -1)
    {
        perror("Can not get share memory id!");
        goto quick_out;
    }
    if((shm->buf = shmat(shm->id, 0, 0)) == (void *)-1)
    {
        perror("Can not map share memory!");
        goto quick_out;
    }

quick_out:
    return ret;
}
static void eth_free(void)
{
    if(shmctl(str_net.shm.id, IPC_RMID, 0) < 0)
    {
        perror("Can not detele share memory!");
    }
    if(shmctl(str_net.q_shm.id, IPC_RMID, 0) < 0)
    {
        perror("Can not detele share memory!");
    }    
}
static int eth_shm_write(uint8_t *buf, uint32_t size, shm_flag *flag, 
ipc_str *sem, ipc_str *shm)
{
    int ret = 0;
    static int overflow_cnt = 0;
    static int overflow_maximum = 0;
#if USE_POSIX_SEM   
    if((flag) && (flag->is_block == false))
    {
        if((ret = sem_trywait(sem->sem_empty)) == -1)
        {
            overflow_cnt += 1;
            if (overflow_maximum < overflow_cnt) {
                overflow_maximum = overflow_cnt;
            }
            // log_error("overflow = %d, maximum = %d\n", overflow_cnt, overflow_maximum);
            goto quick_out;
        }
    }
    else
    {
        if((ret = sem_wait(sem->sem_empty)) == -1)
        {
            perror("Waitting semaphore failed!");
            goto quick_out;
        }
    }
    overflow_cnt = 0;
#else
    struct sembuf semops;
    semops.sem_flg = IPC_NOWAIT;

    //getting an empty flag
    semops.sem_num = SEM_EMPTY_INDEX;
    semops.sem_op = -1;   
    // if((ret = semctl(str_net.sem.id, SEM_EMPTY_INDEX, GETVAL, 0)) == -1)
    // {
    //     perror("can not get value of sem:");
    // }
    // INFO("send buffer addr = %p, empty value = %d\n", buf, ret);
    if((ret = semop(sem->id, &semops, 1)) == -1)
    {
        // perror("Can not get an empty flag!");
        goto quick_out;
    }
#endif     
    //fill buffer
    uint8_t *str_buf = shm->buf + (uint32_t)shm->wr_index * CHUNK_SIZE;
    uint32_t copy_size = size;
    if(copy_size > (CHUNK_SIZE - 4))
    {
        copy_size = CHUNK_SIZE - 4;
        ERR("send size -> %d is larger than chunk size -> %d\n", size, CHUNK_SIZE);
    }
    memcpy(str_buf, buf, copy_size);
    if((flag != NULL)&&(flag->is_flag == true))
    {
        memcpy(str_buf + copy_size, &(flag->data), sizeof(flag->data));
    }
    if(++shm->wr_index >= BUF_CNT)
    {
        shm->wr_index = 0;
    }
    //release a full flag
#if USE_POSIX_SEM 
    if((ret = sem_post(sem->sem_full)) == -1)
    {
        perror("release semaphore failed!");
        goto quick_out;
    }
#else    
    semops.sem_num = SEM_FULL_INDEX;
    semops.sem_op = 1;
    if((ret = semop(sem->id, &semops, 1)) == -1)
    {
        perror("release full semaphore failed!");
        goto quick_out;
    }
#endif    
quick_out:
    return ret;
}
static int eth_shm_sem_clear(ipc_str *sem)
{
    int ret = 0;
    if((ret = sem_trywait(sem->sem_full)) == -1)
    {
        goto quick_out;
    }
    if((ret = sem_post(sem->sem_empty)) == -1)
    {
        perror("release semaphore failed!");
    }
quick_out:
    return ret;
}
static void eth_shm_clear(void)
{
    while(eth_shm_sem_clear(&str_net.sem) == 0)
    {
        // printf("==============> clear sem\n");
    }
    while(eth_shm_sem_clear(&str_net.q_sem) == 0)
    {
        // printf("================> clear q sem\n");
    }

    str_net.sem.wr_index = 0;
    str_net.shm.wr_index = 0;

    str_net.q_sem.wr_index = 0;
    str_net.q_shm.wr_index = 0;
}
static int eth_shm_send_normal(uint8_t *buf, uint32_t size, shm_flag *flag)
{
    return eth_shm_write(buf, size, flag,
    &str_net.sem, &str_net.shm);
}
static int eth_shm_send_fast(uint8_t *buf, uint32_t size, shm_flag *flag)
{
    return eth_shm_write(buf, size, flag,
    &str_net.q_sem, &str_net.q_shm);
}
static void eth_buf_set(void)
{
    static int16_t his_index = -1;
    static int32_t his_size = -1;

    fpga.fft_ret_par(&user_set.ui.send_point, &user_set.ui.span);
    user_set.ui.bufsize = user_set.ui.send_point * 4;
    user_set.ui.start_index = (user_set.ui.fft_point - user_set.ui.send_point) / 2;

    if((str_net.det == AUTO) && (user_set.ui.start_index & 0x01))
    {
        user_set.ui.start_index -= 1;
    }

    if(his_index != user_set.ui.start_index ||\
       his_size != user_set.ui.bufsize)
       {
            his_index = user_set.ui.start_index;
            his_size = user_set.ui.bufsize;

            str_net.linear_buf_rst = true;

            DEBUG("get send_point = %d, span = %d, start_index = %d\n",
            user_set.ui.send_point, user_set.ui.span,
            user_set.ui.start_index);
       }

}
static void eth_get_bufsize(uint16_t point)
{
    user_set.ui.fft_point =  point;            
}
static void eth_stop_control_stream(void)
{
    fft_trigger fft_data = 
    {
        false,
        true,
    };
    eth_fft_channel_trigger(&fft_data);
    engine.demo_stop();
    engine.interferometer_stop();
}
static bool eth_dataInit(void)
{
    bool b_return = true;

    str_net.fft_thread_run = false;
    str_net.fft_thread_exit = false;
    str_net.shm.path = SHM_KEY_PATH;
    str_net.shm.proj_id = SHM_PROJ_ID;
#if !USE_POSIX_SEM    
    str_net.sem.path = SEM_KEY_PATH;
    str_net.sem.proj_id = SEM_PROJ_ID;
#endif    

    str_net.q_shm.path = Q_SHM_KEY_PATH;
    str_net.q_shm.proj_id = Q_SHM_PROJ_ID;
#if !USE_POSIX_SEM     
    str_net.q_sem.path = Q_SEM_KEY_PATH;
    str_net.q_sem.proj_id = Q_SEM_PROJ_ID;
#endif    

#if USE_POSIX_SEM 
    if(eth_shm_sem_create(&str_net.sem, &str_net.shm, false) == -1)
#else
    if(eth_shm_sem_create(&str_net.sem, &str_net.shm) == -1)
#endif    
    {
        b_return = false;
    }
#if USE_POSIX_SEM 
    if(eth_shm_sem_create(&str_net.q_sem, &str_net.q_shm, true) == -1)
#else    
    if(eth_shm_sem_create(&str_net.q_sem, &str_net.q_shm) == -1)
#endif    
    {
        b_return = false;
    }

    if(sem_init(&str_net.fast_trigger, 0, 0) != 0)
    {
        ERR("sem init error!\n");
    }

    // 320k
    str_net.linear_buf = rb.create(CHUNK_SIZE * 20);    
#if DBG_FFT_DATA    
    fft_rb = rb.create(6000 * 2048 * 4);    
#endif

    eth_get_bufsize(DEFAULT_FFT_P);

    server.stop_stream_set(eth_stop_control_stream);

    zerospan_str_init();
    zerospan.init();

    // str_net.spec_sweep = ZERO_SPAN;

    return b_return;
}
static void eth_stream_send_set(int (*in)(void))
{
    #if DBG_STREAM_SEND && STREAM_PROTOCOL_ETH
    str_net.stream_send = in;
    #endif
}
#if DBG_STREAM_SEND && STREAM_PROTOCOL_ETH
static bool eth_serverCreate(int *socketfd, uint16_t port);
static void * thread_stream_out(void *parameter)
{
    eth_serverCreate(&str_net.stream_fd, 60903);
    int err;
    if((err = listen(str_net.stream_fd, CLIENT_NUM)) < 0)
    {
        ERR("listen client error: %s[%s]\n",gai_strerror(err),errorGet(errno));
    }   

    struct sockaddr     str_addr;
    int addr_len = sizeof(str_addr);
    int status = 0;
    while(1)
    {
        if(status == 0)
        {
            printf("waiting for stream client.....\n");
            str_net.str_client.stream_fd = accept(str_net.stream_fd,&str_addr,&addr_len);
            struct sockaddr_in *sin = (struct sockaddr_in *)&str_addr;
            char pi8_disBuf[50];
            const char * pi8_addr = inet_ntop(AF_INET,&sin->sin_addr,pi8_disBuf,sizeof(pi8_disBuf));
            INFO("stream addr --> %s,port = %d,len = %d\n",pi8_addr,ntohs(sin->sin_port),str_net.str_client.len);

            status = 1;
        }
        else
        {
            if(str_net.stream_send)
            {
                if(str_net.stream_send()) status = 0;
            }
            usleep(10000);
        }
    }
}
#endif
static bool eth_start(void)
{
    bool b_return = true;
    int err = 0;
#if DBG_STREAM_SEND && STREAM_PROTOCOL_ETH    
    if((err = pthread_create(&thread_stream,NULL,thread_stream_out,NULL)) != 0)
    {
        b_return = false;
    }    
#endif    

    return b_return;
}

static bool eth_serverCreate(int *socketfd, uint16_t port)
{
    struct sockaddr_in str_addr;

    memset(&str_addr, 0, sizeof(str_addr));
    str_addr.sin_family = AF_INET;
    str_addr.sin_port = htons(port);
    str_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if((*socketfd = socket(str_addr.sin_family,SOCK_STREAM,0)) < 0)
    {
        ERR("can not create socket!\n");
        goto errOut;
    }
    int option = true;
    socklen_t optlen;

    optlen = sizeof(option);
    
    if(setsockopt(*socketfd, SOL_SOCKET, SO_REUSEADDR, (void *)&option, optlen) < 0)
    {
        perror("setsockopt failed!");
        assert(0);
    }

    str_net.u32_sendSize = 8192;

    if(bind(*socketfd, (struct sockaddr *)&str_addr, sizeof(struct sockaddr)) == 0)
    {
        // DEBUG("bind server success!\n");
    }
    else
    {
        perror("bind failed , close socket ..\n");
        close(*socketfd);
        goto errOut;
    }

    return true;

errOut:
    return false;
}
static bool eth_fft_is_run(void)
{
    return str_net.fft_thread_run;
}
static void eth_stop_fft_thread(bool is_double_chan)
{
    if(str_net.fft_thread_run == true)
    {
        if(pthread_cancel(thread_fft))
        {
            perror("can not cancel eth send thread!");
            return;
        }
        void *res;
        INFO("waiting for eth thread exit...\n");
        str_net.fft_thread_exit = true;
        if(pthread_join(thread_fft, &res))
        {
            perror("can not join eth send thread!");
        }
        str_net.fft_thread_exit = false;
        INFO("waiting for eth thread exit done.\n"); 

        if((is_double_chan == true) && (str_net.fast_thread_running == true))
        {
            if(pthread_cancel(thread_fast_channel))
            {
                perror("can not cancel eth fast channel thread!");
                return;
            }

            INFO("waiting for eth fast channel thread exit...\n");
            if(pthread_join(thread_fast_channel, &res))
            {
                perror("can not join fast channel thread!");
            }
            str_net.fast_thread_running = false;
            INFO("waiting for fast channel thread exit done.\n");  
        }       
        str_net.fft_thread_run = false;
    }
}

#define FFT_TRIGGER_TIME_DBG 0
#if TEMP_TEST
#define TEMP_PERIOD (200000)
FILE *temp_file;
static struct timeval temp_before, temp_now;
static uint64_t temp_elapse;
static char temp_file_name[40];
fe_sweep_user_t temp_sweep;
static void temp_file_close(void)
{
    if(temp_file)
    {
        printf("close temp file!\n");
        close(temp_file);
        temp_file = NULL;
    }
}
void rx_sweep_freq(uint64_t freq, int8_t att, int8_t examp, int8_t ifgain)
{
    temp_sweep.p1.is_auto_gain = false;
    temp_sweep.p1.is_att_ext_manual =true;
	temp_sweep.p1.att_ext = att;

	temp_sweep.p1.is_gain_ext_manual = true;
	temp_sweep.p1.gain_ext = examp;

	temp_sweep.p1.is_gain_in_manual = true;
	temp_sweep.p1.gain_in = ifgain;

    temp_sweep.p2 = temp_sweep.p1;

    temp_sweep.range.start = freq;
    temp_sweep.range.stop = freq;
    engine.rx_sweep_ctl(&temp_sweep);
}
static void sys_temp_test(int64_t current_freq, float *lev, uint16_t size)
{
    static int64_t his_freq = -1;
    gettimeofday(&temp_now, 0);
    temp_elapse = (temp_now.tv_sec - temp_before.tv_sec) * 1000000 +
    (temp_now.tv_usec - temp_before.tv_usec);
    if(temp_elapse > TEMP_PERIOD)
    {
        gettimeofday(&temp_before, 0);

        if(his_freq != current_freq)
        {
            his_freq = current_freq;

            temp_file_close();

            snprintf(temp_file_name, sizeof(temp_file_name),
            "/home/root/temp_%llu.txt", current_freq);
            printf("create file: %s\n", temp_file_name);
            temp_file = fopen(temp_file_name, 
            "w");
            ASSERT(temp_file);
        }
        else
        {
            if(temp_file)
            {
                float adc_temp, rf_temp;

                float maximum_lev = lev[0];
                for(uint16_t i = 1; i < size; i++)
                {
                    if(maximum_lev < lev[i])
                    {
                        maximum_lev = lev[i];
                    }
                }

                engine.msgGetRfTemp(&adc_temp, &rf_temp);
                int ret = fprintf(temp_file, "%f,%f\n", rf_temp, maximum_lev);
                if(ret < 0)
                {
                    perror("write fail:");
                }
            }
        }
    }
}
#endif
static void * thread_fft_send(void *parameter)
{
    dmaData         str_dma;
    uint8_t         trigger_val = 0;
    uint16_t         stable_cnt = 0;

    str_net.fft_thread_run = true;

#if FFT_TRIGGER_TIME_DBG
    struct timeval start;
    struct timeval end; 
    bool   t_start = true;
    uint64_t    total_lock_time = 0;
    uint32_t    total_lock_cnt = 0;    
#endif      
    while(1)
    {      
#if FFT_TRIGGER_TIME_DBG  
        if(t_start == true)
        {
            t_start = false;

            gettimeofday(&start, NULL); 
        }
#endif        
        if(sem_wait(axidma.once(true)) != 0)
        {
            ERR("sem wait error!\n");
        }
        str_dma = axidma.buf_get(true);
        if(str_dma.pbuf == NULL)
        {
            continue;
        }        
        if(rfBoard.has_locked(true) == false)
        {
            continue;
        }

        uint16_t sweep_point = rfBoard.sweep_point_get(true);

        //waiting for data stable
        if((++stable_cnt <= fpga.dma_stable_cnt()) &&
        (sweep_point > 1))
        {
            continue;
        }
        // gettimeofday(&start, NULL);
    #if FFT_TRIGGER_TIME_DBG
            t_start = true;
            gettimeofday(&end, NULL);
            unsigned long timer = 0;
            timer = 1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec;

            total_lock_cnt += 1;
            total_lock_time += timer;

            DEBUG("fft trigger took %luus, avg = %llu\n", timer, total_lock_time / total_lock_cnt);        
    #endif 
        stable_cnt = 0;
        int32_t *i_linear_buf = (int32_t *)(str_dma.pbuf);
        memcpy((str_net.fft_linear_buf + user_set.ui.fft_point / 2), i_linear_buf, 
        user_set.ui.fft_point * 4 / 2);
        memcpy(str_net.fft_linear_buf, (i_linear_buf + user_set.ui.fft_point / 2), 
        user_set.ui.fft_point * 4 / 2);

        sweep_freq_t freq = rfBoard.current_freq(true);

        freq.is_overload = cal.rx_rssi_overload();
        if(sweep_point > 1)
        {
            rfBoard.lock_clear(true);
            // axidma.data_control(true, false);
            rfBoard.start_next_point(true);
        }

        i_linear_buf = (int32_t *)str_net.fft_linear_buf + user_set.ui.start_index;
        uint16_t data_size = user_set.ui.bufsize / 4;   

        if(user_set.cal.is_cal == true)
        {
            cal.raw_data_get(i_linear_buf, data_size);
        } 
        cal.rx_fft_channel((int32_t *)str_net.fft_linear_buf, 
        str_net.fft_linear_buf, user_set.ui.fft_point, freq.cur_freq,
        fpga.ui_bw_get()); 

        float *valid_buf = str_net.fft_linear_buf + user_set.ui.start_index;
#if TEMP_TEST
        sys_temp_test(freq.cur_freq, valid_buf, data_size);
#endif        

#if DBG_FFT_DATA 
        sweep_freq_t freq_save = rfBoard.current_freq(true);

        if(!str_net.trigger.is_double_chan)
        {
            rb.write(fft_rb, user_set.ui.bufsize, valid_buf);
        }
#endif        
        
        if(str_net.trigger.is_double_chan == true)
        {
            if(str_net.linear_buf_rst == false)
            {
                rb.write(str_net.linear_buf, user_set.ui.bufsize,
                (uint8_t *)valid_buf);
                //trigger fast data channel
                if(++trigger_val >= engine.fft_trigger_cnt())
                {
                    trigger_val = 0;
                    if(sem_post(&str_net.fast_trigger) != 0)
                    {
                        ERR("sem post error!\n");
                    }            
                }  
            }          
            else
            {
                str_net.linear_buf_rst = false;
                rb.flush(str_net.linear_buf, str_net.linear_buf->size, NULL);
            }
        }
        else
        {
            cal.rssi_ck(freq.cur_freq, UINT64_MAX);
        }

        shm_flag flag = 
        {
            .is_flag = false,
        };        
        if(str_net.trigger.is_double_chan == false)
        {
            flag.data = freq,
            flag.is_flag = true;
            flag.is_block = false;            
        }

        // if(rfBoard.is_changing(true) == false)
        {
            // printf("put: str = %llu,  stop = %llu, cur = %llu\n",
            // freq.str, freq.stop, freq.cur_freq);

    // #if FFT_TRIGGER_TIME_DBG
    //         t_start = true;
    //         gettimeofday(&end, NULL);
    //         unsigned long timer = 0;
    //         timer = 1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec;

    //         total_lock_cnt += 1;
    //         total_lock_time += timer;

    //         DEBUG("fft trigger took %luus, avg = %llu\n", timer, total_lock_time / total_lock_cnt);        
    // #endif
            // printf("float fft_buffer[%d] = {\n", user_set.ui.bufsize / 4);
            // for(int i = 0; i < user_set.ui.bufsize / 4; i++)
            // {
            //     printf("%f,", valid_buf[i]);
            //     if((i) && (i % 5 == 0))
            //     {
            //         printf("\n");
            //     }
            // }
            // printf("};\n") ;
            // for (int i = 0; i < user_set.ui.bufsize / 4; ++i) {
            //     // if((valid_buf[i] > -24) && (freq.cur_freq != 2277500000)) {
            //     //     log_debug("val: %f\n", valid_buf[i]);
            //     //     log_debug("signal freq: %llu\n", freq.cur_freq);
            //     //     break;
            //     // }
            // }
            if((str_net.spec_sweep == SWEEP) && (freq.cur_freq >= freq.str) && (freq.cur_freq <= freq.stop + 7500000))
            {
                int ret = eth_shm_write((uint8_t *)valid_buf, user_set.ui.bufsize, &flag,
                &str_net.q_sem, &str_net.q_shm);
                
                if((ret != 0) && (!user_set.cal.is_cal))
                {
                    // ERR("error: shared memory is full!\n");
                }
            }
        }
 
        if(str_net.fft_thread_exit == true)
        {
            break;
        }
    }
    str_net.fft_thread_exit = false;
    return (void *)0;
}
static void eth_detect_peak(uint16_t len)
{
    for(uint8_t j = 0; j < engine.fft_trigger_cnt() - 1; j++)
    {
        for(uint16_t i = 0; i < len; i++)
        {
            if(str_net.fast_handle_buf[0][i] < str_net.fast_handle_buf[j + 1][i])
            {
                str_net.fast_handle_buf[0][i] = str_net.fast_handle_buf[j + 1][i];
            }
        }
    }
}
static void eth_detect_npeak(uint16_t len)
{
    for(uint8_t j = 0; j < engine.fft_trigger_cnt() - 1; j++)
    {
        for(uint16_t i = 0; i < len; i++)
        {
            if(str_net.fast_handle_buf[0][i] > str_net.fast_handle_buf[j + 1][i])
            {
                str_net.fast_handle_buf[0][i] = str_net.fast_handle_buf[j + 1][i];
            }
        }
    }
}
static void eth_detect_average(uint16_t len)
{
    for(uint16_t i = 0; i < len; i++)
    {
        str_net.fast_handle_buf[0][i] = DB_2_LINEAR(str_net.fast_handle_buf[0][i]);
    }
    for(uint8_t j = 1; j < engine.fft_trigger_cnt(); j++)
    {
        for(uint16_t i = 0; i < len; i++)
        {
            str_net.fast_handle_buf[0][i] += DB_2_LINEAR(str_net.fast_handle_buf[j][i]);
        }
    }    
    for(uint16_t i = 0; i < len; i++)
    {
        str_net.fast_handle_buf[0][i] /= engine.fft_trigger_cnt();
        str_net.fast_handle_buf[0][i] = LINEAR_2_DB(str_net.fast_handle_buf[0][i]);
    }
}
static void eth_detect_rms(uint16_t len)
{  
    memset(str_net.rms_buf, 0, sizeof(float) * len);
    for(uint8_t j = 0; j < engine.fft_trigger_cnt(); j++)
    {
        for(uint16_t i = 0; i < len; i++)
        {
            str_net.fast_handle_buf[j][i] = DB_2_LINEAR(str_net.fast_handle_buf[j][i]);
            str_net.rms_buf[i] += (str_net.fast_handle_buf[j][i]
            * str_net.fast_handle_buf[j][i]);
        }
    }
    for(uint16_t i = 0; i < len; i++)
    {
        str_net.fast_handle_buf[0][i] = sqrt(str_net.rms_buf[i] / engine.fft_trigger_cnt());
        str_net.fast_handle_buf[0][i] = LINEAR_2_DB(str_net.fast_handle_buf[0][i]);
    }
}
static void eth_detect_apeak(uint16_t len)
{
    for(uint8_t j = 0; j < engine.fft_trigger_cnt() - 1; j++)
    {
        for(uint16_t i = 0; i < len; i++)
        {
            if((i & 0x01) && (str_net.fast_handle_buf[0][i] > str_net.fast_handle_buf[j + 1][i]))
            {
                str_net.fast_handle_buf[0][i] = str_net.fast_handle_buf[j + 1][i];
            }
            else if((!(i & 0x01)) && (str_net.fast_handle_buf[0][i] < str_net.fast_handle_buf[j + 1][i]))
            {
                str_net.fast_handle_buf[0][i] = str_net.fast_handle_buf[j + 1][i];
            }
        }
    }
}
static void eth_detector(uint16_t len)
{
    switch(str_net.det)
    {
        case PEAK:
        {
            eth_detect_peak(len);
        }break;
        case NPEAK:
        {
            eth_detect_npeak(len);
        }break;
        case AVERAGE:
        {
            eth_detect_average(len);
        }break;
        case RMS:
        {
            eth_detect_rms(len);
        }break;
        case AUTO:
        {
            eth_detect_apeak(len);
        }break;
        case SAMPLE:
        {

        }break;
        default:break;
    }
}
static void * t_fast_channel(void *parameter)
{
    str_net.fast_thread_running = true;
    while(1)
    {      
        if(sem_wait(&str_net.fast_trigger) != 0)
        {
            ERR("sem wait error!\n");
        }

        uint16_t read_cnt = engine.fft_trigger_cnt();
        if(read_cnt == 1)
        {
            read_cnt = (str_net.linear_buf->size - str_net.linear_buf->empty_size) / user_set.ui.bufsize;
        }

        if(read_cnt > FAST_HANDLE_LEN)
        {
            read_cnt = FAST_HANDLE_LEN;
        }

        for(uint8_t i = 0; i < read_cnt; i++)
        {
            rb.read(str_net.linear_buf, user_set.ui.bufsize,
            (uint8_t *)&str_net.fast_handle_buf[i]);
        }

        uint16_t data_size = user_set.ui.bufsize / 4;

        if(engine.fft_trigger_cnt() > 1)
        {
            eth_detector(data_size);
        }  

#if DBG_FFT_DATA  
        // rb.write(fft_rb, user_set.ui.bufsize, (uint8_t *)&str_net.fast_handle_buf[0]);
#endif
        shm_flag flag = 
        {
            .is_flag = false,
            .is_block = false,
        };         
        int ret = eth_shm_write((uint8_t *)&str_net.fast_handle_buf[0], user_set.ui.bufsize, &flag,
        &str_net.sem, &str_net.shm); 

        // if(ret)
        // {
        //     ERR("slow shared memory buffer is full!\n");
        // }
    }
    return (void *)0;
}
static void eth_str_fft_thread(bool is_double_chan)
{
    if(!rfBoard.is_normal())
    {
        return;
    }
    rfBoard.is_receiver(is_double_chan);    
    fpga.stable_wait_sw(!is_double_chan);
    fpga.bw_par_refresh_callback(eth_buf_set);
    if(str_net.fft_thread_run == false)
    {
        if(sem_wait(axidma.thread_sem(true)) != 0)
        {
            ERR("sem wait error!\n");
        }
        pthread_attr_t  attr;

        attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO - 7);
        if(pthread_create(&thread_fft,&attr,thread_fft_send,NULL) != 0)
        {
            ERR("create fft thread error!\n");
            return;
        }
        if((is_double_chan == true) && (str_net.fast_thread_running == false))
        {
            attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO - 8);
            if(pthread_create(&thread_fast_channel,&attr,t_fast_channel,NULL) != 0)
            {
                ERR("create fft thread error!\n");
                return;
            }
        }        
    }
}
#if DBG_STREAM_SEND && STREAM_PROTOCOL_ETH
static int eth_send_stream(uint8_t *buf, uint32_t size)
{
    int ret = 0;
    if(str_net.str_client.stream_fd != 0)
    {
        if(send(str_net.str_client.stream_fd, buf, size, 0) == -1)
        {
            perror("Can not send progress data to client!");
            close(str_net.str_client.stream_fd);
            str_net.str_client.stream_fd = 0;
            ret = -1;
        }
    }

    return ret;
}
int sendbyte(uint8_t onebyte)
{
    return eth_send_stream(&onebyte, 1);
}
#endif
static void eth_set_actually_fft_point(uint16_t point)
{
    if(point < 2048)
    {
        ERR("invalid fft point -> %d\n", point);
        return;
    }

    eth_get_bufsize(point);

    engine.msgFpga_ui_fft_point(point);
}
static void eth_spec_mode_set(void);
static void eth_fft_channel_trigger(fft_trigger *trigger)
{
    str_net.trigger = *trigger;

    eth_spec_mode_set();

    fpga.dds_is_double(trigger->is_start & trigger->is_double_chan);
    pm.hit_run(trigger->is_start);
    if(trigger->is_start == true)
    {
        eth_buf_set();
        user_set.ui.compensate = fpga.rx_fir_compensate_get();
        engine.msg_dma_start(true);
        engine.rx_sweep_trigger(true);
        eth_str_fft_thread(trigger->is_double_chan);
#if DBG_FFT_DATA 
        rb.flush(fft_rb, fft_rb->size, NULL);
#endif        
    }
    else
    {
        eth.cal_det(false);
        eth_stop_fft_thread(trigger->is_double_chan);
        engine.msg_dma_stop(true);
        engine.rx_sweep_trigger(false);
        rb.flush(str_net.linear_buf, str_net.linear_buf->size, NULL);
        rfBoard.lock_clear(true);
#if TEMP_TEST        
        temp_file_close();
#endif        
#if DBG_FFT_DATA  
    fp_fft = fopen(FFT_FILE, "w");
    ASSERT(fp_fft);  

    uint32_t bytes = (fft_rb->size - fft_rb->empty_size);
    log_debug("save %u bytes\n", bytes);
    float *buf = malloc(bytes);
    ASSERT(buf);

    rb.read(fft_rb, bytes, buf);
    fwrite(buf, sizeof(float), bytes / 4, fp_fft);
    fclose(fp_fft);
    free(buf);
#endif        
    }

    fpga.stable_wait_sw(!str_net.trigger.is_double_chan);
}
static bool eth_data_is_double_chan(void)
{
    return str_net.trigger.is_double_chan;
}
static struct timeval start;
static struct timeval end;
#if USE_ZERO_SPAN
static void eth_spec_mode_set(void)
{
    if((str_net.trigger.is_start) && (!str_net.trigger.is_double_chan))
    {
        if(str_net.spec_sweep == SWEEP)
        {
            zerospan.stop();
        }
        else if(str_net.spec_sweep == ZERO_SPAN)
        {
            zerospan.start();
        }
    }
    else
    {
        zerospan.stop();
    }
}
static void eth_spec_mode_reset(spec_mode mode)
{
    str_net.spec_sweep = mode;
    #if USE_ZERO_SPAN
        eth_spec_mode_set();
    #endif
}
#endif
static void eth_cal_det(bool is_on)
{
    user_set.cal.is_cal = is_on;
}
static uint32_t eth_get_spec_sweep_time(void)
{
    uint32_t sweep_time;
    if(str_net.spec_sweep == SWEEP)
    {
        sweep_time = engine.spec_sweep_time();
    }
    else
    {
        sweep_time = zerospan.get_sweep_time();
    }

    return sweep_time;
}
static void eth_det_type(detector_type type)
{
    str_net.det = type;
    eth_buf_set(); 
}
static uint32_t eth_rx_ui_speed(float speed)
{
    uint32_t sweep_time = speed;

    if(str_net.spec_sweep == SWEEP)
    {
        fpga.ui_data_speed(speed);
    }
    else
    {
        zerospan.set_sweep_time(speed);

        sweep_time = zerospan.get_sweep_time();
    }

    return sweep_time;
}
static spec_mode eth_sweep_mode(void)
{
    return str_net.spec_sweep;
}
static void eth_refersh_buf(void)
{
    eth_buf_set();
}
void eth_strInit(void)
{
    eth.dataInit = eth_dataInit;
    eth.start = eth_start;
    eth.free = eth_free;
    eth.shm_send = eth_shm_send_normal;
    eth.set_actually_fft_point = eth_set_actually_fft_point;
    eth.fft_channel_trigger = eth_fft_channel_trigger;
    eth.cal_det = eth_cal_det;
#if DBG_STREAM_SEND && STREAM_PROTOCOL_ETH    
    eth.send_stream = eth_send_stream;
#endif    
    eth.stream_send_set = eth_stream_send_set;
    eth.shm_send_fast = eth_shm_send_fast;
    eth.spec_mode_reset = eth_spec_mode_reset;
    eth.spec_sweep_time = eth_get_spec_sweep_time;
    eth.det_type = eth_det_type;
    eth.rx_ui_speed = eth_rx_ui_speed;
    eth.fft_is_run = eth_fft_is_run;
    eth.data_is_double_chan = eth_data_is_double_chan;
    eth.sweep_mode = eth_sweep_mode;
    eth.refersh_buf = eth_refersh_buf;

    server.clear_stat(eth_shm_clear);
}
