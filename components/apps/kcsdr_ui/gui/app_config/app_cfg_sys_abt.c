#include "app_cfg_sys_abt.h"
#include "../app_interface/app_interface_config.h"
#include <time.h>

extern __strdigitalbatton configdigitalbutton;
extern update_ct_ver_str update_ct_ver;
extern cfg_all_set_value cfg_set_value;

#define USE_CPU_TEMP
#define USE_TEMP_WARRING
//#include
typedef enum
{
	TXT_BTY_VLG,//battery voltage
	TXT_CHG_VLG,//charge voltage
	TXT_USB_VLG,//battery voltage
	TXT_TPE_MB,//temperature
	TXT_TPE_RB,//temperature
	TXT_TPE_CPU,//temperature
	TXT_TPE_ADC,//temperature
	TXT_BOOT_TIMES,//boot times
	TXT_UP_TIME,//up time
	TXT_USED_TIME,//used time
	TXT_PRESSURE,//pressure
	TXT_ALTITUDE,//altitude
	TXT_SOFTWARE_VER,
	TXT_HAD_VER,//hardware ver
	TXT_DC_INPUT,//dc input
	TXT_RX_FREQ_RANGE,//rx freq range
	TXT_TX_FREQ_RANGE,//tx freq range
	TXT_RX_FREQ_RANGE1,//rx freq range
	TXT_TX_FREQ_RANGE1,//tx freq range
	TXT_SERIAL,
    TXT_COPYRIGHT,
	ABT_TXT_OTHER,
}app_cfg_sys_abtIndexEnum;

cfg_pressure press_alt;
cfg_voltage voltage;
long int now_time_sec_num = 0;

typedef struct {
	lv_obj_t * sysabt_allobj[ABT_TXT_OTHER][TXT_NUM_OTHER];
	lv_obj_t * chart_sysabt_obj;
	lv_obj_t * chart_sysabt_obj1;
	lv_obj_t * abt_topbck_obj;
	lv_obj_t * chart_line;
	cfg_sysabt_list *now_ptr;
	lv_style_t txt_style;
	lv_style_t txt_style_w;
	lv_style_t txt_style_b;
	lv_style_t copyright_style;
	lv_task_t *abt_task;
	char buf_abt[100];
	lv_style_t chart_default_style;
	lv_style_t chart_style;
	lv_obj_t * abt_toptxt_obj;
	lv_obj_t * exp_line;
}cfg_sysabt_struct;
cfg_sysabt_struct * cfg_sysabt = NULL;


extern int cfg_abt_menu_exit(void*param);
//static void cfg_abt_menu_bat_refrash(void);
//static void cfg_abt_dgt_bat_refrash(__strdigitalbatton* button);
static void cfg_abt_init_button(void);
static void cfg_abt_background_creat(void);
static void cfg_abt_background_pos(void);
static void cfg_abt_refresh_value(void *paramter);

void cdg_sys_abt_get_time_diff(void)
{
#ifdef USE_SEC_NUM
	time_t timer = now_time_sec_num;
	long int now_time_diff = timer;
#else
	time_t timer =time(NULL);
	long int now_time_diff = timer - atoi(cfg_set_value.NOW_TIME_buf);
#endif
	int tim_dif_day = now_time_diff/86400;//day
	long int tim_dif_day_rema = now_time_diff%86400;
    int tim_dif_hour = tim_dif_day_rema/3600;//hour
	long int tim_dif_hour_rema = tim_dif_day_rema%3600;
    int tim_dif_min = tim_dif_hour_rema/60;//min
	int tim_dif_min_rema = tim_dif_hour_rema%60;//sec
	snprintf(cfg_sysabt->buf_abt,100,"%3dDay-%02d:%02d:%02d",tim_dif_day,\
			tim_dif_hour,tim_dif_min,tim_dif_min_rema);

}
void cfg_time_diff(void)
{
	static uint8_t test = 0;
	test++;
	if(test >= 20)
	{
		now_time_sec_num = now_time_sec_num +1;
		test = 0;
	}
}

