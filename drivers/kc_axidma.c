#define pr_fmt(fmt)     "[driver] axidma:" fmt
#include <linux/dmaengine.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/dma-mapping.h>
#include <linux/slab.h>
#include <linux/cdev.h>
#include <linux/miscdevice.h>
#include <linux/device.h>
#include <linux/fs.h>
#include <linux/workqueue.h>
#include <linux/of_dma.h>
#include <linux/platform_device.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/wait.h>
#include <linux/time.h>
#include <asm/ioctl.h>
#include <asm/uaccess.h>

#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/of_platform.h>


#define TX_USE_SG 0
#define USE_ASYNC 0
#define BLOCK_FOREVER 0
#define SG_PERIOD_SIZE  (28672)

/*
 * module infomation
 */
MODULE_LICENSE("GPL v2");
MODULE_AUTHOR("kcl");
MODULE_DESCRIPTION("Linux driver for the axi dma");
MODULE_VERSION("ver0.1");

/*
 * data struct
 */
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

#define DMA_SET_MAGIC   0
#define DMA_SET_NUM     0
#define DMA_CMD_SET     _IOW(DMA_SET_MAGIC, DMA_SET_NUM, unsigned long)

#define DMA_GET_MAGIC   1
#define DMA_GET_NUM     1
#define DMA_CMD_GET     _IOWR(DMA_GET_MAGIC, DMA_GET_NUM, unsigned long)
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
    cmdGetEnum  en_cmdGet;
    cmdSetEnum  en_userSet;
    bool        b_update;
    uint16_t     index;
}cmdGetStr;
typedef struct
{
    dmaChannelDataStr       pstr_channelData;
    dma_addr_t              channelPhyAddr;
    struct miscdevice       misc_dev;
    struct dma_chan         *pstr_channel;
    dma_cookie_t            cookie;
    dma_addr_t              dmaHandle;
    u32                     direction;
    cmdGetStr               cmd;
    uint16_t                 buf_cnt;
    bool                    is_running;
    struct device           *dev;
#if USE_ASYNC
    struct fasync_struct    *async_queue;
#endif
    wait_queue_head_t       wait;
#if !BLOCK_FOREVER
    unsigned long           wait_time;
#endif
    atomic_t *health;
}dmaStr;
/* Low two bits: stopped, collecting, one full timeout, two full timeouts.
 * An epoch change invalidates sleeping readers across stop/start and data.
 * Only one receiver exists for each of the two named platform channels.
 */
static atomic_t kc_fft = ATOMIC_INIT(0);
static atomic_t kc_iq = ATOMIC_INIT(0);

static void kc_epoch(atomic_t *state, int active)
{
    int old, next;
    if (!state) return;
    do {
        old = atomic_read(state);
        next = (((unsigned int)old + 4u) & 0x7ffffffcu) | active;
    } while (atomic_cmpxchg(state, old, next) != old);
}

static void kc_frame(atomic_t *state)
{
    int old, next;
    if (!state) return;
    old = atomic_read(state);
    while (old & 3) {
        next = (((unsigned int)old + 4u) & 0x7ffffffcu) | 1;
        if (atomic_cmpxchg(state, old, next) == old) return;
        old = atomic_read(state);
    }
}

static void kc_expired(atomic_t *state, int snapshot)
{
    if (state && ((snapshot & 3) == 1 || (snapshot & 3) == 2))
        atomic_cmpxchg(state, snapshot, snapshot + 1);
}


static int kc_health_read(char *buf, const struct kernel_param *kp)
{
    return scnprintf(buf, PAGE_SIZE, "%d %d\n", atomic_read(&kc_fft), atomic_read(&kc_iq));
}
static const struct kernel_param_ops kc_health_ops = { .get = kc_health_read };
module_param_cb(capture_health, &kc_health_ops, NULL, 0444);


/*
 *function
 */

