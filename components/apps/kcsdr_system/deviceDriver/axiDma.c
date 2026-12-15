#include "../debug.h"
#include "./axiDma.h"
#include "../sysCfg.h"
#include "../engine/engine.h"
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <asm/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <stdlib.h>
#include <sys/time.h>
#include <stdio.h>
#include "fpgaCtl.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DISABLE);

#define DISPLAY_IQBUF	0
#define DMA_RECV_USE_SIGNAL 0


#define DMA_SET_MAGIC   0
#define DMA_SET_NUM     0
#define DMA_CMD_SET     _IOW(DMA_SET_MAGIC, DMA_SET_NUM, unsigned long)

#define DMA_GET_MAGIC   1
#define DMA_GET_NUM     1
#define DMA_CMD_GET     _IOWR(DMA_GET_MAGIC, DMA_GET_NUM, unsigned long)

#define TIME_DEBUG   0
typedef enum
{
    EN_CMD_CLASS_SET = DMA_CMD_SET,
    EN_CMD_CLASS_GET = DMA_CMD_GET,
}cmdClassEN;
typedef enum
{
    EN_CMD_SET_START,
    EN_CMD_SET_STOP,
    EN_CMD_SET_RESET,
    EN_CMD_SET_ALLOC,
    EN_CMD_SET_FREE,
    EN_CMD_SET_PERIOD,
}cmdSetEnum;
typedef enum
{
    EN_CMD_GET_STATUS,
}cmdGetEnum;
typedef struct
{
    cmdSetEnum  en_cmdSet;
    uint32_t  len;
}cmdSetStr;
typedef struct
{
    bool        b_finished;
}cmdBufIndex;
typedef struct
{
    cmdGetEnum  en_cmdGet;
    cmdSetEnum  en_userSet;
    bool        b_update;
    uint16_t     index;
}cmdGetStr;


#define KCAXIDMA_BUFFER_SIZE                (2 * 1024 * 1024)
#define PL_DMA_TX_SIZE                      (65536 - 1)
#define PL_TX_DMA_ANALOG_ALLOC              (16 * 1024 * 1024)
#define PL_TX_DMA_FILE_ALLOC                (160 * 1024 * 1024)

#define MINIMUM_SEND_SIZE                   (128 * 4)

#define MAXIMUM_BUFFER_COUNT				(KCAXIDMA_BUFFER_SIZE / MINIMUM_SEND_SIZE)

typedef enum
{
    EN_KCAXIDMA_NORMAL,
    EN_KCAXIDMA_BUSY,
    EN_KCAXIDMA_TIMEOUT,
    EN_KCAXIDMA_ERROR,
}dmaErrorEnum;

typedef struct
{
    unsigned char*   pbuf;
    dmaErrorEnum    en_dmaError;
    unsigned int    length;
    uint32_t        alloc_len;
}dmaChannelDataStr;

struct ctrl{
    uint8_t *buf_index[MAXIMUM_BUFFER_COUNT];
    int     fd;
    bool    is_run;
    uint16_t index_size;
    uint16_t index_cnt;
    sem_t   once;
    sem_t   thread;
    dmaChannelDataStr data;
    pthread_t handle;
    dmaData   str_dma;
    bool    dma_status;
    pthread_mutex_t   mtx_ctl;
};

static struct
{
    struct ctrl fft;
    struct ctrl demodu;
    struct ctrl send;
}dma_ctrl;


struct axidmaFuncStr axidma;