void cfg_sys_abt_get_used_time(void)
{
	#ifdef USE_SEC_NUM
		time_t timer = now_time_sec_num;
		long int now_time_diff = timer+ cfg_set_value.used_time;
	#else
		time_t timer =time(NULL);
		long int now_time_diff = timer - cfg_set_value.now_time  + cfg_set_value.used_time  ;
	#endif
//

	int tim_dif_day = now_time_diff/86400;//day
	long int tim_dif_day_rema = now_time_diff%86400;
    int tim_dif_hour = tim_dif_day_rema/3600;//hour
	long int tim_dif_hour_rema = tim_dif_day_rema%3600;
    int tim_dif_min = tim_dif_hour_rema/60;//min
	int tim_dif_min_rema = tim_dif_hour_rema%60;//sec
	snprintf(cfg_sysabt->buf_abt,100,"%3dDay-%02d:%02d:%02d",tim_dif_day,\
			tim_dif_hour,tim_dif_min,tim_dif_min_rema);
}
extern lv_font_t kcfont30_genp;
void cfg_sys_abt_init(void)
{
	if(cfg_sysabt == NULL)
	{
		cfg_sysabt = (cfg_sysabt_struct *)malloc(sizeof(cfg_sysabt_struct));
		memset(cfg_sysabt, 0, sizeof(cfg_sysabt_struct));
	}

	cdg_sys_abt_get_time_diff();
	cfg_abt_init_button();

	lv_style_copy(&cfg_sysabt->chart_default_style, &lv_style_plain);
	cfg_sysabt->chart_default_style.line.width = 1;
	cfg_sysabt->chart_default_style.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	cfg_sysabt->chart_default_style.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	cfg_sysabt->chart_default_style.line.color = LV_COLOR_MAKE(0xAF, 0xAF, 0xAF);


	lv_style_copy(&cfg_sysabt->chart_style, &lv_style_plain);
	cfg_sysabt->chart_style.body.main_color=LV_COLOR_MAKE(0x3A, 0x5F, 0xCD);
	cfg_sysabt->chart_style.body.grad_color=LV_COLOR_MAKE(0x3A, 0x5F, 0xCD);
	cfg_sysabt->chart_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	cfg_sysabt->chart_style.text.font=&kcfont30_genp;

	lv_style_copy(&cfg_sysabt->txt_style, &lv_style_plain);
//	cfg_sysabt->txt_style.text.color = LV_COLOR_MAKE(0x43, 0x6E, 0xEE);
	cfg_sysabt->txt_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0x00);
	cfg_sysabt->txt_style.text.font = &kcfont30_genp;

	lv_style_copy(&cfg_sysabt->txt_style_w, &lv_style_plain);
	cfg_sysabt->txt_style_w.text.color = LV_COLOR_MAKE(0xFF, 0x00, 0x00);
	cfg_sysabt->txt_style_w.text.font = &kcfont30_genp;

	lv_style_copy(&cfg_sysabt->txt_style_b, &lv_style_plain);

	cfg_sysabt->txt_style_b.text.color=LV_COLOR_MAKE(0xEF, 0xEF, 0xEF);
	cfg_sysabt->txt_style_b.text.font = &kcfont30_genp;

	extern lv_font_t kcfont30_genp5;
	lv_style_copy(&cfg_sysabt->copyright_style, &cfg_sysabt->txt_style_b);
	cfg_sysabt->copyright_style.text.font = &kcfont30_genp5;



	cfg_sysabt->chart_sysabt_obj = lv_chart_create(app_cfg_father_obj_lab, NULL);
	lv_obj_set_size(cfg_sysabt->chart_sysabt_obj, 803, 271);
	lv_obj_set_pos(cfg_sysabt->chart_sysabt_obj,-2,29);
	lv_obj_set_style(cfg_sysabt->chart_sysabt_obj, &cfg_sysabt->chart_default_style);
	lv_chart_set_div_line_count(cfg_sysabt->chart_sysabt_obj, 7, 1);

	cfg_sysabt->chart_sysabt_obj1 = lv_chart_create(app_cfg_father_obj_lab, NULL);
	lv_obj_set_size(cfg_sysabt->chart_sysabt_obj1, 800, 122);
	lv_obj_set_pos(cfg_sysabt->chart_sysabt_obj1,0,298);
	lv_obj_set_style(cfg_sysabt->chart_sysabt_obj1, &cfg_sysabt->chart_default_style);
	lv_chart_set_div_line_count(cfg_sysabt->chart_sysabt_obj1, 3, 0);

	cfg_sysabt->abt_topbck_obj = lv_obj_create(app_cfg_father_obj_lab, NULL);
	lv_obj_set_size(cfg_sysabt->abt_topbck_obj, 800, 30);
	lv_obj_set_pos(cfg_sysabt->abt_topbck_obj,0,0);
	lv_obj_set_style(cfg_sysabt->abt_topbck_obj, &cfg_sysabt->chart_style);

//	static lv_obj_t * abt_toptxt_obj;
	cfg_sysabt->abt_toptxt_obj =  lv_label_create(cfg_sysabt->abt_topbck_obj, NULL);   /*Create a Label on the current screen*/
	lv_label_set_text(cfg_sysabt->abt_toptxt_obj, config_cp_lan_sys_abt_bar_stu[str_config.en_lan][APP_CONFIG_NAME]);                  /*Modify the Label's text*/
	lv_obj_set_style(cfg_sysabt->abt_toptxt_obj, &cfg_sysabt->chart_style);                       /*Set the new style*/
	lv_obj_set_pos(cfg_sysabt->abt_toptxt_obj, 10 , 0);
	lv_label_set_body_draw(cfg_sysabt->abt_toptxt_obj,false);

	static lv_point_t sysabt_points[2] = {{399,30},{399,359}};
	cfg_sysabt->exp_line = lv_line_create(app_cfg_father_obj_lab, NULL);//创建
	lv_line_set_style(cfg_sysabt->exp_line , &cfg_sysabt->chart_default_style);
	lv_obj_set_top(cfg_sysabt->exp_line,true);
	lv_line_set_points(cfg_sysabt->exp_line,sysabt_points, 2);

	cfg_abt_background_creat();
	cfg_abt_background_pos();

	cfg_sysabt->abt_task=lv_task_create(cfg_abt_refresh_value, 50, LV_TASK_PRIO_HIGH, NULL);
}
bool cfg_ret_status_alt(char * dis)
{
//	printf_str("alt");
	itf_get_pressure(&press_alt);
	if(cfg_set_value.pressure_unit == 0)
	{
		sprintf(dis,"%4.1fm",press_alt.altitude);
		return true;
	}
	else if(cfg_set_value.pressure_unit == 1)
	{
		sprintf(dis,"%4.1fhPa",press_alt.pressure);
		return true;
	}
	else
	{
		return false;
	}
}
bool RF_OR_CB_temprHigh(void)
{
	itf_get_pressure(&press_alt);
	if(press_alt.MB_temperature > 50 || press_alt.RB_temperature > 50)
	{
		return true;
	}

	return false;
}

