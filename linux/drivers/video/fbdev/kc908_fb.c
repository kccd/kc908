/**
 * @brief 基于zynq vdma 的 framebuffer 驱动
 */
#define pr_fmt(fmt)     "[driver] boardfb:" fmt

#define USE_VTC 0

#include <linux/device.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/mm.h>
#include <linux/fb.h>
#include <linux/init.h>
#include <linux/dma-mapping.h>
#include <linux/slab.h>
#include <linux/io.h>

#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/of_platform.h>

#include <linux/dmaengine.h>
#include <linux/dma-mapping.h>
#include <linux/dma/xilinx_dma.h>
//#include <drivers/media/platform/xilinx/xilinx-vtc.h>
#if USE_VTC
#include <linux/xilinx-vtc.h>
#endif
#include <linux/delay.h>
#include <linux/kthread.h>
#include <linux/of_dma.h>
#include <linux/platform_device.h>
#include <linux/random.h>
#include <linux/slab.h>
#include <linux/wait.h>
#include <linux/linux_logo.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("kcmetercec");
MODULE_DESCRIPTION("boardfb - zynq framebuffer driver with vdma");

#define DRIVER_NAME "boardfb"

/**
 * @brief 此驱动默认只支持RGBA8888(8880)格式
 */
#define BYTES_PER_PIXEL     (4)
#define BITS_PER_PIXEL       (BYTES_PER_PIXEL * 8)
#define RED_SHIFT           (16)
#define GREEN_SHIFT         (8)
#define BLUE_SHIFT          (0)
#define PALETTE_ENTRIES_NO  (16)


/**
 * @brief 从设备树获取的配置
 */
struct boardfb_platform_data{
    uint32_t    u32_xres;
    uint32_t    u32_yres;
    uint32_t    u32_xvirt;
    uint32_t    u32_yvirt;
    uint32_t    u32_height;
    uint32_t    u32_width;
};

/**
 * @beirf 参考 skeletonfb.c 所使用的默认设置
 */
static struct fb_fix_screeninfo boardfb_fix = {
    .id =       "kcl",
    .type = FB_TYPE_PACKED_PIXELS,
    .visual = FB_VISUAL_PSEUDOCOLOR,
    .xpanstep = 1,
    .ypanstep = 1,
    .ywrapstep = 1,
    .accel = FB_ACCEL_NONE,
};
/**
 * @brief 设置显示器的显示格式
 */

static struct fb_var_screeninfo boardfb_var = {
    .bits_per_pixel = BITS_PER_PIXEL,

    .red =      {RED_SHIFT, 8, 0},
    .green =    {GREEN_SHIFT, 8, 0},
    .blue =     {BLUE_SHIFT, 8, 0},
    .transp =   {0, 0, 0},

    .activate = FB_ACTIVATE_NOW
};

/**
 * @brief 驱动数据结构体
 */
struct boardfb_drvdata{
    struct fb_info  str_info;       /// 包括framebuffer设备的全部信息
    phys_addr_t     u32_regsPhys;   /// 控制寄存器的物理地址
    void __iomem    *p_regsVirt;    /// 控制寄存器的虚拟地址
    dma_addr_t      u32_fbPhys;     /// framebuffer 物理地址
    void            *p_fbVirt;      /// framebuffer 虚拟地址
    uint32_t        u32_pseudoPalette[PALETTE_ENTRIES_NO]; ///调色板
    struct dma_chan *str_dmaChannel;
    struct completion str_cmp;
    dma_cookie_t    str_dmaCookie;
    dma_addr_t      dmaHandle;
    struct mutex vdma_lock;
    bool vdma_running;
#if USE_VTC
    struct xvtc_device *pstr_vtc;
    struct xvtc_config  str_vtcCfg;
#endif
};

static int boardfb_display(bool b_on, struct boardfb_drvdata *pstr_drvData);
static int boardfb_blank(int blank_mode, struct fb_info *fbi)
{
    struct boardfb_drvdata *pstr_drvData = container_of(fbi, struct boardfb_drvdata, str_info);
    switch(blank_mode)
    {
        case FB_BLANK_NORMAL:
            {
                return boardfb_display(true, pstr_drvData);
            }
        case FB_BLANK_POWERDOWN:
            {
                return boardfb_display(false, pstr_drvData);
            }
        default:break;

    }
    return 0;
}
static int boardfb_setcolreg(unsigned regno, unsigned red, unsigned green, unsigned blue, unsigned transp, struct fb_info *fbi)
{
    u32 *palettle = fbi->pseudo_palette;

    if(regno >= PALETTE_ENTRIES_NO)
    {
        return -EINVAL;
    }
    if(fbi->var.grayscale)
    {
        red = green = blue = (red * 77 + green * 151 + blue * 28 + 127) >> 8;
    }

    red >>= 8;
    green >>= 8;
    blue >>= 8;
    palettle[regno] = (red << RED_SHIFT) | (green << GREEN_SHIFT) | (blue << BLUE_SHIFT);

    return 0;
}

