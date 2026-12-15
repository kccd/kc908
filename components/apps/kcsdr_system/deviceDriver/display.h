#ifndef __DISPLAY_H__
#define __DISPLAY_H__
#include <stdbool.h>
#include <stdint.h>

#define RGB_BLACK           (0x00)
#define RGB_WHITE           (0xffffff)
#define RGB_RED             (0xff0000)
#define RGB_GREEN           (0x00ff00)
#define RGB_BLUE            (0x0000ff)

struct displayFuncStr
{
    bool (*dataInit)(void);
    void (*printBuf)(void);
    void (*displayOnOff)(bool b_onOff);
    uint32_t (*disBufferGet)(void);
    void (*str)(char *str, uint16_t x, uint16_t y, uint32_t color);
};

extern struct displayFuncStr display;
extern void display_strInit(void);
#endif