static bool axidma_dma_alloc(int fd, struct ctrl *ctl, uint32_t alloc_size)
{
    cmdSetStr cmd_set;
    cmd_set.en_cmdSet = EN_CMD_SET_ALLOC;
    cmd_set.len = alloc_size;

    if(ioctl(fd, DMA_CMD_SET, &cmd_set) != 0)
    {
        log_error("can't alloc dma memory for %u bytes!\n", alloc_size);

        return false;
    }

    ctl->data.alloc_len = alloc_size;

    return true;
}
static bool axidma_dma_free(int fd, struct ctrl *ctl, uint32_t free_size) {
    cmdSetStr cmd_set;
    cmd_set.en_cmdSet = EN_CMD_SET_FREE;
    cmd_set.len = free_size;

    if (ioctl(fd, DMA_CMD_SET, &cmd_set) != 0) {
        log_error("can't free dma memory for %u bytes!\n", free_size);

        return false;
    }

    ctl->data.alloc_len = 0;

    return true;
}
static bool axidma_dma_period_set(struct ctrl *ctl, uint32_t period)
{
    cmdSetStr cmd_set;
    cmd_set.en_cmdSet = EN_CMD_SET_PERIOD;
    cmd_set.len = period;

    if(ioctl(ctl->fd, DMA_CMD_SET, &cmd_set) != 0)
    {
        log_error("can't set period for %u bytes!\n", period);

        return false;
    }

    ctl->data.length = period;
    ctl->index_size = ctl->data.alloc_len / ctl->data.length;

    return true;
}
static bool axidma_dmarequest(char *name,struct ctrl *ctl, uint32_t alloc_size, uint32_t period)
{

    bool b_return = true;
#if __SIZEOF_POINTER__ == 4
    ctl->fd = open(name,O_RDWR);
    if(ctl->fd < 1)
    {
        ERR("Unable to open DMA proxy device [%s] file!\n", name);
        b_return= false;
        goto out;
    }

    if(!axidma_dma_alloc(ctl->fd, ctl, alloc_size))
    {
        return false;
    }

    if(!axidma_dma_period_set(ctl, period))
    {
        return false;
    }

    ctl->data.pbuf = (unsigned char *)mmap(NULL,alloc_size,
            PROT_READ | PROT_WRITE,MAP_SHARED,ctl->fd,0);

    if(ctl->data.pbuf == MAP_FAILED)
    {
        ERR("Failed to mmap[%s]\n", name);
        b_return = false;
        goto out;
    }
    if(sem_init(&ctl->thread, 0, 0) != 0)
    {
        ERR("thread sem init error! [%s]\n", name);
    }

    for(uint16_t i = 0; i < MAXIMUM_BUFFER_COUNT; i++)
    {
        ctl->buf_index[i] = ctl->data.pbuf;
    }

	ctl->is_run = false;

    if(sem_init(&ctl->once, 0, 0) != 0)
    {
        ERR("sem init error!\n");
    }
out:
#endif
    return b_return;
}

static bool axidma_dmarelease(struct ctrl *ctl, uint32_t size) {
    bool ret = true;
    
    if (munmap(ctl->data.pbuf, size) != 0) {
        log_error("Can't unmap memory!\n");

        ret = false;
        goto quick_exit;
    }

    if (!axidma_dma_free(ctl->fd, ctl, size)) {
        log_error("Can't free dma memory!\n");

        ret = false;
        goto quick_exit;
    }

quick_exit:
    close(ctl->fd);

    return ret;
}

#if DMA_RECV_USE_SIGNAL
static void axidma_recv_handler(int num)
{

}
#endif

