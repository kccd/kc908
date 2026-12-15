#include "LCD.h"
#include "ASCII.h"
u32 LTDC_Buf[XSIZE_PHYS*YSIZE_PHYS] ={0};

static void DrawPixel(u16 x, u16 y, int Color)
{
	LTDC_Buf[x+XSIZE_PHYS*y] = Color;
}

void SPILCD_ShowChar(unsigned short x,unsigned short y,unsigned char num, unsigned int fColor, unsigned int bColor,unsigned char flag)
{
	unsigned char temp;
	unsigned int pos,i,j;

	num=num-' ';
	i=num*16;
	for(pos=0;pos<16;pos++)
	{
		temp=nAsciiDot[i+pos];
		for(j=0;j<8;j++)
	   {
			if(temp&0x80)
				DrawPixel(x+j,y,fColor);
			else
				if(flag) DrawPixel(x+j,y,bColor); //???????????flag?1
				temp<<=1;
		}
		 y++;
	}
}
/*************************
(x,y): 坐标
*s:
fColor 前景色
bColor 背景色
flag:  有无背景色 1-》有 0-》无
*********************************************/
void LCD_PutString(unsigned short x, unsigned short y, char *s, unsigned int fColor, unsigned int bColor,unsigned char flag)
{
	unsigned char l=0;
	while(*s)
	{
		SPILCD_ShowChar(x+l*8,y,*s,fColor,bColor,flag);
		s++;l++;
	}
}
/****
 *
 * 画指定颜色的矩形
 */
void Lcd_ColorBox(u16 xStart,u16 yStart,u16 xLong,u16 yLong,u32 Color)
{
	u16 i,j;
	u32 temp;
	temp = XSIZE_PHYS*yStart;
	for(i=0;i<yLong;i++)
	{
		for(j=0;j<xLong;j++)
		LTDC_Buf[xStart+j+XSIZE_PHYS*i+temp]=Color;
	}
}
/*
 * 画图函数
 * （x,y）坐标
 * （HV）寛高
 * pic 指针
 */
void LCD_Fill_Pic(u16 x, u16 y,u16 pic_H, u16 pic_V, u32* pic)
{
  u16 i,j;
	u32 temp,k=0;
	temp = XSIZE_PHYS*y;
	for(i=0;i<pic_V;i++)
	{
		for(j=0;j<pic_H;j++)
		LTDC_Buf[x+j+XSIZE_PHYS*i+temp]=pic[k++];
	}
}