static struct fb_ops boardfb_ops =
{
    .owner      = THIS_MODULE,
    .fb_setcolreg = boardfb_setcolreg,
    .fb_fillrect = cfb_fillrect,
    .fb_copyarea = cfb_copyarea,
    .fb_imageblit = cfb_imageblit,
    .fb_blank = boardfb_blank,
};

/**
 * @brief get platform data
 */
static int boardfb_platformData_get(struct device *pstr_dev, struct boardfb_platform_data *pstr_platform)
{
    uint32_t                  u32_dataBuf[2];

    if(of_property_read_u32_array(pstr_dev->of_node, "resolution", u32_dataBuf, 2) != 0)
    {
        dev_err(pstr_dev, "can not get <resolution>");
        return -EIO;
    }
    pstr_platform->u32_xres = u32_dataBuf[0];
    pstr_platform->u32_yres = u32_dataBuf[1];

    if(of_property_read_u32_array(pstr_dev->of_node, "virtual-resolution", u32_dataBuf, 2) != 0)
    {
        dev_err(pstr_dev, "can not get <virtual resolution>");
        return -EIO;
    }
    pstr_platform->u32_xvirt = u32_dataBuf[0];
    pstr_platform->u32_yvirt = u32_dataBuf[1];

    if(of_property_read_u32_array(pstr_dev->of_node, "phys-size", u32_dataBuf, 2) != 0)
    {
        dev_err(pstr_dev, "can not get <phys-size>");
        return -EIO;
    }
    pstr_platform->u32_height = u32_dataBuf[0];
    pstr_platform->u32_width = u32_dataBuf[1];

    pr_info("get display resolution is %u:%u, \nthe virtual resolution is %u:%u, \nphys: %u:%u\n",
            pstr_platform->u32_xres, pstr_platform->u32_yres,
            pstr_platform->u32_xvirt, pstr_platform->u32_yvirt,
            pstr_platform->u32_height, pstr_platform->u32_width);

    return 0;
}
/**
 * @brief set driver data
 */
static int boardfb_vdmaInit(struct platform_device *pdev, struct boardfb_drvdata *pstr_drvData);
static void boardfb_show_logo(struct platform_device *pdev);
#if USE_VTC
static int boardfb_vtcInit(struct platform_device *pdev, struct boardfb_drvdata *pstr_drvData);
#endif
extern void fpgaCtl_lcd_init(void);
extern void kc908_display_clock_ready(bool fallback);
static int boardfb_driverData_set(struct platform_device *pdev,
        struct boardfb_drvdata *pstr_drvData, struct boardfb_platform_data *pstr_platform)
{
    struct device                   *pstr_dev = &pdev->dev;
    uint32_t u32_fbSize = pstr_platform->u32_xvirt * pstr_platform->u32_yvirt * BYTES_PER_PIXEL;
    int             rc;
    /// allocate the framebuffer memory
    if(dma_set_coherent_mask(pstr_dev,DMA_BIT_MASK(32)) != 0)
    {
        dev_err(pstr_dev," set memory address limit error!\n");
        return -1;
    }
    pstr_drvData->p_fbVirt = dmam_alloc_coherent(pstr_dev, PAGE_ALIGN(u32_fbSize),
            &pstr_drvData->u32_fbPhys, GFP_KERNEL);
    if(pstr_drvData->p_fbVirt == NULL)
    {
        dev_err(pstr_dev, "can not allocate frame buffer memory\n");
        return -ENOMEM;
    }
    // dev_info(pstr_dev, "allocated the framebuffer virtual address -> %#x\nphy address -> %#x\n",
    //         pstr_drvData->p_fbVirt,
    //         pstr_drvData->u32_fbPhys);
    ///clear (turn to black) the framebuffer
    // memset(pstr_drvData->p_fbVirt, 0xff, u32_fbSize);
    /// fill struct fb_info
    pstr_drvData->str_info.device = pstr_dev;
    pstr_drvData->str_info.screen_base = (void __iomem *)pstr_drvData->p_fbVirt;
    pstr_drvData->str_info.fbops = &boardfb_ops;
    pstr_drvData->str_info.fix = boardfb_fix;
    pstr_drvData->str_info.fix.smem_start = pstr_drvData->u32_fbPhys;
    pstr_drvData->str_info.fix.smem_len = u32_fbSize;
    pstr_drvData->str_info.fix.line_length = pstr_platform->u32_xvirt * BYTES_PER_PIXEL;

