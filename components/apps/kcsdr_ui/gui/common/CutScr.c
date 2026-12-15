#include "math.h"
//#include "printf_str.h"
#include "unistd.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "../app_config/app_config.h"
#include <stdlib.h> //malloc free

#include "bmp_rdwr.h"
#include "../app_config/app_cfg_dcmt_basic.h"
#include <sys/stat.h>
#include <sys/types.h>
#include "../app_config/other_ui/LCD.h"
static u32 CutPic_buf[800*(480+YSIZE_PHYS)];
extern uint8_t vfo_PrtSc_add_inf_get(void);
 static char file_path[500];
 static uint32_t * CutSrc_ptr = NULL;
 extern dcmt_mag now_dcmt_str;
 extern bool itf_get_now_dcmt_path(dcmt_mag * path_file);
 static char time_buf[100];
 static char alt_press_buf[100];
 extern cfg_pressure press_alt;
#include "time.h"
 static void get_picture_time(void)
 {
	time_t t_t = time(NULL);
	struct tm *str_tm = localtime(&t_t);
	int tim_year=str_tm->tm_year+1900;
	int tim_mon=str_tm->tm_mon+1;

	int tim_mday=str_tm->tm_mday;
	int tim_hour=str_tm->tm_hour;

	int tim_min=str_tm->tm_min;
	int tim_sec=str_tm->tm_sec;

	snprintf(time_buf,100,"%04d/%02d/%02d %02d:%02d:%02d",
			tim_year,tim_mon,tim_mday,
						tim_hour,tim_min,tim_sec);
 }
 static void get_picture_alt_press(void)
 {
	 snprintf(alt_press_buf,100,"press:%0.2fhPa alt:%0.2fm",
			 press_alt.pressure,press_alt.altitude);
 }
static void create_msg_pic(void)
{
	memset(LTDC_Buf,0xFF,sizeof(u32) * 800 *YSIZE_PHYS);
	get_picture_time();
	get_picture_alt_press();
	LCD_PutString(10,10,time_buf,Black,Black,0);
	LCD_PutString(10,40,alt_press_buf,Black,Black,0);
//	Lcd_ColorBox(50,20,20,23,Blue);
}
static void cpy_men_buf(void)
{
	memcpy(CutPic_buf,CutSrc_ptr,sizeof(u32) * 800 * 480);
	memcpy(&(CutPic_buf[800*480]),LTDC_Buf,sizeof(u32) * 800 * YSIZE_PHYS);
}
 /*
  * 告知底层是否保存
  * saved：1-》保存之前截屏的文件，0-》不保存之前的文件
  * name：保存的文件名称，不包含后缀。（.bmp）（如果saved==0,则保存的文件名传递下来的是NULL）
  * file_name:存储文件夹的名称，（如果saved==0,则保存的文件夹名传递下来的是NULL）
  *0777
  **/
 void itf_CutScr_Save_ui(uint8_t saved,char * name,char * file_name)
 {
//	  printf_str("CutScr saved = %d;name = %s,file_name = %s\n",saved,name,file_name);
	  if(CutSrc_ptr != NULL && saved == 1)
	  {
		  itf_get_now_dcmt_path(&now_dcmt_str);
		  snprintf(file_path,500,"%s/%s",now_dcmt_str.now_path,file_name);
		  mkdir(file_path,0777);
		  snprintf(file_path,500,"%s%s/%s.png",now_dcmt_str.now_path,file_name,name);
//		  printf_str("%s\n",file_path);
//		  bmp_create(file_path, (unsigned char *)CutSrc_ptr, 800, 480, 4);
		  if(vfo_PrtSc_add_inf_get() == 1)
		  {
			  cpy_men_buf();
	//		  writeImage(file_path, 800, 120, LTDC_Buf, " ");
	//		  writeImage(file_path, 800, 480+YSIZE_PHYS, CutSrc_ptr, " ");
			  writeImage(file_path, 800, 480+YSIZE_PHYS,CutPic_buf , " ");
		  }
		  else
		  {
			  writeImage(file_path, 800, 480, CutSrc_ptr, " ");
		  }
#if __SIZEOF_POINTER__ == 4
		  system("sync");
#endif
	  }
 }
/*
 *
 * 告知底层开始截屏,并且在截屏完成的时候才退出该函数，退出函数后ui会进行弹窗。
 */
  extern uint32_t * itf_CutScr_DataPtr(void);
  void itf_CutScr_Start_ui(void)
  {
	CutSrc_ptr = itf_CutScr_DataPtr();
	if(vfo_PrtSc_add_inf_get() == 1)
	{
		create_msg_pic();
	}
  }