static void cfg_sys_abt_delect(void)
{
	lv_obj_del(cfg_sysabt->chart_sysabt_obj);
	lv_obj_del(cfg_sysabt->chart_sysabt_obj1);
	lv_obj_del(cfg_sysabt->abt_topbck_obj);
	lv_obj_del(cfg_sysabt->exp_line);
}

//////////////////////////////////////
//button
static void cfg_abt_dgt_bat_refrash(__strdigitalbatton* button)
{
//	config_menustrinit(&button->Add,KEY_NOR_ADD_DOWN,NULL);
//	config_menustrinit(&button->Sub,KEY_NOR_SUB_DOWN,NULL);
	cfg_menustrinit(&button->Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			NULL,NULL,NULL,NULL);
	cfg_menustrinit(&button->Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			NULL,NULL,NULL,NULL);
	config_menustrinit(&button->Enter,KEY_NOR_ENTER_DOWN,cfg_abt_menu_exit);
}
#include "app_config_ini.h"
#include "app_cfg_dcmt_basic.h"
void cfg_abt_writeFile(FILE *fp_Write_tp)
{
	char buf[100];
	snprintf(buf,100,"%sMB-%s RB-%s",config_cp_lan_hard_ver[str_config.en_lan][APP_CONFIG_NAME],update_ct_ver.ct_hard_mb_ver,update_ct_ver.ct_hard_rb_ver);
	fprintf(fp_Write_tp,"%s\n",buf);
}
#include"../common/statusBar.h"
static warnStr warn_ExportStatus =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};
static void CFG_EXPORTOutMessage(char * txt,int beep_type)
{
	strfunc_statusBar.warn_on(&warn_ExportStatus, txt);
	if(beep_type == 1)
	itf_beep_sound(beep_type);
}

static int cfg_abt_exportMsgSdCard(void * param)
{
	extern int find_sd_card(void);
	if(find_sd_card() != 0)
	{
		CFG_EXPORTOutMessage(SD_not_find[str_config.en_lan][APP_CONFIG_NAME],1);
		return 0;
	}
	itf_get_now_dcmt_path(&now_dcmt_str);
	FILE *fp_Write_tp;

	char cfg_ini_path_temp[500];
	char cfg_ini_path_temp_t[500];
	snprintf(cfg_ini_path_temp_t,500,"%stemp.txt",now_dcmt_str.now_path);
	fp_Write_tp = fopen(cfg_ini_path_temp_t,"w");

	if(fp_Write_tp == NULL)
	{
#ifdef READINIDEBUG
		printf_str("temp.ini is write error!");
#endif
		return -1;
	}
	cfg_abt_writeFile(fp_Write_tp);
	fclose(fp_Write_tp);

	snprintf(cfg_ini_path_temp,500,"%sKC908_About.txt",now_dcmt_str.now_path);
	snprintf(cfg_ini_path_temp_t,500,"%stemp.txt",now_dcmt_str.now_path);
	remove(cfg_ini_path_temp);
	rename(cfg_ini_path_temp_t,cfg_ini_path_temp);
	CFG_EXPORTOutMessage(cp_cfg_finish[str_config.en_lan][APP_CONFIG_NAME],1);
	return 0;
}
bool export_Log_start_flag = false;
static uint16_t  export_LogGetCnt = 0;
static int cfg_abt_exportLogSdCard(void * param)
{
	extern int find_sd_card(void);
	if(find_sd_card() != 0)
	{
		CFG_EXPORTOutMessage(SD_not_find[str_config.en_lan][APP_CONFIG_NAME],1);
		return 0;
	}
	export_Log_start_flag = true;
	itf_export_log_start();
//	itf_get_now_dcmt_path(&now_dcmt_str);
//	FILE *fp_Write_tp;
//
//	char cfg_ini_path_temp[500];
//	char cfg_ini_path_temp_t[500];
//	snprintf(cfg_ini_path_temp_t,500,"%stemp.txt",now_dcmt_str.now_path);
//	fp_Write_tp = fopen(cfg_ini_path_temp_t,"w");
//
//	if(fp_Write_tp == NULL)
//	{
//#ifdef READINIDEBUG
//		printf_str("temp.ini is write error!");
//#endif
//		return -1;
//	}
//	cfg_abt_writeFile(fp_Write_tp);
//	fclose(fp_Write_tp);
//
//	snprintf(cfg_ini_path_temp,500,"%sKC908_About.txt",now_dcmt_str.now_path);
//	snprintf(cfg_ini_path_temp_t,500,"%stemp.txt",now_dcmt_str.now_path);
//	remove(cfg_ini_path_temp);
//	rename(cfg_ini_path_temp_t,cfg_ini_path_temp);

	return 0;
}

