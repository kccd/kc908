/*  axi-i2s.c - The simplest kernel module.
 */

#define pr_fmt(fmt)     "[driver] i2s:"fmt

#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/interrupt.h>
#include <linux/dmaengine.h>
#include <linux/dma-mapping.h>
#include <linux/spinlock.h>

#include <linux/platform_device.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/of_platform.h>
#include <asm-generic/io.h>

#include <sound/core.h>
#include <sound/pcm.h>
#include <sound/pcm_params.h>
#include <sound/soc.h>
#include <sound/dmaengine_pcm.h>


/* Standard module information, edit as appropriate */
MODULE_LICENSE("GPL");
MODULE_AUTHOR("KCL.");
MODULE_DESCRIPTION("axi-i2s - it's used for pl i2s to audio");

#define DRIVER_NAME "axi-i2s"
//1 -> sg mode ; 0 -> circular mode
#define DMA_SG_MODE 1

#define DMA_SELF_BUFFER 1

#define DEBUG_VALUE_CHECK 0



struct i2s_dma{
    struct dma_chan                 *channel;
    struct dma_async_tx_descriptor  *tx_desc;
    dma_cookie_t                    cookie;
    uint32_t                        buf_bytes;
    uint32_t                        period_bytes;
    dma_addr_t                      phy_addr;
    unsigned char                   *vir_addr;
    enum dma_transfer_direction     direction;
    uint32_t                        current_send;
    uint32_t                        have_send;
};

struct i2s_dma_common{
    unsigned char                   *vir_addr;
    dma_addr_t                      phy_addr;
    uint32_t                        size;
};

struct axi_i2s {
    struct device                   *dev;
    struct i2s_dma                  dma_playback;
    struct i2s_dma                  dma_capture;
    struct i2s_dma_common           dma_common;
    struct snd_pcm_substream        *substream;
    struct tasklet_struct           tasklet;
    bool                            is_running;
    spinlock_t                      lock;
};
#define KCAXIDMA_BUFFER_SIZE        (4 * 12 * 1024)
typedef enum
{
    EN_KCAXIDMA_NORMAL,
    EN_KCAXIDMA_BUSY,
    EN_KCAXIDMA_TIMEOUT,
    EN_KCAXIDMA_ERROR,
}dmaErrorEnum;
typedef struct
{
    unsigned char   pbuf[KCAXIDMA_BUFFER_SIZE];
    dmaErrorEnum    en_dmaError;
    unsigned int    length;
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
}cmdSetEnum;
typedef enum
{
    EN_CMD_GET_STATUS,
}cmdGetEnum;
typedef struct
{
    cmdSetEnum  en_cmdSet;
}cmdSetStr;
typedef struct
{
    cmdGetEnum  en_cmdGet;
    cmdSetEnum  en_userSet;
    bool        b_update;
}cmdGetStr;
typedef struct
{
    dmaChannelDataStr       *pstr_channelData;
    dma_addr_t              channelPhyAddr;
    struct miscdevice       misc_dev;
    struct dma_chan         *pstr_channel;
    dma_cookie_t            cookie;
    dma_addr_t              dmaHandle;
    u32                     direction;
    cmdGetStr               cmd;
    uint8_t                 buf_cnt;
    bool                    is_running;
    struct device           *dev;
}dmaStr;
/**
 *  @brief DAI operation
 */
static int axi_i2s_trigger(struct snd_pcm_substream *substream, int cmd,
	struct snd_soc_dai *dai)
{
	struct axi_i2s *i2s = snd_soc_dai_get_drvdata(dai);
	unsigned int mask, val;

    pr_info("%s\n", __func__);
	if (substream->stream == SNDRV_PCM_STREAM_CAPTURE)
    {

    }
	else
    {

    }

	switch (cmd) {
	case SNDRV_PCM_TRIGGER_START:
	case SNDRV_PCM_TRIGGER_RESUME:
	case SNDRV_PCM_TRIGGER_PAUSE_RELEASE:
		val = mask;
		break;
	case SNDRV_PCM_TRIGGER_STOP:
	case SNDRV_PCM_TRIGGER_SUSPEND:
	case SNDRV_PCM_TRIGGER_PAUSE_PUSH:
		val = 0;
		break;
	default:
		return -EINVAL;
	}

	return 0;
}

//static int axi_i2s_hw_params(struct snd_pcm_substream *substream,
	//struct snd_pcm_hw_params *params, struct snd_soc_dai *dai)
