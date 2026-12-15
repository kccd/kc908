#ifndef APP_RECV_WATERFALL_H
#define APP_RECV_WATERFALL_H
#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"

#include <stdint.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#define FIFO_FREAME 85

#define COLOR_LEN_MAX 4096
#define YY_PI 3.141592654
#define COLOR_NUM 6
#define COLOR_DIS_X  200
#define COLOR_DIS_Y  10



typedef struct{
	uint8_t compress;//compress 压缩比例，1->无压缩，2->2帧压缩为1帧，3->3帧压缩为1帧，4->4帧压缩为1帧

	float fftwf_dataTemp[RECVFFTBUF_LEN];
	float fftwf_dT[FIFO_FREAME][RECVFFTBUF_LEN];
	int fft_AbsPtr[RECVFFTBUF_LEN];
	float fft_AbsdataTemp[RECVFFTBUF_LEN];
	float fft_calwfdata[RECVFFTBUF_LEN];

	int wf_AbsPtr[RECVFFTBUF_LEN];
	float wf_AbsdataTemp[RECVFFTBUF_LEN];
	uint8_t frameID;
	uint8_t dataFrameID;
	bool ui_read_flag;
	sem_t   sem_ui_readWF;

	pthread_t wf_refresh_ps;
	bool wf_refresh_ps_flag;
	pthread_t getwf_ps;
	bool getwf_ps_flag;
	pthread_t getSavewf_ps;
	bool getSavewf_ps_flag;

	sem_t   sem_getWF;
	uint8_t img_map[WF_X * WF_Y * 4 * 2];
	uint8_t img_map_mini[WF_X * WF_Y * 4 * 2];
	uint8_t *img_map_ptr;
	uint8_t *img_map_mini_ptr;
	lv_img_dsc_t* img;
	lv_style_t wf_img_style;
	lv_obj_t * wf_obj;

	uint32_t color_high;
	uint32_t color_low;

	lv_color_int_t colorcard[COLOR_LEN_MAX];
	uint32_t color_len;
	lv_color_t div_color;

	uint8_t default_color;//颜色模板的选择寄存器

	uint8_t color_img_map[COLOR_NUM][COLOR_DIS_X * COLOR_DIS_Y * 4]; //色卡选择的颜色展示
	lv_img_dsc_t color_img[COLOR_NUM];
	lv_obj_t * color_wf_obj[COLOR_NUM];
	lv_color_int_t colordis[COLOR_LEN_MAX];
	uint32_t color_dislen;

	float ref_lev;
	float ref_scale;
	uint8_t style;
	float sleep_time;

	bool runstop;
}apprecv_wf_t;


extern  void apprecv_pthread_waterfall_init(void);
extern void apprecv_refresh_wf_ui(void);
extern void apprecv_wf_reflev_recover(void);
extern void apprecv_wf_change_style(void);
extern void apprecv_wf_thread_runStop(bool  runstop);
extern  void apprecv_pthread_waterfall_exit(void);
extern int  recvWfMenu(void * param);
#endif
