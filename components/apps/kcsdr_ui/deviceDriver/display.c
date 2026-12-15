#include "../debug.h"
//#include "../sysCfg.h"
#define _XOPEN_SOURCE 600
#include "display.h"
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include <stdio.h>
#include <linux/fb.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <semaphore.h>
#include "../lvgl/lvgl.h"
#include "../lv_drv_conf.h"
#include "../engineLib/engineLib.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

displayFuncStr strfunc_display;

typedef struct
{
    int display_fd;
    struct fb_fix_screeninfo str_fix;
    struct fb_var_screeninfo str_var;
    uint8_t     u8_pixelBytes;
    uint8_t     *pu8_disBuf;
    uint32_t    *pixel;
}displayDataStr;

#define FAST_REFRESH

#ifdef FAST_REFRESH
#define LCD_Y_RES (800)
#define LCD_X_RES (480)
#define LCD_PIX_BYTES (4)
#endif

static displayDataStr str_display;
static pthread_t thread_tick;
static pthread_t thread_dis;
static uint32_t tft_fb_temp[MONITOR_HOR_RES];
pthread_mutex_t     mutex_ui_rb;

#define KCSDR_RT_THREAD_MAXIMUM_PRIO    (99 - 50)

static pthread_attr_t rt_thread_cfg(uint8_t u8_prio)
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

static void * thread_tick_get(void *parameter)
{
    while(1)
    {
        lv_tick_inc(1);
        usleep(10000);
    }
    return (void *)0;
}
#ifdef FAST_REFRESH
static inline void display_draw_pixel(uint16_t x, uint16_t y, uint32_t color)
{
    str_display.pixel[x + y * LCD_Y_RES] = color;
}
#else
static void display_draw_pixel(uint16_t x, uint16_t y, uint32_t color)
{
    /* Forward 90 degrees */
    //uint32_t v = (uint32_t)str_display.str_var.xres * (uint32_t)str_display.u8_pixelBytes * (uint32_t)x;
    //uint32_t h = (uint32_t)(str_display.str_var.xres - 1 - y) * str_display.u8_pixelBytes;
    /* Forward 270 degrees */
    uint32_t v = (uint32_t)(str_display.str_var.yres - 1 - x) *(uint32_t)str_display.u8_pixelBytes * (uint32_t)str_display.str_var.xres;
    uint32_t h = (uint32_t)y * str_display.u8_pixelBytes;
    uint32_t index = v + h;
    str_display.pu8_disBuf[index + 2] = color >> 16 & 0xff;
    str_display.pu8_disBuf[index + 1] = color >> 8 & 0xff;
    str_display.pu8_disBuf[index] = color & 0xff;
}
#endif

static void display_draw_line(uint16_t x, uint16_t y, uint32_t color, uint16_t len, bool b_isH)
{
    if(b_isH == true)
    {
        for(uint16_t i = 0; i < len; i++)
        {
            display_draw_pixel(x + i, y, color);
        }
    }
    else
    {
        for(uint16_t i = 0; i < len; i++)
        {
            display_draw_pixel(x, y + i, color);
        }
    }
}
static void display_draw_rect(uint16_t x, uint16_t y, uint32_t color, uint16_t len, uint16_t hig)
{
    display_draw_line(x, y, color, len, true);
    display_draw_line(x, y + hig, color, len, true);
    display_draw_line(x, y, color, hig, false);
    display_draw_line(x + len, y, color, hig, false);
}
/**
 * Flush a buffer to the display. Calls 'lv_flush_ready()' when finished
 * @param x1 left coordinate
 * @param y1 top coordinate
 * @param x2 right coordinate
 * @param y2 bottom coordinate
 * @param color_p array of colors to be flushed
 */