//{
    //pr_info("%s\n", __func__);
	//struct axi_i2s *i2s = snd_soc_dai_get_drvdata(dai);

	//return 0;
//}

//static int axi_i2s_startup(struct snd_pcm_substream *substream,
	//struct snd_soc_dai *dai)
//{
    //pr_info("%s\n", __func__);
	//struct axi_i2s *i2s = snd_soc_dai_get_drvdata(dai);
	//int ret = 0;

	//return ret;
//}

//static void axi_i2s_shutdown(struct snd_pcm_substream *substream,
	//struct snd_soc_dai *dai)
//{
    //pr_info("%s\n", __func__);
	//struct axi_i2s *i2s = snd_soc_dai_get_drvdata(dai);

//}

static const struct snd_soc_dai_ops axi_i2s_dai_ops = {
	//.startup = axi_i2s_startup,
	//.shutdown = axi_i2s_shutdown,
	.trigger = axi_i2s_trigger,
	//.hw_params = axi_i2s_hw_params,
};

#define AXI_I2S_RATE    (SNDRV_PCM_RATE_8000 | SNDRV_PCM_RATE_16000 | SNDRV_PCM_RATE_32000 | SNDRV_PCM_RATE_48000 | SNDRV_PCM_RATE_96000)
#define AXI_I2S_FORMAT  (SNDRV_PCM_FMTBIT_S16_LE | SNDRV_PCM_FMTBIT_S24_LE | \
                         SNDRV_PCM_FMTBIT_S32_LE)

static struct snd_soc_dai_driver axi_i2s_dai = {
    .name = "axi-i2s-dai",
	.playback = {
        .stream_name = "Playback",
		.channels_min = 2,
		.channels_max = 2,
		.rates = AXI_I2S_RATE,
		.formats = AXI_I2S_FORMAT,
	},
	.capture = {
        .stream_name = "Capture",
		.channels_min = 2,
		.channels_max = 2,
		.rates = AXI_I2S_RATE,
		.formats = AXI_I2S_FORMAT,
	},
	.ops = &axi_i2s_dai_ops,
    .symmetric_rates = 1,
};

static const struct snd_soc_component_driver axi_i2s_component = {
	.name = "axi-i2s",
};

/**
 * @brief dma operation
 */
#define DMA_PERIOD_BYTES_MIN    (256)
#define DMA_PERIOD_BYTES_MAX    (10240)
#define DMA_PERIOD_COUNT_MIN    (4)
#define DMA_PERIOD_COUNT_MAX    (20)
#define DMA_BUFFER_SIZE         (DMA_PERIOD_BYTES_MAX * DMA_PERIOD_COUNT_MAX)
#define DMA_AUDIO_CHANNEL       (2)
static const struct snd_pcm_hardware i2s_pcm_hardware = {
    .info = SNDRV_PCM_INFO_INTERLEAVED,
    .formats = AXI_I2S_FORMAT,
    .rates = AXI_I2S_RATE,
    .channels_min = DMA_AUDIO_CHANNEL,
    .channels_max = DMA_AUDIO_CHANNEL,
    .period_bytes_min = DMA_PERIOD_BYTES_MIN,
    .period_bytes_max = DMA_PERIOD_BYTES_MAX,
    .periods_min = DMA_PERIOD_COUNT_MIN,
    .periods_max = DMA_PERIOD_COUNT_MAX,
    .buffer_bytes_max = DMA_BUFFER_SIZE,
    .fifo_size = 0,
};
static struct axi_i2s *i2s_data_get(struct snd_pcm_substream *ss)
{
	struct device *card_dev = ss->pcm->card->dev;
    struct snd_soc_card *soc_card = card_dev->driver_data;
    struct device_node *platform_node = soc_card->dai_link->platform_of_node;
    struct device *dev = &of_find_device_by_node(platform_node)->dev;
    struct axi_i2s *i2s = dev_get_drvdata(dev);

    i2s->dev = dev;