static struct timespec before;
static struct timespec after;
static bool kcaxidma_fillBuf(dmaStr *dma);
static void kcaxidma_callback(void * completion)
{
    dmaStr *dma = (dmaStr *)completion;


    if(++dma->cmd.index > dma->buf_cnt)
    {
        dma->cmd.index = 1;
    }
#if USE_ASYNC
    if(dma->async_queue != NULL)
    {
        kill_fasync(&dma->async_queue, SIGIO, POLL_IN);
    }
#endif
    kc_frame(dma->health);
    dma->cmd.b_update = true;
    //pr_info("finish index = %d\n", dma->cmd.index);
    if(dma->direction == DMA_DEV_TO_MEM)
    {
        wake_up_interruptible(&dma->wait);
    }
#if TX_USE_SG    
    else
    {
        kcaxidma_fillBuf(dma);
    }
#endif
    //getnstimeofday(&after);
    //printk("%ld\n", (unsigned long)(after.tv_sec - before.tv_sec) * 1000000000 + (after.tv_nsec - before.tv_nsec));
    //before = after;
}
static bool kcaxidma_fillBuf(dmaStr *dma)
{
    struct dma_async_tx_descriptor  *pstr_descBuf;
    enum dma_ctrl_flags en_flags = DMA_CTRL_ACK | DMA_PREP_INTERRUPT;
    uint32_t buf_len = dma->pstr_channelData.length;
    int i = 0;
    if(dma->direction == DMA_DEV_TO_MEM)
    {
        buf_len *= dma->buf_cnt;
    }

    dma->cmd.b_update = false;
    if(dma->cmd.en_userSet == EN_CMD_SET_START)
    {
        // pr_info("\nbuf_len = %d, period = %d, dir = %d, flag = %d, channel = %p, addr = %#x\n",
        //        buf_len, dma->pstr_channelData.length, dma->direction, en_flags, dma->pstr_channel,
        //        dma->dmaHandle);
#if TX_USE_SG    
        if(dma->direction == DMA_MEM_TO_DEV)
        {
            int period_cnt = buf_len / SG_PERIOD_SIZE;
            int period_remain = buf_len % SG_PERIOD_SIZE;
            int all_cnt = period_cnt + (period_remain ? 1 : 0);
            dma_addr_t current_addr = 0;

            //pr_info("cnt = %d, remain = %d, all_cnt = %d\n",
                    //period_cnt, period_remain, all_cnt);

            struct scatterlist sg[all_cnt];
            sg_init_table(sg, all_cnt);

            for(i = 0; i < period_cnt; i++)
            {
                current_addr = dma->dmaHandle + SG_PERIOD_SIZE * i;
                sg_set_page(&sg[i], pfn_to_page(PFN_DOWN(current_addr)),
                        SG_PERIOD_SIZE,
                        offset_in_page(current_addr));
                sg_dma_len(&sg[i]) = SG_PERIOD_SIZE;
                sg_dma_address(&sg[i]) = current_addr;
                //pr_info("sg -> %d = %#x\n", current_addr, sg_dma_len(&sg[i]));
            }
            if(period_remain)
            {
                current_addr = dma->dmaHandle + SG_PERIOD_SIZE * period_cnt;
                sg_set_page(&sg[period_cnt], pfn_to_page(PFN_DOWN(current_addr)),
                        period_remain,
                        offset_in_page(current_addr));
                sg_dma_len(&sg[period_cnt]) = period_remain;
                sg_dma_address(&sg[period_cnt]) = current_addr;
                //pr_info("sg -> %d = %#x\n", current_addr, sg_dma_len(&sg[period_cnt]));
            }

            pstr_descBuf = dmaengine_prep_slave_sg(dma->pstr_channel,
                    sg, all_cnt, dma->direction, en_flags);
        }
        else
        {
#endif            
            pstr_descBuf = dmaengine_prep_dma_cyclic(dma->pstr_channel,dma->dmaHandle, buf_len,
                    dma->pstr_channelData.length ,dma->direction,en_flags);
#if TX_USE_SG    
        }
#endif        

        dma->cmd.index = 0;
        if(!pstr_descBuf)
        {
            pr_err("dmaengine_prep_slave_cyclic buffer error!\n");
            goto errorOut;
        }
        pstr_descBuf->callback = kcaxidma_callback;
        pstr_descBuf->callback_param = dma;
        dma->cookie = dmaengine_submit(pstr_descBuf);
        if(dma_submit_error(dma->cookie))
        {
            pr_err("submit buffer error!\n");
            goto errorOut;
        }
        dma_async_issue_pending(dma->pstr_channel);
        dma->is_running = true;
    }

    return true;
errorOut:
    return false;
}
static bool kcaxidma_transferStr(dmaStr *dma)
{
    if(kcaxidma_fillBuf(dma) == false)
    {
        goto errorOut;
    }
    return true;

errorOut:
    return false;
}
static void kcaxidma_transfer(dmaStr *dma)
{
    dma->buf_cnt = dma->pstr_channelData.alloc_len / dma->pstr_channelData.length;
    // pr_info("one period length = %d, buf cnt = %d\n", dma->pstr_channelData.length, dma->buf_cnt);

    dma->dmaHandle = (dma_addr_t)dma->channelPhyAddr;

     if(kcaxidma_transferStr(dma) == false)
     {
        pr_err("start transfer failed!\n");
        return;
     }
}
/*
 *character device
 */