static bool axidma_dataInit(void)
{
    bool b_return = true;

    if(axidma_dmarequest("/dev/dma_fft_get", &dma_ctrl.fft, KCAXIDMA_BUFFER_SIZE,MINIMUM_SEND_SIZE) == false)
    {
        b_return = false;
    }
    if(axidma_dmarequest("/dev/dma_demodu_get", &dma_ctrl.demodu, KCAXIDMA_BUFFER_SIZE, 8000 * 8) == false)
    {
        b_return = false;
    }
    pthread_mutexattr_t attr = mutex_robust();    
    if(pthread_mutex_init(&dma_ctrl.fft.mtx_ctl, &attr) != 0)
    {
        ERR("mutex init error!\n");
    } 
    if(pthread_mutex_init(&dma_ctrl.demodu.mtx_ctl, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }         
    dma_ctrl.fft.str_dma.index = 1;
    dma_ctrl.demodu.str_dma.index = 1;
    return b_return;
}
static struct ctrl *axidma_get_ctrl(bool is_fft)
{
    if(is_fft == true)
    {
        return &dma_ctrl.fft;
    }
    return &dma_ctrl.demodu;
}
static sem_t * axidma_once(bool is_fft)
{
    struct ctrl *ctl = axidma_get_ctrl(is_fft);
    return &ctl->once;
}
static sem_t * axidma_thead_sem(bool is_fft)
{
    struct ctrl *ctl = axidma_get_ctrl(is_fft);
    return &ctl->thread;
}
#if TIME_DEBUG
static struct timeval start;
#endif
static void axidma_ref_time(void)
{
#if TIME_DEBUG    
    gettimeofday(&start, NULL);
#endif    
}
#if __SIZEOF_POINTER__ == 4  && !DMA_RECV_USE_SIGNAL 
static void * thread_fft_get(void *parameter)
{
    struct ctrl *ctl = (struct ctrl *)parameter;
    cmdGetStr    str_cmdGet;
    uint16_t  real_index = 0;
#if TIME_DEBUG
    
    struct timeval end;
    uint8_t   time_count = 0;

    gettimeofday(&start, NULL);
#endif
    while(1)
    {
        str_cmdGet.en_cmdGet = EN_CMD_GET_STATUS;
#if TIME_DEBUG
        gettimeofday(&start, NULL);
#endif 
        // INFO("get dma status\n");
        if(ioctl(ctl->fd,DMA_CMD_GET,&str_cmdGet) != 0)
        {
            ERR("dma thread: control error!\n");
            break;
        }

        //! bug: something causes index = 0, I have no idea why.
        if (str_cmdGet.index == 0) {
            log_warn("str_cmdGet.index = 0!\n");
            continue;
        }

        real_index = str_cmdGet.index - 1;
        //  INFO("get dma status done\n");
        ctl->str_dma.pbuf = ctl->data.pbuf + (uint32_t)ctl->data.length * (uint32_t)real_index;

#if TIME_DEBUG
        if(ctl->dma_status == true)
        {
            gettimeofday(&end, NULL);
            unsigned long timer = 1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec;
            if(++time_count > 0)
            {
                time_count = 0;
                DEBUG("bufok!,t = %lums, index = %d,cntl_index = %d, addr = %p, id = %d\n", timer / 1000, real_index,
                        ctl->index_cnt, ctl->str_dma.pbuf, pthread_self());
            }           
        }

#endif     
        ctl->buf_index[real_index] = ctl->str_dma.pbuf;
#if DISPLAY_IQBUF
        uint32_t *buf = (uint32_t *)ctl->str_dma.pbuf;
        for(uint32_t i = 0; i < ctl->data.length / 4 ; i++)
        {
            if((i + 1) % 10 == 0)
            {
                printf("\n");
            }
            printf("%d,", buf[i]);
        }
#endif
        if(ctl->dma_status == true)
        {
            uint16_t sem_cnt = 0;
            if(real_index > ctl->index_cnt)
            {
                sem_cnt = real_index - ctl->index_cnt;
            }
            else if(real_index < ctl->index_cnt)
            {
                sem_cnt = (ctl->index_size - ctl->index_cnt) + real_index;
            }
            else if(real_index == ctl->index_cnt)
            {
                // sem_cnt = ctl->index_size;
                ERR("dma buffer is overflow!, ctl = %p, id = %d\n",
                ctl, pthread_self());
            }
            if(sem_cnt > 1)
            {
                // INFO("dma index = %d, ctl->index_cnt = %d,post more semaphore : %d\n", 
                //     real_index, ctl->index_cnt,sem_cnt);
                uint16_t add_index = ctl->index_cnt;
                for(uint8_t i = 1; i < sem_cnt; i++)
                {
                    if(++add_index >= ctl->index_size)
                    {
                        add_index = 0;
                    }
                    ctl->str_dma.pbuf = ctl->data.pbuf + (uint32_t)ctl->data.length * (uint32_t)add_index;
                    ctl->buf_index[add_index] = ctl->str_dma.pbuf;
                }
            }
            ctl->index_cnt = real_index;
            
            for(uint8_t i = 0; i < sem_cnt; i++)
            {
                if(sem_post(&ctl->once) != 0)
                {
                    ERR("sem post error!\n");
                }
            }
        }
        //!!!!
        usleep(10);

		if(ctl->is_run == false)
		{
			goto outThread;
		}
    }
outThread:
    pthread_detach(ctl->handle);
    return (void *)0;
}
#endif
static bool axidma_data_control(bool is_fft, bool is_start)
{
    bool b_return = true;

    struct ctrl *ctl = axidma_get_ctrl(is_fft);
    cmdSetStr str_cmdSet;

    mutex_get(&ctl->mtx_ctl); 

    if(is_start == true)
    {
        if(ctl->dma_status == true)
        {
            goto quick_exit;
        }
        fpga.dma_rst(false, is_fft); 
        ctl->dma_status = true;
        str_cmdSet.en_cmdSet = EN_CMD_SET_START;
        ctl->index_cnt = ctl->index_size - 1;
        ctl->str_dma.index = 0;
        memset(ctl->buf_index, 0, MAXIMUM_BUFFER_COUNT);        
        INFO("dma data start\n");
        if(ioctl(ctl->fd,DMA_CMD_SET,&str_cmdSet) != 0)
        {
            ERR("dma : start/stop failed!\n");
            b_return = false;
        }         
    }
    else
    {
        if(ctl->dma_status == false)
        {
            goto quick_exit;
        }
        if(fpga.dma_status(is_fft))
        {
            fpga.dma_rst(false, is_fft); 
        }        
        ctl->dma_status = false;
        str_cmdSet.en_cmdSet = EN_CMD_SET_RESET;
        if(ioctl(ctl->fd,DMA_CMD_SET,&str_cmdSet) != 0)
        {
            ERR("dma : reset failed!\n");
            b_return = false;
        } 
        str_cmdSet.en_cmdSet = EN_CMD_SET_STOP;    
        if(ioctl(ctl->fd,DMA_CMD_SET,&str_cmdSet) != 0)
        {
            ERR("dma : start/stop failed!\n");
            b_return = false;
        }
        fpga.dma_rst(true, is_fft); 
    }
   
quick_exit:
    if(pthread_mutex_unlock(&ctl->mtx_ctl) != 0)
    {
        perror("unlock mutex failed!");
        ASSERT(0);
    }
    return b_return;
}
static bool axidma_start(bool is_fft)
{
    bool b_return = true;
#if __SIZEOF_POINTER__ == 4
    struct ctrl *ctl = axidma_get_ctrl(is_fft);

    if(ctl->is_run == true)
    {
        ERR("dma is already running!\n");
        b_return = false;
        goto out;
    }
    if(is_fft == false)
    {
        axidma.data_control(false, true);
    }

    // if(sem_init(&ctl->once, 0, 0) != 0)
    // {
    //     ERR("sem init error!\n");
    // }
#if !DMA_RECV_USE_SIGNAL
    pthread_attr_t  attr;

    attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO - 1);

	ctl->str_dma.index = 0;
    ctl->is_run = true;
    ctl->index_cnt = ctl->index_size - 1;
    if(pthread_create(&ctl->handle,&attr,thread_fft_get,ctl) != 0)
    {
        ERR("create iq get thread error!->%s\n", errorGet(errno));
        b_return = false;
		goto out;
    }   
#endif
	if(sem_post(&ctl->thread) != 0)
	{
		ERR("thread sem post error!\n");
	}

out:
#endif
    return b_return;
}
static int32_t axidma_buf_size(bool is_fft)
{
    struct ctrl *ctl = axidma_get_ctrl(is_fft);
    return ctl->data.length;
}
static bool axidma_stop(bool is_fft)
{
    bool b_return = true;
    struct ctrl *ctl = axidma_get_ctrl(is_fft);

	if(ctl->is_run == true)
    {
        if(pthread_cancel(ctl->handle) != 0)
        {
            ERR("can not stop IQ get thread->%s\n", errorGet(errno));
        }
        void *res;
        INFO("waiting for dma thread exit...\n");
        if(pthread_join(ctl->handle, &res))
        {
            perror("can not join dma sweep thread!");
        }      
         INFO("waiting for dma thread exit done.\n"); 
         while(sem_trywait(&ctl->once) == 0); 
        // if(sem_destroy(&ctl->once) != 0)
        // {
        //     ERR("sem destroy error!\n");
        // }
        ctl->is_run = false;
    }
    axidma_data_control(is_fft, false);

    return b_return;
}
/*
 *注意:目前仅允许一个客户端读,因为每读一次update位就会清除
 *需要修改机制来支持多种客户端同时读取
 */