static struct timeval start_time;
static struct timeval end_time;
extern uint8_t writeImagMode;
static void fb_color_inv(uint32_t w)
{
    for(int i = 0; i < w; ++i){
        tft_fb_temp[i] = ~tft_fb_temp[i] | 0xff000000;
    }
}
static void fb_color_gray(uint32_t w)
{
    uint8_t r = 0, g = 0, b = 0;
    uint32_t gray = 0;
    for(int i = 0; i < w; ++i){
        r = tft_fb_temp[i];
        g = tft_fb_temp[i] >> 8;
        b = tft_fb_temp[i] >> 16;
        gray = (299 * r + 587 * g + 114 * b) / 1000;
        tft_fb_temp[i] = (gray << 16) | (gray << 8) | gray | 0xff000000;
    }
}
static void fb_color_gray_inv(uint32_t w)
{
    uint8_t r = 0, g = 0, b = 0;
    uint32_t gray = 0;
    for(int i = 0; i < w; ++i){
        r = tft_fb_temp[i];
        g = tft_fb_temp[i] >> 8;
        b = tft_fb_temp[i] >> 16;
        gray = (uint8_t)~((299 * r + 587 * g + 114 * b) / 1000);
        tft_fb_temp[i] = (gray << 16) | (gray << 8) | gray | 0xff000000;
    }
}
void monitor_flush(int32_t x1, int32_t y1, int32_t x2, int32_t y2, const lv_color_t *color_p)
{
    /*Return if the area is out the screen*/
    if(x2 < 0 || y2 < 0 || x1 > MONITOR_HOR_RES - 1 || y1 > MONITOR_VER_RES - 1) {
        lv_flush_ready();
        return;
    } 

    uint32_t size = (y2 - y1 + 1) * (x2 - x1 + 1) * 4;
    uint32_t w = x2 - x1 + 1;
    void (*fb_color_handle)(uint32_t w) = fb_color_gray_inv;

    pthread_mutex_lock(&mutex_ui_rb);
    if(writeImagMode == 0){
        memcpy(str_display.pixel, color_p, size);
    }else{
        if(writeImagMode == 1){
            fb_color_handle = fb_color_inv;
        }else if(writeImagMode == 2){
            fb_color_handle = fb_color_gray;
        }
        for(int y = y1; y <= y2; ++y){
            memcpy(tft_fb_temp, color_p, w * sizeof(lv_color_t));
            fb_color_handle(w);
            memcpy(&str_display.pixel[MONITOR_HOR_RES * y + x1],
            tft_fb_temp, w * sizeof(lv_color_t));
            color_p += w;
        }
    }
    
    pthread_mutex_unlock(&mutex_ui_rb);


    /*IMPORTANT! It must be called to tell the system the flush is ready*/
    lv_flush_ready();
}
static void display_fb_mem(uint32_t *buf)
{
    pthread_mutex_lock(&mutex_ui_rb);
    memcpy(buf, str_display.pixel, LCD_X_RES * LCD_Y_RES * LCD_PIX_BYTES);
    pthread_mutex_unlock(&mutex_ui_rb);

    uint32_t tmp;
    for(int i = 0; i < LCD_X_RES * LCD_Y_RES; i++)
    {
        tmp = (buf[i] & 0xff) << 16 | 0xff000000;
        tmp |= (buf[i] >> 16) & 0xff;
        buf[i] &= 0xff00ff00;
        buf[i] |= tmp;
    }
}

/**
 * Fill out the marked area with a color
 * @param x1 left coordinate
 * @param y1 top coordinate
 * @param x2 right coordinate
 * @param y2 bottom coordinate
 * @param color fill color
 */
void monitor_fill(int32_t x1, int32_t y1, int32_t x2, int32_t y2, lv_color_t color)
{
    /*Return if the area is out the screen*/
    if(x2 < 0) return;
    if(y2 < 0) return;
    if(x1 > MONITOR_HOR_RES - 1) return;
    if(y1 > MONITOR_VER_RES - 1) return;

    /*Truncate the area to the screen*/
    int32_t act_x1 = x1 < 0 ? 0 : x1;
    int32_t act_y1 = y1 < 0 ? 0 : y1;
    int32_t act_x2 = x2 > MONITOR_HOR_RES - 1 ? MONITOR_HOR_RES - 1 : x2;
    int32_t act_y2 = y2 > MONITOR_VER_RES - 1 ? MONITOR_VER_RES - 1 : y2;

	int32_t x;
	int32_t y;
#ifdef FAST_REFRESH
	uint32_t color24 = color.full;
#else
	uint32_t color24 = lv_color_to24(color);
#endif

	for(x = act_x1; x <= act_x2; x++) {
		for(y = act_y1; y <= act_y2; y++) {
			//tft_fb[y * MONITOR_HOR_RES + x] = color24;
            display_draw_pixel(x, y, color24);
		}
	}

	//sdl_refr_qry = true;
}

/**
 * Put a color map to the marked area
 * @param x1 left coordinate
 * @param y1 top coordinate
 * @param x2 right coordinate
 * @param y2 bottom coordinate
 * @param color_p an array of colors
 */
