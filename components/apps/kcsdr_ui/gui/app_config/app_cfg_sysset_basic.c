#include "app_cfg_sysset_basic.h"
#include "app_cfg_basic.h"
#include <string.h>

#include <time.h>
#include "../common/enter_str.h"
//#include "../common/app_num_key.h"
#include "../common/num_key.h"

extern cfg_pressure press_alt;
char cfg_ini[100];
bool lcd_test_flag=false;



extern void app_spec_top_menu_lan_update(void);
extern void app_receiver_top_menu_lan_update(void);
extern void app_transceiver_top_menu_lan_update(void);
extern void app_src_top_menu_lan_update(void);
extern void app_itfomt_top_menu_lan_update(void);
extern void app_tx_top_menu_lan_update(void);
static int cfg_userName(void * param);
static  int cfgSys_lock_enter(void *param);
static  int cfgSys_cutimg_enter(void *param);
static  int cfgSys_resetAllnoChan(void *param);
static  int cfgSys_resetAllhasChan(void *param);
//static int cfgSys_refClockCal(void * param);
void cfg_userRefClockCal_display_language_refresh(void);

/*
 * 0->TFT_light
 * 1->key_light
 * 2->apo_timer
 * 3->alt_shift
 * 4->press_shift
 * 5->refClockAdj
 * 6->cable loss
 * 7->at freq
 */
static lv_obj_t * cfg_hid_obj[8];
static lv_obj_t * cfg_unit_obj[8];

typedef enum
{
	LANGUAGE,//language
	TFT_LIGHT,//TFT back light
	TIME,//time
	KEY_LIGHT,
	USER_NAME,
//	KNOB_DIR,
	APO_TIMER,//Automatic shut-down
	PRESSURE_UNIT,//pressure unit
	ALT_SHIFT,//Height compensation
	PRESS_SHIFT,//pressure compensation
	LOCK_MODE,//pressure compensation
	BEEP,
	CUTIMGMODE,//pressure compensation
	VFO_SEGMENTATION,
	PRTSC_ADD_INF,
	HEADSET_SET,
	REF_CLOCK_ADJ,
	CABLE_LOSS,
	AT_FREQ,
	AUTOPEAKDELAYMAX,
	SYS_TXT_OTHER,
}app_cfg_sys_setEnum;


//bool cfg_is_new = true;
cfg_all_set_value cfg_set_value={
		2,//language_buf
		50,//TFT_backlight
		50,//KEY_backlight
		"KCSDR",//USER_NAME
//		0,//KNOB_DIR
		59,//APO_TIMER
		0,//PRESSURE_UNIT
		0.0,//ALT_SHIFT
		1,//BEEP
		0.0,//PRESS_SHIFT
		1,//BOOT_TIMES
		0,//NOW_TIME
		0,//USED_TIME
		2,//lock_mode
		0,//cutimg_mode
		1,//vfo_segmentation
		0,//PrtSc_add_inf
		0,//Headset_set
		2,//poweroffPicStatus
		0.0,//cable_loss
		1000,//at_freq MHz
		0,//autoPeakDelayMax
		/////////////////////////
		//calibration
		0,//uint16_t cal_vco_tune_offset;
		0,//cal_vco_tune_onoff
		////////////////////////
		///////////////////////
		///////////////////////////
		0,//CAL_TXRSP_TIMES_buf
};


typedef struct {
	cfg_sysset_time str_now_time;
	bool error;
	cfg_sysset_list *setNow_ptr;
	cfg_sysset_list_time *listTimeNow_ptr;
	lv_obj_t * sysSet_obj[SYS_TXT_OTHER][TXT_NUM_OTHER];
	lv_obj_t * sysLanSetBck_obj[3];
	lv_obj_t * sysLanSetTxt_obj[3];
	lv_obj_t * sysRefClockAdjDefault_obj;
	lv_obj_t * sysRefClockAdjNowUseTop_obj;
	lv_obj_t * sysRefClocjAdjNowUseNum_obj;

	lv_obj_t * sysSet_obj_time[TXT_TIME_OTHER];
	lv_obj_t * chart_lab_obj;
//	lv_obj_t * chart_lab1_obj;
	lv_obj_t * chart_lab2_obj;
	lv_obj_t * chart_lab2txt_obj;
	lv_obj_t * app_cfg_set_time_error;
	lv_style_t sysSet_selStyle;
	lv_style_t sysSet_NselStyle;

	lv_style_t sysRefClock_sys_style;

	lv_style_t sysSet_enterStyle;
	lv_style_t sysSet_NenterStyle;

	lv_style_t chart_style;
	lv_style_t chart_bar_style;
	lv_style_t chart_bar1_style;


}cfg_sysset_struct;
cfg_sysset_struct * cfg_sysset = NULL;



///////////////////////
static int cfg_sysset_tft_lightNumKey(void * param);
static int cfg_sysset_key_lightNumKey(void * param);
static int cfg_sysset_apoNumKey(void * param);
static int cfg_sysset_alt_shiftNumKey(void * param);
static  int cfg_sysset_modify_beep(void *param);
static int cfg_sysset_press_shiftNumKey(void * param);
static int cfg_sysset_modify_segmentation(void *param);
static int cfg_sysset_modify_PrtSc_add_inf(void *param);
static int cfg_sysset_modify_Headset_set(void *param);
static int cfg_sysset_modify_userRefClockCal_set(void *param);
static int cfg_sysset_modify_autoPeakDelayMax_set(void *param);
static void cfgInitButKey(void);
static int cfg_sysset_cable_lossNumKey(void * param);
static int cfg_sysset_at_freqNumKey(void * param);

#include "../common/statusBar.h"
static warnStr warn_Auto_poweroff =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 5,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};