    pstr_drvData->str_info.pseudo_palette = pstr_drvData->u32_pseudoPalette;
    pstr_drvData->str_info.flags = FBINFO_DEFAULT;
    pstr_drvData->str_info.var = boardfb_var;
    pstr_drvData->str_info.var.height = pstr_platform->u32_height;
    pstr_drvData->str_info.var.width = pstr_platform->u32_width;
    pstr_drvData->str_info.var.xres = pstr_platform->u32_xres;
    pstr_drvData->str_info.var.yres = pstr_platform->u32_yres;
    pstr_drvData->str_info.var.xres_virtual = pstr_platform->u32_xvirt;
    pstr_drvData->str_info.var.yres_virtual = pstr_platform->u32_yvirt;
    pstr_drvData->str_info.var.xoffset = 0;
    pstr_drvData->str_info.var.yoffset = 0;

    pstr_drvData->str_info.skip_vt_switch = true;

    /// allocate a colour map
    rc = fb_alloc_cmap(&pstr_drvData->str_info.cmap, PALETTE_ENTRIES_NO, 0);
    if(rc)
    {
        dev_err(pstr_dev, "can not allocate color map!\n");
        goto err_cmap;
    }

    /* Prepare the full image before switching scanout away from U-Boot.
     * Rebinding after a runtime FPGA load keeps the existing order. */
    if (system_state == SYSTEM_BOOTING) {
        boardfb_show_logo(pdev);
        wmb();
    }

    /// request vdma channel
    if((rc = boardfb_vdmaInit(pdev, pstr_drvData)) != 0)
    {
        goto err_regfb;
    }
#if USE_VTC
    if((rc = boardfb_vtcInit(pdev, pstr_drvData)) != 0)
    {
        goto err_regfb;
    }
#endif
    // fpgaCtl_lcd_init();
    /// register new frame buffer
    rc = register_framebuffer(&pstr_drvData->str_info);
    if(rc)
    {
        dev_err(pstr_dev, "can not register new frame buffer\n");
        goto err_regfb;
    }
err_regfb:
    fb_dealloc_cmap(&pstr_drvData->str_info.cmap);
err_cmap:

    return rc;
}

static void boardfb_callback(void *completion)
{
    // pr_info("vdma callback!\n");
    complete(completion);
}

