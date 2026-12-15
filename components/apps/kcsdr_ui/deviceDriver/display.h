#ifndef __DISPLAY_H__
#define __DISPLAY_H__
#include <stdbool.h>
#include <stdint.h>
typedef struct
{
    bool (*init)(void);
    void (*disBufferGet)(uint32_t u32_addr);
    void (*draw_pixel)(uint16_t x, uint16_t y, uint32_t color);
    void (*running)(void);
    void (*start_refresh)(void);
    void (*fb_mem)(uint32_t *buf);
}displayFuncStr;
extern displayFuncStr strfunc_display;
extern void display_strInit(void);
#endif