void monitor_map(int32_t x1, int32_t y1, int32_t x2, int32_t y2, const lv_color_t * color_p)
{
   /*Return if the area is out the screen*/
	if(x2 < 0) return;
	if(y2 < 0) return;
	if(x1 > MONITOR_HOR_RES - 1) return;
	if(y1 > MONITOR_VER_RES - 1) return;

	/*Truncate the area to the screen*/
	int32_t act_x1 = x1 < 0 ? 0 : x1;
	int32_t act_y1 = y1 < 0 ? 0 : y1;
	int32_t act_x2 = x2 > MONITOR_HOR_RES - 1 ? MONITOR_HOR_RES - 1 : x2;
	int32_t act_y2 = y2 > MONITOR_VER_RES - 1 ? MONITOR_VER_RES - 1 : y2;

	int32_t x;
	int32_t y;

	for(y = act_y1; y <= act_y2; y++) {
		for(x = act_x1; x <= act_x2; x++) {
			//tft_fb[y * MONITOR_HOR_RES + x] = lv_color_to24(*color_p);
#ifdef FAST_REFRESH
            display_draw_pixel(x, y, color_p->full);
#else
            display_draw_pixel(x, y, lv_color_to24(*color_p));
#endif
			color_p++;
		}

		color_p += x2 - act_x2;
	}

	//sdl_refr_qry = true;
}
static void hal_init(void)
{
    lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);            /*Basic initialization*/
    disp_drv.disp_flush = monitor_flush;
    disp_drv.disp_fill = monitor_fill;
    disp_drv.disp_map = monitor_map;
    lv_disp_drv_register(&disp_drv);
}
static bool display_init(void)
{
    bool b_return = true;

#if __SIZEOF_POINTER__ == 4
    str_display.display_fd = open("/dev/fb0", O_RDWR);
    if(str_display.display_fd < 1)
    {
        ERR("unable to open framedevice!\n");
        b_return = false;
        goto out;
    }

    if(ioctl(str_display.display_fd, FBIOGET_FSCREENINFO, &str_display.str_fix) < 0)
    {
        ERR("unable to get fix screen info!\n");
        b_return = false;
        goto fix_err;
    }
    if(ioctl(str_display.display_fd, FBIOGET_VSCREENINFO, &str_display.str_var) < 0)
    {
        ERR("unable to get var screen info!\n");
        b_return = false;
        goto fix_err;
    }

    str_display.u8_pixelBytes = str_display.str_var.bits_per_pixel / 8;
    uint32_t u32_frameBufferSize = str_display.str_fix.line_length * str_display.str_var.yres_virtual;
    //INFO("get frame parameter:\n\
//line_length = %u\n\
//xres = %u\n\
//yres = %u\n\
//xres_virtual = %u\n\
//yres_virtual = %u\n\
//height = %d\n\
//width = %d\n\
//buffersize = %u",
        //str_display.str_fix.line_length,
        //str_display.str_var.xres,
        //str_display.str_var.yres,
        //str_display.str_var.xres_virtual,
        //str_display.str_var.yres_virtual,
        //str_display.str_var.height,
        //str_display.str_var.width,
        //u32_frameBufferSize
        //);
    str_display.pu8_disBuf = (uint8_t *)mmap(NULL, u32_frameBufferSize, PROT_READ | PROT_WRITE,
                                              MAP_SHARED, str_display.display_fd, 0);
    if(str_display.pu8_disBuf == MAP_FAILED)
    {
        ERR("map failed!\n");
        b_return = false;
        goto fix_err;

    }
    str_display.pixel = (uint32_t *)str_display.pu8_disBuf;
    engine_lib_init();
    engine_lib.waiting_for_server();
    if(engine_lib.connect() == false)
    {
        DEBUG("Can not connect to engine!\n");
        b_return = false;
        goto out;
    }
#else
    str_display.pu8_disBuf = (uint8_t *)malloc(800 * 480 * 4);
#endif



    lv_init();
    hal_init();

    pthread_attr_t  attr;

    attr = rt_thread_cfg(KCSDR_RT_THREAD_MAXIMUM_PRIO);
    if(pthread_create(&thread_tick,&attr,thread_tick_get,NULL) != 0)
    {
        ERR("create tick thread error!\n");
    }    
    if(pthread_mutex_init(&mutex_ui_rb, NULL) != 0)
    {
        ERR("mutex init error!\n");
    }     
fix_err:
#if __SIZEOF_POINTER__ == 4
    close(str_display.display_fd);
#endif
out:
    return b_return;
}
static void display_disBufferGet(uint32_t u32_addr)
{
    str_display.pu8_disBuf = (uint8_t *)u32_addr;

    display_draw_rect(200, 200, 0xff0000, 100, 100);
}
// #include <sys/time.h>
static void display_running(void)
{
	// struct timeval t_start;
	// struct timeval end;
	// gettimeofday(&t_start,NULL);    

    lv_task_handler();

    // gettimeofday(&end,NULL);
    // unsigned long cus_timer = 1000000 * (end.tv_sec - t_start.tv_sec) + end.tv_usec - t_start.tv_usec;
    // if(cus_timer > 10000)
    // printf("lv_task_handler cost %luuS\n",cus_timer);    

    usleep(5000);
}
static void * thread_display(void *parameter)
{
    while(1)
    {
        display_running();
    }
}
static void display_start_refresh(void)
{
    pthread_attr_t  attr;

    attr = rt_thread_cfg(KCSDR_RT_THREAD_MAXIMUM_PRIO - 1);
    if(pthread_create(&thread_dis,&attr,thread_display,NULL) != 0)
    {
        ERR("create tick thread error!\n");
    } 
}
void display_strInit(void)
{
    strfunc_display.init = display_init;
    strfunc_display.disBufferGet = display_disBufferGet;
    strfunc_display.running = display_running;
    strfunc_display.draw_pixel = display_draw_pixel;
    strfunc_display.start_refresh = display_start_refresh;
    strfunc_display.fb_mem = display_fb_mem;
}