void cfg_abt_exportLogSdCard_refresh(void)
{
	if(export_Log_start_flag == true)
	{
		if(export_LogGetCnt < 10)//0.5秒
		{
			export_LogGetCnt++;
		}
		else
		{
			if(itf_export_log_get_status() == 1)
			{
				CFG_EXPORTOutMessage(cp_cfg_recordingSave[str_config.en_lan][APP_CONFIG_NAME],0);
			}
			else if(itf_export_log_get_status() == 2)
			{
				CFG_EXPORTOutMessage(cp_cfg_finish[str_config.en_lan][APP_CONFIG_NAME],1);
				export_Log_start_flag = false;
			}
			else if(itf_export_log_get_status() == 3)
			{
				CFG_EXPORTOutMessage(cp_cfg_export_error[str_config.en_lan][APP_CONFIG_NAME],1);
				export_Log_start_flag = false;
			}
			else
			{
				export_Log_start_flag = false;
			}
			export_LogGetCnt = 0;
		}
	}
//	else
//	{
//		recv_PlaseWaitMsg_exit();
//	}

}

int cfg_clear_log_file(void * param)
{
	if(itf_clear_log_start() == true)
	{
		CFG_EXPORTOutMessage(cp_cfg_SucceedClear[str_config.en_lan][APP_CONFIG_NAME],1);
	}
	else
	{
		CFG_EXPORTOutMessage(cp_cfg_errorClear[str_config.en_lan][APP_CONFIG_NAME],1);
	}

	return 0;
}
static void cfg_abt_menu_bat_refrash(void)
{
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_abt_menu_exit,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,config_cp_lan_sys_export[str_config.en_lan][APP_CONFIG_NAME],cfg_abt_exportMsgSdCard,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,config_cp_lan_sys_exportlog[str_config.en_lan][APP_CONFIG_NAME],cfg_abt_exportLogSdCard,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,config_cp_lan_sys_clearlog[str_config.en_lan][APP_CONFIG_NAME],cfg_clear_log_file,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_abt_menu_exit,NULL);
}
static void cfg_abt_init_button(void)
{
	cfg_abt_menu_bat_refrash();
	cfg_abt_dgt_bat_refrash(&configdigitalbutton);
}
#define CFG_MENU_ABT_NUM 22

static void app_cfg_menu_delect_list(void)
{
	cfg_sysabt_list *temp;
	for (int i=0;i < CFG_MENU_ABT_NUM;i ++)
	{
		temp = cfg_sysabt->now_ptr;
		cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
		free(temp);
	}
}

int cfg_abt_menu_exit(void*param)
{
	cfg_flag.sysabt_flag = false;
	lv_task_del(cfg_sysabt->abt_task);
	congifMainMenuVFO();
	cfg_DigitalbuttonInit(&configdigitalbutton);
	cfg_sys_abt_delect();
	app_cfg_menu_delect_list();
	free(cfg_sysabt);
	cfg_sysabt = NULL;
	return 0;
}

static void cfg_abt_background_creat(void)
{
	 /*********************************************************************************/
	cfg_sysabt_list *p,*t;
	cfg_sysabt_list *head;
	head=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));//
	memset(head, 0, sizeof(cfg_sysabt_list));
	p = head;
	/*********************************************************************************/
	/*********************************************************************************/
	/*Create a lab TXT_BTY_VLG background*/
	cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][TXT_TOPIC], config_cp_lan_bat_vtg[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);
//	lv_label_set_body_draw(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][TXT_TOPIC],true);

	/*Create a lab  TXT_BTY_VLG menu*/
	cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][TXT_MENU], &cfg_sysabt->txt_style);//app_cfg_sysabt_txt->txt_style
	itf_get_vlg(&voltage);
	snprintf(cfg_sysabt->buf_abt,100,"%2.2fV",voltage.battery_voltage);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	head->next = p;
	p->prev = head;
	t = p;
	/*Create a lab TXT_CHG_VLG background*/
	cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][TXT_TOPIC], config_cp_lan_chg_vtg[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab  TXT_CHG_VLG menu*/
	cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][TXT_MENU], &cfg_sysabt->txt_style);

//    vlg = itf_get_chg_vlg();
	snprintf(cfg_sysabt->buf_abt,100,"%2.2fV",voltage.charge_voltage);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);

	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_USB_VLG background*/
	cfg_sysabt->sysabt_allobj[TXT_USB_VLG][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_USB_VLG][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_USB_VLG][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_USB_VLG][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_USB_VLG][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_USB_VLG][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_USB_VLG][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_USB_VLG][TXT_TOPIC], config_cp_lan_usb_vtg[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_USB_VLG][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_USB_VLG][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab  TXT_USB_VLG menu*/
	cfg_sysabt->sysabt_allobj[TXT_USB_VLG][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_USB_VLG][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_USB_VLG][TXT_MENU], &cfg_sysabt->txt_style);
