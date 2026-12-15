#ifndef APP_CFG_SYSSET_BASIC_H
#define APP_CFG_SYSSET_BASIC_H
#include "../app_interface/app_interface_config.h"
#include "app_cfg_common.h"

typedef struct{
	uint8_t language; // lan = 1 -> 英文 2 -> 中文
	uint8_t tftbck_light;//1-100
	uint8_t keybck_light;//0-100
	char USER_NAME_buf[20];
//	uint8_t knob_dir;//0 ->左  1 ->右
	uint8_t apo_timer;//分钟
	uint8_t pressure_unit;//0->"m"  1->"hPa"
	float alt_shift;//-900.0 - 900
	uint8_t beep; //0->OFF 1->ON
	float press_shift;
	uint16_t boot_times;
	uint64_t now_time;
	uint64_t used_time;
	uint8_t lock_mode;
	uint8_t cutImgMode; //1->颜色反转 2-> 黑白  3-> 黑白反转
	uint8_t vfo_segmentation;
	uint8_t PrtSc_add_inf;
	uint8_t Headset_set;
	uint8_t poweroffPicStatus;//1->频谱界面，2-》接收机界面，2-》矢量网络分析仪界面，3-》信号源界面 4-》相干仪界面，
	float cable_loss;
	uint16_t at_freq;
	uint8_t autoPeakDelayMax;// 0-> 50ms 1-> 100ms 2 ->500ms 3->1s 4 ->2s 5 ->3s 6 -> 4s 7 ->5s
	/////////////////////////////
	//calibration
	int16_t cal_vco_tune_offset;
	uint8_t cal_vco_tune_onoff;
	//////////////////////////////
	//////////////////////////////
	//////////////////////////////
	uint8_t cal_txrsp_times;

}cfg_all_set_value;
extern cfg_all_set_value cfg_set_value;
//////////////////////////////////////////////////////
 struct cfg_sysset_list_menu
{
	int (*funok)(void* param);
	lv_obj_t * obj;
	lv_obj_t * obj_menu;
	struct cfg_sysset_list_menu *next,*prev;
};
//////////////////////////////////////////////////////
 typedef struct
 {
	  int tim_sec;			/* Seconds.	[0-60] (1 leap second) */
	  int tim_min;			/* Minutes.	[0-59] */
	  int tim_hour;			/* Hours.	[0-23] */
	  int tim_mday;			/* Day.		[1-31] */
	  int tim_mon;			/* Month.	[1-12] */
	  int tim_year;			/* Year  */
 }cfg_sysset_time;

 typedef enum
 {
 	PUNC,//punctuation
 	YEAR,//year
 	MON,//month
 	DAY,//day
 	HOUR,//hour
 	MIN,//minute
 	SEC,//second
 	TXT_TIME_OTHER,
 }app_cfg_sys_settime_enmu;
 struct cfg_sysset_list_time_menu
{
	app_cfg_sys_settime_enmu ID;
	int time_num;
	int (*funok)(void* param);
	lv_obj_t * obj;
	struct cfg_sysset_list_time_menu *next,*prev;
};

typedef struct cfg_sysset_list_menu cfg_sysset_list ;
typedef struct cfg_sysset_list_time_menu cfg_sysset_list_time ;

extern void cfg_sys_set_init(void);

extern void cfg_set_menu_bat_refrash(void);
extern void cfg_set_dgt_bat_refrash(__strdigitalbatton* button);

extern int cfg_sysset_modify_language(void *param);
extern int cfg_sysset_modify_time(void *param);
extern int cfg_sysset_modify_user_name(void *param);
//extern int cfg_sysset_modify_knob_dir(void *param);
extern int cfg_sysset_modify_pressure_unit(void *param);
extern bool itf_set_system_time(cfg_sysset_time str_now_time);
extern bool itf_setGetUsedTimeBootTimes(uint64_t *usedTime,uint16_t *bootTimes,bool isSet);
#endif