    return i2s;
}
static struct dma_chan *i2s_dma_rx_channel_get(struct axi_i2s *i2s)
{
    struct dma_chan *chan = NULL;
    struct device *dev = NULL;
    dmaStr *dma = NULL;
    struct device_node *platform_node = of_find_node_by_name(NULL,
            "dma_demodu");
    if(platform_node == NULL)
    {
        pr_err("can not find node through name dma_demodu\n");
        goto quick_out;
    }
    //pr_info("full name = %s\n", of_node_full_name(platform_node));
    dev = &of_find_device_by_node(platform_node)->dev;
    //pr_info("dev name = %s\n", dev_name(dev));
    dma = dev_get_drvdata(dev);
    chan = dma->pstr_channel;

quick_out:
    return chan;
}
static int i2s_pcm_open(struct snd_pcm_substream *ss)
{
    struct axi_i2s *i2s = i2s_data_get(ss);
    int ret = 0;

    pr_info("%s\n", __func__);
    if(ss->stream == SNDRV_PCM_STREAM_PLAYBACK)
    {
        if((i2s->dma_playback.channel = dma_request_slave_channel(i2s->dev, "dma_playback")) == NULL)
        {
            dev_err(i2s->dev, "dma request playback channel failed!\n");
            ret = -EINVAL;
            goto quick_out;
        }
    }
    else
    {
        //if((i2s->dma_capture.channel = dma_request_slave_channel(i2s->dev, "dma_capture")) == NULL)
        //{
            //dev_err(i2s->dev, "dma request capture channel failed!\n");
            //ret = -EINVAL;
            //goto quick_out;
        //}

        if((i2s->dma_capture.channel = i2s_dma_rx_channel_get(i2s)) == NULL)
        {
            dev_err(i2s->dev, "dma request capture channel failed!\n");
            ret = -EINVAL;
            goto quick_out;
        }
    }

    i2s->substream = ss;

    snd_soc_set_runtime_hwparams(ss, &i2s_pcm_hardware);

    struct i2s_dma *dma_stream = NULL;

    if(ss->stream == SNDRV_PCM_STREAM_PLAYBACK)
    {
        dma_stream = &i2s->dma_playback;
        dma_stream->direction = DMA_MEM_TO_DEV;
    }
    else
    {
        dma_stream = &i2s->dma_capture;
        dma_stream->direction = DMA_DEV_TO_MEM;
    }
quick_out:
	return ret;
}

static int i2s_pcm_close(struct snd_pcm_substream *ss)
{
    struct axi_i2s *i2s = i2s_data_get(ss);

    pr_info("%s\n", __func__);
    if(ss->stream == SNDRV_PCM_STREAM_PLAYBACK)
    {
        dma_release_channel(i2s->dma_playback.channel);
    }
    else
    {
        //dma_release_channel(i2s->dma_capture.channel);
    }
	return 0;
}

static int i2s_pcm_prepare(struct snd_pcm_substream *ss)
{
    struct axi_i2s *i2s = i2s_data_get(ss);
    struct snd_pcm_runtime *rt = ss->runtime;
    struct i2s_dma *dma_stream = NULL;

    if(ss->stream == SNDRV_PCM_STREAM_PLAYBACK)
    {
        dma_stream = &i2s->dma_playback;
        dma_stream->direction = DMA_MEM_TO_DEV;
    }
    else
    {
        dma_stream = &i2s->dma_capture;
        dma_stream->direction = DMA_DEV_TO_MEM;
    }
    dma_stream->buf_bytes = snd_pcm_lib_buffer_bytes(ss);
    dma_stream->period_bytes = snd_pcm_lib_period_bytes(ss);
    dma_stream->phy_addr = rt->dma_addr;
    dma_stream->vir_addr = rt->dma_area;
    i2s->is_running = false;

	return 0;
}

static void i2s_dma_callback(void *completion)
{
    struct axi_i2s *i2s = completion;
    struct snd_pcm_substream *ss = i2s->substream;
    struct i2s_dma *dma_stream = NULL;
    if(ss->stream == SNDRV_PCM_STREAM_PLAYBACK)
    {
        dma_stream = &i2s->dma_playback;
    }
    else
    {
        dma_stream = &i2s->dma_capture;
    }

    dma_stream->have_send += dma_stream->current_send;
    //pr_info("dma callback -> %d!\n", dma_stream->have_send);
    snd_pcm_period_elapsed(i2s->substream);
#if DMA_SG_MODE
    tasklet_schedule(&i2s->tasklet);
#endif
}