static int boardfb_vdmaStartStop(bool start, struct boardfb_drvdata *data)
{
    struct dma_async_tx_descriptor *desc;
    struct dma_interleaved_template *tx;
    int ret = 0;

    mutex_lock(&data->vdma_lock);
    if (start == data->vdma_running)
        goto out;

    if (!start) {
        ret = dmaengine_terminate_all(data->str_dmaChannel);
        if (!ret)
            data->vdma_running = false;
        goto out;
    }

    /* VDMA owns submitted descriptors and frees them on termination. */
    tx = kzalloc(sizeof(*tx) + sizeof(tx->sgl[0]), GFP_KERNEL);
    if (!tx) {
        ret = -ENOMEM;
        goto out;
    }
    tx->src_start = data->dmaHandle;
    tx->dir = DMA_MEM_TO_DEV;
    tx->numf = data->str_info.var.yres;
    tx->sgl[0].size = data->str_info.var.xres * BYTES_PER_PIXEL;
    tx->frame_size = 1;
    desc = dmaengine_prep_interleaved_dma(data->str_dmaChannel, tx,
                                         DMA_CTRL_ACK | DMA_PREP_INTERRUPT);
    kfree(tx);
    if (!desc) {
        ret = -EIO;
        goto out;
    }
    reinit_completion(&data->str_cmp);
    desc->callback = boardfb_callback;
    desc->callback_param = &data->str_cmp;
    data->str_dmaCookie = dmaengine_submit(desc);
    ret = dma_submit_error(data->str_dmaCookie);
    if (ret)
        goto out;
    data->vdma_running = true;
    dma_async_issue_pending(data->str_dmaChannel);
out:
    mutex_unlock(&data->vdma_lock);
    return ret;
}
static int boardfb_vdmaInit(struct platform_device *pdev, struct boardfb_drvdata *data)
{
    struct xilinx_vdma_config config = { .coalesc = 1, .reset = 1 };
    int ret;

    mutex_init(&data->vdma_lock);
    init_completion(&data->str_cmp);
    data->str_dmaChannel = dma_request_slave_channel(&pdev->dev, "vdma-tx");
    if (!data->str_dmaChannel)
        return -ENODEV;
    data->dmaHandle = (dma_addr_t)data->u32_fbPhys;
    if (dma_mapping_error(data->str_dmaChannel->device->dev, data->dmaHandle)) {
        ret = -EIO;
        goto release;
    }
    ret = xilinx_vdma_channel_set_config(data->str_dmaChannel, &config);
    if (!ret) {
        if (system_state == SYSTEM_BOOTING)
            kc908_display_clock_ready(false);
        ret = boardfb_vdmaStartStop(true, data);
    }
    if (!ret)
        return 0;
release:
    dma_release_channel(data->str_dmaChannel);
    return ret;
}
#if USE_VTC
static int boardfb_vtcStartStop(bool b_startStop, struct boardfb_drvdata *pstr_drvData);
#endif
static int boardfb_display(bool b_on, struct boardfb_drvdata *pstr_drvData)
{
    if(b_on == true)
    {
        if(boardfb_vdmaStartStop(true, pstr_drvData) != 0)
        {
            pr_err("vdma start error!\n");
            return -1;
        }
#if USE_VTC
        boardfb_vtcStartStop(true, pstr_drvData);
#endif
    }
    else
    {
        if(boardfb_vdmaStartStop(false, pstr_drvData) != 0)
        {
            pr_err( "vdma stop error!\n");
            return -1;
        }
#if USE_VTC
        boardfb_vtcStartStop(false, pstr_drvData);
#endif
    }
    return 0;
}
#if USE_VTC
static int boardfb_vtcStartStop(bool b_startStop, struct boardfb_drvdata *pstr_drvData)
{
    if(b_startStop == true)
    {
        if(xvtc_generator_start(pstr_drvData->pstr_vtc, &pstr_drvData->str_vtcCfg))
        {
            pr_info("vtc start failed!\n");
            return -1;
        }
    }
    else
    {
        if(xvtc_generator_stop(pstr_drvData->pstr_vtc) != 0)
        {
            pr_err("vtc stop failed!\n");
        }
        return -1;
    }
    return 0;
}