static dmaData  axidma_buf_get(bool is_fft)
{
    struct ctrl *ctl = axidma_get_ctrl(is_fft);
    dmaData r_dma = ctl->str_dma;

	r_dma.pbuf = ctl->buf_index[ctl->str_dma.index];

    ctl->buf_index[ctl->str_dma.index] = NULL;
    if(r_dma.pbuf != NULL)
    {
        if(++ctl->str_dma.index >= ctl->index_size)
        {
            ctl->str_dma.index = 0;
        }
    }

    return r_dma;
}
static void axidma_period_set(bool is_fft, uint32_t period)
{
#if __SIZEOF_POINTER__ == 4    
    struct ctrl *ctl = axidma_get_ctrl(is_fft);
    bool start_again = false;
    if(ctl->is_run == true)
    {
        // axidma_stop(is_fft);
        axidma_data_control(is_fft, false);
        start_again = true;
    }

    axidma_dma_period_set(ctl, period * 4);

    if(start_again == true)
    {
        // axidma_start(is_fft);
        axidma_data_control(is_fft, true);
    }
#endif
}
static int32_t * axidma_send_buf(void)
{
    return (int32_t *)dma_ctrl.send.data.pbuf;
}
static uint32_t axidma_tx_size(uint32_t period_bytes)
{
    //make the period as more as enough
    int cnt = PL_DMA_TX_SIZE / period_bytes;

    if(cnt)
    {
        period_bytes *= cnt;
    }

    return period_bytes;
}
static void axidma_send_str(uint32_t period_bytes)
{
    if (period_bytes < 400) {
        log_warn("dma period set is too small: %u\n", period_bytes);
        return;
    }    
    if(!axidma_dma_period_set(&dma_ctrl.send, period_bytes)) {
        log_error("set tx period failed!\n");
        return;
    }
    
    dma_ctrl.send.data.length = period_bytes;

    log_debug("start tx dma: period bytes = %u\n", period_bytes);

    if(dma_ctrl.send.dma_status)
    {
        axidma.send_stop();
    }
    fpga.dma_rst(false, true);
    cmdSetStr str_cmdSet;
    
    str_cmdSet.en_cmdSet = EN_CMD_SET_START;
    if(ioctl(dma_ctrl.send.fd ,DMA_CMD_SET,&str_cmdSet) != 0)
    {
        ERR("dma : start/stop failed!\n");
    }
    dma_ctrl.send.dma_status = true;    
}
static void axidma_send_stop(void)
{
    if(!dma_ctrl.send.dma_status)
    {
        return;
    }
    if(fpga.dma_status(true))
    {
        fpga.dma_rst(false, true); 
    }
    cmdSetStr str_cmdSet;
    str_cmdSet.en_cmdSet = EN_CMD_SET_RESET;
    if(ioctl(dma_ctrl.send.fd,DMA_CMD_SET,&str_cmdSet) != 0)
    {
        ERR("dma : reset failed!\n");
    } 
    str_cmdSet.en_cmdSet = EN_CMD_SET_STOP;    
    if(ioctl(dma_ctrl.send.fd,DMA_CMD_SET,&str_cmdSet) != 0)
    {
        ERR("dma : start/stop failed!\n");
    } 
    dma_ctrl.send.dma_status = false;
    fpga.dma_rst(true, true);          
}
static bool axidma_status(bool is_fft)
{
    struct ctrl *ctl = axidma_get_ctrl(is_fft);

    return ctl->is_run;
}