static int dmachar_open(struct inode * pstr_node,struct file *pstr_file)
{
    return 0;
}
#if USE_ASYNC
static int dmachar_fasync(int fd, struct file* filp, int mode)
{
    dmaStr *dma_user = container_of(filp->private_data, dmaStr, misc_dev);

    return fasync_helper(fd, filp, mode, &dma_user->async_queue);
}
#endif
static int dmachar_release(struct inode * pstr_node,struct file *pstr_file)
{
#if USE_ASYNC
    dmachar_fasync(-1, pstr_file, 0);
#endif
    return 0;
}
static void dmachar_free_mem(dmaStr* dma_user)
{
    if(dma_user->pstr_channelData.pbuf) {
        dmam_free_coherent(dma_user->dev,
                            dma_user->pstr_channelData.alloc_len,
                            dma_user->pstr_channelData.pbuf,
                            dma_user->channelPhyAddr);
        // pr_info("free dma len: %u\n", dma_user->pstr_channelData.alloc_len);

        dma_user->pstr_channelData.pbuf = NULL;
        dma_user->pstr_channelData.alloc_len = 0;                                                
    }
}
static long dmachar_ioctl(struct file *pstr_file,unsigned int cmd,unsigned long arg)
{
    long i32_return = 0;
    cmdClassEN  en_cmdClass = (cmdClassEN)cmd;
    dmaStr *dma_user = container_of(pstr_file->private_data, dmaStr, misc_dev);

    DECLARE_WAITQUEUE(data_wait, current);
    add_wait_queue(&dma_user->wait, &data_wait);

    switch(en_cmdClass)
    {
        case EN_CMD_CLASS_GET:
        {
            cmdGetStr   cmd_get ;
            if(copy_from_user(&cmd_get, (cmdGetStr *)arg, sizeof(cmdGetStr)) != 0)
            {
                pr_err("copy from user get failed!\n");
                i32_return = -1;
                goto out;
            }
            switch(cmd_get.en_cmdGet)
            {
                case EN_CMD_GET_STATUS:
                {
                    int snapshot = dma_user->health ? atomic_read(dma_user->health) : 0;
                    if(dma_user->cmd.b_update == false)
                    {
                        if(pstr_file->f_flags & O_NONBLOCK)
                        {
                            i32_return = -EAGAIN;
                            goto out;
                        }
                        #if BLOCK_FOREVER
                        __set_current_state(TASK_INTERRUPTIBLE);
                        schedule();
                        if(signal_pending(current))
                        {
                            i32_return = -ERESTARTSYS;
                            goto out;
                        }
                        #else
                        i32_return = wait_event_interruptible_timeout(dma_user->wait,
                                dma_user->cmd.b_update, dma_user->wait_time);

                        if(i32_return == 1)
                        {
                            pr_info("timeout and true!\n");
                        }
                        else if(i32_return == 0)
                        {
                            kc_expired(dma_user->health, snapshot);
                            pr_info("timeout and false~~~~~\n");
                        }
                        else if(i32_return == -ERESTARTSYS)
                        {
                            //pr_info("interrupted by a signal\n");
                        }
                        else
                        {
                            // pr_info("succedded!\n");
                            i32_return = 0;
                        }
                        #endif
                    }
                    if(dma_user->cmd.index == 0)
                    {
                        dma_user->cmd.index = 1;
                    }
                    if(copy_to_user((cmdGetStr *)arg, &dma_user->cmd, sizeof(cmdGetStr)) != 0)
                    {
                        pr_err("copy to user get failed!\n");
                    }
                    dma_user->cmd.b_update = false;
                }break;
                default:
                {
                    pr_err("get cmd get status [unknown]!\n");
                    i32_return = -1;
                    goto out;
                }
            }
        }break;
        case EN_CMD_CLASS_SET:
        {
            cmdSetStr user_set;
            if(copy_from_user(&user_set, (cmdSetStr *)arg, sizeof(cmdSetStr)) != 0)
            {
                pr_err("copy from user get failed!\n");
                i32_return = -1;
                goto out;
            }
            dma_user->cmd.en_userSet = user_set.en_cmdSet;

            switch(dma_user->cmd.en_userSet)
            {
                case EN_CMD_SET_START:
                {
                    kc_epoch(dma_user->health, 1);
                    kcaxidma_transfer(dma_user);

                }break;
                case EN_CMD_SET_STOP:
                {
                    kc_epoch(dma_user->health, 0);
                    // if(dma_user->is_running == true)
                    // {
                    //     dma_user->is_running = false;
                        dma_user->cmd.index = 0;
                        dmaengine_terminate_all(dma_user->pstr_channel);
                    // }
                }break;
                case EN_CMD_SET_RESET:
                {
                    kc_epoch(dma_user->health, 0);
                    if(dmaengine_pause(dma_user->pstr_channel) != 0)
                    {
                        pr_err("can not pause dmaengine!\n");
                    }
                }break;
                case EN_CMD_SET_ALLOC:
                {
                    dmachar_free_mem(dma_user);
                    // pr_info("alloc dma memory: %u\n", user_set.len);

                    dma_user->pstr_channelData.pbuf = (unsigned char*)dmam_alloc_coherent(dma_user->dev,
                            user_set.len,&dma_user->channelPhyAddr,GFP_KERNEL);

                    if(!dma_user->pstr_channelData.pbuf)
                    {
                        pr_err("DMA allocation error!\r\n");
                        i32_return = -1;
                        goto out;
                    }
                    dma_user->pstr_channelData.alloc_len = user_set.len;                    
                }break;
                case EN_CMD_SET_FREE:
                {
                    dmachar_free_mem(dma_user);
                }break;
                case EN_CMD_SET_PERIOD:
                {
                    dma_user->pstr_channelData.length = user_set.len;
                    // pr_info("set dma period len = %u\n", dma_user->pstr_channelData.length);
                }break;
                default:
                {
                    pr_info("get cmd set [unknown]\n");
                    i32_return = -1;
                    goto out;
                }
            }
        }break;
        default:
        {
            pr_info("unknown cmd class!\n");
            i32_return = -1;
            goto out;
        }
    }
out:
    remove_wait_queue(&dma_user->wait, &data_wait);
    set_current_state(TASK_RUNNING);
    return i32_return;
}
static int dmachar_mmap(struct file *pstr_file,struct vm_area_struct *vma)
{
    dmaStr *dma_user = container_of(pstr_file->private_data, dmaStr, misc_dev);

    return dma_mmap_coherent(dma_user->dev,vma,dma_user->pstr_channelData.pbuf,
                           dma_user->channelPhyAddr,vma->vm_end - vma->vm_start);

}
static struct file_operations dma_fops =
{
    .owner = THIS_MODULE,
    .open = dmachar_open,
    .release = dmachar_release,
    .unlocked_ioctl = dmachar_ioctl,
    .mmap = dmachar_mmap,
#if USE_ASYNC
    .fasync = dmachar_fasync,
#endif
};