static int dma_trigger_once(struct axi_i2s *i2s)
{
    int ret = 0;
    struct snd_pcm_substream *ss = i2s->substream;
    struct i2s_dma *dma_stream = NULL;
    enum dma_ctrl_flags flags = DMA_CTRL_ACK | DMA_PREP_INTERRUPT;

    if(ss->stream == SNDRV_PCM_STREAM_PLAYBACK)
    {
        dma_stream = &i2s->dma_playback;
    }
    else
    {
        dma_stream = &i2s->dma_capture;
    }

    if(dma_stream->have_send == dma_stream->buf_bytes)
    {
        dma_stream->have_send = 0;
    }

    uint32_t remain_bytes = dma_stream->buf_bytes - dma_stream->have_send;
    if(remain_bytes >= dma_stream->period_bytes)
    {
        dma_stream->current_send = dma_stream->period_bytes;
    }
    else
    {
        dma_stream->current_send = remain_bytes;
    }
    //dev_info(i2s->dev,"trigger byte: %d\n", dma_stream->current_send);

#if DMA_SG_MODE
    struct scatterlist sg;
    sg_init_table(&sg, 1);

    dma_addr_t buf_addr = dma_stream->phy_addr + dma_stream->have_send;
#if DEBUG_VALUE_CHECK
    uint32_t *buf = (uint32_t *)(dma_stream->vir_addr + dma_stream->have_send);
    uint32_t i;
    uint32_t str = buf[0];
    //printk(KERN_INFO "\naddr -> %p, phy = %d, tr = %d\n", buf, buf_addr, virt_to_phys(buf));
    for(i = 0; i < dma_stream->period_bytes / 4; i++)
    {
        //if(buf[i] != str)
        //{
            //printk(KERN_INFO "buf = %8x != str = %8x, index = %d", buf[i], str, i);
        //}
        //str += 0x10001;
        //if(str > 0x90009)
        //{
            //str = 0;
        //}
        //printk(KERN_INFO "%4d --> %8x\n", i, buf[i]);
        printk(KERN_INFO "%d ", buf[i]);
    }
#endif

    sg_set_page(&sg, pfn_to_page(PFN_DOWN(buf_addr)),
            dma_stream->current_send,
            offset_in_page(buf_addr));
    sg_dma_len(&sg) = dma_stream->current_send;
    sg_dma_address(&sg) = buf_addr;
    dma_stream->tx_desc = dmaengine_prep_slave_sg(dma_stream->channel,
        &sg, 1, dma_stream->direction, flags);
    if (!dma_stream->tx_desc) {
        dev_err(i2s->dev, "Failed to allocate a dma descriptor\n");
        return -ENOMEM;
    }
#else
    dma_stream->tx_desc = dmaengine_prep_dma_cyclic(dma_stream->channel,
            dma_stream->phy_addr, dma_stream->buf_bytes,
            dma_stream->period_bytes, dma_stream->direction,
            flags);
    if (!dma_stream->tx_desc) {
        dev_err(i2s->dev, "Failed to allocate a dma descriptor\n");
        return -ENOMEM;
    }
#endif
    dma_stream->tx_desc->callback = i2s_dma_callback;
    dma_stream->tx_desc->callback_param = i2s;
    dma_stream->cookie = dmaengine_submit(dma_stream->tx_desc);
    if(dma_submit_error(dma_stream->cookie))
    {
        dev_err(i2s->dev, "submit dma failed!\n");
        ret = -EINVAL;
        goto quick_out;
    }
    dma_async_issue_pending(dma_stream->channel);
quick_out:
    return ret;
}
static void dma_start(struct axi_i2s *i2s)
{
    struct snd_pcm_substream *ss = i2s->substream;
    struct i2s_dma *dma_stream = NULL;

    if(ss->stream == SNDRV_PCM_STREAM_PLAYBACK)
    {
        dma_stream = &i2s->dma_playback;
    }
    else
    {
        dma_stream = &i2s->dma_capture;
    }
    dma_stream->current_send = 0;
    dma_stream->have_send = 0;
    i2s->is_running = true;
    tasklet_schedule(&i2s->tasklet);
}
static void dma_stop(struct axi_i2s *i2s)
{
    struct snd_pcm_substream *ss = i2s->substream;
    struct i2s_dma *dma_stream = NULL;

    if(ss->stream == SNDRV_PCM_STREAM_PLAYBACK)
    {
        dma_stream = &i2s->dma_playback;
    }
    else
    {
        dma_stream = &i2s->dma_capture;
    }
    spin_lock(&i2s->lock);
    i2s->is_running = false;
    dmaengine_terminate_all(dma_stream->channel);
    spin_unlock(&i2s->lock);
}