//	itf_get_vlg(&voltage);
	snprintf(cfg_sysabt->buf_abt,100,"%2.2fV",voltage.usb_voltage);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_USB_VLG][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_USB_VLG][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_USB_VLG][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/

	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_TPE_MB background*/
	cfg_sysabt->sysabt_allobj[TXT_TPE_MB][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_TPE_MB][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_TPE_MB][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][TXT_TOPIC], config_cp_lan_tep_mb[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_TPE_MB][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab  TXT_TPE_MB menu*/
	cfg_sysabt->sysabt_allobj[TXT_TPE_MB][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][TXT_MENU], &cfg_sysabt->txt_style);
	itf_get_pressure(&press_alt);
	snprintf(cfg_sysabt->buf_abt,100,"%3.1f℃",press_alt.MB_temperature);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_TPE_MB][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/
	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_TPE_MB background*/
	cfg_sysabt->sysabt_allobj[TXT_TPE_RB][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_TPE_RB][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_TPE_RB][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][TXT_TOPIC], config_cp_lan_tep_rb[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_TPE_RB][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab  TXT_TPE_MB menu*/
	cfg_sysabt->sysabt_allobj[TXT_TPE_RB][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][TXT_MENU], &cfg_sysabt->txt_style);
//	itf_get_pressure(&press_alt);
	snprintf(cfg_sysabt->buf_abt,100,"%3.1f℃",press_alt.RB_temperature);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_TPE_RB][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/

#ifdef USE_CPU_TEMP
	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_TPE_MB background*/
	cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][TXT_TOPIC], config_cp_lan_tep_cpu[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab  TXT_TPE_MB menu*/
	cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][TXT_MENU], &cfg_sysabt->txt_style);
	itf_get_pressure(&press_alt);
	snprintf(cfg_sysabt->buf_abt,100,"%3.1f℃",press_alt.CPU_temperature);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/
	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_TPE_MB background*/
	cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][TXT_TOPIC], config_cp_lan_tep_adc[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab  TXT_TPE_MB menu*/
	cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][TXT_MENU], &cfg_sysabt->txt_style);
//	itf_get_pressure(&press_alt);
	snprintf(cfg_sysabt->buf_abt,100,"%3.1f℃",press_alt.ADC_temperature);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/
#endif
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_BOOT_TIMES background*/
	cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][TXT_TOPIC], config_cp_lan_boot_times[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab TXT_BOOT_TIMES menu*/
	cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][TXT_MENU], &cfg_sysabt->txt_style);

	snprintf(cfg_sysabt->buf_abt,100,"%d",cfg_set_value.boot_times);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_UP_TIME background*/
	cfg_sysabt->sysabt_allobj[TXT_UP_TIME][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_UP_TIME][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_UP_TIME][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_UP_TIME][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_UP_TIME][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_UP_TIME][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_UP_TIME][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_UP_TIME][TXT_TOPIC], config_cp_lan_up_time[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_UP_TIME][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_UP_TIME][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab TXT_UP_TIME menu*/
	cfg_sysabt->sysabt_allobj[TXT_UP_TIME][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_UP_TIME][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_UP_TIME][TXT_MENU], &cfg_sysabt->txt_style);
//	char * up_time = itf_get_up_time();
	cdg_sys_abt_get_time_diff();
//	sprintf(cfg_sysabt->buf_abt,"%s",up_time);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_UP_TIME][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_UP_TIME][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_UP_TIME][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_USED_TIME background*/
	cfg_sysabt->sysabt_allobj[TXT_USED_TIME][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_USED_TIME][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_USED_TIME][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_USED_TIME][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_USED_TIME][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_USED_TIME][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_USED_TIME][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_USED_TIME][TXT_TOPIC], config_cp_lan_used_time[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_USED_TIME][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_USED_TIME][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab TXT_USED_TIME menu*/
	cfg_sysabt->sysabt_allobj[TXT_USED_TIME][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_USED_TIME][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_USED_TIME][TXT_MENU], &cfg_sysabt->txt_style);
//	char * used_time = itf_get_used_time();
	cfg_sys_abt_get_used_time();
//	sprintf(cfg_sysabt->buf_abt,"%s",used_time);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_USED_TIME][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_USED_TIME][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_USED_TIME][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_PRESSURE background*/
	cfg_sysabt->sysabt_allobj[TXT_PRESSURE][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_PRESSURE][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_PRESSURE][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_PRESSURE][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_PRESSURE][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_PRESSURE][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_PRESSURE][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_PRESSURE][TXT_TOPIC], config_cp_lan_pressure[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_PRESSURE][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_PRESSURE][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab TXT_PRESSURE menu*/
	cfg_sysabt->sysabt_allobj[TXT_PRESSURE][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_PRESSURE][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_PRESSURE][TXT_MENU], &cfg_sysabt->txt_style);

	snprintf(cfg_sysabt->buf_abt,100,"%.1fhPa",press_alt.pressure);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_PRESSURE][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_PRESSURE][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_PRESSURE][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_ALTITUDE background*/
	cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][TXT_TOPIC], config_cp_lan_altitude[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab TXT_ALTITUDE menu*/
	cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][TXT_MENU], &cfg_sysabt->txt_style);