static int boardfb_vtcInit(struct platform_device *pdev, struct boardfb_drvdata *pstr_drvData)
{
    struct device                   *pstr_dev = &pdev->dev;
    uint32_t                        u32_dataBuf[4];
    uint16_t hblank_start, hsync_start, hsync_end, hsize;
    uint16_t vblank_start, vsync_start, vsync_end, vsize;
    pstr_drvData->pstr_vtc = xvtc_of_get(pdev->dev.of_node);
    if(pstr_drvData->pstr_vtc == NULL)
    {
        dev_err(pstr_dev, "can not find vtc node!\n");
        return -1;
    }
    if(of_property_read_u32_array(pstr_dev->of_node, "htiming", u32_dataBuf, 4) != 0)
    {
        dev_err(pstr_dev, "can not get <htiming>");
        return -EIO;
    }
    hblank_start = u32_dataBuf[0];
    hsync_start = u32_dataBuf[1];
    hsync_end = u32_dataBuf[2];
    hsize = u32_dataBuf[3];

    if(of_property_read_u32_array(pstr_dev->of_node, "vtiming", u32_dataBuf, 4) != 0)
    {
        dev_err(pstr_dev, "can not get <vtiming>");
        return -EIO;
    }
    vblank_start = u32_dataBuf[0];
    vsync_start = u32_dataBuf[1];
    vsync_end = u32_dataBuf[2];
    vsize = u32_dataBuf[3];

    // dev_info(pstr_dev, "h : %d, %d, %d, %d\n v: %d, %d, %d, %d\n", hblank_start, hsync_start, hsync_end, hsize,
    //         vblank_start, vsync_start, vsync_end, vsize);

    pstr_drvData->str_vtcCfg.hblank_start = hblank_start ;
    pstr_drvData->str_vtcCfg.hsync_start =  hsync_start;
    pstr_drvData->str_vtcCfg.hsync_end =  hsync_end;
    pstr_drvData->str_vtcCfg.hsize = hsize;
    pstr_drvData->str_vtcCfg.vblank_start =  vblank_start;
    pstr_drvData->str_vtcCfg.vsync_start =  vsync_start;
    pstr_drvData->str_vtcCfg.vsync_end =  vsync_end;
    pstr_drvData->str_vtcCfg.vsize =  vsize;

    if(boardfb_vtcStartStop(true, pstr_drvData))
    {
        dev_err(pstr_dev, "vtc start failed!\n");
        return -1;
    }
    return 0;
}
#endif
static void boardfb_show_logo(struct platform_device *pdev)
{
    struct boardfb_drvdata *fb = dev_get_drvdata(&pdev->dev);
    const struct linux_logo *logo = fb_find_logo(8);
    const struct fb_info *info = &fb->str_info;
    u32 *pixels = fb->p_fbVirt;
    unsigned int i, count;

    if (!logo || logo->type != LINUX_LOGO_CLUT224 ||
        logo->width != info->var.yres || logo->height != info->var.xres ||
        info->fix.line_length != info->var.xres * sizeof(*pixels))
        return;

    /* The KC908 display path consumes a contiguous landscape frame, as does the UI. */
    count = logo->width * logo->height;
    for (i = 0; i < count; i++) {
        unsigned int index = logo->data[i] - 32;
        const unsigned char *rgb = &logo->clut[3 * index];

        pixels[i] = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
    }
}
static int boardfb_probe(struct platform_device *pdev)
{
	struct boardfb_platform_data    str_platform;
    struct boardfb_drvdata          *pstr_drvData;
    struct device                   *pstr_dev = &pdev->dev;
    int                             rc;

    dev_info(pstr_dev, "device tree probing!\n");

    /// allocate the driver data region
    pstr_drvData = (struct boardfb_drvdata *)devm_kzalloc(pstr_dev, sizeof(struct boardfb_drvdata), GFP_KERNEL);
    if(pstr_drvData == NULL)
    {
        dev_err(pstr_dev, "can not allocate framebuffer driver data!\n");
        return -ENOMEM;
    }
    /// get platform data
    if((rc = boardfb_platformData_get(pstr_dev, &str_platform)) != 0)
    {
        return rc;
    }
    dev_set_drvdata(pstr_dev, pstr_drvData);
    /// set driver data and register framebuffer
    if((rc = boardfb_driverData_set(pdev, pstr_drvData, &str_platform)) != 0)
    {
        return rc;
    }
    if (system_state != SYSTEM_BOOTING)
        boardfb_show_logo(pdev);

	return 0;
}

static int boardfb_remove(struct platform_device *pdev)
{
    struct device                   *pstr_dev = &pdev->dev;
    struct boardfb_drvdata          *pstr_drvData = (struct boardfb_drvdata *)dev_get_drvdata(pstr_dev);
    size_t buf_len = pstr_drvData->str_info.fix.line_length * pstr_drvData->str_info.var.yres_virtual;
    dev_info(pstr_dev, "frame buffer removing!\n");

    dma_unmap_single(pstr_drvData->str_dmaChannel->device->dev, pstr_drvData->dmaHandle,buf_len, DMA_MEM_TO_DEV);
    dma_release_channel(pstr_drvData->str_dmaChannel);
    unregister_framebuffer(&pstr_drvData->str_info);
    fb_dealloc_cmap(&pstr_drvData->str_info.cmap);
	return 0;
}

#ifdef CONFIG_OF
static struct of_device_id boardfb_of_match[] = {
	{ .compatible = "vendor,boardfb", },
	{ /* end of list */ },
};
MODULE_DEVICE_TABLE(of, boardfb_of_match);
#else
# define boardfb_of_match
#endif


static struct platform_driver boardfb_driver = {
	.driver = {
		.name = DRIVER_NAME,
		.owner = THIS_MODULE,
		.of_match_table	= boardfb_of_match,
	},
	.probe		= boardfb_probe,
	.remove		= boardfb_remove,
};

static int __init boardfb_init(void)
{
    int ret;

	pr_info("Hello framebuffer.\n");

    ret = platform_driver_register(&boardfb_driver);
    /* Missing, failed or deferred framebuffer: still restore the normal
     * audio clock before userspace and the audio modules start. */
    kc908_display_clock_ready(true);
    return ret;
}


static void __exit boardfb_exit(void)
{
	platform_driver_unregister(&boardfb_driver);
	pr_info("Goodbye framebuffer.\n");
}

module_init(boardfb_init);
// fs_initcall_sync(boardfb_init);
module_exit(boardfb_exit);