static int i2s_pcm_trigger(struct snd_pcm_substream *ss, int cmd)
{
    int ret = 0;
    struct axi_i2s *i2s = i2s_data_get(ss);

    switch(cmd)
    {
        case SNDRV_PCM_TRIGGER_START:
            {
                dma_start(i2s);
            }break;
        case SNDRV_PCM_TRIGGER_STOP:
            {
                dma_stop(i2s);
            }break;
        default:
            dev_err(i2s->dev, "unsupported cmd = %d\n", cmd);
            ret = -EINVAL;
    }

quick_out:
	return ret;
}

static void dma_task_let(unsigned long i2s_addr)
{
    struct axi_i2s *i2s = (struct axi_i2s *)i2s_addr;
    unsigned long flags = 0;

    spin_lock_irqsave(&i2s->lock, flags);
    if(i2s->is_running == true)
    {
        dma_trigger_once(i2s);
    }
    else
    {
        pr_info("tasklet stop!\n");
    }
    spin_unlock_irqrestore(&i2s->lock, flags);
}

/*
 * So far only resolution of one period is supported, subject to extending the
 * dmangine API
 */
static snd_pcm_uframes_t i2s_pcm_pointer_dma(struct snd_pcm_substream *ss)
{
    struct axi_i2s *i2s = i2s_data_get(ss);
    struct i2s_dma *dma_stream = NULL;
	struct snd_pcm_runtime *rt = ss->runtime;
    snd_pcm_uframes_t   frame_index = 0;

    if(ss->stream == SNDRV_PCM_STREAM_PLAYBACK)
    {
        dma_stream = &i2s->dma_playback;
    }
    else
    {
        dma_stream = &i2s->dma_capture;
    }

    if(dma_stream->have_send >= dma_stream->buf_bytes)
    {
        dma_stream->have_send = 0;
    }

	frame_index =  bytes_to_frames(rt, dma_stream->have_send);
    //dev_info(i2s->dev, "return addr = %d, frame = %d\n", dma_stream->have_send, frame_index);

    return frame_index;
}

static int i2s_pcm_new(struct snd_soc_pcm_runtime *rtd)
{
    int ret = 0;
    struct snd_pcm *pcm = rtd->pcm;
	struct snd_card *card = rtd->card->snd_card;

    pr_info("%s\n", __func__);

#if DMA_SELF_BUFFER
    struct device * dev = rtd->platform->dev;
    struct axi_i2s *i2s = dev->driver_data;
    pr_info("i2s ->addr = %p\n", i2s);
    i2s->dma_common.size = DMA_BUFFER_SIZE;
    i2s->dma_common.vir_addr = (unsigned char *)dmam_alloc_coherent(dev,
            i2s->dma_common.size, &i2s->dma_common.phy_addr, GFP_KERNEL);
    if(i2s->dma_common.vir_addr == NULL)
    {
        dev_err(dev,"can not prealloc dma buffer\n");
        ret = -ENOMEM;
        goto quick_out;
    }
#else
    if((ret = snd_pcm_lib_preallocate_pages_for_all(pcm,
                    SNDRV_DMA_TYPE_CONTINUOUS, snd_dma_continuous_data(GFP_KERNEL),
                    DMA_BUFFER_SIZE, DMA_BUFFER_SIZE)) != 0)
    {
        dev_err(card->dev,"can not prealloc dma buffer\n");
        ret = -ENOMEM;
        goto quick_out;
    }
#endif

quick_out:
	return ret;
}

static void i2s_pcm_free(struct snd_pcm *pcm)
{
    pr_info("%s\n", __func__);
}
static int i2s_pcm_hw_params(struct snd_pcm_substream *ss,
			     struct snd_pcm_hw_params *hw_params)
{
    struct axi_i2s *i2s = i2s_data_get(ss);
	struct device *dev = ss->pcm->card->dev;
    struct snd_pcm_runtime *rt = ss->runtime;
    struct snd_dma_buffer  *dmab = rt->dma_buffer_p;
    int ret  = 0;
    pr_info("%s\n", __func__);
#if DMA_SELF_BUFFER
    if(dmab == NULL)
    {
        if((dmab = kzalloc(sizeof(struct snd_dma_buffer), GFP_KERNEL)) == NULL)
        {
            dev_err(dev, "can not alloc dmab buffer!\n");
            ret = -ENOMEM;
            goto quick_out;
        }
    }
    dmab->dev = ss->dma_buffer.dev;
    dmab->bytes = params_buffer_bytes(hw_params);
    if(dmab->bytes > i2s->dma_common.size)
    {
        dev_err(dev, "request memory is larger than dma common have\n");
        ret = -ENOMEM;
        goto quick_out;
    }