//	float alt = itf_get_altitude();
	snprintf(cfg_sysabt->buf_abt,100,"%.1fm",press_alt.altitude);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/
	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_HAD_VER background*/
	cfg_sysabt->sysabt_allobj[TXT_HAD_VER][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj1, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_HAD_VER][BACKGROUND],800,29);//800,29)
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_HAD_VER][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_HAD_VER][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_HAD_VER][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_HAD_VER][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_HAD_VER][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_HAD_VER][TXT_TOPIC], config_cp_lan_hard_ver[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_HAD_VER][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_HAD_VER][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab TXT_HAD_VER menu*/
	cfg_sysabt->sysabt_allobj[TXT_HAD_VER][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_HAD_VER][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_HAD_VER][TXT_MENU], &cfg_sysabt->txt_style_b);
//	char * hard_ver = itf_get_hard_ver();
	snprintf(cfg_sysabt->buf_abt,100,"MB-%s RB-%s",update_ct_ver.ct_hard_mb_ver,update_ct_ver.ct_hard_rb_ver);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_HAD_VER][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_HAD_VER][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_HAD_VER][TXT_TOPIC],LV_ALIGN_OUT_RIGHT_MID,0,0);

	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_DC_INPUT background*/
	cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][TXT_TOPIC], config_cp_lan_dc_input[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,2);

	/*Create a lab TXT_DC_INPUT menu*/
	cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][TXT_MENU], &cfg_sysabt->txt_style_b);
//	char * freq_range = itf_get_freq_range();
	snprintf(cfg_sysabt->buf_abt,100,"%s",config_cp_lan_sys_MAXI[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_DC_INPUT][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_RX_FREQ_RANGE background*/
	cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][BACKGROUND],400,33);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][TXT_TOPIC], config_cp_lan_rx_freq_rangeA[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,0);

	/*Create a lab TXT_RX_FREQ_RANGE menu*/
	cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][TXT_MENU], &cfg_sysabt->txt_style_b);

	snprintf(cfg_sysabt->buf_abt,100,"%.0f-%.0fMHz",KC908FreqRange.RX_PORT1_MINFREQ,KC908FreqRange.RX_PORT1_MAXFREQ);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	if(get_ct_ver_rf_status() == RB_V_4G || get_ct_ver_rf_status() == RB_V_43G)
	{
		lv_obj_set_hidden(p->obj_background,true);
	}
	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_TX_FREQ_RANGE background*/
	cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj1, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][BACKGROUND],400,28);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][TXT_TOPIC], config_cp_lan_tx_freq_rangeA[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,0);

	/*Create a lab TXT_TX_FREQ_RANGE menu*/
	cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][TXT_MENU], &cfg_sysabt->txt_style_b);
//	snprintf(cfg_sysabt->buf_abt,100,"%s",freq_range_get.tx_freq_rangeA);
	double p1txMax = KC908FreqRange.TX_PORT1_MAXFREQ;
	uint8_t ver = get_ct_ver_rf_status();
    printf("p1txMax:%lf\n",p1txMax);
    printf("ver:%d\n",ver);
	if(p1txMax > 12400 && ver <= 1)
	{
		p1txMax = 12400;
	}
	snprintf(cfg_sysabt->buf_abt,100,"%.0f-%.0fMHz",KC908FreqRange.TX_PORT1_MINFREQ,p1txMax);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
//	lv_obj_set_hidden(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE][BACKGROUND], true);
	/*********************************************************************************/
		p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
		memset(p, 0, sizeof(cfg_sysabt_list));
		t->next = p;
		p->prev = t;
		t = p;
		/*Create a lab TXT_RX_FREQ_RANGE background*/
		cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
		lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][BACKGROUND],400,33);
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][BACKGROUND], &cfg_sysabt->chart_default_style);
		p->obj_background = cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][BACKGROUND];

		cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][BACKGROUND], NULL);   /*Create a Label on the current screen*/
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][TXT_TOPIC], &cfg_sysabt->txt_style_b);
		lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][TXT_TOPIC], config_cp_lan_rx_freq_rangeB[str_config.en_lan][APP_CONFIG_NAME]);
		lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,0);

		/*Create a lab TXT_RX_FREQ_RANGE menu*/
		cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][TXT_MENU], &cfg_sysabt->txt_style_b);

//		snprintf(cfg_sysabt->buf_abt,100,"%s",freq_range_get.rx_freq_rangeB);
		double p2rxMax = KC908FreqRange.RX_PORT2_MAXFREQ;
		if(p2rxMax > 12400 && ver <= 1)
		{
			p2rxMax = 12400;
		}
		snprintf(cfg_sysabt->buf_abt,100,"%.0f-%.0fMHz",KC908FreqRange.RX_PORT2_MINFREQ,p2rxMax);
		lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][TXT_MENU],cfg_sysabt->buf_abt);
		lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_RX_FREQ_RANGE1][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);


		/*********************************************************************************/
		p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
		memset(p, 0, sizeof(cfg_sysabt_list));
		t->next = p;
		p->prev = t;
		t = p;
		/*Create a lab TXT_TX_FREQ_RANGE background*/
		cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj1, NULL);
		lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][BACKGROUND],400,28);
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][BACKGROUND], &cfg_sysabt->chart_default_style);
		p->obj_background = cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][BACKGROUND];

		cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][BACKGROUND], NULL);   /*Create a Label on the current screen*/
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][TXT_TOPIC], &cfg_sysabt->txt_style_b);
		lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][TXT_TOPIC], config_cp_lan_tx_freq_rangeB[str_config.en_lan][APP_CONFIG_NAME]);
		lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,0);

		/*Create a lab TXT_TX_FREQ_RANGE menu*/
		cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][BACKGROUND], NULL);
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][TXT_MENU], &cfg_sysabt->txt_style_b);
		snprintf(cfg_sysabt->buf_abt,100,"%.0f-%.0fMHz",KC908FreqRange.TX_PORT2_MINFREQ,KC908FreqRange.TX_PORT2_MAXFREQ);
		lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][TXT_MENU],cfg_sysabt->buf_abt);
		lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
