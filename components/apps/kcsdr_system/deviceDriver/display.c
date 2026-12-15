#include "../debug.h"
//#include "../sysCfg.h"
#include "display.h"
#include "font.h"
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <linux/fb.h>
#include <stdint.h>
#include <string.h>

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

typedef struct
{
    int display_fd;
    struct fb_fix_screeninfo str_fix;
    struct fb_var_screeninfo str_var;
    uint8_t     u8_pixelBytes;
    uint8_t     *pu8_disBuf;
    uint32_t    *pixel;
}displayDataStr;

static displayDataStr str_display;


struct displayFuncStr display;

#ifdef USE_DISPLAY_DRV
static void display_draw_pixel(uint16_t x, uint16_t y, uint32_t color)
{
    uint32_t v = (uint32_t)(str_display.str_var.yres - 1 - x) * (uint32_t)str_display.str_var.xres;
    uint32_t h = (uint32_t)y ;
    uint32_t index = v + h;
    str_display.pixel[index] = color;
}
static void display_draw_line(uint16_t x , uint16_t y, uint32_t color, uint16_t len, bool b_isH)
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
            display_draw_pixel(x , y + i, color);
        }        
    }
}
#endif
static void display_char(char val, uint16_t x, uint16_t y, uint32_t c_color, uint32_t b_color)
{
    if(val < 32)  return;
#ifdef USE_DISPLAY_DRV
    for(uint16_t j = 0; j < 48; j++)
    {
        uint32_t start_index = (val - 32) * (24 * 48 / 8) + j * (24 / 8);
        uint32_t font = code_AsciiDot[start_index];
        font <<= 8;
        font |= code_AsciiDot[start_index + 1];
        font <<= 8;
        font |= code_AsciiDot[start_index + 2];
        for(uint16_t k = 0; k < 24; k++)
        {
            if(font & 0x800000)
            {
                display_draw_pixel(x + k, y + j, c_color);
            }
            else
            {
                display_draw_pixel(x + k, y + j, b_color);
            }
            font <<= 1;
        }
    }
#endif
}
static void display_str(char *str, uint16_t x, uint16_t y, uint32_t c_color)
{
    uint16_t str_index = x;
    while(*str)
    {
        display_char(*str, str_index , y, c_color, RGB_WHITE);
        str++;
        str_index += 24;
        if(str_index >= 800)
        {
            y += 48;
        }
    }
}
#define BUF_SIZE 100
static char buf[BUF_SIZE];
static bool display_init(void)
{
    bool b_return = true;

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

    str_display.pu8_disBuf = (uint8_t *)mmap(NULL, u32_frameBufferSize, PROT_READ | PROT_WRITE,
                                              MAP_SHARED, str_display.display_fd, 0);
    if(str_display.pu8_disBuf == MAP_FAILED)
    {
        ERR("map failed!\n");
        b_return = false;
        goto fix_err;

    }
    str_display.pixel = (uint32_t *)str_display.pu8_disBuf;

    memset(str_display.pu8_disBuf, 0xff, u32_frameBufferSize);

    FILE *file_index = fopen("/home/root/r_status", "r");
    if(file_index != NULL)
    {
        fgets(buf, BUF_SIZE -1 , file_index);
        display_str(buf, 0, 150, RGB_BLUE);
        fclose(file_index);
    }
    else
    {
        file_index = fopen("/home/root/e_status", "r");
        if(file_index != NULL)
        {
            fgets(buf, BUF_SIZE -1 , file_index);
            display_str(buf, 0, 150, RGB_RED);
            fclose(file_index);
        }
    }

fix_err:
    close(str_display.display_fd);
out:
    return b_return;
}
static void display_onOff(bool b_onOff)
{
    if(b_onOff == true)
    {
        if(ioctl(str_display.display_fd, FBIOBLANK, FB_BLANK_NORMAL) < 0)
        {
            ERR("can not start display!\n");
        }
    }
    else
    {
        if(ioctl(str_display.display_fd, FBIOBLANK, FB_BLANK_POWERDOWN) < 0)
        {
            ERR("can not stop display!\n");
        }
    }
}

static void display_printBuf(void)
{
    //for(uint16_t i = 0; i < str_display.str_var.yres; i++)
    //{
        //for(uint16_t j = 0; j < str_display.str_var.xres; j++)
        //{
            //if(str_display.pu32_disBuf[(uint32_t)i * str_display.str_var.xres + (uint32_t)j])
            //{
                //printf("*");
            //}
            //else
            //{
                //printf(" ");
            //}
        //}
        //printf("\n");
    //}
}

static uint32_t display_disbufferGet(void)
{
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpointer-to-int-cast"
    return (uint32_t)&str_display.pu8_disBuf;
#pragma GCC diagnostic pop
}

void display_strInit(void)
{
    display.dataInit = display_init;
    display.printBuf = display_printBuf;
    display.displayOnOff = display_onOff;
    display.disBufferGet = display_disbufferGet;
    display.str = display_str;
}