static int kcaxidma_request_channel(dmaStr *dma_user, const char *request_name,
                                   struct device_node *of_node, 
                                   struct platform_device *pstr_dev)
{
    int returnVal = 0;

    if (!strcmp(request_name, "dma_fft_get")) dma_user->health = &kc_fft;
    if (!strcmp(request_name, "dma_demodu_get")) dma_user->health = &kc_iq;
    kc_epoch(dma_user->health, 0);
    dma_user->dev = &pstr_dev->dev;
    dma_user->pstr_channel = dma_request_slave_channel(&pstr_dev->dev, request_name);
    if(dma_user->pstr_channel == NULL)
    {
        pr_err("DMA channel request error!\n");
        returnVal =  -EINVAL;
        goto quick_out;
    }
    if((strcmp(request_name, "dma_fft_get") == 0) ||\
       (strcmp(request_name, "dma_demodu_get") == 0))
    {
        dma_user->direction = DMA_DEV_TO_MEM;
    }
    else if(strcmp(request_name, "dma_send") == 0)
    {
        dma_user->direction = DMA_MEM_TO_DEV;
    }
    else
    {
        dev_err(dma_user->dev, "can not get direction!\n");
        returnVal =  -EINVAL;
        goto quick_out;
    }

    if(dma_set_coherent_mask(&pstr_dev->dev,DMA_BIT_MASK(32)) != 0)
    {
        pr_err(" set memory address limit error!\n");
    }
    dma_user->wait_time = __msecs_to_jiffies(5000);