//		lv_obj_set_hidden(cfg_sysabt->sysabt_allobj[TXT_TX_FREQ_RANGE1][BACKGROUND], true);
		if(get_ct_ver_rf_status() == RB_V_4G  || get_ct_ver_rf_status() == RB_V_43G)
		{
			lv_obj_set_hidden(p->obj_background,true);
		}
//	/*********************************************************************************/

	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_SERIAL background*/
	cfg_sysabt->sysabt_allobj[TXT_SERIAL][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj1, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_SERIAL][BACKGROUND],400,30);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_SERIAL][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_SERIAL][BACKGROUND];

	/*Create a lab TXT_SERIAL menu*/
	cfg_sysabt->sysabt_allobj[TXT_SERIAL][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_SERIAL][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_SERIAL][TXT_MENU], &cfg_sysabt->txt_style_b);
	char * serial = itf_get_serial();
	snprintf(cfg_sysabt->buf_abt,100,"%s",config_cp_lan_serial[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_SERIAL][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_SERIAL][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_SERIAL][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,0);

	/*Create a lab  menu*/
	cfg_sysabt->sysabt_allobj[TXT_SERIAL][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_SERIAL][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_SERIAL][TXT_MENU], &cfg_sysabt->txt_style_b);
	snprintf(cfg_sysabt->buf_abt,100,"%s",serial);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_SERIAL][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_SERIAL][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_SERIAL][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	/*********************************************************************************/

	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_SOFTWARE_VER background*/
	cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][BACKGROUND],400,33);//400,33
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][BACKGROUND];

	cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][TXT_TOPIC], &cfg_sysabt->txt_style_b);
#ifdef ALL_VER
	if(str_config.en_lan == ENGLISH)
		{snprintf(cfg_sysabt->buf_abt,100,"%sSYSTEM VER:%s POWER VER:%s RF VER:%s",\
					config_cp_lan_soft_ver[str_config.en_lan][APP_CONFIG_NAME],update_ct_ver.ct_soft_linux_ver,\
					update_ct_ver.ct_soft_power_mb_ver,update_ct_ver.ct_soft_rb_ver);
			lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][TXT_TOPIC], cfg_sysabt->buf_abt);}
	else if(str_config.en_lan == CHINESE_SIMPLIFIED)

	{snprintf(cfg_sysabt->buf_abt,100,"%s系统版本:%s 电源组件版本:%s 射频组件版本:%s",\
			config_cp_lan_soft_ver[str_config.en_lan][APP_CONFIG_NAME],update_ct_ver.ct_soft_linux_ver,\
			update_ct_ver.ct_soft_power_mb_ver,update_ct_ver.ct_soft_rb_ver);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][TXT_TOPIC], cfg_sysabt->buf_abt);}
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,0);
#else


	snprintf(cfg_sysabt->buf_abt,100,"%s",config_cp_lan_soft_ver[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][TXT_TOPIC], cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][TXT_TOPIC],cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,0);

	/*Create a lab TXT_TX_FREQ_RANGE menu*/
	cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][TXT_MENU] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][BACKGROUND], NULL);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][TXT_MENU], &cfg_sysabt->txt_style_b);
	snprintf(cfg_sysabt->buf_abt,100,"%s",update_ct_ver.ct_soft_linux_ver);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_SOFTWARE_VER][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);

#endif
	/*********************************************************************************/
	p=(cfg_sysabt_list *)malloc(sizeof(cfg_sysabt_list));
	memset(p, 0, sizeof(cfg_sysabt_list));
	t->next = p;
	p->prev = t;
	t = p;
	/*Create a lab TXT_SERIAL background*/
	cfg_sysabt->sysabt_allobj[TXT_COPYRIGHT][BACKGROUND] = lv_obj_create(cfg_sysabt->chart_sysabt_obj1, NULL);
	lv_obj_set_size(cfg_sysabt->sysabt_allobj[TXT_COPYRIGHT][BACKGROUND],800,29);
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_COPYRIGHT][BACKGROUND], &cfg_sysabt->chart_default_style);
	p->obj_background = cfg_sysabt->sysabt_allobj[TXT_COPYRIGHT][BACKGROUND];

	static lv_obj_t * copyright_icon_obj;
	copyright_icon_obj= lv_label_create(cfg_sysabt->sysabt_allobj[TXT_COPYRIGHT][BACKGROUND], NULL);
	lv_obj_set_style(copyright_icon_obj, &cfg_sysabt->copyright_style);
	lv_label_set_text(copyright_icon_obj, "©");
	lv_obj_set_pos(copyright_icon_obj,9,-9);