uint16_t cfg_autoPeakDelayMax(void)
{
	uint8_t style = cfg_set_value.autoPeakDelayMax;
	switch(style)
	{
		case 1:{return 2;break;} //100ms
		case 2:{return 10;break;} //500ms
		case 3:{return 20;break;} //1s
		case 4:{return 40;break;} //2s
		case 5:{return 60;break;} //3s
		case 6:{return 80;break;} //4s
		case 7:{return 100;break;} //5s
		default:return 0 ;break; //50ms
	}
}
char * cfg_autoPeakDelayMax_bufRefresh(char * buf)
{
	uint8_t style = cfg_set_value.autoPeakDelayMax;
	switch(style)
	{
		case 1:{snprintf(cfg_ini,100,"100ms");break;} //100ms
		case 2:{snprintf(cfg_ini,100,"500ms");break;} //500ms
		case 3:{snprintf(cfg_ini,100,"1s");break;} //1s
		case 4:{snprintf(cfg_ini,100,"2s");break;} //2s
		case 5:{snprintf(cfg_ini,100,"3s");break;} //3s
		case 6:{snprintf(cfg_ini,100,"4s");break;} //4s
		case 7:{snprintf(cfg_ini,100,"5s");break;} //5s
		default:snprintf(cfg_ini,100,"OFF");break; //50ms
	}
	return buf;
}
static void cfg_outOfRange(char * txt,int time,int beep_type)
{
	strfunc_statusBar.warn_on(&warn_Auto_poweroff, txt);
	itf_beep_sound(beep_type);
}
static void cfg_locked_refresh(void)
{
	lv_label_set_text(cfg_sysset->sysSet_obj[LOCK_MODE][TXT_TOPIC], config_cp_lan_set_lock_mode[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[LOCK_MODE][TXT_TOPIC],cfg_sysset->sysSet_obj[LOCK_MODE][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);
	if(cfg_set_value.lock_mode == 1)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_lock_mode1[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else if(cfg_set_value.lock_mode == 2)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_lock_mode2[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else if(cfg_set_value.lock_mode == 3)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_lock_mode3[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else if(cfg_set_value.lock_mode == 4)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_lock_mode4[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_lock_mode0[str_config.en_lan][APP_CONFIG_NAME]);
	}
	lv_label_set_text(cfg_sysset->sysSet_obj[LOCK_MODE][TXT_MENU],cfg_ini);
	lv_obj_align(cfg_sysset->sysSet_obj[LOCK_MODE][TXT_MENU],cfg_sysset->sysSet_obj[LOCK_MODE][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-7,0);
}

static void cfg_cutImgMode_refresh(void)
{
	lv_label_set_text(cfg_sysset->sysSet_obj[CUTIMGMODE][TXT_TOPIC], config_cp_lan_set_cutimg_mode[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[CUTIMGMODE][TXT_TOPIC],cfg_sysset->sysSet_obj[CUTIMGMODE][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);
	if(cfg_set_value.cutImgMode == 1)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_cutimg_mode2[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else if(cfg_set_value.cutImgMode == 2)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_cutimg_mode3[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else if(cfg_set_value.cutImgMode == 3)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_cutimg_mode4[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_cutimg_mode1[str_config.en_lan][APP_CONFIG_NAME]);
	}
	lv_label_set_text(cfg_sysset->sysSet_obj[CUTIMGMODE][TXT_MENU],cfg_ini);
	lv_obj_align(cfg_sysset->sysSet_obj[CUTIMGMODE][TXT_MENU],cfg_sysset->sysSet_obj[CUTIMGMODE][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-23,0);
}

static void cfg_VFO_SEGMENTATION_refresh(void)
{
	lv_label_set_text(cfg_sysset->sysSet_obj[VFO_SEGMENTATION][TXT_TOPIC], config_cp_lan_set_vfo_segmentation[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[VFO_SEGMENTATION][TXT_TOPIC],cfg_sysset->sysSet_obj[VFO_SEGMENTATION][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);
	if(cfg_set_value.vfo_segmentation == 0)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_sys_OFF[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else if(cfg_set_value.vfo_segmentation == 1)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_sys_ON[str_config.en_lan][APP_CONFIG_NAME]);
	}

	lv_label_set_text(cfg_sysset->sysSet_obj[VFO_SEGMENTATION][TXT_MENU],cfg_ini);
	lv_obj_align(cfg_sysset->sysSet_obj[VFO_SEGMENTATION][TXT_MENU],cfg_sysset->sysSet_obj[VFO_SEGMENTATION][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-7,0);
}
static void cfg_PrtSc_add_inf_refresh(void)
{
	lv_label_set_text(cfg_sysset->sysSet_obj[PRTSC_ADD_INF][TXT_TOPIC], config_cp_lan_set_PrtSc_add_inf[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[PRTSC_ADD_INF][TXT_TOPIC],cfg_sysset->sysSet_obj[PRTSC_ADD_INF][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);
	if(cfg_set_value.PrtSc_add_inf == 0)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_sys_OFF[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else if(cfg_set_value.PrtSc_add_inf == 1)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_sys_ON[str_config.en_lan][APP_CONFIG_NAME]);
	}

	lv_label_set_text(cfg_sysset->sysSet_obj[PRTSC_ADD_INF][TXT_MENU],cfg_ini);
	lv_obj_align(cfg_sysset->sysSet_obj[PRTSC_ADD_INF][TXT_MENU],cfg_sysset->sysSet_obj[PRTSC_ADD_INF][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-23,0);
}
static void cfg_headset_set_refresh(void)
{
	lv_label_set_text(cfg_sysset->sysSet_obj[HEADSET_SET][TXT_TOPIC], config_cp_lan_set_headset_set[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[HEADSET_SET][TXT_TOPIC],cfg_sysset->sysSet_obj[HEADSET_SET][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);
	if(cfg_set_value.Headset_set == 0)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_sys_OFF[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else if(cfg_set_value.Headset_set == 1)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_sys_ON[str_config.en_lan][APP_CONFIG_NAME]);
	}

	lv_label_set_text(cfg_sysset->sysSet_obj[HEADSET_SET][TXT_MENU],cfg_ini);
	lv_obj_align(cfg_sysset->sysSet_obj[HEADSET_SET][TXT_MENU],cfg_sysset->sysSet_obj[HEADSET_SET][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-7,0);
}

//static void cfg_refClockAdj_refresh(void)
//{
//	lv_label_set_text(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_TOPIC], cfg_lan_calRefClock[str_config.en_lan][APP_CONFIG_NAME]);
//	lv_obj_align(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_TOPIC],cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,15);
//	snprintf(cfg_ini,100,"%d",cfg_set_value.cal_vco_tune_offset);
//	lv_label_set_text(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_MENU],cfg_ini);
////	lv_obj_align(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_MENU],cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-23,0);
//}

static void cfg_refClockAdj_refresh(void)
{
	lv_label_set_text(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_TOPIC], cfg_lan_calRefClock[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_TOPIC],cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,15);
	if(cfg_set_value.cal_vco_tune_onoff == 0)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_sys_OFF[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else if(cfg_set_value.cal_vco_tune_onoff == 1)
	{
		snprintf(cfg_ini,100,"%s",config_cp_lan_sys_ON[str_config.en_lan][APP_CONFIG_NAME]);
	}
	lv_label_set_text(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_MENU],cfg_ini);
		lv_obj_align(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_MENU],cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-23,0);
	if(1)
	{
		snprintf(cfg_ini,100,"%d",cfg_set_value.cal_vco_tune_offset);
		lv_label_set_text(cfg_hid_obj[5],cfg_ini);
		lv_obj_align(cfg_hid_obj[5],cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-100,0);
	}

}
static void cfg_sys_set_style_init(void)
{
	lv_style_copy(&cfg_sysset->chart_style, &lv_style_plain);
	cfg_sysset->chart_style.line.width = 1;
	cfg_sysset->chart_style.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	cfg_sysset->chart_style.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);

	lv_style_copy(&cfg_sysset->chart_bar_style, &lv_style_plain);
	cfg_sysset->chart_bar_style.body.main_color= LV_COLOR_MAKE(0x3A, 0x5F, 0xCD);
	cfg_sysset->chart_bar_style.body.grad_color= LV_COLOR_MAKE(0x3A, 0x5F, 0xCD);

	cfg_sysset->chart_bar_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	cfg_sysset->chart_bar_style.text.font = &kcfont30_genp;
	cfg_sysset->chart_bar_style.line.width = 1;

	/*Create a style for the lab*/
	lv_style_copy(&cfg_sysset->chart_bar1_style, &lv_style_plain);
	cfg_sysset->chart_bar1_style.text.color=LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	cfg_sysset->chart_bar1_style.body.grad_color = LV_COLOR_TEAL;//LV_COLOR_MAKE(0x36, 0x64, 0x8B);//
	cfg_sysset->chart_bar1_style.body.main_color = LV_COLOR_TEAL;//LV_COLOR_MAKE(0x36, 0x64, 0x8B);//LV_COLOR_TEAL;
	cfg_sysset->chart_bar1_style.text.font = &kcfont30_genp;
	cfg_sysset->chart_bar1_style.body.padding.hor = 3;
	cfg_sysset->chart_bar1_style.body.padding.ver = 3;



	lv_style_copy(&cfg_sysset->sysSet_selStyle, &cfg_sysset->chart_bar1_style);
	cfg_sysset->sysSet_selStyle.body.grad_color = LV_COLOR_MAKE(0x50, 0x50, 0x50);
	cfg_sysset->sysSet_selStyle.body.main_color = LV_COLOR_MAKE(0x50, 0x50, 0x50);
//	cfg_sysset->sysSet_selStyle.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);//LV_COLOR_CYAN;

//	cfg_sysset->sysSet_selStyle.body.grad_color = LV_COLOR_TEAL;
//	cfg_sysset->sysSet_selStyle.body.main_color = LV_COLOR_TEAL;
	cfg_sysset->sysSet_selStyle.text.color = LV_COLOR_WHITE;//LV_COLOR_CYAN;

	lv_style_copy(&cfg_sysset->sysRefClock_sys_style, &cfg_sysset->sysSet_selStyle);
	cfg_sysset->sysRefClock_sys_style.text.color = LV_COLOR_SILVER;//LV_COLOR_CYAN;
	cfg_sysset->sysRefClock_sys_style.text.font = &kcfont24_genp;

	lv_style_copy(&cfg_sysset->sysSet_NselStyle, &cfg_sysset->chart_bar1_style);
	cfg_sysset->sysSet_NselStyle.body.grad_color = LV_COLOR_BLACK;
	cfg_sysset->sysSet_NselStyle.body.main_color = LV_COLOR_BLACK;
	cfg_sysset->sysSet_NselStyle.text.color = LV_COLOR_WHITE;//LV_COLOR_CYAN;
}
static void cfg_sys_set_bck_create(void)
{
	cfg_sysset->chart_lab_obj = lv_chart_create(app_cfg_father_obj_lab, NULL);
	lv_obj_set_size(cfg_sysset->chart_lab_obj, 803, 390);
	lv_obj_set_pos(cfg_sysset->chart_lab_obj,-2,29);
	lv_obj_set_style(cfg_sysset->chart_lab_obj, &cfg_sysset->chart_style);
	lv_chart_set_div_line_count(cfg_sysset->chart_lab_obj, 11, 1);

	/*Create a chart top*/
	cfg_sysset->chart_lab2_obj = lv_obj_create(app_cfg_father_obj_lab, NULL);
	lv_obj_set_size(cfg_sysset->chart_lab2_obj, 800, 30);
	lv_obj_set_pos(cfg_sysset->chart_lab2_obj,0,0);
	lv_obj_set_style(cfg_sysset->chart_lab2_obj, &cfg_sysset->chart_bar_style);
	/*Create a chart top lab*/

	cfg_sysset->chart_lab2txt_obj =  lv_label_create(cfg_sysset->chart_lab2_obj, NULL);
	lv_label_set_text(cfg_sysset->chart_lab2txt_obj, config_cp_lan_system_set[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(cfg_sysset->chart_lab2txt_obj, &cfg_sysset->chart_bar_style);
	lv_obj_set_pos(cfg_sysset->chart_lab2txt_obj, 10 , -1);
}
static void cfg_sys_set_time_create(void)
{
	int time_base_pos = 120;
	int time_base_y = 3;
	time_t t_t = time(NULL);
	struct tm *str_tm = localtime(&t_t);
	cfg_sysset->str_now_time.tim_year=str_tm->tm_year+1900;
	cfg_sysset->str_now_time.tim_mon=str_tm->tm_mon + 1;
//	cfg_sysset->str_now_time.tim_mon=12;
	cfg_sysset->str_now_time.tim_mday=str_tm->tm_mday;
	cfg_sysset->str_now_time.tim_hour=str_tm->tm_hour;
//	cfg_sysset->str_now_time.tim_hour = 24;
	cfg_sysset->str_now_time.tim_min=str_tm->tm_min;
	cfg_sysset->str_now_time.tim_sec=str_tm->tm_sec;
//	printf_str("time = %d-%d-%d %d:%d:%d\n",cfg_sysset->str_now_time.tim_year,
//			cfg_sysset->str_now_time.tim_mon+1,cfg_sysset->str_now_time.tim_mday,cfg_sysset->str_now_time.tim_hour,
//			cfg_sysset->str_now_time.tim_min,cfg_sysset->str_now_time.tim_sec);

	/*Create a lab  time year menu*/
	cfg_sysset->sysSet_obj_time[YEAR] =  lv_label_create(cfg_sysset->sysSet_obj[TIME][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj_time[YEAR], &cfg_sysset->chart_bar1_style);
	snprintf(cfg_ini,100,"%04d",cfg_sysset->str_now_time.tim_year);
	lv_label_set_text(cfg_sysset->sysSet_obj_time[YEAR],cfg_ini);
	lv_obj_set_pos(cfg_sysset->sysSet_obj_time[YEAR], time_base_pos-26 , time_base_y);
	lv_label_set_body_draw(cfg_sysset->sysSet_obj_time[YEAR],false);
	/*********************************************************************************/
	/*********************************************************************************/
	cfg_sysset_list_time *ti_p,*ti_t;
	cfg_sysset_list_time *ti_head;
	ti_head=(cfg_sysset_list_time *)malloc(sizeof(cfg_sysset_list_time));//
	memset(ti_head, 0, sizeof(cfg_sysset_list_time));
	ti_p = ti_head;
	ti_p->funok= NULL;
	ti_p->obj = cfg_sysset->sysSet_obj_time[YEAR];
	ti_p->time_num = cfg_sysset->str_now_time.tim_year;
	ti_p->ID = YEAR;
	/*********************************************************************************/
	/*********************************************************************************/
	/*Create a lab  time mon menu*/
	cfg_sysset->sysSet_obj_time[MON] =  lv_label_create(cfg_sysset->sysSet_obj[TIME][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj_time[MON], &cfg_sysset->chart_bar1_style);
	snprintf(cfg_ini,100,"%02d",cfg_sysset->str_now_time.tim_mon);
	lv_label_set_text(cfg_sysset->sysSet_obj_time[MON],cfg_ini);
	lv_obj_set_pos(cfg_sysset->sysSet_obj_time[MON], time_base_pos+60 , time_base_y);
	lv_label_set_body_draw(cfg_sysset->sysSet_obj_time[MON],false);
	/***************************************/
	ti_p=(cfg_sysset_list_time *)malloc(sizeof(cfg_sysset_list_time));
	memset(ti_p, 0, sizeof(cfg_sysset_list_time));
	ti_head->next = ti_p;
	ti_p->prev = ti_head;
	ti_t = ti_p;
	ti_p->obj = cfg_sysset->sysSet_obj_time[MON];
	ti_p->funok = NULL;
	ti_p->time_num = cfg_sysset->str_now_time.tim_mon;
	ti_p->ID = MON;
	/*Create a lab  time day menu*/
	cfg_sysset->sysSet_obj_time[DAY] =  lv_label_create(cfg_sysset->sysSet_obj[TIME][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj_time[DAY], &cfg_sysset->chart_bar1_style);
	snprintf(cfg_ini,100,"%02d",cfg_sysset->str_now_time.tim_mday);
	lv_label_set_text(cfg_sysset->sysSet_obj_time[DAY],cfg_ini);
	lv_obj_set_pos(cfg_sysset->sysSet_obj_time[DAY], time_base_pos+111 , time_base_y);
	lv_label_set_body_draw(cfg_sysset->sysSet_obj_time[DAY],false);
	/***************************************/
	ti_p=(cfg_sysset_list_time *)malloc(sizeof(cfg_sysset_list_time));
	memset(ti_p, 0, sizeof(cfg_sysset_list_time));
	ti_t->next = ti_p;
	ti_p->prev = ti_t;
	ti_t = ti_p;
	ti_p->obj = cfg_sysset->sysSet_obj_time[DAY];
	ti_p->funok = NULL;
	ti_p->time_num = cfg_sysset->str_now_time.tim_mday;
	ti_p->ID = DAY;
	/*Create a lab  time hour menu*/
	cfg_sysset->sysSet_obj_time[HOUR] =  lv_label_create(cfg_sysset->sysSet_obj[TIME][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj_time[HOUR], &cfg_sysset->chart_bar1_style);
	snprintf(cfg_ini,100,"%02d",cfg_sysset->str_now_time.tim_hour);
	lv_label_set_text(cfg_sysset->sysSet_obj_time[HOUR],cfg_ini);
	lv_obj_set_pos(cfg_sysset->sysSet_obj_time[HOUR], time_base_pos+155 , time_base_y);
	lv_label_set_body_draw(cfg_sysset->sysSet_obj_time[HOUR],false);
	/***************************************/
	ti_p=(cfg_sysset_list_time *)malloc(sizeof(cfg_sysset_list_time));
	memset(ti_p, 0, sizeof(cfg_sysset_list_time));
	ti_t->next = ti_p;
	ti_p->prev = ti_t;
	ti_t = ti_p;
	ti_p->obj = cfg_sysset->sysSet_obj_time[HOUR];
	ti_p->funok = NULL;
	ti_p->time_num = cfg_sysset->str_now_time.tim_hour;
	ti_p->ID = HOUR;
	/*Create a lab  time min menu*/
	cfg_sysset->sysSet_obj_time[MIN] =  lv_label_create(cfg_sysset->sysSet_obj[TIME][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj_time[MIN], &cfg_sysset->chart_bar1_style);
	snprintf(cfg_ini,100,"%02d",cfg_sysset->str_now_time.tim_min);
	lv_label_set_text(cfg_sysset->sysSet_obj_time[MIN],cfg_ini);
	lv_obj_set_pos(cfg_sysset->sysSet_obj_time[MIN], time_base_pos+199 , time_base_y);
	lv_label_set_body_draw(cfg_sysset->sysSet_obj_time[MIN],false);
	/***************************************/
	ti_p=(cfg_sysset_list_time *)malloc(sizeof(cfg_sysset_list_time));
	memset(ti_p, 0, sizeof(cfg_sysset_list_time));
	ti_t->next = ti_p;
	ti_p->prev = ti_t;
	ti_t = ti_p;
	ti_p->obj = cfg_sysset->sysSet_obj_time[MIN];
	ti_p->funok = NULL;
	ti_p->time_num = cfg_sysset->str_now_time.tim_min;
	ti_p->ID = MIN;
	/*Create a lab  time sec menu*/
	cfg_sysset->sysSet_obj_time[SEC] =  lv_label_create(cfg_sysset->sysSet_obj[TIME][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj_time[SEC], &cfg_sysset->chart_bar1_style);
	snprintf(cfg_ini,100,"%02d",cfg_sysset->str_now_time.tim_sec);
	lv_label_set_text(cfg_sysset->sysSet_obj_time[SEC],cfg_ini);
	lv_obj_set_pos(cfg_sysset->sysSet_obj_time[SEC], time_base_pos+243 , time_base_y);
	lv_label_set_body_draw(cfg_sysset->sysSet_obj_time[SEC],false);
	/***************************************/
	ti_p=(cfg_sysset_list_time *)malloc(sizeof(cfg_sysset_list_time));
	memset(ti_p, 0, sizeof(cfg_sysset_list_time));
	ti_t->next = ti_p;
	ti_p->prev = ti_t;
	ti_t = ti_p;
	ti_p->obj = cfg_sysset->sysSet_obj_time[SEC];
	ti_p->funok = NULL;
	ti_p->time_num = cfg_sysset->str_now_time.tim_sec;
	/********last*****/
	ti_head->prev = ti_t;
	ti_t->next = ti_head;
	ti_p->ID = SEC;
	/*************/
	cfg_sysset->listTimeNow_ptr = ti_head;
	/*Create a lab  time  punc menu*/
	/* Each separator has its own slot. Spaces in a proportional font do not
	 * correspond to the independently editable date/time fields. */
	static const int separator_x[] = {45, 96, 191, 235};
	for (int i = 0; i < 4; ++i)
	{
		lv_obj_t *sep = lv_label_create(cfg_sysset->sysSet_obj[TIME][BACKGROUND], NULL);
		if (i == 0)
			cfg_sysset->sysSet_obj_time[PUNC] = sep;
		lv_obj_set_style(sep, &cfg_sysset->chart_bar1_style);
		lv_label_set_text(sep, i < 2 ? "-" : ":");
		lv_obj_set_pos(sep, time_base_pos + separator_x[i], time_base_y);
	}
}
///////////////////////////
extern lv_font_t kcfont30_genp;
void cfg_sys_set_init(void)
{
	cfg_sysset = (cfg_sysset_struct *)malloc(sizeof(cfg_sysset_struct));//
	memset(cfg_sysset, 0, sizeof(cfg_sysset_struct));
	cfg_sysset->error = false;
	if(pubNumKey == NULL)
	{
		pubNumKey = (PubNumkey_t*)realloc(pubNumKey,sizeof(PubNumkey_t));
		memset(pubNumKey,0,sizeof(PubNumkey_t));
	}

	cfg_sys_set_style_init();
	cfg_sys_set_bck_create();
    /*********************************************************************************/
	cfg_sysset_list *p,*t;
	cfg_sysset_list *head;
	head=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));//
	memset(head, 0, sizeof(cfg_sysset_list));
	p = head;
	/*********************************************************************************/
	/*Create a lab language background*/
	cfg_sysset->sysSet_obj[LANGUAGE][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
	lv_obj_set_size(cfg_sysset->sysSet_obj[LANGUAGE][BACKGROUND],399,32);
	lv_obj_set_pos(cfg_sysset->sysSet_obj[LANGUAGE][BACKGROUND],2,0);
	lv_obj_set_style(cfg_sysset->sysSet_obj[LANGUAGE][BACKGROUND], &cfg_sysset->sysSet_selStyle);

	cfg_sysset->sysSet_obj[LANGUAGE][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[LANGUAGE][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[LANGUAGE][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
	lv_label_set_text(cfg_sysset->sysSet_obj[LANGUAGE][TXT_TOPIC], config_cp_lan_sys_set_language[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[LANGUAGE][TXT_TOPIC],cfg_sysset->sysSet_obj[LANGUAGE][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);
//	lv_label_set_body_draw(cfg_sysset->sysSet_obj[LANGUAGE][TXT_TOPIC],true);

	cfg_sysset->sysSet_obj[LANGUAGE][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[LANGUAGE][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[LANGUAGE][TXT_MENU], &cfg_sysset->chart_bar1_style);
	lv_label_set_recolor(cfg_sysset->sysSet_obj[LANGUAGE][TXT_MENU], true);
	if(cfg_set_value.language == 2)
		lv_label_set_text(cfg_sysset->sysSet_obj[LANGUAGE][TXT_MENU],"简体中文");
	else
		lv_label_set_text(cfg_sysset->sysSet_obj[LANGUAGE][TXT_MENU],"English");
	lv_obj_align(cfg_sysset->sysSet_obj[LANGUAGE][TXT_MENU],
			cfg_sysset->sysSet_obj[LANGUAGE][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-8,0);
	/**************************************************************************************/
	/*create list for the menu set system*/
	p->obj = cfg_sysset->sysSet_obj[LANGUAGE][BACKGROUND];
	p->obj_menu = cfg_sysset->sysSet_obj[LANGUAGE][TXT_MENU];
	p->funok = cfg_sysset_modify_language;
/**************************************************************************************/
	/*Create a lab  tftlight  background*/
	cfg_sysset->sysSet_obj[TFT_LIGHT][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
	lv_obj_set_size(cfg_sysset->sysSet_obj[TFT_LIGHT][BACKGROUND],400,32);
	lv_obj_set_pos(cfg_sysset->sysSet_obj[TFT_LIGHT][BACKGROUND],402,0);
	lv_obj_set_style(cfg_sysset->sysSet_obj[TFT_LIGHT][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
	/*Create a lab  tftlight*/
	cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[TFT_LIGHT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
	lv_label_set_text(cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_TOPIC], config_cp_lan_sys_set_tftlight[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_pos(cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_TOPIC], 8 , 0);

	cfg_hid_obj[0] = lv_label_create(cfg_sysset->sysSet_obj[TFT_LIGHT][BACKGROUND], NULL);
	lv_obj_set_hidden(cfg_hid_obj[0], true);

	/*Create a lab  tftlight menu*/
	cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[TFT_LIGHT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_MENU], &cfg_sysset->chart_bar1_style);
	snprintf(cfg_ini,100,"%d",cfg_set_value.tftbck_light);
	lv_label_set_text(cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_MENU],cfg_ini);


	cfg_unit_obj[0] = lv_label_create(cfg_sysset->sysSet_obj[TFT_LIGHT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_unit_obj[0], &cfg_sysset->chart_bar1_style);
	lv_label_set_text(cfg_unit_obj[0],"%");
	lv_obj_set_pos(cfg_unit_obj[0],361,3);

	lv_obj_align(cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_MENU],cfg_unit_obj[0],LV_ALIGN_OUT_LEFT_MID,-4,0);
	lv_obj_align(cfg_hid_obj[0],cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_MENU],LV_ALIGN_OUT_LEFT_MID,-7,0);
	/***************************************/
	p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
	memset(p, 0, sizeof(cfg_sysset_list));
	head->next = p;
	p->prev = head;
	t = p;
	p->obj = cfg_sysset->sysSet_obj[TFT_LIGHT][BACKGROUND];
	p->obj_menu = cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_MENU];
	p->funok = cfg_sysset_tft_lightNumKey;

	/**************************************************************************************/
	/*Create a lab  time  background*/
	cfg_sysset->sysSet_obj[TIME][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
	lv_obj_set_size(cfg_sysset->sysSet_obj[TIME][BACKGROUND],399,32);
	lv_obj_set_pos(cfg_sysset->sysSet_obj[TIME][BACKGROUND],2,33);
	lv_obj_set_style(cfg_sysset->sysSet_obj[TIME][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
	/*Create a lab  time*/
	cfg_sysset->sysSet_obj[TIME][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[TIME][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[TIME][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
	lv_label_set_text(cfg_sysset->sysSet_obj[TIME][TXT_TOPIC], config_cp_lan_sys_set_time[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[TIME][TXT_TOPIC],cfg_sysset->sysSet_obj[TIME][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);

	cfg_sys_set_time_create();
	/***************************************/
	p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
	memset(p, 0, sizeof(cfg_sysset_list));
	t->next = p;
	p->prev = t;
	t = p;
	p->obj = cfg_sysset->sysSet_obj[TIME][BACKGROUND];
//	p->obj_menu = NULL;
	p->funok = cfg_sysset_modify_time;
	/******************************************************/
	/*Create a lab  keylight  background*/
	cfg_sysset->sysSet_obj[KEY_LIGHT][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
	lv_obj_set_size(cfg_sysset->sysSet_obj[KEY_LIGHT][BACKGROUND],400,32);
	lv_obj_set_pos(cfg_sysset->sysSet_obj[KEY_LIGHT][BACKGROUND],402,33);
	lv_obj_set_style(cfg_sysset->sysSet_obj[KEY_LIGHT][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
	/*Create a lab  keylight*/
	cfg_sysset->sysSet_obj[KEY_LIGHT][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[KEY_LIGHT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[KEY_LIGHT][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
	lv_label_set_text(cfg_sysset->sysSet_obj[KEY_LIGHT][TXT_TOPIC], config_cp_lan_sys_set_keylight[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[KEY_LIGHT][TXT_TOPIC],cfg_sysset->sysSet_obj[KEY_LIGHT][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);
	cfg_hid_obj[1] = lv_label_create(cfg_sysset->sysSet_obj[KEY_LIGHT][BACKGROUND], NULL);
	lv_obj_set_hidden(cfg_hid_obj[1], true);

	/*Create a lab  keylight menu*/
	cfg_sysset->sysSet_obj[KEY_LIGHT][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[KEY_LIGHT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[KEY_LIGHT][TXT_MENU], &cfg_sysset->chart_bar1_style);
	snprintf(cfg_ini,100,"%d",cfg_set_value.keybck_light);
	lv_label_set_text(cfg_sysset->sysSet_obj[KEY_LIGHT][TXT_MENU],cfg_ini);

	cfg_unit_obj[1] = lv_label_create(cfg_sysset->sysSet_obj[KEY_LIGHT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_unit_obj[1], &cfg_sysset->chart_bar1_style);
	lv_label_set_text(cfg_unit_obj[1],"%");
	lv_obj_set_pos(cfg_unit_obj[1],361,3);
	lv_obj_align(cfg_sysset->sysSet_obj[KEY_LIGHT][TXT_MENU],cfg_unit_obj[1],LV_ALIGN_OUT_LEFT_MID,-4,0);
	lv_obj_align(cfg_hid_obj[1],cfg_sysset->sysSet_obj[KEY_LIGHT][TXT_MENU],LV_ALIGN_OUT_LEFT_MID,-7,0);

	/***************************************/
	p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
	memset(p, 0, sizeof(cfg_sysset_list));
	t->next = p;
	p->prev = t;
	t = p;
	p->obj = cfg_sysset->sysSet_obj[KEY_LIGHT][BACKGROUND];
	p->obj_menu = cfg_sysset->sysSet_obj[KEY_LIGHT][TXT_MENU];
	p->funok = cfg_sysset_key_lightNumKey;
/******************************************************/
	/*Create a lab  username  background*/
	cfg_sysset->sysSet_obj[USER_NAME][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
	lv_obj_set_size(cfg_sysset->sysSet_obj[USER_NAME][BACKGROUND],399,31);
	lv_obj_set_pos(cfg_sysset->sysSet_obj[USER_NAME][BACKGROUND],2,66);
	lv_obj_set_style(cfg_sysset->sysSet_obj[USER_NAME][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
	/*Create a lab  user name*/
	cfg_sysset->sysSet_obj[USER_NAME][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[USER_NAME][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[USER_NAME][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
	lv_label_set_text(cfg_sysset->sysSet_obj[USER_NAME][TXT_TOPIC], config_cp_lan_set_user_name[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[USER_NAME][TXT_TOPIC],cfg_sysset->sysSet_obj[USER_NAME][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);
	/*Create a lab  username menu*/
	cfg_sysset->sysSet_obj[USER_NAME][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[USER_NAME][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[USER_NAME][TXT_MENU], &cfg_sysset->chart_bar1_style);
	lv_label_set_recolor(cfg_sysset->sysSet_obj[USER_NAME][TXT_MENU], false);
	snprintf(cfg_ini,100,"%s",cfg_set_value.USER_NAME_buf);
	lv_label_set_text(cfg_sysset->sysSet_obj[USER_NAME][TXT_MENU],cfg_ini);
	lv_obj_align(cfg_sysset->sysSet_obj[USER_NAME][TXT_MENU],cfg_sysset->sysSet_obj[USER_NAME][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_label_set_body_draw(cfg_sysset->sysSet_obj[USER_NAME][TXT_MENU],false);
	/*create list for the menu set system*/
	/***************************************/
	p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
	memset(p, 0, sizeof(cfg_sysset_list));
	t->next = p;
	p->prev = t;
	t = p;
	p->obj = cfg_sysset->sysSet_obj[USER_NAME][BACKGROUND];
	p->obj_menu = cfg_sysset->sysSet_obj[USER_NAME][TXT_MENU];
	p->funok = cfg_userName;
	/******************************************************/
	/*Create a lab  APO timer (Automatic shut-down) background*/
	cfg_sysset->sysSet_obj[APO_TIMER][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
	lv_obj_set_size(cfg_sysset->sysSet_obj[APO_TIMER][BACKGROUND],400,31);
	lv_obj_set_pos(cfg_sysset->sysSet_obj[APO_TIMER][BACKGROUND],402,66);
	lv_obj_set_style(cfg_sysset->sysSet_obj[APO_TIMER][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
	/*Create a lab  APO timer*/
	cfg_sysset->sysSet_obj[APO_TIMER][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[APO_TIMER][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[APO_TIMER][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
	lv_label_set_text(cfg_sysset->sysSet_obj[APO_TIMER][TXT_TOPIC], config_cp_lan_set_apo_timer[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[APO_TIMER][TXT_TOPIC],cfg_sysset->sysSet_obj[APO_TIMER][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);
	cfg_hid_obj[2] = lv_label_create(cfg_sysset->sysSet_obj[APO_TIMER][BACKGROUND], NULL);
	lv_obj_set_hidden(cfg_hid_obj[2], true);
	/*Create a lab  APO timer menu*/
	cfg_sysset->sysSet_obj[APO_TIMER][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[APO_TIMER][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[APO_TIMER][TXT_MENU], &cfg_sysset->chart_bar1_style);
	if(cfg_set_value.apo_timer == 0)
	{
		snprintf(cfg_ini,100,"OFF");
	}
	else
	{
		snprintf(cfg_ini,100,"%d",cfg_set_value.apo_timer);
	}
	lv_label_set_text(cfg_sysset->sysSet_obj[APO_TIMER][TXT_MENU],cfg_ini);
	cfg_unit_obj[2] = lv_label_create(cfg_sysset->sysSet_obj[APO_TIMER][BACKGROUND], NULL);
	lv_obj_set_style(cfg_unit_obj[2], &cfg_sysset->chart_bar1_style);
	lv_label_set_text(cfg_unit_obj[2],"min");
//	lv_obj_align(cfg_unit_obj[2],cfg_sysset->sysSet_obj[APO_TIMER][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_set_pos(cfg_unit_obj[2],341,3);

	lv_obj_align(cfg_sysset->sysSet_obj[APO_TIMER][TXT_MENU],cfg_unit_obj[2],LV_ALIGN_OUT_LEFT_MID,-4,0);
	lv_obj_align(cfg_hid_obj[2],cfg_sysset->sysSet_obj[APO_TIMER][TXT_MENU],LV_ALIGN_OUT_LEFT_MID,-7,0);
	/*create list for the menu set system*/
	/***************************************/
	p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
	memset(p, 0, sizeof(cfg_sysset_list));
	t->next = p;
	p->prev = t;
	t = p;
	p->obj = cfg_sysset->sysSet_obj[APO_TIMER][BACKGROUND];
	p->obj_menu = cfg_sysset->sysSet_obj[APO_TIMER][TXT_MENU];
	p->funok = cfg_sysset_apoNumKey;
	/******************************************************/
	/******************************************************/
	/*Create a lab  PRESSURE_UNIT background*/
	cfg_sysset->sysSet_obj[PRESSURE_UNIT][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
	lv_obj_set_size(cfg_sysset->sysSet_obj[PRESSURE_UNIT][BACKGROUND],399,32);
	lv_obj_set_pos(cfg_sysset->sysSet_obj[PRESSURE_UNIT][BACKGROUND],2,98);
	lv_obj_set_style(cfg_sysset->sysSet_obj[PRESSURE_UNIT][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
	/*Create a lab PRESSURE_UNIT*/
	cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[PRESSURE_UNIT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
	lv_label_set_text(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_TOPIC], config_cp_lan_set_pressure_unit[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_TOPIC],cfg_sysset->sysSet_obj[PRESSURE_UNIT][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);
	/*Create a lab  PRESSURE_UNIT menu*/
	cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[PRESSURE_UNIT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_MENU], &cfg_sysset->chart_bar1_style);
	lv_label_set_recolor(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_MENU], true);
	if(cfg_set_value.pressure_unit == 0)
	lv_label_set_text(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_MENU],"m");
	else
		lv_label_set_text(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_MENU],"hPa");

	lv_obj_align(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_MENU],cfg_sysset->sysSet_obj[PRESSURE_UNIT][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-7,0);
	lv_label_set_body_draw(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_MENU],false);
	/*create list for the menu set system*/
	/***************************************/
	p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
	memset(p, 0, sizeof(cfg_sysset_list));
	t->next = p;
	p->prev = t;
	t = p;
	p->obj = cfg_sysset->sysSet_obj[PRESSURE_UNIT][BACKGROUND];
	p->obj_menu = cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_MENU];
	p->funok = cfg_sysset_modify_pressure_unit;
	/******************************************************/
	/******************************************************/
	/*Create a lab  ALT shift background*/
	cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
//	lv_obj_set_size(cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND],399,33);
//	lv_obj_set_pos(cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND],2,136);
		lv_obj_set_size(cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND],400,32);
		lv_obj_set_pos(cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND],402,98);
	lv_obj_set_style(cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
	/*Create a lab ALT shift*/
	cfg_sysset->sysSet_obj[ALT_SHIFT][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[ALT_SHIFT][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
	lv_label_set_text(cfg_sysset->sysSet_obj[ALT_SHIFT][TXT_TOPIC], config_cp_lan_set_alt_shift[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[ALT_SHIFT][TXT_TOPIC],cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);


	cfg_hid_obj[3] = lv_label_create(cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND], NULL);
	lv_obj_set_hidden(cfg_hid_obj[3], true);

	/*Create a lab  ALT shift menu*/
	cfg_sysset->sysSet_obj[ALT_SHIFT][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[ALT_SHIFT][TXT_MENU], &cfg_sysset->chart_bar1_style);
	snprintf(cfg_ini,100,"%.1f",cfg_set_value.alt_shift);
	lv_label_set_text(cfg_sysset->sysSet_obj[ALT_SHIFT][TXT_MENU],cfg_ini);


	cfg_unit_obj[3] = lv_label_create(cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_unit_obj[3], &cfg_sysset->chart_bar1_style);
	lv_label_set_text(cfg_unit_obj[3],"m");
//	lv_obj_align(cfg_unit_obj[3],cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_set_pos(cfg_unit_obj[3],360,3);

	lv_obj_align(cfg_sysset->sysSet_obj[ALT_SHIFT][TXT_MENU],cfg_unit_obj[3],LV_ALIGN_OUT_LEFT_MID,-4,0);
	lv_obj_align(cfg_hid_obj[3],cfg_sysset->sysSet_obj[ALT_SHIFT][TXT_MENU],LV_ALIGN_OUT_LEFT_MID,-7,0);

	/*create list for the menu set system*/
	/***************************************/
	p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
	memset(p, 0, sizeof(cfg_sysset_list));
	t->next = p;
	p->prev = t;
	t = p;
	p->obj = cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND];
	p->obj_menu = cfg_sysset->sysSet_obj[ALT_SHIFT][TXT_MENU];
	p->funok = cfg_sysset_alt_shiftNumKey;
	/******************************************************/
	/******************************************************/
	/******************************************************/
	/*Create a lab  ALT shift background*/
	cfg_sysset->sysSet_obj[BEEP][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
	lv_obj_set_size(cfg_sysset->sysSet_obj[BEEP][BACKGROUND],399,31);
	lv_obj_set_pos(cfg_sysset->sysSet_obj[BEEP][BACKGROUND],2,131);
	lv_obj_set_style(cfg_sysset->sysSet_obj[BEEP][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
	/*Create a lab ALT shift*/
	cfg_sysset->sysSet_obj[BEEP][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[BEEP][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[BEEP][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
	lv_label_set_text(cfg_sysset->sysSet_obj[BEEP][TXT_TOPIC], config_cp_lan_beep[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[BEEP][TXT_TOPIC],cfg_sysset->sysSet_obj[BEEP][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);
	/*Create a lab  ALT shift menu*/
	cfg_sysset->sysSet_obj[BEEP][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[BEEP][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[BEEP][TXT_MENU], &cfg_sysset->chart_bar1_style);
	lv_label_set_recolor(cfg_sysset->sysSet_obj[BEEP][TXT_MENU], true);
    if(cfg_set_value.beep == 0)
    	lv_label_set_text(cfg_sysset->sysSet_obj[BEEP][TXT_MENU],"OFF");
    else
    	lv_label_set_text(cfg_sysset->sysSet_obj[BEEP][TXT_MENU],"ON");

	lv_obj_align(cfg_sysset->sysSet_obj[BEEP][TXT_MENU],cfg_sysset->sysSet_obj[BEEP][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-7,0);
	lv_label_set_body_draw(cfg_sysset->sysSet_obj[BEEP][TXT_MENU],false);
	/*create list for the menu set system*/
	/***************************************/
	p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
	memset(p, 0, sizeof(cfg_sysset_list));
	t->next = p;
	p->prev = t;
	t = p;
	p->obj = cfg_sysset->sysSet_obj[BEEP][BACKGROUND];
	p->obj_menu = cfg_sysset->sysSet_obj[BEEP][TXT_MENU];
	p->funok = cfg_sysset_modify_beep;
	/******************************************************/
	/******************************************************/
	/*Create a lab  PRESS_SHIFT background*/
	cfg_sysset->sysSet_obj[PRESS_SHIFT][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
	lv_obj_set_size(cfg_sysset->sysSet_obj[PRESS_SHIFT][BACKGROUND],400,31);
	lv_obj_set_pos(cfg_sysset->sysSet_obj[PRESS_SHIFT][BACKGROUND],402,131);
	lv_obj_set_style(cfg_sysset->sysSet_obj[PRESS_SHIFT][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
	/*Create a lab PRESS_SHIFT*/
	cfg_sysset->sysSet_obj[PRESS_SHIFT][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[PRESS_SHIFT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[PRESS_SHIFT][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
	lv_label_set_text(cfg_sysset->sysSet_obj[PRESS_SHIFT][TXT_TOPIC], config_cp_lan_set_press_shift[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysset->sysSet_obj[PRESS_SHIFT][TXT_TOPIC],cfg_sysset->sysSet_obj[PRESS_SHIFT][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);

	cfg_hid_obj[4] = lv_label_create(cfg_sysset->sysSet_obj[PRESS_SHIFT][BACKGROUND], NULL);
	lv_obj_set_hidden(cfg_hid_obj[4], true);

	/*Create a lab PRESS_SHIFT menu*/
	cfg_sysset->sysSet_obj[PRESS_SHIFT][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[PRESS_SHIFT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[PRESS_SHIFT][TXT_MENU], &cfg_sysset->chart_bar1_style);
	snprintf(cfg_ini,100,"%.1f",cfg_set_value.press_shift);
	lv_label_set_text(cfg_sysset->sysSet_obj[PRESS_SHIFT][TXT_MENU],cfg_ini);


	cfg_unit_obj[4] = lv_label_create(cfg_sysset->sysSet_obj[PRESS_SHIFT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_unit_obj[4], &cfg_sysset->chart_bar1_style);
	lv_label_set_text(cfg_unit_obj[4],"hPa");
	lv_obj_set_pos(cfg_unit_obj[4],334,3);

	lv_obj_align(cfg_sysset->sysSet_obj[PRESS_SHIFT][TXT_MENU],cfg_unit_obj[4],LV_ALIGN_OUT_LEFT_MID,-4,0);
	lv_obj_align(cfg_hid_obj[4],cfg_sysset->sysSet_obj[PRESS_SHIFT][TXT_MENU],LV_ALIGN_OUT_LEFT_MID,-7,0);
	/*create list for the menu set system*/
	/***************************************/
	p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
	memset(p, 0, sizeof(cfg_sysset_list));
	t->next = p;
	p->prev = t;
	t = p;
	p->obj = cfg_sysset->sysSet_obj[PRESS_SHIFT][BACKGROUND];
	p->obj_menu = cfg_sysset->sysSet_obj[PRESS_SHIFT][TXT_MENU];
	p->funok = cfg_sysset_press_shiftNumKey;
	/******************************************************/
		/*Create a lab  LOCK_MODE background*/
		cfg_sysset->sysSet_obj[LOCK_MODE][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
		lv_obj_set_size(cfg_sysset->sysSet_obj[LOCK_MODE][BACKGROUND],399,32);
		lv_obj_set_pos(cfg_sysset->sysSet_obj[LOCK_MODE][BACKGROUND],2,163);
		lv_obj_set_style(cfg_sysset->sysSet_obj[LOCK_MODE][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
		/*Create a lab LOCK_MODE*/
		cfg_sysset->sysSet_obj[LOCK_MODE][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[LOCK_MODE][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[LOCK_MODE][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
//		/*Create a lab LOCK_MODE menu*/
		cfg_sysset->sysSet_obj[LOCK_MODE][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[LOCK_MODE][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[LOCK_MODE][TXT_MENU], &cfg_sysset->chart_bar1_style);
		cfg_locked_refresh();

//		/*create list for the menu set system*/
//		/***************************************/
		p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
		memset(p, 0, sizeof(cfg_sysset_list));
		t->next = p;
		p->prev = t;
		t = p;
		p->obj = cfg_sysset->sysSet_obj[LOCK_MODE][BACKGROUND];
		p->obj_menu = cfg_sysset->sysSet_obj[LOCK_MODE][TXT_MENU];
		p->funok = cfgSys_lock_enter;
//		/******************************************************/

		/*Create a lab  CUTIMGMODE background截图的模式*/
		cfg_sysset->sysSet_obj[CUTIMGMODE][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
		lv_obj_set_size(cfg_sysset->sysSet_obj[CUTIMGMODE][BACKGROUND],400,32);
		lv_obj_set_pos(cfg_sysset->sysSet_obj[CUTIMGMODE][BACKGROUND],402,163);
		lv_obj_set_style(cfg_sysset->sysSet_obj[CUTIMGMODE][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
		/*Create a lab CUTIMGMODE*/
		cfg_sysset->sysSet_obj[CUTIMGMODE][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[CUTIMGMODE][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[CUTIMGMODE][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
//		/*Create a lab CUTIMGMODE menu*/
		cfg_sysset->sysSet_obj[CUTIMGMODE][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[CUTIMGMODE][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[CUTIMGMODE][TXT_MENU], &cfg_sysset->chart_bar1_style);
		cfg_cutImgMode_refresh();

//	/*create list for the menu set system*/
//	/***************************************/
		p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
		memset(p, 0, sizeof(cfg_sysset_list));
		t->next = p;
		p->prev = t;
		t = p;
		p->obj = cfg_sysset->sysSet_obj[CUTIMGMODE][BACKGROUND];
		p->obj_menu = cfg_sysset->sysSet_obj[CUTIMGMODE][TXT_MENU];
		p->funok = cfgSys_cutimg_enter;
//	/******************************************************/

		/******************************************************/
		/*Create a lab  VFO_SEGMENTATION 设置VFO分段*/
		cfg_sysset->sysSet_obj[VFO_SEGMENTATION][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
		lv_obj_set_size(cfg_sysset->sysSet_obj[VFO_SEGMENTATION][BACKGROUND],399,31);
		lv_obj_set_pos(cfg_sysset->sysSet_obj[VFO_SEGMENTATION][BACKGROUND],2,196);
		lv_obj_set_style(cfg_sysset->sysSet_obj[VFO_SEGMENTATION][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
		/*Create a lab CUTIMGMODE*/
		cfg_sysset->sysSet_obj[VFO_SEGMENTATION][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[VFO_SEGMENTATION][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[VFO_SEGMENTATION][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
//		/*Create a lab CUTIMGMODE menu*/
		cfg_sysset->sysSet_obj[VFO_SEGMENTATION][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[VFO_SEGMENTATION][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[VFO_SEGMENTATION][TXT_MENU], &cfg_sysset->chart_bar1_style);
		cfg_VFO_SEGMENTATION_refresh();

//	/*create list for the menu set system*/
//	/***************************************/
		p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
		memset(p, 0, sizeof(cfg_sysset_list));
		t->next = p;
		p->prev = t;
		t = p;
		p->obj = cfg_sysset->sysSet_obj[VFO_SEGMENTATION][BACKGROUND];
		p->obj_menu = cfg_sysset->sysSet_obj[VFO_SEGMENTATION][TXT_MENU];
		p->funok = cfg_sysset_modify_segmentation;
/******************************************************/
/*Create a lab  PRTSC_ADD_INF 截图附加信息*/
	cfg_sysset->sysSet_obj[PRTSC_ADD_INF][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
	lv_obj_set_size(cfg_sysset->sysSet_obj[PRTSC_ADD_INF][BACKGROUND],400,31);
	lv_obj_set_pos(cfg_sysset->sysSet_obj[PRTSC_ADD_INF][BACKGROUND],402,196);
	lv_obj_set_style(cfg_sysset->sysSet_obj[PRTSC_ADD_INF][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
	cfg_sysset->sysSet_obj[PRTSC_ADD_INF][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[PRTSC_ADD_INF][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[PRTSC_ADD_INF][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
	cfg_sysset->sysSet_obj[PRTSC_ADD_INF][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[PRTSC_ADD_INF][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysset->sysSet_obj[PRTSC_ADD_INF][TXT_MENU], &cfg_sysset->chart_bar1_style);
	cfg_PrtSc_add_inf_refresh();
/*create list for the menu set system*/
		p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
		memset(p, 0, sizeof(cfg_sysset_list));
		t->next = p;
		p->prev = t;
		t = p;
		p->obj = cfg_sysset->sysSet_obj[PRTSC_ADD_INF][BACKGROUND];
		p->obj_menu = cfg_sysset->sysSet_obj[PRTSC_ADD_INF][TXT_MENU];
		p->funok = cfg_sysset_modify_PrtSc_add_inf;
/******************************************************/
/*Create a lab  HEADSET_SET 耳机插入操作信息*/
		cfg_sysset->sysSet_obj[HEADSET_SET][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
		lv_obj_set_size(cfg_sysset->sysSet_obj[HEADSET_SET][BACKGROUND],399,32);
		lv_obj_set_pos(cfg_sysset->sysSet_obj[HEADSET_SET][BACKGROUND],2,228);
		lv_obj_set_style(cfg_sysset->sysSet_obj[HEADSET_SET][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
		cfg_sysset->sysSet_obj[HEADSET_SET][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[HEADSET_SET][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[HEADSET_SET][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
		cfg_sysset->sysSet_obj[HEADSET_SET][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[HEADSET_SET][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[HEADSET_SET][TXT_MENU], &cfg_sysset->chart_bar1_style);
		cfg_headset_set_refresh();
/*create list for the menu set system*/
		p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
		memset(p, 0, sizeof(cfg_sysset_list));
		t->next = p;
		p->prev = t;
		t = p;
		p->obj = cfg_sysset->sysSet_obj[HEADSET_SET][BACKGROUND];
		p->obj_menu = cfg_sysset->sysSet_obj[HEADSET_SET][TXT_MENU];
		p->funok = cfg_sysset_modify_Headset_set;

		cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
		lv_obj_set_size(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND],400,32);
		lv_obj_set_pos(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND],402,228);
		lv_obj_set_style(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND], &cfg_sysset->sysSet_NselStyle);

		cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);

		cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_MENU], &cfg_sysset->chart_bar1_style);

		cfg_hid_obj[5] = lv_label_create(cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND], NULL);
		lv_obj_set_style(cfg_hid_obj[5], &cfg_sysset->chart_bar1_style);
		cfg_refClockAdj_refresh();
	//	/*create list for the menu set system*/
	//	/***************************************/
		p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
		memset(p, 0, sizeof(cfg_sysset_list));
		t->next = p;
		p->prev = t;
		t = p;
		p->obj = cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND];
		p->obj_menu = cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][TXT_MENU];
		p->funok = cfg_sysset_modify_userRefClockCal_set;
/******************************************************/
		/*Create a lab  CABLE_LOSS background*/
		cfg_sysset->sysSet_obj[CABLE_LOSS][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
		lv_obj_set_size(cfg_sysset->sysSet_obj[CABLE_LOSS][BACKGROUND],399,31);
		lv_obj_set_pos(cfg_sysset->sysSet_obj[CABLE_LOSS][BACKGROUND],2,228+33);
		lv_obj_set_style(cfg_sysset->sysSet_obj[CABLE_LOSS][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
		/*Create a lab CABLE_LOSS*/
		cfg_sysset->sysSet_obj[CABLE_LOSS][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[CABLE_LOSS][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[CABLE_LOSS][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
		lv_label_set_text(cfg_sysset->sysSet_obj[CABLE_LOSS][TXT_TOPIC], config_cp_lan_set_cableLoss[str_config.en_lan][APP_CONFIG_NAME]);
		lv_obj_align(cfg_sysset->sysSet_obj[CABLE_LOSS][TXT_TOPIC],cfg_sysset->sysSet_obj[CABLE_LOSS][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);

		cfg_hid_obj[6] = lv_label_create(cfg_sysset->sysSet_obj[CABLE_LOSS][BACKGROUND], NULL);
		lv_obj_set_hidden(cfg_hid_obj[6], true);

		/*Create a lab CABLE_LOSS menu*/
		cfg_sysset->sysSet_obj[CABLE_LOSS][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[CABLE_LOSS][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[CABLE_LOSS][TXT_MENU], &cfg_sysset->chart_bar1_style);
		snprintf(cfg_ini,100,"%.2f",cfg_set_value.cable_loss);
		lv_label_set_text(cfg_sysset->sysSet_obj[CABLE_LOSS][TXT_MENU],cfg_ini);


		cfg_unit_obj[6] = lv_label_create(cfg_sysset->sysSet_obj[CABLE_LOSS][BACKGROUND], NULL);
		lv_obj_set_style(cfg_unit_obj[6], &cfg_sysset->chart_bar1_style);
		lv_label_set_text(cfg_unit_obj[6],"dB");
//		lv_obj_set_pos(cfg_unit_obj[6],334,3);

		lv_obj_align(cfg_unit_obj[6],cfg_sysset->sysSet_obj[CABLE_LOSS][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-7,0);
		lv_obj_align(cfg_sysset->sysSet_obj[CABLE_LOSS][TXT_MENU],cfg_unit_obj[6],LV_ALIGN_OUT_LEFT_MID,-4,0);
		lv_obj_align(cfg_hid_obj[6],cfg_sysset->sysSet_obj[CABLE_LOSS][TXT_MENU],LV_ALIGN_OUT_LEFT_MID,-7,0);
		/*create list for the menu set system*/
		/***************************************/
		p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
		memset(p, 0, sizeof(cfg_sysset_list));
		t->next = p;
		p->prev = t;
		t = p;
		p->obj = cfg_sysset->sysSet_obj[CABLE_LOSS][BACKGROUND];
		p->obj_menu = cfg_sysset->sysSet_obj[CABLE_LOSS][TXT_MENU];
		p->funok = cfg_sysset_cable_lossNumKey;//cfg_sysset_press_shiftNumKey;
/******************************************************/
		/*Create a lab  AT_FREQ background*/
		cfg_sysset->sysSet_obj[AT_FREQ][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
		lv_obj_set_size(cfg_sysset->sysSet_obj[AT_FREQ][BACKGROUND],400,31);
		lv_obj_set_pos(cfg_sysset->sysSet_obj[AT_FREQ][BACKGROUND],402,228+33);
		lv_obj_set_style(cfg_sysset->sysSet_obj[AT_FREQ][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
		/*Create a lab AT_FREQ*/
		cfg_sysset->sysSet_obj[AT_FREQ][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[AT_FREQ][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[AT_FREQ][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
		lv_label_set_text(cfg_sysset->sysSet_obj[AT_FREQ][TXT_TOPIC], config_cp_lan_set_atFreq[str_config.en_lan][APP_CONFIG_NAME]);
		lv_obj_align(cfg_sysset->sysSet_obj[AT_FREQ][TXT_TOPIC],cfg_sysset->sysSet_obj[AT_FREQ][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);

		cfg_hid_obj[7] = lv_label_create(cfg_sysset->sysSet_obj[AT_FREQ][BACKGROUND], NULL);
		lv_obj_set_hidden(cfg_hid_obj[7], true);

		/*Create a lab AT_FREQ menu*/
		cfg_sysset->sysSet_obj[AT_FREQ][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[AT_FREQ][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[AT_FREQ][TXT_MENU], &cfg_sysset->chart_bar1_style);
		snprintf(cfg_ini,100,"%d",cfg_set_value.at_freq);
		lv_label_set_text(cfg_sysset->sysSet_obj[AT_FREQ][TXT_MENU],cfg_ini);


		cfg_unit_obj[7] = lv_label_create(cfg_sysset->sysSet_obj[AT_FREQ][BACKGROUND], NULL);
		lv_obj_set_style(cfg_unit_obj[7], &cfg_sysset->chart_bar1_style);
		lv_label_set_text(cfg_unit_obj[7],"MHz");
		lv_obj_set_pos(cfg_unit_obj[7],334,3);

		lv_obj_align(cfg_sysset->sysSet_obj[AT_FREQ][TXT_MENU],cfg_unit_obj[7],LV_ALIGN_OUT_LEFT_MID,-4,0);
		lv_obj_align(cfg_hid_obj[7],cfg_sysset->sysSet_obj[AT_FREQ][TXT_MENU],LV_ALIGN_OUT_LEFT_MID,-7,0);
		/*create list for the menu set system*/
		/***************************************/
		p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
		memset(p, 0, sizeof(cfg_sysset_list));
		t->next = p;
		p->prev = t;
		t = p;
		p->obj = cfg_sysset->sysSet_obj[AT_FREQ][BACKGROUND];
		p->obj_menu = cfg_sysset->sysSet_obj[AT_FREQ][TXT_MENU];
		p->funok = cfg_sysset_at_freqNumKey;//cfg_sysset_press_shiftNumKey;




/******************************************************/
		/*Create a lab  CABLE_LOSS background*/
		cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][BACKGROUND] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
		lv_obj_set_size(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][BACKGROUND],399,32);
		lv_obj_set_pos(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][BACKGROUND],2,228+33+33-1);
		lv_obj_set_style(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][BACKGROUND], &cfg_sysset->sysSet_NselStyle);
		/*Create a lab CABLE_LOSS*/
		cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][TXT_TOPIC] =  lv_label_create(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][TXT_TOPIC], &cfg_sysset->sysSet_selStyle);
		lv_label_set_text(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][TXT_TOPIC], config_cp_lan_autoPeakDelay[str_config.en_lan][APP_CONFIG_NAME]);
		lv_obj_align(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][TXT_TOPIC],cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][BACKGROUND],LV_ALIGN_IN_LEFT_MID,8,0);

		/*Create a lab CABLE_LOSS menu*/
		cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][TXT_MENU] =  lv_label_create(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][TXT_MENU], &cfg_sysset->chart_bar1_style);
		char * new_buf = cfg_autoPeakDelayMax_bufRefresh(cfg_ini);
		lv_label_set_text(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][TXT_MENU],new_buf);
		lv_obj_align(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][TXT_MENU],cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-7,0);
		/*create list for the menu set system*/
		p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
		memset(p, 0, sizeof(cfg_sysset_list));
		t->next = p;
		p->prev = t;
		t = p;
		p->obj = cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][BACKGROUND];
		p->obj_menu = cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][TXT_MENU];
		p->funok = cfg_sysset_modify_autoPeakDelayMax_set;//;
/******************************************************/

	int reste_base_pos_y = 228+32+33;
	cfg_sysset->sysLanSetBck_obj[1] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
	lv_obj_set_size(cfg_sysset->sysLanSetBck_obj[1],399,31);
	lv_obj_set_pos(cfg_sysset->sysLanSetBck_obj[1],2,33+reste_base_pos_y);
	lv_obj_set_style(cfg_sysset->sysLanSetBck_obj[1], &cfg_sysset->sysSet_NselStyle);//

	cfg_sysset->sysLanSetTxt_obj[1] =  lv_label_create(cfg_sysset->sysLanSetBck_obj[1], NULL);
	lv_obj_set_style(cfg_sysset->sysLanSetTxt_obj[1], &cfg_sysset->sysSet_selStyle);
	lv_label_set_text(cfg_sysset->sysLanSetTxt_obj[1], cfg_lan_resetall_top[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_pos(cfg_sysset->sysLanSetTxt_obj[1],8,0);
	/***************************************/
	p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
	memset(p, 0, sizeof(cfg_sysset_list));
	t->next = p;
	p->prev = t;
	t = p;
	p->obj = cfg_sysset->sysLanSetBck_obj[1];
	p->obj_menu = NULL;
	p->funok = cfgSys_resetAllnoChan;
	/******************************************************/

	cfg_sysset->sysLanSetBck_obj[2] = lv_obj_create(cfg_sysset->chart_lab_obj, NULL);
	lv_obj_set_size(cfg_sysset->sysLanSetBck_obj[2],400,31);
	lv_obj_set_pos(cfg_sysset->sysLanSetBck_obj[2],402,33+reste_base_pos_y);
	lv_obj_set_style(cfg_sysset->sysLanSetBck_obj[2], &cfg_sysset->sysSet_NselStyle);//cfg_sysset->sysSet_selStyle)

	cfg_sysset->sysLanSetTxt_obj[2] =  lv_label_create(cfg_sysset->sysLanSetBck_obj[2], NULL);
	lv_obj_set_style(cfg_sysset->sysLanSetTxt_obj[2], &cfg_sysset->sysSet_selStyle);
	lv_label_set_text(cfg_sysset->sysLanSetTxt_obj[2], cfg_lan_resetsystem_top[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_pos(cfg_sysset->sysLanSetTxt_obj[2],8,0);

	/***************************************/
	p=(cfg_sysset_list *)malloc(sizeof(cfg_sysset_list));
	memset(p, 0, sizeof(cfg_sysset_list));
	t->next = p;
	p->prev = t;
	t = p;
	p->obj = cfg_sysset->sysLanSetBck_obj[2];
	p->obj_menu = NULL;
	p->funok = cfgSys_resetAllhasChan;
	/******************************************************/

	/********last*****/
	head->prev = t;
	t->next = head;
	/*************/
	cfg_sysset->setNow_ptr = head;
}


/*************delect now obj****/
static void cfg_sys_set_delect(void)
{
	lv_obj_del(cfg_sysset->chart_lab_obj);
//	lv_obj_del(cfg_sysset->chart_lab1_obj);
	lv_obj_del(cfg_sysset->chart_lab2_obj);
}
/*************next menu****/
static int cfg_add_menu_sysset(void*param)
{
	lv_obj_set_style(cfg_sysset->setNow_ptr->obj, &cfg_sysset->sysSet_NselStyle);
	cfg_sysset->setNow_ptr = cfg_sysset->setNow_ptr->next;
	lv_obj_set_style(cfg_sysset->setNow_ptr->obj, &cfg_sysset->sysSet_selStyle);
	cfg_return_NumKey(&configdigitalbutton);
	cfg_set_menu_bat_refrash();
	cfgInitButKey();
	cfg_set_dgt_bat_refrash(&configdigitalbutton);

	return 0;
}
/*************prev menu****/
static int cfg_sub_menu_sysset(void*param)
{
	lv_obj_set_style(cfg_sysset->setNow_ptr->obj, &cfg_sysset->sysSet_NselStyle);
	cfg_sysset->setNow_ptr = cfg_sysset->setNow_ptr->prev;
	lv_obj_set_style(cfg_sysset->setNow_ptr->obj, &cfg_sysset->sysSet_selStyle);
	cfg_return_NumKey(&configdigitalbutton);
	cfg_set_menu_bat_refrash();
	cfgInitButKey();
	cfg_set_dgt_bat_refrash(&configdigitalbutton);

	return 0;
}
/*************enter menu****/
static int cfg_enter_menu_sysset(void*param)
{
	if(cfg_sysset->setNow_ptr->funok == NULL) return 0;
	cfg_sysset->setNow_ptr->funok(param);
	return 0;
}

static int init_sysset_save_set_language(void * param)
{
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,false);
	lv_obj_refresh_style(cfg_sysset->setNow_ptr->obj);
	cfg_set_menu_bat_refrash();
	cfg_set_dgt_bat_refrash(&configdigitalbutton);
	return 0;
}
//////////////////////////////////////
//button
void cfg_set_dgt_bat_refrash(__strdigitalbatton* button)
{
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_add_menu_sysset,cfg_add_menu_sysset,cfg_add_menu_sysset,cfg_add_menu_sysset);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_sub_menu_sysset,cfg_sub_menu_sysset,cfg_sub_menu_sysset,cfg_sub_menu_sysset);
	config_menustrinit(&button->Enter,KEY_NOR_ENTER_DOWN,cfg_enter_menu_sysset);
}
#define CFG_MENU_SYSSET_NUM 15+2
#define CDF_SET_TIME_NUM 6

static void app_cfg_sys_set_delect_list(void)
{
	cfg_sysset_list *temp;
	cfg_sysset_list_time *temp1;
	int i;
	for ( i=0;i < CFG_MENU_SYSSET_NUM;i ++)
	{
		temp = cfg_sysset->setNow_ptr;
		cfg_sysset->setNow_ptr = cfg_sysset->setNow_ptr->next;
		free(temp);
	}
	for ( i=0;i < CDF_SET_TIME_NUM; i ++)
	{
		temp1 = cfg_sysset->listTimeNow_ptr;
		cfg_sysset->listTimeNow_ptr = cfg_sysset->listTimeNow_ptr->next;
		free(temp1);
	}
}

int cfg_set_menu_exit(void*param)
{
	pubNumKey_enter_exit();
	cfg_flag.sysset_flag = false;
	congifMainMenuVFO();
	cfg_DigitalbuttonInit(&configdigitalbutton);
	cfg_sys_set_delect();
	app_cfg_sys_set_delect_list();
	cfg_basic_refresh_language();
	free(cfg_sysset);
	cfg_sysset = NULL;
	return 0;
}



static int cfg_set_lcd_test_add(void)
{
	static int lcd_test_num=0;
	lcd_test_num = lcd_test_num + 1;
	if(lcd_test_num == 1)
	{
		cfg_lcd_basic->style_sb.body.main_color = LV_COLOR_MAKE(0x80, 0x80, 0x80);
		cfg_lcd_basic->style_sb.body.grad_color = LV_COLOR_MAKE(0x80, 0x80, 0x80);
		lv_obj_set_style(cfg_lcd_basic->txt_background,&cfg_lcd_basic->style_sb);
	}
	else if(lcd_test_num == 2)
	{
		cfg_lcd_basic->style_sb.body.main_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
		cfg_lcd_basic->style_sb.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
		lv_obj_set_style(cfg_lcd_basic->txt_background,&cfg_lcd_basic->style_sb);
	}
	else if(lcd_test_num == 3)
	{
		cfg_lcd_basic->style_sb.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0xFF);
		cfg_lcd_basic->style_sb.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0xFF);
		lv_obj_set_style(cfg_lcd_basic->txt_background,&cfg_lcd_basic->style_sb);
	}
	else if(lcd_test_num == 4)
	{
		cfg_lcd_basic->style_sb.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
		cfg_lcd_basic->style_sb.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
		lv_obj_set_style(cfg_lcd_basic->txt_background,&cfg_lcd_basic->style_sb);
	}
	else if(lcd_test_num == 5)
	{
		cfg_lcd_basic->style_sb.body.main_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
		cfg_lcd_basic->style_sb.body.grad_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
		lv_obj_set_style(cfg_lcd_basic->txt_background,&cfg_lcd_basic->style_sb);
	}
	else if(lcd_test_num == 6)
	{
		cfg_lcd_basic->style_sb.body.main_color = LV_COLOR_MAKE(0xFF, 0xFF, 0x00);
		cfg_lcd_basic->style_sb.body.grad_color = LV_COLOR_MAKE(0xFF, 0xFF, 0x00);
		lv_obj_set_style(cfg_lcd_basic->txt_background,&cfg_lcd_basic->style_sb);
	}
	else if(lcd_test_num == 7)
	{
		cfg_lcd_basic->style_sb.body.main_color = LV_COLOR_MAKE(0xFF, 0x00, 0x00);
		cfg_lcd_basic->style_sb.body.grad_color = LV_COLOR_MAKE(0xFF, 0x00, 0x00);
		lv_obj_set_style(cfg_lcd_basic->txt_background,&cfg_lcd_basic->style_sb);
	}
	else if(lcd_test_num == 8)
	{
		cfg_lcd_basic->style_sb.body.main_color = LV_COLOR_MAKE(0x00, 0xFF, 0x00);
		cfg_lcd_basic->style_sb.body.grad_color = LV_COLOR_MAKE(0x00, 0xFF, 0x00);
		lv_obj_set_style(cfg_lcd_basic->txt_background,&cfg_lcd_basic->style_sb);
	}
	else if(lcd_test_num == 9)
	{
		lcd_test_num = 0;
		lv_obj_del(cfg_lcd_basic->txt_background);
		lcd_test_flag = false;
	}
	if(lcd_test_num == 0)
	{
		itf_TFT_light_set((int)cfg_set_value.tftbck_light);
	}
	else
	{
		itf_TFT_light_set(100);
	}
	return 0;
}


bool ConfigGetScrTestFlag(void)
{
	return 	lcd_test_flag;
}
void ConfigScrTest()
{
	cfg_set_lcd_test_add();
}
int cfg_set_lcd_test(void *param)
{
	lcd_test_flag = true;
	lv_style_copy(&cfg_lcd_basic->style_sb, &lv_style_plain);
	cfg_lcd_basic->style_sb.body.main_color = LV_COLOR_MAKE(0x5F, 0x5F, 0x5F);
	cfg_lcd_basic->style_sb.body.grad_color = LV_COLOR_MAKE(0x5F, 0x5F, 0x5F);
//	/*Create a window*/
	cfg_lcd_basic->txt_background = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_style(cfg_lcd_basic->txt_background,&cfg_lcd_basic->style_sb);
	lv_obj_set_size(cfg_lcd_basic->txt_background,800,480);
	lv_obj_set_pos(cfg_lcd_basic->txt_background,0,0);

	itf_TFT_light_set(100);
	return 0;
}

void cfg_set_menu_bat_refrash(void)
{
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_enter_menu_sysset,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
//	config_Modifybutton(&Str_configMainMenuVFO.key3,config_cp_lan_sys_lcd_test[str_config.en_lan][APP_CONFIG_NAME],cfg_set_lcd_test,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_set_menu_exit,NULL);
}
static void cfg_setLan_refresh(void)
{
	if(str_config.en_lan == ENGLISH)
	{
		str_config.en_lan = CHINESE_SIMPLIFIED;
		cfg_set_value.language = 2;
		lv_label_set_text(cfg_sysset->sysSet_obj[LANGUAGE][TXT_MENU],"简体中文");
	}
	else if(str_config.en_lan == CHINESE_SIMPLIFIED)
	{
		str_config.en_lan = ENGLISH;
		cfg_set_value.language = 1;
		lv_label_set_text(cfg_sysset->sysSet_obj[LANGUAGE][TXT_MENU],"English");
	}
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],init_sysset_save_set_language,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],init_sysset_save_set_language,NULL);
	lv_label_set_text(cfg_sysset->chart_lab2txt_obj, config_cp_lan_system_set[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysSet_obj[LANGUAGE][TXT_TOPIC], config_cp_lan_sys_set_language[str_config.en_lan][APP_CONFIG_NAME]);

	lv_obj_align(cfg_sysset->sysSet_obj[LANGUAGE][TXT_MENU],cfg_sysset->sysSet_obj[LANGUAGE][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,0,0);
	lv_label_set_text(cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_TOPIC], config_cp_lan_sys_set_tftlight[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysSet_obj[TIME][TXT_TOPIC], config_cp_lan_sys_set_time[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysSet_obj[KEY_LIGHT][TXT_TOPIC], config_cp_lan_sys_set_keylight[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysSet_obj[USER_NAME][TXT_TOPIC], config_cp_lan_set_user_name[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysSet_obj[APO_TIMER][TXT_TOPIC], config_cp_lan_set_apo_timer[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_TOPIC], config_cp_lan_set_pressure_unit[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysSet_obj[ALT_SHIFT][TXT_TOPIC], config_cp_lan_set_alt_shift[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysSet_obj[BEEP][TXT_TOPIC], config_cp_lan_beep[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysSet_obj[PRESS_SHIFT][TXT_TOPIC], config_cp_lan_set_press_shift[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysSet_obj[CABLE_LOSS][TXT_TOPIC], config_cp_lan_set_cableLoss[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysSet_obj[AT_FREQ][TXT_TOPIC], config_cp_lan_set_atFreq[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][TXT_TOPIC], config_cp_lan_autoPeakDelay[str_config.en_lan][APP_CONFIG_NAME]);

	lv_label_set_text(cfg_sysset->sysLanSetTxt_obj[1], cfg_lan_resetall_top[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysset->sysLanSetTxt_obj[2], cfg_lan_resetsystem_top[str_config.en_lan][APP_CONFIG_NAME]);
	userrunmode(config_cp_lan_status_bar[str_config.en_lan][APP_CONFIG_NAME]);

	cfg_locked_refresh();
	cfg_cutImgMode_refresh();
	cfg_VFO_SEGMENTATION_refresh();
	cfg_PrtSc_add_inf_refresh();
	cfg_headset_set_refresh();
	cfg_refClockAdj_refresh();
	menuBar_theme_lan_update();
	app_spec_top_menu_lan_update();
	app_receiver_top_menu_lan_update();
	app_transceiver_top_menu_lan_update();
	app_src_top_menu_lan_update();
	app_itfomt_top_menu_lan_update();
	app_tx_top_menu_lan_update();
	cfg_userRefClockCal_display_language_refresh();
	lv_obj_align(cfg_sysset->sysSet_obj[LANGUAGE][TXT_MENU],
				cfg_sysset->sysSet_obj[LANGUAGE][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-10,0);
}
static int cfg_setlanguage_add(void * param)
{
	cfg_setLan_refresh();
	return 0;
}

static int cfg_setlanguage_sub(void * param)
{
	cfg_setLan_refresh();
	return 0;
}

 int cfg_sysset_modify_language(void *param)
{
/******************refresh  button****************/
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],init_sysset_save_set_language,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],init_sysset_save_set_language,NULL);

	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_setlanguage_add,cfg_setlanguage_add,cfg_setlanguage_add,cfg_setlanguage_add);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_setlanguage_sub,cfg_setlanguage_sub,cfg_setlanguage_sub,cfg_setlanguage_sub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,init_sysset_save_set_language);

	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,true);

	return 0;
}
static int cfg_set_enter(void *param)
{
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,false);
	lv_obj_refresh_style(cfg_sysset->setNow_ptr->obj);
	cfg_set_menu_bat_refrash();
	cfg_set_dgt_bat_refrash(&configdigitalbutton);
	return 0;
}
 /***************************************TFT Light********************************************************************/
static bool cfg_enter_setnum_flag= false;
static void cfg_sysset_tft_lightNumKey_t(uint8_t style);
static uint8_t tft_light_step = 1;
static void cfg_sysset_tft_light_exit(void)
{
	cfg_return_NumKey(&configdigitalbutton);
	cfg_set_menu_bat_refrash();
	cfg_set_dgt_bat_refrash(&configdigitalbutton);
	cfg_enter_setnum_flag = true;
}
static void set_TFT_light_value(uint8_t style)
{
	cfg_set_value.tftbck_light = (uint8_t)(pubNumKey->set_value + 0.5);
	tft_light_step = (uint8_t)(pubNumKey->set_step + 0.5);
	if(style == 1)return;
	itf_TFT_light_set((int)cfg_set_value.tftbck_light);
	cfg_sysset_tft_lightNumKey_t(1);
	if(cfg_enter_setnum_flag == true)
	{
		cfg_set_dgt_bat_refrash(&configdigitalbutton);
		cfg_enter_setnum_flag = false;
	}
}
static int cfg_sysset_tft_lightNumKey(void * param)
{
	cfg_sysset_tft_lightNumKey_t(0);
	return 0;
}

static void cfg_sysset_tft_lightNumKey_t(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 100;
	pubNumKey->set_min_value = 1;
	pubNumKey->set_step =(double)tft_light_step;
	pubNumKey->set_value =(double)cfg_set_value.tftbck_light;
	pubNumKey->exit_refresh_button = cfg_sysset_tft_light_exit;
	pubNumKey->set_value_fun = set_TFT_light_value;
	pubNumKey->topObjBck = cfg_hid_obj[0];
	pubNumKey->numObj = cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_MENU];
	pubNumKey->unitObj = cfg_unit_obj[0];
	pubNumKey->font = &kcfont30_genp;
	pubNumKey->now_num_style = &cfg_sysset->chart_bar1_style;
	pubNumKey->Str_pubMainMenuVFO = &Str_configMainMenuVFO;
	pubNumKey->pubdgtbtn = &configdigitalbutton;
	pubNumKey->pubMainMenu =&configmainmenu;
	pubNumKey->align_style =14;
	pubNumKey->enableDisStr = true;
	snprintf(pubNumKey->unit,20,"%s","%");
	if(style == 0)
	{
		cfg_enter_setnum_flag = false;
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
 /***********************************************************************************************************/

 static int cfg_settime_next(void*param)
 {
	 lv_label_set_body_draw(cfg_sysset->listTimeNow_ptr->obj,false);
	 cfg_sysset->listTimeNow_ptr = cfg_sysset->listTimeNow_ptr->next;
	 lv_label_set_body_draw(cfg_sysset->listTimeNow_ptr->obj,true);
	 lv_obj_refresh_style(cfg_sysset->setNow_ptr->obj);
 	return 0;
 }
 static int cfg_settime_back(void*param)
 {
	 lv_label_set_body_draw(cfg_sysset->listTimeNow_ptr->obj,false);
	 cfg_sysset->listTimeNow_ptr = cfg_sysset->listTimeNow_ptr->prev;
	 lv_label_set_body_draw(cfg_sysset->listTimeNow_ptr->obj,true);
	 lv_obj_refresh_style(cfg_sysset->setNow_ptr->obj);
 	return 0;
 }
 static int Cfg_GetMaxDay(int year,int mon)
 {
	 switch(mon)
	{
		 case 1:{return 31;break;}
		 case 2:{
			 if(year%4 == 0)
			 {
				 if(year%100 != 0)
				 {
					 return 29;
				 }
				 else if(year%400 == 0)
				 {
					 return 29;
				 }
				 else
				 {
					 return 28;
				 }
			 }
			 else
			 {
				 return 28;
			 }
				 break;
		 }
		 case 3:{return 31;break;}
		 case 4:{return 30;break;}
		 case 5:{return 31;break;}
		 case 6:{return 30;break;}
		 case 7:{return 31;break;}
		 case 8:{return 31;break;}
		 case 9:{return 30;break;}
		 case 10:{return 31;break;}
		 case 11:{return 30;break;}
		 case 12:{return 31;break;}
		 default:{return 31;break;}
	}
	 return 31;
 }
 static int cfgNeedChangeDay(int year,int mon,int day)
 {
	 if(day > 28)
	 {
		 switch(mon)
		{
			 case 2:{
				 if(year%4 == 0)
				 {
					 if(year%100 != 0)
					 {
						 return 29;
					 }
					 else if(year%400 == 0)
					 {
						 return 29;
					 }
					 else
					 {
						 return 28;
					 }
				 }
				 else
				 {
					 return 28;
				 }
				 break;
			 }
			 case 4:{if(day == 31)return 30;break;}
			 case 6:{if(day == 31)return 30;break;}
			 case 9:{if(day == 31)return 30;break;}
			 case 11:{if(day == 31)return 30;break;}
		}
	 }
	 return day;
 }
 static void cfg_dayRefresh(void)
 {
	 char buf[100];
	 cfg_sysset->str_now_time.tim_mday = cfgNeedChangeDay(cfg_sysset->str_now_time.tim_year,cfg_sysset->str_now_time.tim_mon,cfg_sysset->str_now_time.tim_mday);
	 snprintf(buf,100,"%02d",cfg_sysset->str_now_time.tim_mday);
	 lv_label_set_text(cfg_sysset->sysSet_obj_time[DAY],buf);
 }
 static int cfg_settime_add(void *param)
 {
	 switch(cfg_sysset->listTimeNow_ptr->ID)
	 { case YEAR:
	 {
		 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->str_now_time.tim_year;
		 if(cfg_sysset->listTimeNow_ptr->time_num <2037)
		 {
			cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->listTimeNow_ptr->time_num +1;
			cfg_sysset->str_now_time.tim_year = cfg_sysset->listTimeNow_ptr->time_num;
			snprintf(cfg_ini,100,"%04d",cfg_sysset->listTimeNow_ptr->time_num);
			cfg_dayRefresh();
			break;
		 }
		 else
		 {
			cfg_sysset->listTimeNow_ptr->time_num = 2037;
			cfg_sysset->str_now_time.tim_year = cfg_sysset->listTimeNow_ptr->time_num;
			snprintf(cfg_ini,100,"%04d",cfg_sysset->listTimeNow_ptr->time_num);
			cfg_dayRefresh();
			break;
		 }
	 }
	 case MON:
	 {
		 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->str_now_time.tim_mon;
		 if(cfg_sysset->listTimeNow_ptr->time_num < 12)
		 {
			cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->listTimeNow_ptr->time_num + 1;
			cfg_sysset->str_now_time.tim_mon = cfg_sysset->listTimeNow_ptr->time_num;
			snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
			cfg_dayRefresh();
			break;
		 }
		 else
		 {
			cfg_sysset->listTimeNow_ptr->time_num = 1;
			cfg_sysset->str_now_time.tim_mon = cfg_sysset->listTimeNow_ptr->time_num;
			snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
			cfg_dayRefresh();
			break;
		 }
	 }
	 case DAY:
	 	 {
	 		cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->str_now_time.tim_mday;
	 		if(cfg_sysset->listTimeNow_ptr->time_num < Cfg_GetMaxDay(cfg_sysset->str_now_time.tim_year,cfg_sysset->str_now_time.tim_mon))
			{
	 			cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->listTimeNow_ptr->time_num + 1;
				cfg_sysset->str_now_time.tim_mday = cfg_sysset->listTimeNow_ptr->time_num;
				snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
				break;
			 }
			 else
			 {
				cfg_sysset->listTimeNow_ptr->time_num = 1;
				cfg_sysset->str_now_time.tim_mday = cfg_sysset->listTimeNow_ptr->time_num;
				snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
				break;
			 }
	 	 }
	 case HOUR:
	 	 	 {
	 	 		cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->str_now_time.tim_hour;
	 	 		 if(cfg_sysset->listTimeNow_ptr->time_num < 23)
	 	 		 {
	 	 			 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->listTimeNow_ptr->time_num + 1;
	 	 			 cfg_sysset->str_now_time.tim_hour = cfg_sysset->listTimeNow_ptr->time_num;
	 	 			 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 	 			 break;
	 	 		 }
	 	 		 else
	 	 		 {
	 	 			 cfg_sysset->listTimeNow_ptr->time_num = 0;
	 	 			 cfg_sysset->str_now_time.tim_hour = cfg_sysset->listTimeNow_ptr->time_num;
	 	 		   	 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 	 			 break;
	 	 		 }
	 	 	 }
	 case MIN:
	 	 	 	 {
	 	 	 		cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->str_now_time.tim_min;
	 	 	 		 if(cfg_sysset->listTimeNow_ptr->time_num < 59)
	 	 	 		 {
	 	 	 			 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->listTimeNow_ptr->time_num + 1;
	 	 	 			 cfg_sysset->str_now_time.tim_min = cfg_sysset->listTimeNow_ptr->time_num;
	 	 	 			 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 	 	 			 break;
	 	 	 		 }
	 	 	 		 else
	 	 	 		 {
	 	 	 			 cfg_sysset->listTimeNow_ptr->time_num = 0;
	 	 	 			 cfg_sysset->str_now_time.tim_min = cfg_sysset->listTimeNow_ptr->time_num;
	 	 	 			 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 	 	 			 break;
	 	 	 		 }
	 	 	 	 }
	 case SEC:
	 	 	 	 {
	 	 	 		cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->str_now_time.tim_sec;
	 	 	 		 if(cfg_sysset->listTimeNow_ptr->time_num < 59)
	 	 	 		 {
	 	 	 			 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->listTimeNow_ptr->time_num + 1;
	 	 	 			 cfg_sysset->str_now_time.tim_sec = cfg_sysset->listTimeNow_ptr->time_num;
	 	 	 			 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 	 	 			 break;
	 	 	 		 }
	 	 	 		 else
	 	 	 		 {
	 	 	 			 cfg_sysset->listTimeNow_ptr->time_num = 0;
	 	 	 			 cfg_sysset->str_now_time.tim_sec = cfg_sysset->listTimeNow_ptr->time_num;
	 	 	 			 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 	 	 			 break;
	 	 	 		 }
	 	 	 	 }
	 default:break;
    }

    lv_label_set_text(cfg_sysset->listTimeNow_ptr->obj,cfg_ini);
 	return 0;
 }
 static int cfg_settime_sub(void *param)
 {
	 switch(cfg_sysset->listTimeNow_ptr->ID)
	 { case YEAR:
	 {
		 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->str_now_time.tim_year;
		 if(cfg_sysset->listTimeNow_ptr->time_num >2000)
		 {
			 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->listTimeNow_ptr->time_num - 1;
			 cfg_sysset->str_now_time.tim_year = cfg_sysset->listTimeNow_ptr->time_num;
			 snprintf(cfg_ini,100,"%04d",cfg_sysset->listTimeNow_ptr->time_num);
			 cfg_dayRefresh();
			 break;
		 }
		 else
		 {
			 cfg_sysset->listTimeNow_ptr->time_num = 2000;
			 cfg_sysset->str_now_time.tim_year = cfg_sysset->listTimeNow_ptr->time_num;
			 snprintf(cfg_ini,100,"%04d",cfg_sysset->listTimeNow_ptr->time_num);
			 cfg_dayRefresh();
			 break;
		 }
	 }
	 case MON:
	 {
		 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->str_now_time.tim_mon;
		 if(cfg_sysset->listTimeNow_ptr->time_num >1)
			 {
				 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->listTimeNow_ptr->time_num - 1;
				 cfg_sysset->str_now_time.tim_mon = cfg_sysset->listTimeNow_ptr->time_num;
				 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
				 cfg_dayRefresh();
				 break;
			 }
			 else
			 {
				 cfg_sysset->listTimeNow_ptr->time_num = 12;
				 cfg_sysset->str_now_time.tim_mon = cfg_sysset->listTimeNow_ptr->time_num;
				 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
				 cfg_dayRefresh();
				 break;
			 }
	 }
	 case DAY:
	 	 {
	 		cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->str_now_time.tim_mday;
	 		 if(cfg_sysset->listTimeNow_ptr->time_num >1)
	 			 {
	 				 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->listTimeNow_ptr->time_num - 1;
	 				 cfg_sysset->str_now_time.tim_mday = cfg_sysset->listTimeNow_ptr->time_num;
	 				 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 				 break;
	 			 }
	 			 else
	 			 {
	 				 cfg_sysset->listTimeNow_ptr->time_num = Cfg_GetMaxDay(cfg_sysset->str_now_time.tim_year,cfg_sysset->str_now_time.tim_mon);
	 				 cfg_sysset->str_now_time.tim_mday = cfg_sysset->listTimeNow_ptr->time_num;
	 				 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 				 break;
	 			 }
	 	 }
	 case HOUR:
	 	 {
	 		cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->str_now_time.tim_hour;
	 		 if(cfg_sysset->listTimeNow_ptr->time_num >0)
	 			 {
	 				 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->listTimeNow_ptr->time_num - 1;
	 				 cfg_sysset->str_now_time.tim_hour = cfg_sysset->listTimeNow_ptr->time_num;
	 			     snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 				 break;
	 			 }
	 			 else
	 			 {
	 				 cfg_sysset->listTimeNow_ptr->time_num = 23;
	 				 cfg_sysset->str_now_time.tim_hour = cfg_sysset->listTimeNow_ptr->time_num;
	 				 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 				 break;
	 			 }
	 	 }
	 case MIN:
	 	 {
	 		cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->str_now_time.tim_min;
	 		 if(cfg_sysset->listTimeNow_ptr->time_num >0)
	 			 {
	 				 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->listTimeNow_ptr->time_num - 1;
	 				 cfg_sysset->str_now_time.tim_min = cfg_sysset->listTimeNow_ptr->time_num;
	 				 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 				 break;
	 			 }
	 			 else
	 			 {
	 				 cfg_sysset->listTimeNow_ptr->time_num = 59;
	 				 cfg_sysset->str_now_time.tim_min = cfg_sysset->listTimeNow_ptr->time_num;
	 				 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 				 break;
	 			 }
	 	 }
	 case SEC:
	 	 {
	 		cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->str_now_time.tim_sec;
	 		 if(cfg_sysset->listTimeNow_ptr->time_num >0)
	 			 {
	 				 cfg_sysset->listTimeNow_ptr->time_num = cfg_sysset->listTimeNow_ptr->time_num - 1;
	 				 cfg_sysset->str_now_time.tim_sec = cfg_sysset->listTimeNow_ptr->time_num;
	 				 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 				 break;
	 			 }
	 			 else
	 			 {
	 				 cfg_sysset->listTimeNow_ptr->time_num = 59;
	 				 cfg_sysset->str_now_time.tim_sec = cfg_sysset->listTimeNow_ptr->time_num;
	 				 snprintf(cfg_ini,100,"%02d",cfg_sysset->listTimeNow_ptr->time_num);
	 				 break;
	 			 }
	 	 }
	 default:break;
    }
    lv_label_set_text(cfg_sysset->listTimeNow_ptr->obj,cfg_ini);
 	return 0;
 }
 static int init_sysset_time_exit(void * param)
 {
	 if(cfg_sysset->error==true)
	 {
		 lv_obj_del(cfg_sysset->app_cfg_set_time_error);
		 cfg_sysset->error = false;
	 }
	lv_label_set_body_draw(cfg_sysset->listTimeNow_ptr->obj,false);
	lv_obj_refresh_style(cfg_sysset->setNow_ptr->obj);
 	time_t t_t = time(NULL);
	struct tm *str_tm = localtime(&t_t);
	cfg_sysset->str_now_time.tim_year=str_tm->tm_year+1900;
	cfg_sysset->str_now_time.tim_mon=str_tm->tm_mon + 1;
	cfg_sysset->str_now_time.tim_mday=str_tm->tm_mday;
	cfg_sysset->str_now_time.tim_hour=str_tm->tm_hour;
	cfg_sysset->str_now_time.tim_min=str_tm->tm_min;
	cfg_sysset->str_now_time.tim_sec=str_tm->tm_sec;

	snprintf(cfg_ini,100,"%04d",cfg_sysset->str_now_time.tim_year);
	lv_label_set_text(cfg_sysset->sysSet_obj_time[YEAR],cfg_ini);
	snprintf(cfg_ini,100,"%02d",cfg_sysset->str_now_time.tim_mon);
	lv_label_set_text(cfg_sysset->sysSet_obj_time[MON],cfg_ini);
	snprintf(cfg_ini,100,"%02d",cfg_sysset->str_now_time.tim_mday);
	lv_label_set_text(cfg_sysset->sysSet_obj_time[DAY],cfg_ini);
	snprintf(cfg_ini,100,"%02d",cfg_sysset->str_now_time.tim_hour);
	lv_label_set_text(cfg_sysset->sysSet_obj_time[HOUR],cfg_ini);
	snprintf(cfg_ini,100,"%02d",cfg_sysset->str_now_time.tim_min);
	lv_label_set_text(cfg_sysset->sysSet_obj_time[MIN],cfg_ini);
	snprintf(cfg_ini,100,"%02d",cfg_sysset->str_now_time.tim_sec);
	lv_label_set_text(cfg_sysset->sysSet_obj_time[SEC],cfg_ini);

 	cfg_set_menu_bat_refrash();
 	cfg_set_dgt_bat_refrash(&configdigitalbutton);
 	return 0;
 }
 int cfg_sysset_save_time(void *param)
 {
	 if(itf_set_system_time(cfg_sysset->str_now_time))
	 {
		lv_label_set_body_draw(cfg_sysset->listTimeNow_ptr->obj,false);
		lv_obj_refresh_style(cfg_sysset->setNow_ptr->obj);
		cfg_set_menu_bat_refrash();
		cfg_set_dgt_bat_refrash(&configdigitalbutton);
	 }
	 else
	 {
		 /*Create a chart top lab*/
		 cfg_sysset->app_cfg_set_time_error =  lv_label_create(cfg_sysset->chart_lab2_obj, NULL);
		lv_obj_set_style(cfg_sysset->app_cfg_set_time_error, &lv_style_plain);
		lv_label_set_recolor(cfg_sysset->app_cfg_set_time_error, true);
		lv_label_set_text(cfg_sysset->app_cfg_set_time_error, config_cp_lan_set_time_error[str_config.en_lan][APP_CONFIG_NAME]);

		lv_obj_set_pos(cfg_sysset->app_cfg_set_time_error, 300 , 4);
		lv_label_set_body_draw(cfg_sysset->app_cfg_set_time_error,false);

		config_Modifybutton(&Str_configMainMenuVFO.key1,"--",NULL,NULL);
		config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
		config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
		config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
		config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],init_sysset_time_exit,NULL);

//		config_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,NULL);
//		config_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,NULL);
		cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
				NULL,NULL,NULL,NULL);
		cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
				NULL,NULL,NULL,NULL);
		config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,NULL);
		cfg_sysset->error = true;
	 }

	return 0;
 }
 int cfg_sysset_modify_time(void *param)
{
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_set_save[str_config.en_lan][APP_CONFIG_NAME],cfg_sysset_save_time,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,config_cp_lan_previous[str_config.en_lan][APP_CONFIG_NAME],cfg_settime_back,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,config_cp_lan_next[str_config.en_lan][APP_CONFIG_NAME],cfg_settime_next,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],init_sysset_time_exit,NULL);

	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_settime_add,cfg_settime_add,cfg_settime_add,cfg_settime_add);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_settime_sub,cfg_settime_sub,cfg_settime_sub,cfg_settime_sub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,cfg_sysset_save_time);

	lv_label_set_body_draw(cfg_sysset->listTimeNow_ptr->obj,true);
	return 0;
}
///***************************************************************************************************************/
 /***************************************KEY Light********************************************************************/


 static void cfg_sysset_key_lightNumKey_t(uint8_t style);
 static uint8_t key_light_step = 1;
 static void cfg_sysset_key_light_exit(void)
 {
 	cfg_return_NumKey(&configdigitalbutton);
 	cfg_set_menu_bat_refrash();
 	cfg_set_dgt_bat_refrash(&configdigitalbutton);
 	cfg_enter_setnum_flag = true;
 }
 static void set_key_light_value(uint8_t style)
 {
 	cfg_set_value.keybck_light = (uint8_t)(pubNumKey->set_value + 0.5);
 	key_light_step = (uint8_t)(pubNumKey->set_step + 0.5);
 	if(style == 1)return;
 	itf_KEY_light_set((int)cfg_set_value.keybck_light);
 	cfg_sysset_key_lightNumKey_t(1);
	if(cfg_enter_setnum_flag == true)
	{
		cfg_set_dgt_bat_refrash(&configdigitalbutton);
		cfg_enter_setnum_flag = false;
	}
 }
 static int cfg_sysset_key_lightNumKey(void * param)
 {
 	cfg_sysset_key_lightNumKey_t(0);
 	return 0;
 }

 static void cfg_sysset_key_lightNumKey_t(uint8_t style)
 {
 	pubNumKey->data_accuracy.interger_long = 3;
 	pubNumKey->data_accuracy.decimal_long = 0;
 	pubNumKey->data_accuracy.bufsize_long = 3;
 	pubNumKey->data_redefine_uint = false;
 	pubNumKey->data_symbol =false;
 	pubNumKey->set_max_value = 100;
 	pubNumKey->set_min_value = 0;
 	pubNumKey->set_step =(double)key_light_step;
 	pubNumKey->set_value =(double)cfg_set_value.keybck_light;
 	pubNumKey->exit_refresh_button = cfg_sysset_key_light_exit;
 	pubNumKey->set_value_fun = set_key_light_value;
 	pubNumKey->topObjBck = cfg_hid_obj[1];
 	pubNumKey->numObj = cfg_sysset->sysSet_obj[KEY_LIGHT][TXT_MENU];
 	pubNumKey->unitObj = cfg_unit_obj[1];
 	pubNumKey->font = &kcfont30_genp;
 	pubNumKey->now_num_style = &cfg_sysset->chart_bar1_style;
 	pubNumKey->Str_pubMainMenuVFO = &Str_configMainMenuVFO;
 	pubNumKey->pubdgtbtn = &configdigitalbutton;
 	pubNumKey->pubMainMenu =&configmainmenu;
 	pubNumKey->align_style =14;
 	pubNumKey->enableDisStr = true;
 	snprintf(pubNumKey->unit,20,"%s","%");
 	if(style == 0)
 	{
 		pub_numkey_init();
 		cfg_enter_setnum_flag = false;
 	}
 	else
 	{
 		other_pubnumkey_enterinit();
 	}
 }
 /***********************************************************************************************************/
/***************************************user name********************************************************************/
 static void appSysSetCHRenameExit(void)
 {
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,false);
	lv_obj_refresh_style(cfg_sysset->setNow_ptr->obj);
	cfg_return_NumKey(&configdigitalbutton);
	cfg_set_menu_bat_refrash();
	cfg_set_dgt_bat_refrash(&configdigitalbutton);
	if(PubEnterStr != NULL)
	{
		free(PubEnterStr);
		PubEnterStr = NULL;
	}
 }
 static void appSysSetCHRenameEnter(uint8_t style)
 {
	if(PubEnterStr->enter_buf[0] != '\0')
	snprintf(cfg_set_value.USER_NAME_buf,20,"%s",PubEnterStr->enter_buf);
	lv_label_set_text(cfg_sysset->sysSet_obj[USER_NAME][TXT_MENU],cfg_set_value.USER_NAME_buf);
	lv_obj_align(cfg_sysset->sysSet_obj[USER_NAME][TXT_MENU],cfg_sysset->sysSet_obj[USER_NAME][BACKGROUND],
							LV_ALIGN_IN_RIGHT_MID,-8,0);

	extern void statusBarRefreshUserName(void);
	statusBarRefreshUserName();
 }
static int cfg_userName(void * param)
{
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,true);
	char name[20];
	snprintf(name,20,"%s", config_cp_lan_sys_UserRenameSet[str_config.en_lan][APP_CONFIG_NAME]);
	if(PubEnterStr == NULL)
	PubEnterStr = (PubEnterStr_t*)malloc(sizeof(PubEnterStr_t));
	memset(PubEnterStr, 0, sizeof(PubEnterStr_t));
	PubEnterStr->name = name;
	PubEnterStr->y_pos = 290;
	PubEnterStr->str_len = 12;
	PubEnterStr->exit_refresh_button = appSysSetCHRenameExit;
	PubEnterStr->set_value_fun = appSysSetCHRenameEnter;
	PubEnterStr->now_father_obj = app_cfg_father_obj_lab;
	PubEnterStr->Str_pubMainMenuVFO = &Str_configMainMenuVFO;
	PubEnterStr->pubdgtbtn = &configdigitalbutton;
	PubEnterStr->pubMainMenu =&configmainmenu;
	PubEnterStr->use_all_str = true;
	pubEnterStr_init(param);
	return 0;
}
// /***************************************Knob Dir********************************************************************/
//static void cfg_knob_refresh(void)
//{
//	if(cfg_set_value.knob_dir == 0)
//	{
//		cfg_set_value.knob_dir = 1;
//		lv_label_set_text(cfg_sysset->sysSet_obj[KNOB_DIR][TXT_MENU],config_cp_lan_set_right[str_config.en_lan][APP_CONFIG_NAME]);
//	}
//	else if(cfg_set_value.knob_dir == 1)
//	{
//		cfg_set_value.knob_dir = 0;
//		lv_label_set_text(cfg_sysset->sysSet_obj[KNOB_DIR][TXT_MENU],config_cp_lan_set_left[str_config.en_lan][APP_CONFIG_NAME]);
//	}
//	lv_obj_align(cfg_sysset->sysSet_obj[KNOB_DIR][TXT_MENU],cfg_sysset->sysSet_obj[KNOB_DIR][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,0);
//}
// static int cfg_set_knob_dir_add(void *param)
//  {
//	 cfg_knob_refresh();
//     return 0;
//  }
// static int cfg_set_knob_dir_sub(void *param)
//  {
//	 cfg_knob_refresh();
//  	return 0;
//  }
// int cfg_sysset_modify_knob_dir(void *param)
//{
///******************refresh  button****************/
//	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
//	config_Modifybutton(&Str_configMainMenuVFO.key2," ",NULL,NULL);
//	config_Modifybutton(&Str_configMainMenuVFO.key3," ",NULL,NULL);
//	config_Modifybutton(&Str_configMainMenuVFO.key4," ",NULL,NULL);
//	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
//	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
//			cfg_set_knob_dir_add,cfg_set_knob_dir_add,cfg_set_knob_dir_add,cfg_set_knob_dir_add);
//	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
//			cfg_set_knob_dir_sub,cfg_set_knob_dir_sub,cfg_set_knob_dir_sub,cfg_set_knob_dir_sub);
//	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,cfg_set_enter);
//	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,true);
//	return 0;
//}

/***************************************KEY Light********************************************************************/

extern void AutoPower_return(void);
 static void cfg_sysset_apoNumKey_t(uint8_t style);
 static uint8_t apo_step = 1;
 static void cfg_sysset_apo_exit(void)
 {
 	cfg_return_NumKey(&configdigitalbutton);
 	cfg_set_menu_bat_refrash();
 	cfg_set_dgt_bat_refrash(&configdigitalbutton);
 	cfg_enter_setnum_flag = true;
 }
 static void set_apo_value(uint8_t style)
 {
 	cfg_set_value.apo_timer = (uint8_t)(pubNumKey->set_value + 0.5);
 	apo_step = (uint8_t)(pubNumKey->set_step + 0.5);

	char cfg_apo_timer_str[12]={"0"};
	if(cfg_set_value.apo_timer == 0)
	{
		snprintf(cfg_apo_timer_str,12,"OFF");
		lv_label_set_text(cfg_sysset->sysSet_obj[APO_TIMER][TXT_MENU],cfg_apo_timer_str);
		lv_obj_align(cfg_sysset->sysSet_obj[APO_TIMER][TXT_MENU],cfg_unit_obj[2],LV_ALIGN_OUT_LEFT_MID,-4,0);
		lv_obj_align(cfg_hid_obj[2],cfg_sysset->sysSet_obj[APO_TIMER][TXT_MENU],LV_ALIGN_OUT_LEFT_MID,-7,0);
	}
	AutoPower_return();
 	if(style == 1)return;
 	cfg_sysset_apoNumKey_t(1);
	if(cfg_enter_setnum_flag == true)
	{
		cfg_set_dgt_bat_refrash(&configdigitalbutton);
		cfg_enter_setnum_flag = false;
	}
 }
 static int cfg_sysset_apoNumKey(void * param)
 {
 	cfg_sysset_apoNumKey_t(0);
 	return 0;
 }

 static void cfg_sysset_apoNumKey_t(uint8_t style)
 {
 	pubNumKey->data_accuracy.interger_long = 2;
 	pubNumKey->data_accuracy.decimal_long = 0;
 	pubNumKey->data_accuracy.bufsize_long = 2;
 	pubNumKey->data_redefine_uint = false;
 	pubNumKey->data_symbol =false;
 	pubNumKey->set_max_value = 99;
 	pubNumKey->set_min_value = 0;
 	pubNumKey->set_step =(double)apo_step;
 	pubNumKey->set_value =(double)cfg_set_value.apo_timer;
 	pubNumKey->exit_refresh_button = cfg_sysset_apo_exit;
 	pubNumKey->set_value_fun = set_apo_value;
 	pubNumKey->topObjBck = cfg_hid_obj[2];
 	pubNumKey->numObj = cfg_sysset->sysSet_obj[APO_TIMER][TXT_MENU];
 	pubNumKey->unitObj = cfg_unit_obj[2];
 	pubNumKey->font = &kcfont30_genp;
 	pubNumKey->now_num_style = &cfg_sysset->chart_bar1_style;
 	pubNumKey->Str_pubMainMenuVFO = &Str_configMainMenuVFO;
 	pubNumKey->pubdgtbtn = &configdigitalbutton;
 	pubNumKey->pubMainMenu =&configmainmenu;
 	pubNumKey->align_style =14;
 	pubNumKey->enableDisStr = true;
 	snprintf(pubNumKey->unit,20,"%s","min");
 	if(style == 0)
 	{
 		cfg_enter_setnum_flag = false;
 		pub_numkey_init();
 	}
 	else
 	{
 		other_pubnumkey_enterinit();
 	}
 }
  /***********************************************************************************************************/
 /***************************************PRESSURE UNIT********************************************************************/
static void cfg_unit_press_refresh(void)
{
	if(cfg_set_value.pressure_unit == 0)
	{
		cfg_set_value.pressure_unit = 1;
	    lv_label_set_text(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_MENU],"hPa");
	}
	else if(cfg_set_value.pressure_unit == 1)
	{
		cfg_set_value.pressure_unit = 0;
	    lv_label_set_text(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_MENU],"m");
	}
	lv_obj_align(cfg_sysset->sysSet_obj[PRESSURE_UNIT][TXT_MENU],
			cfg_sysset->sysSet_obj[PRESSURE_UNIT][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-7,0);
}
static int cfg_set_pressure_unit_add(void *param)
{
	cfg_unit_press_refresh();
	return 0;
}
static int cfg_set_pressure_unit_sub(void *param)
{
    cfg_unit_press_refresh();
	return 0;
}
 int cfg_sysset_modify_pressure_unit(void *param)
{
/******************refresh  button****************/
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_set_pressure_unit_add,cfg_set_pressure_unit_add,cfg_set_pressure_unit_add,cfg_set_pressure_unit_add);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_set_pressure_unit_sub,cfg_set_pressure_unit_sub,cfg_set_pressure_unit_sub,cfg_set_pressure_unit_sub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,cfg_set_enter);
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,true);
	return 0;
}
 /***************************************ALT_SHIFT********************************************************************/


 static void cfg_sysset_alt_shiftNumKey_t(uint8_t style);
 static float alt_shift_step = 1.0;
 static void cfg_sysset_alt_shift_exit(void)
 {
 	cfg_return_NumKey(&configdigitalbutton);
 	cfg_set_menu_bat_refrash();
 	cfg_set_dgt_bat_refrash(&configdigitalbutton);
 	cfg_enter_setnum_flag = true;
 }
 static void set_alt_shift_value(uint8_t style)
 {
 	cfg_set_value.alt_shift = (float)(pubNumKey->set_value);
 	alt_shift_step = (float)(pubNumKey->set_step);
 	press_alt.altitude_shift = pubNumKey->set_value;
 	if(style == 1)return;
 	cfg_sysset_alt_shiftNumKey_t(1);
	if(cfg_enter_setnum_flag == true)
	{
		cfg_set_dgt_bat_refrash(&configdigitalbutton);
		cfg_enter_setnum_flag = false;
	}
 }
 static int cfg_sysset_alt_shiftNumKey(void * param)
 {
 	cfg_sysset_alt_shiftNumKey_t(0);
 	return 0;
 }

 static void cfg_sysset_alt_shiftNumKey_t(uint8_t style)
 {
 	pubNumKey->data_accuracy.interger_long = 3;
 	pubNumKey->data_accuracy.decimal_long = 1;
 	pubNumKey->data_accuracy.bufsize_long = 5;
 	pubNumKey->data_redefine_uint = false;
 	pubNumKey->data_symbol =false;
 	pubNumKey->set_max_value = 1000.0;
 	pubNumKey->set_min_value = 0;
 	pubNumKey->set_step =(double)alt_shift_step;
 	pubNumKey->set_value =(double)cfg_set_value.alt_shift;
 	pubNumKey->exit_refresh_button = cfg_sysset_alt_shift_exit;
 	pubNumKey->set_value_fun = set_alt_shift_value;
 	pubNumKey->topObjBck = cfg_hid_obj[3];
 	pubNumKey->numObj = cfg_sysset->sysSet_obj[ALT_SHIFT][TXT_MENU];
 	pubNumKey->unitObj = cfg_unit_obj[3];
 	pubNumKey->font = &kcfont30_genp;
 	pubNumKey->now_num_style = &cfg_sysset->chart_bar1_style;
 	pubNumKey->Str_pubMainMenuVFO = &Str_configMainMenuVFO;
 	pubNumKey->pubdgtbtn = &configdigitalbutton;
 	pubNumKey->pubMainMenu =&configmainmenu;
 	pubNumKey->align_style =14;
 	pubNumKey->enableDisStr = true;
 	snprintf(pubNumKey->unit,20,"%s","m");
 	if(style == 0)
 	{
 		cfg_enter_setnum_flag = false;
 		pub_numkey_init();
 	}
 	else
 	{
 		other_pubnumkey_enterinit();
 	}
 }
 /***************************************BEEP********************************************************************/
	static void cfg_beep_refresh(void)
	{
		if(cfg_set_value.beep == 1)
		{
			cfg_set_value.beep = 0;
			lv_label_set_text(cfg_sysset->sysSet_obj[BEEP][TXT_MENU],config_cp_lan_sys_OFF[str_config.en_lan][APP_CONFIG_NAME]);
			itf_beep_set(false);
		}
		else
		{
			cfg_set_value.beep = 1;
			lv_label_set_text(cfg_sysset->sysSet_obj[BEEP][TXT_MENU],config_cp_lan_sys_ON[str_config.en_lan][APP_CONFIG_NAME]);
			itf_beep_set(true);
		}
		lv_obj_align(cfg_sysset->sysSet_obj[BEEP][TXT_MENU],cfg_sysset->sysSet_obj[BEEP][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-7,0);
	}
  static int cfg_set_beep_add(void *param)
   {
	    cfg_beep_refresh();
		return 0;
   }
  static int cfg_set_beep_sub(void *param)
    {
	    cfg_beep_refresh();
    	return 0;
    }
static int cfg_sysset_modify_beep(void *param)
{
/******************refresh  button****************/
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_set_beep_add,cfg_set_beep_add,cfg_set_beep_add,cfg_set_beep_add);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_set_beep_sub,cfg_set_beep_sub,cfg_set_beep_sub,cfg_set_beep_sub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,cfg_set_enter);
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,true);
	return 0;
}
 /***************************************PRESS_SHIFT********************************************************************/
static void cfg_sysset_press_shiftNumKey_t(uint8_t style);
static float press_shift_step = 1.0;
static void cfg_sysset_press_shift_exit(void)
{
	cfg_return_NumKey(&configdigitalbutton);
	cfg_set_menu_bat_refrash();
	cfg_set_dgt_bat_refrash(&configdigitalbutton);
	cfg_enter_setnum_flag = true;
}
static void set_press_shift_value(uint8_t style)
{
	cfg_set_value.press_shift = (float)(pubNumKey->set_value);
	press_shift_step = (float)(pubNumKey->set_step);
	press_alt.pressure_shift = pubNumKey->set_value;
	if(style == 1)return;
	cfg_sysset_press_shiftNumKey_t(1);
	if(cfg_enter_setnum_flag == true)
	{
		cfg_set_dgt_bat_refrash(&configdigitalbutton);
		cfg_enter_setnum_flag = false;
	}
}
static int cfg_sysset_press_shiftNumKey(void * param)
{
	cfg_sysset_press_shiftNumKey_t(0);
	return 0;
}

static void cfg_sysset_press_shiftNumKey_t(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 1;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 1000.0;
	pubNumKey->set_min_value = 0;
	pubNumKey->set_step =(double)press_shift_step;
	pubNumKey->set_value =(double)cfg_set_value.press_shift;
	pubNumKey->exit_refresh_button = cfg_sysset_press_shift_exit;
	pubNumKey->set_value_fun = set_press_shift_value;
	pubNumKey->topObjBck = cfg_hid_obj[4];
	pubNumKey->numObj = cfg_sysset->sysSet_obj[PRESS_SHIFT][TXT_MENU];
	pubNumKey->unitObj = cfg_unit_obj[4];
	pubNumKey->font = &kcfont30_genp;
	pubNumKey->now_num_style = &cfg_sysset->chart_bar1_style;
	pubNumKey->Str_pubMainMenuVFO = &Str_configMainMenuVFO;
	pubNumKey->pubdgtbtn = &configdigitalbutton;
	pubNumKey->pubMainMenu =&configmainmenu;
	pubNumKey->align_style =14;
	pubNumKey->enableDisStr = true;
	snprintf(pubNumKey->unit,20,"%s","hPa");
	if(style == 0)
	{
		cfg_enter_setnum_flag = false;
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
/*****************sys keylock******************/
extern uint8_t menu_lock_mode;
static void cfg_keyLock_refresh_add(void)
{
	if(cfg_set_value.lock_mode < 4)
	{
		cfg_set_value.lock_mode++;
	}
	else
	{
		cfg_set_value.lock_mode = 0;
	}
	menu_lock_mode = cfg_set_value.lock_mode;
	cfg_locked_refresh();
}
static void cfg_keyLock_refresh_sub(void)
{
	cfg_set_value.lock_mode--;
	if(cfg_set_value.lock_mode > 4)
	{
		cfg_set_value.lock_mode = 4;
	}
//	printf_str("lock_mode == %d\n",cfg_set_value.lock_mode);
	menu_lock_mode = cfg_set_value.lock_mode;
	cfg_locked_refresh();
}
static int cfg_set_key_lock_add(void *param)
{
	cfg_keyLock_refresh_add();
	return 0;
}
static int cfg_set_key_lock_sub(void *param)
{
	cfg_keyLock_refresh_sub();
	return 0;
}

static  int cfgSys_lock_enter(void *param)
 {
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_set_key_lock_add,cfg_set_key_lock_add,cfg_set_key_lock_add,cfg_set_key_lock_add);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_set_key_lock_sub,cfg_set_key_lock_sub,cfg_set_key_lock_sub,cfg_set_key_lock_sub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,cfg_set_enter);
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,true);
 	return 0;
 }
 /***********************************************************************************************************/
extern uint8_t writeImagMode;
static int cfg_set_cutimg_add(void *param)
{
	if(cfg_set_value.cutImgMode < 3)
	{
		cfg_set_value.cutImgMode++;
	}
	else
	{
		cfg_set_value.cutImgMode = 0;
	}
	writeImagMode = cfg_set_value.cutImgMode;
//	printf_str("cfg_set_value.cutImgMode = %d\n",cfg_set_value.cutImgMode);
	cfg_cutImgMode_refresh();
	return 0;
}
static int cfg_set_cutimg_sub(void *param)
{
	cfg_set_value.cutImgMode--;
	if(cfg_set_value.cutImgMode > 3)
	{
		cfg_set_value.cutImgMode = 3;
	}
	writeImagMode = cfg_set_value.cutImgMode;
//	printf_str("cfg_set_value.cutImgMode = %d\n",cfg_set_value.cutImgMode);
	cfg_cutImgMode_refresh();
	return 0;
}
/*****************************/
static  int cfgSys_cutimg_enter(void *param)
 {
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_set_cutimg_add,cfg_set_cutimg_add,cfg_set_cutimg_add,cfg_set_cutimg_add);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_set_cutimg_sub,cfg_set_cutimg_sub,cfg_set_cutimg_sub,cfg_set_cutimg_sub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,cfg_set_enter);
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,true);
 	return 0;
 }
/***************************************segmentation********************************************************************/
	static void cfg_segmentation_refresh(void)
	{
		if(cfg_set_value.vfo_segmentation == 1)
		{
			cfg_set_value.vfo_segmentation = 0;
		}
		else
		{
			cfg_set_value.vfo_segmentation = 1;
		}
		cfg_VFO_SEGMENTATION_refresh();
	}
	uint8_t vfo_segmentation_get(void)
	{
		return cfg_set_value.vfo_segmentation;
	}
 static int cfg_set_segmentation_add(void *param)
  {
	    cfg_segmentation_refresh();
		return 0;
  }
 static int cfg_set_segmentation_sub(void *param)
   {
	    cfg_segmentation_refresh();
   	return 0;
   }
static int cfg_sysset_modify_segmentation(void *param)
{
/******************refresh  button****************/
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_set_segmentation_add,cfg_set_segmentation_add,cfg_set_segmentation_add,cfg_set_segmentation_add);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_set_segmentation_sub,cfg_set_segmentation_sub,cfg_set_segmentation_sub,cfg_set_segmentation_sub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,cfg_set_enter);
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,true);
	return 0;
}

/***************************************PrtSc Additional information********************************************************************/
static void cfg_PrtSc_add_inf_refresh_fun(void)
{
	if(cfg_set_value.PrtSc_add_inf == 1)
	{
		cfg_set_value.PrtSc_add_inf = 0;
	}
	else
	{
		cfg_set_value.PrtSc_add_inf = 1;
	}
	cfg_PrtSc_add_inf_refresh();
}
uint8_t vfo_PrtSc_add_inf_get(void)
{
	return cfg_set_value.PrtSc_add_inf;
}
 static int cfg_set_PrtSc_add_inf_add(void *param)
  {
	 cfg_PrtSc_add_inf_refresh_fun();
		return 0;
  }
 static int cfg_set_PrtSc_add_inf_sub(void *param)
   {
	 cfg_PrtSc_add_inf_refresh_fun();
   	return 0;
   }
static int cfg_sysset_modify_PrtSc_add_inf(void *param)
{
/******************refresh  button****************/
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_set_PrtSc_add_inf_add,cfg_set_PrtSc_add_inf_add,cfg_set_PrtSc_add_inf_add,cfg_set_PrtSc_add_inf_add);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_set_PrtSc_add_inf_sub,cfg_set_PrtSc_add_inf_sub,cfg_set_PrtSc_add_inf_sub,cfg_set_PrtSc_add_inf_sub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,cfg_set_enter);
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,true);
	return 0;
}

/***************************************Headphone insertion operation********************************************************************/
static void cfg_Headset_set_refresh_fun(void)
{
	if(cfg_set_value.Headset_set == 1)
	{
		cfg_set_value.Headset_set = 0;
	}
	else
	{
		cfg_set_value.Headset_set = 1;
	}
	cfg_headset_set_refresh();
	itf_headphone_mute_set(cfg_set_value.Headset_set);
}

 static int cfg_set_Head_set_add(void *param)
  {
	 cfg_Headset_set_refresh_fun();
		return 0;
  }
 static int cfg_set_Head_set_sub(void *param)
   {
	 cfg_Headset_set_refresh_fun();
   	return 0;
   }
static int cfg_sysset_modify_Headset_set(void *param)
{
/******************refresh  button****************/
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_set_Head_set_add,cfg_set_Head_set_add,cfg_set_Head_set_add,cfg_set_Head_set_add);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_set_Head_set_sub,cfg_set_Head_set_sub,cfg_set_Head_set_sub,cfg_set_Head_set_sub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,cfg_set_enter);
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,true);
	return 0;
}
/****************************************/
static void cfgInitButKey(void)
{
	if(cfg_sysset->setNow_ptr->obj == cfg_sysset->sysSet_obj[TFT_LIGHT][BACKGROUND])
	{
		cfg_sysset_tft_lightNumKey_t(1);
	}
	else if(cfg_sysset->setNow_ptr->obj == cfg_sysset->sysSet_obj[KEY_LIGHT][BACKGROUND])
	{
		cfg_sysset_key_lightNumKey_t(1);
	}
	else if(cfg_sysset->setNow_ptr->obj == cfg_sysset->sysSet_obj[APO_TIMER][BACKGROUND])
	{
		cfg_sysset_apoNumKey_t(1);
	}
	else if(cfg_sysset->setNow_ptr->obj == cfg_sysset->sysSet_obj[ALT_SHIFT][BACKGROUND])
	{
		cfg_sysset_alt_shiftNumKey_t(1);
	}
	else if(cfg_sysset->setNow_ptr->obj == cfg_sysset->sysSet_obj[PRESS_SHIFT][BACKGROUND])
	{
		cfg_sysset_press_shiftNumKey_t(1);
	}
}
/***********************************************************************************************************/
static int cfgSysRstExit(void * param)
{
	resetKC908_exit();
	cfg_set_menu_bat_refrash();
	cfg_set_dgt_bat_refrash(&configdigitalbutton);
	return 0;
}
//#include "unistd.h"
static int cfgSysRstAllData(void * param)
{
	resetKC908_remove(0,app_cfg_father_obj_lab);
//	sleep(2);
	itf_reboot_system(true);
	return 0;
}

static int cfgSysRstAllDataNoChan(void * param)
{
	resetKC908_remove(1,app_cfg_father_obj_lab);
//	sleep(2);
	itf_reboot_system(true);
	return 0;
}
static void cfgSysRstBut(uint8_t style)
{
	if(style == 0)
	{
		config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfgSysRstAllData,NULL);
	}
	else
	{
		config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfgSysRstAllDataNoChan,NULL);
	}
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfgSysRstExit,NULL);

	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			NULL,NULL,NULL,NULL);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			NULL,NULL,NULL,NULL);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,NULL);
}
static  int cfgSys_resetAllnoChan(void *param)
 {
	resetKC908(app_cfg_father_obj_lab,1);
	cfgSysRstBut(1);
 	return 0;
 }

static  int cfgSys_resetAllhasChan(void *param)
 {
	resetKC908(app_cfg_father_obj_lab,0);
	cfgSysRstBut(0);
 	return 0;
 }

/***************************************cfg_userRefClockCal_set_refresh_fun********************************************************************/
static lv_obj_t * userRefClkDis_obj;
static lv_style_t clk_dis_style;
//static lv_style_t clk_dis_style40;
static lv_obj_t * userRefDisMsg_obj;
static lv_obj_t * userRefDisNum_obj;
void cfg_userRefClockCal_display_language_refresh(void)
{
	if(userRefClkDis_obj == NULL)return;
	snprintf(cfg_ini,100,"%s",cfg_lan_calRefClock_msg[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(userRefDisMsg_obj,cfg_ini);

	snprintf(cfg_ini,100,"%s:%d",cfg_lan_offset[str_config.en_lan][APP_CONFIG_NAME],cfg_set_value.cal_vco_tune_offset);
	lv_label_set_text(userRefDisNum_obj,cfg_ini);
	lv_obj_align(userRefDisNum_obj,
			userRefClkDis_obj,LV_ALIGN_IN_BOTTOM_MID,0,0);

	if(cfg_set_value.cal_vco_tune_onoff == 1)
		itf_set_ref_clock_adj_offset(cfg_set_value.cal_vco_tune_offset,true);
	else
		itf_set_ref_clock_adj_offset(cfg_set_value.cal_vco_tune_offset,false);
}
void cfg_userRefClockCal_display_init_fun(void)
{
	if(userRefClkDis_obj != NULL) return;
	if(cfg_set_value.cal_vco_tune_onoff == 0)return;
	lv_style_copy(&clk_dis_style, &lv_style_plain);	//lv_style_plain
	clk_dis_style.text.font = &kcfont30_genp;	//lv_font10 lv_font16 arial_18 LV_FONT_DEFAULT arial_18
	clk_dis_style.text.letter_space = 2;
	clk_dis_style.text.line_space = 1;
	clk_dis_style.line.width = 1;
	clk_dis_style.text.color = LV_COLOR_BLACK;
	clk_dis_style.text.opa = LV_OPA_COVER;
	clk_dis_style.body.empty = false;
	clk_dis_style.body.main_color = LV_COLOR_SILVER;
	clk_dis_style.body.grad_color = LV_COLOR_SILVER;
	clk_dis_style.body.border.color = LV_COLOR_RED;
	clk_dis_style.body.opa = LV_OPA_60;
	clk_dis_style.body.border.opa = LV_OPA_80;
	clk_dis_style.body.border.width = 1;
	clk_dis_style.body.padding.hor = 2;
	clk_dis_style.body.padding.ver = 1;
	clk_dis_style.body.radius = 2;
//	lv_style_copy(&clk_dis_style40, &clk_dis_style);	//lv_style_plain
//	clk_dis_style40.text.font = &kcfont40_genp;

	userRefClkDis_obj  = lv_obj_create(lv_scr_act(),NULL);
	lv_obj_set_style(userRefClkDis_obj, &clk_dis_style);
	lv_obj_set_size(userRefClkDis_obj,600,120);
	lv_obj_set_pos(userRefClkDis_obj,100,200);

	userRefDisMsg_obj = lv_label_create(userRefClkDis_obj,NULL);
	lv_obj_set_style(userRefDisMsg_obj, &clk_dis_style);
	lv_obj_set_pos(userRefDisMsg_obj,20,20);
//	snprintf(cfg_ini,100,"%s",cfg_lan_calRefClock_msg[str_config.en_lan][APP_CONFIG_NAME]);
//	lv_label_set_text(userRefDisMsg_obj,cfg_ini);

	userRefDisNum_obj = lv_label_create(userRefClkDis_obj,NULL);
	lv_obj_set_style(userRefDisNum_obj, &clk_dis_style);
//	lv_obj_set_pos(userRefDisNum_obj,80,60);
//	snprintf(cfg_ini,100,"%s:%d",cfg_lan_offset[str_config.en_lan][APP_CONFIG_NAME],cfg_set_value.cal_vco_tune_offset);
//	lv_label_set_text(userRefDisNum_obj,cfg_ini);
//	lv_obj_align(userRefDisNum_obj,
//			userRefClkDis_obj,LV_ALIGN_IN_BOTTOM_MID,0,0);

	cfg_userRefClockCal_display_language_refresh();
}

void cfg_userRefClockCal_display_exit_fun(void)
{
	if(userRefClkDis_obj != NULL)
	{
		lv_obj_del(userRefClkDis_obj);
		userRefClkDis_obj = NULL;
	}
}
void cfg_userRefClockCal_add_refresh(void)
{
	if(cfg_set_value.cal_vco_tune_offset < 2046)
	cfg_set_value.cal_vco_tune_offset++;


	cfg_userRefClockCal_display_language_refresh();

	if(cfg_flag.sysset_flag == true)
	{
		snprintf(cfg_ini,100,"%d",cfg_set_value.cal_vco_tune_offset);
		lv_label_set_text(cfg_hid_obj[5],cfg_ini);
		lv_obj_align(cfg_hid_obj[5],cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-100,0);
	}
}

void cfg_userRefClockCal_sub_refresh(void)
{
	if(cfg_set_value.cal_vco_tune_offset > -2046)
	cfg_set_value.cal_vco_tune_offset--;
	cfg_userRefClockCal_display_language_refresh();

	if(cfg_flag.sysset_flag == true)
	{
		snprintf(cfg_ini,100,"%d",cfg_set_value.cal_vco_tune_offset);
		lv_label_set_text(cfg_hid_obj[5],cfg_ini);
		lv_obj_align(cfg_hid_obj[5],cfg_sysset->sysSet_obj[REF_CLOCK_ADJ][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-100,0);
	}
}

/***************************************cfg_userRefClockCal_set_refresh_fun********************************************************************/
static void cfg_userRefClockCal_set_refresh_fun(void)
{
	if(cfg_set_value.cal_vco_tune_onoff == 1)
	{
		cfg_set_value.cal_vco_tune_onoff = 0;
		cfg_userRefClockCal_display_exit_fun();
	}
	else
	{
		cfg_set_value.cal_vco_tune_onoff = 1;
		cfg_userRefClockCal_display_init_fun();
	}
	cfg_refClockAdj_refresh();
	if(cfg_set_value.cal_vco_tune_onoff == 1)
		itf_set_ref_clock_adj_offset(cfg_set_value.cal_vco_tune_offset,true);
	else
		itf_set_ref_clock_adj_offset(cfg_set_value.cal_vco_tune_offset,false);
}

 static int cfg_set_userRefClockCal_set_add(void *param)
  {
	 cfg_userRefClockCal_set_refresh_fun();
		return 0;
  }
 static int cfg_set_userRefClockCal_set_sub(void *param)
   {
	 cfg_userRefClockCal_set_refresh_fun();
   	return 0;
   }
static int cfg_sysset_modify_userRefClockCal_set(void *param)
{
/******************refresh  button****************/
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_set_userRefClockCal_set_add,cfg_set_userRefClockCal_set_add,cfg_set_userRefClockCal_set_add,cfg_set_userRefClockCal_set_add);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_set_userRefClockCal_set_sub,cfg_set_userRefClockCal_set_sub,cfg_set_userRefClockCal_set_sub,cfg_set_userRefClockCal_set_sub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,cfg_set_enter);
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,true);
	return 0;
}


/***************************************autoPeakDelayMax********************************************************************/
static void cfg_autoPeakDelayMax_set_refresh_fun(void)
{
	char * new_buf = cfg_autoPeakDelayMax_bufRefresh(cfg_ini);
	lv_label_set_text(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][TXT_MENU],new_buf);
	lv_obj_align(cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][TXT_MENU],cfg_sysset->sysSet_obj[AUTOPEAKDELAYMAX][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-7,0);
}

 static int cfg_set_autoPeakDelayMax_set_add(void *param)
  {
	 if(++cfg_set_value.autoPeakDelayMax > 7)
	 {
		cfg_set_value.autoPeakDelayMax = 0;
	 }


	 cfg_autoPeakDelayMax_set_refresh_fun();
		return 0;
  }
 static int cfg_set_autoPeakDelayMax_set_sub(void *param)
   {
	 if(cfg_set_value.autoPeakDelayMax == 0)
	 {
		 cfg_set_value.autoPeakDelayMax = 7;
	 }
	 else
	 {
		 cfg_set_value.autoPeakDelayMax--;
	 }
	 cfg_autoPeakDelayMax_set_refresh_fun();
   	return 0;
   }
static int cfg_sysset_modify_autoPeakDelayMax_set(void *param)
{
/******************refresh  button****************/
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_set_enter,NULL);
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_set_autoPeakDelayMax_set_add,cfg_set_autoPeakDelayMax_set_add,cfg_set_autoPeakDelayMax_set_add,cfg_set_autoPeakDelayMax_set_add);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_set_autoPeakDelayMax_set_sub,cfg_set_autoPeakDelayMax_set_sub,cfg_set_autoPeakDelayMax_set_sub,cfg_set_autoPeakDelayMax_set_sub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,cfg_set_enter);
	lv_label_set_body_draw(cfg_sysset->setNow_ptr->obj_menu,true);
	return 0;
}


/***************************************CABLE LOSS********************************************************************/
static void cfg_sysset_cable_lossNumKey_t(uint8_t style);
static float cable_loss_step = 1.0;
static void cfg_sysset_cable_loss_exit(void)
{
	cfg_return_NumKey(&configdigitalbutton);
	cfg_set_menu_bat_refrash();
	cfg_set_dgt_bat_refrash(&configdigitalbutton);
	cfg_enter_setnum_flag = true;
}
static void set_cable_loss_value(uint8_t style)
{
	cfg_set_value.cable_loss = (float)(pubNumKey->set_value);
	cable_loss_step = (float)(pubNumKey->set_step);
	itf_set_cable_loss(cfg_set_value.cable_loss);
	if(style == 1)return;
	cfg_sysset_cable_lossNumKey_t(1);
	if(cfg_enter_setnum_flag == true)
	{
		cfg_set_dgt_bat_refrash(&configdigitalbutton);
		cfg_enter_setnum_flag = false;
	}
}
static int cfg_sysset_cable_lossNumKey(void * param)
{
	cfg_sysset_cable_lossNumKey_t(0);
	return 0;
}

static void cfg_sysset_cable_lossNumKey_t(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 1;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 100.0;
	pubNumKey->set_min_value = 0;
	pubNumKey->set_step =(double)cable_loss_step;
	pubNumKey->set_value =(double)cfg_set_value.cable_loss;
	pubNumKey->exit_refresh_button = cfg_sysset_cable_loss_exit;
	pubNumKey->set_value_fun = set_cable_loss_value;
	pubNumKey->topObjBck = cfg_hid_obj[6];
	pubNumKey->numObj = cfg_sysset->sysSet_obj[CABLE_LOSS][TXT_MENU];
	pubNumKey->unitObj = cfg_unit_obj[6];
	pubNumKey->font = &kcfont30_genp;
	pubNumKey->now_num_style = &cfg_sysset->chart_bar1_style;
	pubNumKey->Str_pubMainMenuVFO = &Str_configMainMenuVFO;
	pubNumKey->pubdgtbtn = &configdigitalbutton;
	pubNumKey->pubMainMenu =&configmainmenu;
	pubNumKey->align_style =14;
	pubNumKey->enableDisStr = true;
	snprintf(pubNumKey->unit,20,"%s","dB");
	if(style == 0)
	{
		cfg_enter_setnum_flag = false;
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
/***************************************AT FREQ********************************************************************/
static void cfg_sysset_at_freqNumKey_t(uint8_t style);
static uint16_t at_freq_step = 1;
static void cfg_sysset_at_freq_exit(void)
{
	cfg_return_NumKey(&configdigitalbutton);
	cfg_set_menu_bat_refrash();
	cfg_set_dgt_bat_refrash(&configdigitalbutton);
	cfg_enter_setnum_flag = true;
}
static void set_at_freq_value(uint8_t style)
{
	cfg_set_value.at_freq = (uint16_t)(pubNumKey->set_value);
	at_freq_step = (uint16_t)(pubNumKey->set_step);
	itf_set_at_freq(cfg_set_value.at_freq);
	if(style == 1)return;
	cfg_sysset_at_freqNumKey_t(1);
	if(cfg_enter_setnum_flag == true)
	{
		cfg_set_dgt_bat_refrash(&configdigitalbutton);
		cfg_enter_setnum_flag = false;
	}
}

static int cfg_sysset_at_freqNumKey(void * param)
{
	cfg_sysset_at_freqNumKey_t(0);
	return 0;
}

static void cfg_sysset_at_freqNumKey_t(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 5;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 22000;
	pubNumKey->set_min_value = 1;
	pubNumKey->set_step =(double)at_freq_step;
	pubNumKey->set_value =(double)cfg_set_value.at_freq;
	pubNumKey->exit_refresh_button = cfg_sysset_at_freq_exit;
	pubNumKey->set_value_fun = set_at_freq_value;
	pubNumKey->topObjBck = cfg_hid_obj[7];
	pubNumKey->numObj = cfg_sysset->sysSet_obj[AT_FREQ][TXT_MENU];
	pubNumKey->unitObj = cfg_unit_obj[7];
	pubNumKey->font = &kcfont30_genp;
	pubNumKey->now_num_style = &cfg_sysset->chart_bar1_style;
	pubNumKey->Str_pubMainMenuVFO = &Str_configMainMenuVFO;
	pubNumKey->pubdgtbtn = &configdigitalbutton;
	pubNumKey->pubMainMenu =&configmainmenu;
	pubNumKey->align_style =14;
	pubNumKey->enableDisStr = true;
	snprintf(pubNumKey->unit,20,"%s","MHz");
	if(style == 0)
	{
		cfg_enter_setnum_flag = false;
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

/*
 * style  0->代表无按键，直接触发
 *        1->代表有按键触发，需要主动复位
 *
 */
extern void Auto_powerOff_clear_cnt(void);
static uint8_t PowerOffCnt = 0;
void AutoPowerOFF(uint8_t style)
{
	if(cfg_set_value.apo_timer != 0)
	{
		if(style == 0)
		{
			extern bool isUsb30LocalMode;//在远程模式下，自动关机失效
			if(isUsb30LocalMode == false)return;

			PowerOffCnt++;
			if(PowerOffCnt >= cfg_set_value.apo_timer)
			{
				appCfg_powerOff();
			}
			else if(cfg_set_value.apo_timer > 1)
			{
				if(PowerOffCnt == cfg_set_value.apo_timer - 1)
				cfg_outOfRange(config_cp_lan_powerwarning1m[str_config.en_lan][APP_CONFIG_NAME],60,1);
			}
			else if(cfg_set_value.apo_timer > 2)
			{
				if(PowerOffCnt == cfg_set_value.apo_timer - 2)
				cfg_outOfRange(config_cp_lan_powerwarning2m[str_config.en_lan][APP_CONFIG_NAME],60,1);
			}
		}
		else
		{
			PowerOffCnt = 0;
			Auto_powerOff_clear_cnt();
		}
	}
//	printf_str("AutoPowerOFF = %d\n",style);
}

void AutoPower_return(void)
{
	PowerOffCnt = 0;
	Auto_powerOff_clear_cnt();
}
/**
 * 电量低 即将自动关机
 *style  == 1  代表提醒用户
 *style  == 0  代表关机
 */
void PowerLowAutoOFF(uint8_t style)
{
	if(style == 1)
	{
		cfg_outOfRange(config_cp_lan_powerLowwarning[str_config.en_lan][APP_CONFIG_NAME],60,1);
	}
	else
	{
		appCfg_powerOff();
	}
}
/*********
 *
 * 快速修改液晶背光
 */
static void sysSetFasTCHTft_refresh(void)
{
	if(cfg_sysset != NULL)
	{
		snprintf(cfg_ini,100,"%d",cfg_set_value.tftbck_light);
		lv_label_set_text(cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_MENU],cfg_ini);


		lv_obj_align(cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_MENU],cfg_unit_obj[0],LV_ALIGN_OUT_LEFT_MID,-4,0);
		lv_obj_align(cfg_hid_obj[0],cfg_sysset->sysSet_obj[TFT_LIGHT][TXT_MENU],LV_ALIGN_OUT_LEFT_MID,-7,0);
	}
}
void sysSetFastChTftBright(void)
{
	if(cfg_set_value.tftbck_light <= 25)
	{
		cfg_set_value.tftbck_light = 50;
	}
	else if(cfg_set_value.tftbck_light > 25 && cfg_set_value.tftbck_light <= 50)
	{
		cfg_set_value.tftbck_light = 75;
	}
	else if(cfg_set_value.tftbck_light > 50 && cfg_set_value.tftbck_light <= 75)
	{
		cfg_set_value.tftbck_light = 100;
	}
	else if(cfg_set_value.tftbck_light > 75 && cfg_set_value.tftbck_light <= 100)
	{
		cfg_set_value.tftbck_light = 25;
	}
	itf_TFT_light_set((int)cfg_set_value.tftbck_light);
	sysSetFasTCHTft_refresh();
}