    dma_user->misc_dev.minor = MISC_DYNAMIC_MINOR;
    dma_user->misc_dev.name = request_name;
    dma_user->misc_dev.fops = &dma_fops;

    //! 申请注册一个杂散设备
    returnVal = misc_register(&dma_user->misc_dev);
    if(returnVal < 0)
    {
        pr_err("misc register error: %d\n", returnVal);
        returnVal =  -EINVAL;
        goto quick_out;
    }
    //! wait queue head
    init_waitqueue_head(&dma_user->wait);


quick_out:
    if (returnVal && dma_user->pstr_channel)
        dma_release_channel(dma_user->pstr_channel);
    return returnVal;
}

struct kcaxidma_group {
    unsigned int count;
    dmaStr *channels[0];
};

static void kcaxidma_release_group(struct kcaxidma_group *group)
{
    while (group->count) {
        dmaStr *dma = group->channels[--group->count];

        kc_epoch(dma->health, 0);
        misc_deregister(&dma->misc_dev);
        dma_release_channel(dma->pstr_channel);
    }
}

static int kcaxidma_probe(struct platform_device *pdev)
{
    struct device_node *node = pdev->dev.of_node;
    struct kcaxidma_group *group;
    const char *name;
    dmaStr *dma;
    int ret, i, count = of_property_count_strings(node, "dma-names");

    if (count < 1 || count > 16)
        return -EINVAL;
    group = devm_kzalloc(&pdev->dev, sizeof(*group) + count * sizeof(dma), GFP_KERNEL);
    if (!group)
        return -ENOMEM;
    for (i = 0; i < count; ++i) {
        ret = of_property_read_string_index(node, "dma-names", i, &name);
        if (ret)
            goto release;
        dma = devm_kzalloc(&pdev->dev, sizeof(*dma), GFP_KERNEL);
        if (!dma) {
            ret = -ENOMEM;
            goto release;
        }
        ret = kcaxidma_request_channel(dma, name, node, pdev);
        if (ret)
            goto release;
        group->channels[group->count++] = dma;
    }
    platform_set_drvdata(pdev, group);
    return 0;
release:
    kcaxidma_release_group(group);
    return ret;
}

static int kcaxidma_remove(struct platform_device *pdev)
{
    struct kcaxidma_group *group = platform_get_drvdata(pdev);

    platform_set_drvdata(pdev, NULL);
    kcaxidma_release_group(group);
    return 0;
}
static const struct of_device_id kcaxidma_of_ids[] =
{
    {.compatible = "kc,axi_dma",},
    {}
};
static struct platform_driver kcaxidma_driver =
{
    .driver =
    {
        .name = "kc_axidma",
        .owner = THIS_MODULE,
        .of_match_table = kcaxidma_of_ids,
    },
    .probe = kcaxidma_probe,
    .remove = kcaxidma_remove,
};
static int __init kcaxidma_init(void)
{
    return platform_driver_register(&kcaxidma_driver);
}
static void __exit kcaxidma_exit(void)
{
    platform_driver_unregister(&kcaxidma_driver);
}

module_init(kcaxidma_init);
module_exit(kcaxidma_exit);