static bool axidma_tx_mem(tx_alloc_t alloc_lev)
{
    if (alloc_lev >= TX_ALLOC_ANALOG) {
        log_debug("alloc tx memory: %d\n", alloc_lev == TX_ALLOC_ANALOG ? PL_TX_DMA_ANALOG_ALLOC : PL_TX_DMA_FILE_ALLOC);

        if (dma_ctrl.send.data.alloc_len) {
            log_warn("***************************\n");
            log_warn("tx dma buffer is not free!\n");

            axidma_tx_mem(TX_ALLOC_FREE);
        }

        if (axidma_dmarequest("/dev/dma_send", &dma_ctrl.send, 
        alloc_lev == TX_ALLOC_ANALOG ? PL_TX_DMA_ANALOG_ALLOC : PL_TX_DMA_FILE_ALLOC,
        8000 * 8) == false) {
            log_error("Can't request memory from tx dma!\n");

            return false;
        }
    } else {
        log_debug("free tx memory: %d\n", dma_ctrl.send.data.alloc_len);
        if (dma_ctrl.send.data.alloc_len &&
            !axidma_dmarelease(&dma_ctrl.send, dma_ctrl.send.data.alloc_len)) {
            log_error("Can't release tx dma!\n");

            return false;
        }
    }

    return true;
}

void axidma_strInit(void)
{
    axidma.dataInit = axidma_dataInit;
    axidma.start = axidma_start;
    axidma.buf_get = axidma_buf_get;
    axidma.buf_size = axidma_buf_size;
    axidma.stop = axidma_stop;
    axidma.once = axidma_once;
	axidma.thread_sem = axidma_thead_sem;
    axidma.period_set = axidma_period_set;
    axidma.data_control = axidma_data_control;
    axidma.ref_time = axidma_ref_time;
    axidma.status = axidma_status;
    axidma.send_buf = axidma_send_buf;
    axidma.send_str = axidma_send_str;
    axidma.send_stop = axidma_send_stop;
    axidma.tx_size =  axidma_tx_size;
    axidma.tx_mem = axidma_tx_mem;
}
