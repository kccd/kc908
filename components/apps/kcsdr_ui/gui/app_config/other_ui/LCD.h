#include "stdio.h"
#include "stdint.h"
#define XSIZE_PHYS 800
#define YSIZE_PHYS 60

#define u8 uint8_t
#define u16 uint16_t
#define u32 uint32_t

#define White          0xFFFFFFFF
#define Black          0xFF000000
#define Blue           0xFFFF0000
#define Blue2          0xFFFF3F3F
#define Red            0xFF0000FF
#define Magenta        0xFFFF00FF
#define Green          0xFF00FF00
#define Cyan           0xFFFFFF00
#define Yellow         0xFF00FFFF
extern u32 LTDC_Buf[XSIZE_PHYS*YSIZE_PHYS];

void Lcd_ColorBox(u16 xStart,u16 yStart,u16 xLong,u16 yLong,u32 Color);
void LCD_PutString(unsigned short x, unsigned short y, char *s, unsigned int fColor, unsigned int bColor,unsigned char flag);
void LCD_Fill_Pic(u16 x, u16 y,u16 pic_H, u16 pic_V, u32* pic);
