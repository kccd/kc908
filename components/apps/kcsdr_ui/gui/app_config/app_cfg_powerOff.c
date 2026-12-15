#include "app_config.h"
#include "app_cfg_common.h"
static  bool poweroff_flag = false;
extern char cfg_ini_path[100];
typedef struct {
	char buf[1000];
	lv_obj_t *app_powof_bck;
	lv_obj_t *app_cfg_lab;
	lv_style_t bck_style;
}cfg_poweroff_t; //基本设置的结构体

/////////////////////////////////////////////////////////////////////////////////
//存储所有文件
///////////////////////////////////////////////////////

static cfg_poweroff_t * power_off = NULL;
extern lv_font_t kcfont30_genp;
static void init_poweroff_style(void)
{
	lv_style_copy(&power_off->bck_style, &lv_style_btn_tgl_pr);
	power_off->bck_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	power_off->bck_style.body.radius = 0;
	power_off->bck_style.text.font = &kcfont30_genp;
}
void init_poweroff(bool dison_off)
{
	if(power_off == NULL)
	{
		power_off = (cfg_poweroff_t *)malloc(sizeof(cfg_poweroff_t));
		memset(power_off,0,sizeof(cfg_poweroff_t));
	}
	init_poweroff_style();

	power_off->app_powof_bck=lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(power_off->app_powof_bck, 800, 480);
	lv_obj_set_pos(power_off->app_powof_bck,0,0);
	lv_obj_set_style(power_off->app_powof_bck, &power_off->bck_style);
	if(dison_off == false)
	{
		lv_obj_set_hidden(power_off->app_powof_bck,true);
	}

//	lv_obj_set_style(power_off->app_powof_bck,&power_off->bck_style);

	power_off->app_cfg_lab =  lv_label_create(power_off->app_powof_bck, NULL);
	lv_label_set_text(power_off->app_cfg_lab, cfg_lan_poweroffTop[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(power_off->app_cfg_lab, &power_off->bck_style);
	lv_obj_set_pos(power_off->app_cfg_lab,50,100);
//	cfg_set_save_config();
	cfg_set_save_config(cfgShutdownWriteParam,0);

	snprintf(power_off->buf,1000,"%s%s",cfg_lan_poweroffTop[str_config.en_lan][APP_CONFIG_NAME],
				cfg_lan_poweroffspec[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(power_off->app_cfg_lab, power_off->buf);
	spec_param_save();

	snprintf(power_off->buf,1000,"%s%s%s",cfg_lan_poweroffTop[str_config.en_lan][APP_CONFIG_NAME],
				cfg_lan_poweroffspec[str_config.en_lan][APP_CONFIG_NAME],
				cfg_lan_poweroffrecv[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(power_off->app_cfg_lab, power_off->buf);

	extern void apprecvExitSaveLeaveStatus(void);
	apprecvExitSaveLeaveStatus();

	recv_set_save_config(recvShutDownSave,0);//
	recv_set_save_config(recvShutDownSave_peak_list,1);
	recv_set_save_config(recvShutDownSaveWinParam,2);
	recv_set_save_config(recvShutDownSave_apeak_Mask_list,3);


	snprintf(power_off->buf,1000,"%s%s%s%s",cfg_lan_poweroffTop[str_config.en_lan][APP_CONFIG_NAME],
					cfg_lan_poweroffspec[str_config.en_lan][APP_CONFIG_NAME],
					cfg_lan_poweroffrecv[str_config.en_lan][APP_CONFIG_NAME],
					cfg_lan_poweroffsrc[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(power_off->app_cfg_lab, power_off->buf);

	snprintf(power_off->buf,1000,"%s%s%s%s%s",
					cfg_lan_poweroffTop[str_config.en_lan][APP_CONFIG_NAME],
					cfg_lan_poweroffspec[str_config.en_lan][APP_CONFIG_NAME],
					cfg_lan_poweroffrecv[str_config.en_lan][APP_CONFIG_NAME],
					cfg_lan_poweroffsrc[str_config.en_lan][APP_CONFIG_NAME],
					cfg_lan_poweroffitfomt[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(power_off->app_cfg_lab, power_off->buf);

	extern void appSrcExitSaveLeaveStatus(void);
	appSrcExitSaveLeaveStatus();

	src_set_save_config(srcShutdownWriteParam,0);
	src_set_save_config(srcShutdownWriteTempFileParam,1);

	itfomt_set_save_config(itfomtShutdownWriteParam);

	extern void appTxExitSaveLeaveStatus(void);
	appTxExitSaveLeaveStatus();
	tx_set_save_config(txShutdownWriteParam,0);
	tx_set_save_config(txShutdownWriteTempFileParam,1);


	snprintf(power_off->buf,1000,"%s%s%s%s%s%s",
					cfg_lan_poweroffTop[str_config.en_lan][APP_CONFIG_NAME],
					cfg_lan_poweroffspec[str_config.en_lan][APP_CONFIG_NAME],
					cfg_lan_poweroffrecv[str_config.en_lan][APP_CONFIG_NAME],
					cfg_lan_poweroffsrc[str_config.en_lan][APP_CONFIG_NAME],
					cfg_lan_poweroffitfomt[str_config.en_lan][APP_CONFIG_NAME],
					cfg_lan_poweroffsystem[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(power_off->app_cfg_lab, power_off->buf);

}

#include "unistd.h"
#include "time.h"
//#define USE_TIME_TEST;

static void cnt_thread_refresh(void * param)
{
#ifdef USE_TIME_TEST
	unsigned long diff;
	struct timeval start,end;
	gettimeofday(&start,NULL);
#endif
//	usleep(110000);
#ifdef USE_TIME_TEST
	gettimeofday(&end,NULL);
	diff = 1000000 * (end.tv_sec - start.tv_sec)+end.tv_usec - start.tv_usec;
	printf_str("diff = %ldus\n",diff);
#endif
    static uint8_t cnt = 0;

    if(++cnt >= 2)
    {
        cnt = 0;
        itf_powerOFF_system();
    }
}
lv_task_t *cfg_task;
static void crt_task(void)
{
	cfg_task = lv_task_create(cnt_thread_refresh, 7, LV_TASK_PRIO_HIGH, NULL);
}

void appCfg_powerOff(void)
{
	if(poweroff_flag == false)
	{
		poweroff_flag = true;
//		printf_str("power OFF...\n");
		init_poweroff(true);
		crt_task();
	}
}


/***************************
 * reset
 *****************************/
typedef struct{
lv_style_t win_top_style;
lv_style_t win_cnt_style;

lv_style_t reboot_style;

lv_obj_t * win_topBck_obj;
lv_obj_t * win_topLab_obj;

lv_obj_t * win_cntBck_obj;
lv_obj_t * win_cntLab_obj;

lv_obj_t * reboot_window_obj;
lv_obj_t * reboot_window_txt_obj;

}resetKey_t;
static resetKey_t  *resetKey = NULL;
/*
 * style == 0   清空所有 包含频道
 * style == 1   清空所有 不包含频道
 */
void resetKC908(lv_obj_t *father_obj,uint8_t style)
{
	if(resetKey == NULL)
	{
		resetKey = (resetKey_t*)malloc(sizeof(resetKey_t));
		memset(resetKey, 0, sizeof(resetKey_t));
	}
	lv_style_copy(&resetKey->win_top_style, &lv_style_pretty);
	resetKey->win_top_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	resetKey->win_top_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	resetKey->win_top_style.text.letter_space = 2;
	resetKey->win_top_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	resetKey->win_top_style.body.border.width = 0;
	resetKey->win_top_style.body.padding.hor = 0;
	resetKey->win_top_style.body.padding.ver = 0;
	resetKey->win_top_style.body.radius = 0;

	lv_style_copy(&resetKey->win_cnt_style, &resetKey->win_top_style);
	resetKey->win_cnt_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);

	resetKey->win_topBck_obj = lv_obj_create(father_obj,NULL);
	lv_obj_set_style(resetKey->win_topBck_obj, &resetKey->win_top_style);
	lv_obj_set_size(resetKey->win_topBck_obj, 800, 30);
	if(style == 2)
		lv_obj_set_pos(resetKey->win_topBck_obj,0,290);
	else
		lv_obj_set_pos(resetKey->win_topBck_obj,0,260);

	resetKey->win_topLab_obj = lv_label_create(resetKey->win_topBck_obj,NULL);
	lv_obj_set_style(resetKey->win_topLab_obj, &resetKey->win_top_style);
	lv_obj_set_pos(resetKey->win_topLab_obj,10,3);
	if(style == 0)
	{
		lv_label_set_text(resetKey->win_topLab_obj,cfg_lan_resetsystem_top[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else
	{
		lv_label_set_text(resetKey->win_topLab_obj,cfg_lan_resetall_top[str_config.en_lan][APP_CONFIG_NAME]);
	}

	resetKey->win_cntBck_obj = lv_obj_create(father_obj,NULL);
	lv_obj_set_style(resetKey->win_cntBck_obj, &lv_style_plain);
	lv_obj_set_size(resetKey->win_cntBck_obj, 800, 420 - 260 -30);

	if(style == 2)
		lv_obj_set_pos(resetKey->win_cntBck_obj,0,320);
	else
		lv_obj_set_pos(resetKey->win_cntBck_obj,0,290);

	resetKey->win_cntLab_obj = lv_label_create(resetKey->win_cntBck_obj,NULL);
	lv_obj_set_style(resetKey->win_cntLab_obj, &resetKey->win_cnt_style);
	if(style == 0)
	{
		lv_label_set_text(resetKey->win_cntLab_obj, cfg_lan_resetsystem[str_config.en_lan][APP_CONFIG_NAME]);
	}
	else
	{
		lv_label_set_text(resetKey->win_cntLab_obj, cfg_lan_resetall[str_config.en_lan][APP_CONFIG_NAME]);
	}
	lv_obj_set_pos(resetKey->win_cntLab_obj,10,10);
}

extern lv_font_t kcfont30_genp;
static void cdfSysnow_reboot(lv_obj_t * farther_obj)
{
	/*Create a scroll bar style*/
	lv_style_copy(&resetKey->reboot_style, &lv_style_plain);
	resetKey->reboot_style.body.main_color = LV_COLOR_BLACK;
	resetKey->reboot_style.body.grad_color = LV_COLOR_BLACK;
	resetKey->reboot_style.body.border.color = LV_COLOR_MAKE(0x78,0x78,0x78);
	resetKey->reboot_style.body.border.width = 1;
	resetKey->reboot_style.body.border.opa = LV_OPA_80;
	resetKey->reboot_style.body.radius = 10;//;LV_RADIUS_CIRCLE;
	resetKey->reboot_style.body.opa = LV_OPA_80;
	resetKey->reboot_style.text.color = LV_COLOR_MAKE(0xEE,0x2C,0x2C);
	resetKey->reboot_style.text.font = &kcfont30_genp;

	/*Create a window*/
	resetKey->reboot_window_obj = lv_obj_create(farther_obj, NULL);
	lv_obj_set_size(resetKey->reboot_window_obj, 300,200);
	lv_obj_set_pos(resetKey->reboot_window_obj, 200 , 150);
	lv_obj_set_style(resetKey->reboot_window_obj,&resetKey->reboot_style);

	resetKey->reboot_window_txt_obj = lv_label_create(resetKey->reboot_window_obj, NULL);
	lv_obj_set_style(resetKey->reboot_window_txt_obj,&resetKey->reboot_style);

	lv_label_set_text(resetKey->reboot_window_txt_obj, config_cp_lan_sys_nowReboot[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(resetKey->reboot_window_txt_obj,resetKey->reboot_window_obj,LV_ALIGN_CENTER,0,0);
}

void resetKC908_exit(void)
{
	if(resetKey != NULL)
	{
		lv_obj_del(resetKey->win_topBck_obj);
		lv_obj_del(resetKey->win_cntBck_obj);
		free(resetKey);
		resetKey = NULL;
	}
}
void resetKC908_remove_only(uint8_t style)
{
	if(style == 0)
	{
	#ifdef use_pc_linux
		system("rm ./gui/*.ini");
	#else
		char path_temp[100];
		snprintf(path_temp,100,"rm %s*.ini",cfg_ini_path);
		system(path_temp);
	#endif
	}
	else
	{
	resetRecvNochan();
#ifdef use_pc_linux
	system("rm ./gui/*.ini");
	recv_set_save_config(recvShutDownSave_rst,0);
	cfg_set_save_config(cfgShutdownWriteParam_rst_onlyUse,0);
#else
	char path_temp[100];
	snprintf(path_temp,100,"rm %s*.ini",cfg_ini_path);
	system(path_temp);
	recv_set_save_config(recvShutDownSave_rst,0);
	cfg_set_save_config(cfgShutdownWriteParam_rst_onlyUse,0);
#endif
	}
}
void resetKC908_remove(uint8_t style,lv_obj_t * father_obj)
{
	resetKC908_remove_only(style);
	cdfSysnow_reboot(father_obj);
}