    dmab->area = i2s->dma_common.vir_addr;
    dmab->addr = i2s->dma_common.phy_addr;
    if(dmab->area == NULL)
    {
        dev_err(dev, "can not alloc dma buffer!\n");
        ret = -ENOMEM;
        goto quick_out;
    }

    rt->dma_buffer_p = dmab;
    rt->dma_area = dmab->area;
    rt->dma_addr = dmab->addr;
    rt->dma_bytes = dmab->bytes;
#else
    if((ret = snd_pcm_lib_malloc_pages(ss, params_buffer_bytes(hw_params))) < 0)
    {
        dev_err(dev, "malloc pages failed, ret = %d, size = %d\n", ret,
                params_buffer_bytes(hw_params));
        ret = -EINVAL;
    }
#endif
    if(rt->dma_addr == 0)
    {
        rt->dma_addr = virt_to_phys(rt->dma_area);
    }
quick_out:
	return ret;
}

static int i2s_pcm_hw_free(struct snd_pcm_substream *ss)
{
    pr_info("%s\n", __func__);
#if DMA_SELF_BUFFER
    struct snd_pcm_runtime *rt = ss->runtime;
    struct snd_dma_buffer  *dmab = rt->dma_buffer_p;

    kfree(dmab);
    return 0;
#else
	return snd_pcm_lib_free_pages(ss);
#endif
}
static struct snd_pcm_ops i2s_pcm_ops = {
	.open		= i2s_pcm_open,
	.close		= i2s_pcm_close,
	.hw_params	= i2s_pcm_hw_params,
	.hw_free	= i2s_pcm_hw_free,
	.prepare	= i2s_pcm_prepare,
	.trigger	= i2s_pcm_trigger,
	.pointer	= i2s_pcm_pointer_dma,
};
struct snd_soc_platform_driver i2s_platform = {
	.ops			= &i2s_pcm_ops,
	.pcm_new	= i2s_pcm_new,
	.pcm_free	= i2s_pcm_free,
};
/**
 * @brief driver probe and remove
 */
static int axi_i2s_probe(struct platform_device *pdev)
{
	struct axi_i2s *i2s;
    int rc = 0;

	i2s = devm_kzalloc(&pdev->dev, sizeof(*i2s), GFP_KERNEL);
	if (i2s == NULL)
    {
        dev_err(&pdev->dev, "alloc memory failed!\n");
		rc =  -ENOMEM;
        goto quick_out;
    }
    tasklet_init(&i2s->tasklet, dma_task_let,(unsigned long)i2s);
    spin_lock_init(&i2s->lock);

	platform_set_drvdata(pdev, i2s);
    dev_set_drvdata(&pdev->dev, i2s);


    pr_info("i2s ->addr = %p\n", i2s);
	rc = devm_snd_soc_register_component(&pdev->dev, &axi_i2s_component,
					 &axi_i2s_dai, 1);
	if (rc)
    {
        dev_err(&pdev->dev, "can not register component\n");
		goto quick_out;
    }
	rc = devm_snd_soc_register_platform(&pdev->dev, &i2s_platform);
	if (rc < 0)
    {
        dev_err(&pdev->dev, "can not register platform\n");
        goto quick_out;
    }
quick_out:
	return rc;
}

static int axi_i2s_remove(struct platform_device *pdev)
{

	return 0;
}

#ifdef CONFIG_OF
static struct of_device_id axi_i2s_of_match[] = {
	{ .compatible = "zynq,axi-i2s", },
	{ /* end of list */ },
};
MODULE_DEVICE_TABLE(of, axi_i2s_of_match);
#else
# define axi_i2s_of_match
#endif


static struct platform_driver axi_i2s_driver = {
	.driver = {
		.name = DRIVER_NAME,
		.owner = THIS_MODULE,
		.of_match_table	= axi_i2s_of_match,
	},
	.probe		= axi_i2s_probe,
	.remove		= axi_i2s_remove,
};

static int __init axi_i2s_init(void)
{
    pr_info("module initialize\n");
	return platform_driver_register(&axi_i2s_driver);
}


static void __exit axi_i2s_exit(void)
{
    pr_info("module exit\n");
	platform_driver_unregister(&axi_i2s_driver);
}

module_init(axi_i2s_init);
module_exit(axi_i2s_exit);