//	lv_obj_align(copyright_icon_obj,cfg_sysabt->sysabt_allobj[TXT_COPYRIGHT][BACKGROUND],LV_ALIGN_IN_LEFT_MID,9,-20);

	cfg_sysabt->sysabt_allobj[TXT_COPYRIGHT][TXT_TOPIC] =  lv_label_create(cfg_sysabt->sysabt_allobj[TXT_COPYRIGHT][BACKGROUND], NULL);   /*Create a Label on the current screen*/
	lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_COPYRIGHT][TXT_TOPIC], &cfg_sysabt->txt_style_b);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_COPYRIGHT][TXT_TOPIC], config_cp_lan_copyright[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_COPYRIGHT][TXT_TOPIC],copyright_icon_obj,LV_ALIGN_OUT_RIGHT_MID,0,-2);//TXT_COPYRIGHT
	/********last*****/
	head->prev = t;
	t->next = head;
	/*************/
	cfg_sysabt->now_ptr = head;
}
static void cfg_abt_background_pos(void)
{
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,1,0);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,402,0);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,1,34);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,402,34);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,1,68);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,402,68);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,1,102);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,402,102);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,1,136);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,402,136);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,1,170);//1,170
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,402,170);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,0,62);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,402,204);//DC input
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;


#ifdef USE_CPU_TEMP

	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,1,238);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,0,2);  //发射 端口1 频率范围
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
#endif
	uint8_t ver = get_ct_ver_rf_status();
	if(ver != RB_V_4G && ver != RB_V_43G)
	{
		lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,402,238);  //发射 端口1 频率范围
	}
	else
	{
		lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,0,238);  //发射 端口1 频率范围
	}
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;

	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,400,2);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;

	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,400,31);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;

	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,0,31);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;

	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,1,204);//1,204
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;

	lv_obj_set_pos(cfg_sysabt->now_ptr->obj_background,0,92);
	cfg_sysabt->now_ptr = cfg_sysabt->now_ptr->next;
}

///////////////////////////////////////

static void cfg_abt_refresh_value(void *paramter)
	{
	itf_get_vlg(&voltage);
	snprintf(cfg_sysabt->buf_abt,100,"%2.2fV",voltage.battery_voltage);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_BTY_VLG][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);


	snprintf(cfg_sysabt->buf_abt,100,"%2.2fV",voltage.charge_voltage);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_CHG_VLG][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);

	snprintf(cfg_sysabt->buf_abt,100,"%2.2fV",voltage.usb_voltage);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_USB_VLG][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_USB_VLG][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_USB_VLG][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);

	itf_get_pressure(&press_alt);

#ifdef USE_TEMP_WARRING
	if(press_alt.MB_temperature >= 80.0)
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][TXT_MENU], &cfg_sysabt->txt_style_w);
	else
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][TXT_MENU], &cfg_sysabt->txt_style);

	if(press_alt.RB_temperature >= 80.0)
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][TXT_MENU], &cfg_sysabt->txt_style_w);
	else
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][TXT_MENU], &cfg_sysabt->txt_style);

	if(press_alt.CPU_temperature >= 95.0)
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][TXT_MENU], &cfg_sysabt->txt_style_w);
	else
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][TXT_MENU], &cfg_sysabt->txt_style);

	if(press_alt.ADC_temperature >= 80.0)
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][TXT_MENU], &cfg_sysabt->txt_style_w);
	else
		lv_obj_set_style(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][TXT_MENU], &cfg_sysabt->txt_style);
#endif

	snprintf(cfg_sysabt->buf_abt,100,"%3.1f℃",press_alt.MB_temperature);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TPE_MB][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_TPE_MB][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);

	snprintf(cfg_sysabt->buf_abt,100,"%3.1f℃",press_alt.RB_temperature);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TPE_RB][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_TPE_RB][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
#ifdef USE_CPU_TEMP
	snprintf(cfg_sysabt->buf_abt,100,"%3.1f℃",press_alt.CPU_temperature);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_TPE_CPU][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);

	snprintf(cfg_sysabt->buf_abt,100,"%3.1f℃",press_alt.ADC_temperature);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_TPE_ADC][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
#endif


	snprintf(cfg_sysabt->buf_abt,100,"%d",cfg_set_value.boot_times);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_BOOT_TIMES][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);

	cdg_sys_abt_get_time_diff();
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_UP_TIME][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_UP_TIME][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_UP_TIME][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);

	cfg_sys_abt_get_used_time();
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_USED_TIME][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_USED_TIME][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_USED_TIME][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);

	snprintf(cfg_sysabt->buf_abt,100,"%.1fhPa",press_alt.pressure);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_PRESSURE][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_PRESSURE][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_PRESSURE][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);

	snprintf(cfg_sysabt->buf_abt,100,"%.1fm",press_alt.altitude);
	lv_label_set_text(cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][TXT_MENU],cfg_sysabt->buf_abt);
	lv_obj_align(cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][TXT_MENU],cfg_sysabt->sysabt_allobj[TXT_ALTITUDE][BACKGROUND],LV_ALIGN_IN_RIGHT_MID,-20,2);
	}
