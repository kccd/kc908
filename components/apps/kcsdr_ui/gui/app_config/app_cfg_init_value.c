#include <stdio.h>
#include "app_cfg_common.h"
#include "app_cfg_basic.h"
#include "app_cfg_sys_abt.h"
#include "app_cfg_update_basic.h"
#include "app_cfg_sysset_basic.h"
#include "app_config_ini.h"


static FILE *fpRead_cfg_fil;
static char Head_str[30];
static char DataHead_str[30];
static char Data_str[50];

extern cfg_pressure press_alt;

//extern update_ct_ver_str update_ct_ver;
extern char cfg_ini[100];
extern cfg_all_set_value cfg_set_value;
extern long int now_time_sec_num;
extern UI_STATUS CUR_UI_STATUS;
//#include "app_cfg_update_basic.h"
#ifdef use_pc_linux
extern int test_main(void);
#endif
void app_cfg_sys_init_set(void)
{

#ifdef use_pc_linux
	test_main();
#endif
	itf_setGetUsedTimeBootTimes(&cfg_set_value.used_time,&cfg_set_value.boot_times,false);
	cfg_set_value.boot_times++;
	itf_TFT_light_set(cfg_set_value.tftbck_light);
	itf_KEY_light_set(cfg_set_value.keybck_light);
	if(cfg_set_value.beep == 0)
	 itf_beep_set(false);
	else if(cfg_set_value.beep == 1)
	 itf_beep_set(true);
	itf_headphone_mute_set(cfg_set_value.Headset_set);
	itf_get_ct_ver_ifm(&update_ct_ver);
	itf_set_ref_clock_adj_offset(cfg_set_value.cal_vco_tune_offset,true);
	itf_set_at_freq(cfg_set_value.at_freq);
	itf_set_cable_loss(cfg_set_value.cable_loss);
	app_itfomt_check_is_use();
}
void get_ctVer(void)
{
	itf_get_ct_ver_ifm(&update_ct_ver);
}
uint8_t get_ct_ver_rf_status(void)
{
//	printf_str("^^^^^%s\n",update_ct_ver.ct_hard_rb_ver);
	uint8_t ver = RB_V_10_8G;
	char data[2] = {0};
	snprintf(data,2,"%c",update_ct_ver.ct_hard_rb_ver[1]);
	ver =  atoi(data);
	if(ver == RB_V_10_8G_TYPE2){ver = RB_V_18_6G_TYPE2;}
	if(RB_V_4G_V ==  atoi(data))
		ver = RB_V_4G;
	return ver;
}


uint8_t get_ct_ver_rf_status_real(void)
{
//	printf_str("^^^^^%s\n",update_ct_ver.ct_hard_rb_ver);
	uint8_t ver = RB_V_10_8G;
	char data[2] = {0};
	snprintf(data,2,"%c",update_ct_ver.ct_hard_rb_ver[1]);
	ver =  atoi(data);
	if(ver == RB_V_10_8G_TYPE2){ver = RB_V_18_6G_TYPE2;}
	return ver;
}

int get_ct_sw_ver_status(bool is_now)
{
	int real_data = 0;
	char buf1[5] = {0};
	if(is_now == true)
	{
		buf1[0] = update_ct_ver.ct_soft_linux_ver[1];
		buf1[1] = update_ct_ver.ct_soft_linux_ver[3];
		buf1[2] = update_ct_ver.ct_soft_linux_ver[5];
	}
	else
	{
		char buf_new[7];
		snprintf(buf_new,7,"%s",itf_get_update_sw_ver());
		buf1[0] = buf_new[1];
		buf1[1] = buf_new[3];
		buf1[2] = buf_new[5];
	}

	if(atoi(buf1) > 1 && atoi(buf1) < 999)
	{
		real_data =  atoi(buf1);
	}
//	printf_str("update_ct_ver.ct_soft_linux_ver = %s \n",update_ct_ver.ct_soft_linux_ver);
//	printf_str("data = %d-->real_data = %d\n",real_data,real_data);
	return real_data;
}
#include "picker_resume.h"
int kc908_initial_mode(void)
{
    return initial_work_mode(cfg_set_value.poweroffPicStatus);
}
extern UI_STATUS CFG_OLD_CUR_UI_STATUS;
void cfgShutdownWriteParam(FILE *fp_Write_tp)
{
//	char temp[100];
	fprintf(fp_Write_tp,"[CFG_LANGUAGE]=%1d;\n",cfg_set_value.language);
	fprintf(fp_Write_tp,"[CFG_TFT_BACKLIGHT]=%d;\n",cfg_set_value.tftbck_light);
	fprintf(fp_Write_tp,"[CFG_KEY_BACKLIGHT]=%d;\n",cfg_set_value.keybck_light);
	fprintf(fp_Write_tp,"[CFG_USER_NAME]=%s;\n",cfg_set_value.USER_NAME_buf);
	fprintf(fp_Write_tp,"[CFG_APO_TIMER]=%d;\n",cfg_set_value.apo_timer);
	fprintf(fp_Write_tp,"[CFG_ALT_SHIFT]=%.1f;\n",cfg_set_value.alt_shift);
	fprintf(fp_Write_tp,"[CFG_BEEP]=%1d;\n",cfg_set_value.beep);
	fprintf(fp_Write_tp,"[CFG_PRESS_SHIFT]=%.1f;\n",cfg_set_value.press_shift);
//	fprintf(fp_Write_tp,"[CFG_BOOT_TIMES]=%d;\n",cfg_set_value.boot_times);
//	uint64_t now_time_diff = now_time_sec_num + cfg_set_value.used_time;
//	snprintf(temp,100,"%ld",now_time_diff);
//	fprintf(fp_Write_tp,"[CFG_USED_TIME]=%s;\n",temp);
	fprintf(fp_Write_tp,"[CFG_LOCK_MODE]=%d;\n",cfg_set_value.lock_mode);
	fprintf(fp_Write_tp,"[CFG_CUTIMG_MODE]=%d;\n",cfg_set_value.cutImgMode);
	fprintf(fp_Write_tp,"[CFG_VFO_SEGMENTATION]=%d;\n",cfg_set_value.vfo_segmentation);
	fprintf(fp_Write_tp,"[CFG_PRTSC_ADD_INF]=%d;\n",cfg_set_value.PrtSc_add_inf);
	fprintf(fp_Write_tp,"[CFG_HEADSET_SET]=%d;\n",cfg_set_value.Headset_set);

	fprintf(fp_Write_tp, "[CFG_POWEROFF_PIC_STATUS]=%1d;\n",
            shutdown_work_mode(CUR_UI_STATUS, CFG_OLD_CUR_UI_STATUS,
                               cfg_set_value.poweroffPicStatus));
	fprintf(fp_Write_tp,"[CFG_CABLE_LOSS]=%.1f;\n",cfg_set_value.cable_loss);
	fprintf(fp_Write_tp,"[CFG_AT_FREQ]=%d;\n",cfg_set_value.at_freq);
	fprintf(fp_Write_tp,"[CFG_AUTOPEAKDELAYMAX]=%d;\n",cfg_set_value.autoPeakDelayMax);

	fprintf(fp_Write_tp,"[CFG_PRESSURE_UNIT]=%1d;\n",cfg_set_value.pressure_unit);
	fprintf(fp_Write_tp,"[CFG_SYSCAL_VCOTUNE_OFFSET]=%d;\n",cfg_set_value.cal_vco_tune_offset);
	fprintf(fp_Write_tp,"[CFG_CAL_TXRSP_TIMES]=%d;\n",cfg_set_value.cal_txrsp_times );

	uint64_t now_time_diff = now_time_sec_num + cfg_set_value.used_time;
	if(now_time_diff > 315360000){
		now_time_diff = 432000;
		cfg_set_value.boot_times = 200;
	}
	itf_setGetUsedTimeBootTimes(&now_time_diff,&cfg_set_value.boot_times,true);
}

void cfgShutdownWriteParam_rst_onlyUse(FILE *fp_Write_tp)
{
	fprintf(fp_Write_tp,"[CFG_LANGUAGE]=%1d;\n",cfg_set_value.language);
	fprintf(fp_Write_tp,"[CFG_USER_NAME]=%s;\n",cfg_set_value.USER_NAME_buf);
}



static int cfg_fopen_fi(uint8_t style)
{
#ifdef use_pc_linux
	char cfg_ini_path_temp[SAVE_FILE_PATH_LEN];
	if(style == 0)
		snprintf(cfg_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_cfg.ini","./gui/");
	else if(style == 1)
		snprintf(cfg_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_cfg_temp_file.ini","./gui/");


	if(NULL == (fpRead_cfg_fil = fopen(cfg_ini_path_temp,"r")))
#else
	char cfg_ini_path_temp[SAVE_FILE_PATH_LEN];
	if(style == 0)
		snprintf(cfg_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_cfg.ini",cfg_ini_path);
	else if(style == 1)
		snprintf(cfg_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_cfg_temp_file.ini",cfg_ini_path);
	if(NULL == (fpRead_cfg_fil = fopen(cfg_ini_path_temp,"r")))
#endif
	{
		if(style == 0)
		{
			if(cfg_set_value.language == 2)
			{
				str_config.en_lan = CHINESE_SIMPLIFIED;
			}
			else
			{
				str_config.en_lan = ENGLISH;
			}
		}
		printf_str("app_cfg.ini is not exist!");
		return -1;
	}
	else
	{
		return 0;
	}
}
static void checkcfgMatchStr(void)
{
	if(cfg_set_value.language == 2)
	{
		str_config.en_lan = CHINESE_SIMPLIFIED;
	}
	else
	{
		str_config.en_lan = ENGLISH;
		cfg_set_value.language = 1;
	}

	if(cfg_set_value.tftbck_light > 100)
	{
		cfg_set_value.tftbck_light = 50;
	}

	if(cfg_set_value.keybck_light == 0 && cfg_set_value.keybck_light > 100)
	{
		cfg_set_value.keybck_light = 50;
	}

	if(cfg_set_value.apo_timer > 100)
	{
		cfg_set_value.apo_timer = 99;
	}

	if(cfg_set_value.alt_shift < -900 && cfg_set_value.alt_shift > 900)
	{
		cfg_set_value.alt_shift = 0;
	}
	press_alt.altitude_shift = cfg_set_value.alt_shift;

	if(cfg_set_value.press_shift < -900 && cfg_set_value.press_shift > 900)
	{
		cfg_set_value.press_shift = 0;
	}
	press_alt.pressure_shift = cfg_set_value.press_shift;

	if(cfg_set_value.beep > 1)
	{
		cfg_set_value.beep = 1;
	}

	if(cfg_set_value.pressure_unit > 1)
	{
	    cfg_set_value.pressure_unit = 0;
	}

//	if(cfg_set_value.boot_times == 0)
//	{
//	   cfg_set_value.boot_times = 1;
//	}


	 if(cfg_set_value.lock_mode > 4)
	 {
		 cfg_set_value.lock_mode = 0;
	 }
	 extern uint8_t menu_lock_mode;
	 menu_lock_mode = cfg_set_value.lock_mode;

	 if(cfg_set_value.cutImgMode > 3)
	 {
		 cfg_set_value.cutImgMode = 0;
	 }

	 if(cfg_set_value.vfo_segmentation > 1)
	 {
		 cfg_set_value.vfo_segmentation = 0;
	 }

	 if(cfg_set_value.PrtSc_add_inf > 1)
	 {
		 cfg_set_value.PrtSc_add_inf = 0;
	 }

	 if(cfg_set_value.Headset_set > 1)
	 {
		 cfg_set_value.Headset_set = 0;
	 }

	 extern uint8_t writeImagMode;
	 writeImagMode = cfg_set_value.cutImgMode;

	 if(cfg_set_value.poweroffPicStatus > 7)
	 {
		 cfg_set_value.poweroffPicStatus =1;
	 }

	 if(cfg_set_value.cable_loss < 0 || cfg_set_value.cable_loss > 100)
	 {
		cfg_set_value.cable_loss = 0;
	 }

	 if(cfg_set_value.at_freq <= 0 || cfg_set_value.at_freq > 22000)
	 {
		cfg_set_value.at_freq = 1000;
	 }

	 if(cfg_set_value.autoPeakDelayMax > 8)
	 {
		cfg_set_value.autoPeakDelayMax = 0;
	 }

	 if(cfg_set_value.cal_vco_tune_offset > 1000 || cfg_set_value.cal_vco_tune_offset  < -1000)
	 {
		 cfg_set_value.cal_vco_tune_offset  = 0;
	 }

	 extern void statusBarRefreshUserName(void);
	 statusBarRefreshUserName();
}
static int cfgMatchStr(void)
{
	if(strcmp(DataHead_str,"CFG_LANGUAGE") == 0)
	{
		cfg_set_value.language = atoi(Data_str);
		return 0;
	}

	if(strcmp(DataHead_str,"CFG_TFT_BACKLIGHT") == 0)
	{
		cfg_set_value.tftbck_light = atoi(Data_str);
		return 0;
	}

	if(strcmp(DataHead_str,"CFG_KEY_BACKLIGHT") == 0)
	{
		cfg_set_value.keybck_light = atoi(Data_str);
		return 0;
	}

	if(strcmp(DataHead_str,"CFG_APO_TIMER") == 0)
	{
		cfg_set_value.apo_timer = atoi(Data_str);
		return 0;
	}

	if(strcmp(DataHead_str,"CFG_ALT_SHIFT") == 0)
	{

		cfg_set_value.alt_shift = atof(Data_str);
		return 0;
	}//ALT SHIFT

	if(strcmp(DataHead_str,"CFG_PRESS_SHIFT") == 0)
	{
		cfg_set_value.press_shift = atof(Data_str);
		return 0;
	}//ALT PRESS

	if(strcmp(DataHead_str,"CFG_BEEP") == 0)
	{
		cfg_set_value.beep = atoi(Data_str);
		return 0;
	}//BEEP

	if(strcmp(DataHead_str,"CFG_USER_NAME") == 0)
	{
		snprintf(cfg_set_value.USER_NAME_buf,20,"%s",Data_str);
		return 0;
	}//USER NAME

	if(strcmp(DataHead_str,"CFG_PRESSURE_UNIT") == 0)
	{

		cfg_set_value.pressure_unit = atoi(Data_str);
		return 0;
	}//PRESSURE UNIT

//	if(strcmp(DataHead_str,"CFG_BOOT_TIMES") == 0)
//	{
//		cfg_set_value.boot_times = atoi(Data_str) + 1;
//		return 0;
//	}//BOOT TIMES
//
//	if(strcmp(DataHead_str,"CFG_USED_TIME") == 0)
//	{
//		cfg_set_value.used_time = atoi(Data_str);
//		return 0;
//	}//USED TIME

	if(strcmp(DataHead_str,"CFG_LOCK_MODE") == 0)
	{
		cfg_set_value.lock_mode = atoi(Data_str);
		return 0;
	}//LOCK_MODE

	if(strcmp(DataHead_str,"CFG_CUTIMG_MODE") == 0)
	{
		cfg_set_value.cutImgMode = atoi(Data_str);
		return 0;
	}//CFG_CUTIMG_MODE

	if(strcmp(DataHead_str,"CFG_VFO_SEGMENTATION") == 0)
	{
		cfg_set_value.vfo_segmentation = atoi(Data_str);
		return 0;
	}//CFG_VFO_SEGMENTATION

	if(strcmp(DataHead_str,"CFG_PRTSC_ADD_INF") == 0)
	{
		cfg_set_value.PrtSc_add_inf = atoi(Data_str);
		return 0;
	}//CFG_PRTSC_ADD_INF

	if(strcmp(DataHead_str,"CFG_HEADSET_SET") == 0)
	{
		cfg_set_value.Headset_set = atoi(Data_str);
		return 0;
	}//CFG_HEADSET_SET

	if(strcmp(DataHead_str,"CFG_POWEROFF_PIC_STATUS") == 0)
	{
		cfg_set_value.poweroffPicStatus = atoi(Data_str);
		return 0;
	}//POWEROFF_PIC_STATUS

	if(strcmp(DataHead_str,"CFG_CABLE_LOSS") == 0)
	{
		cfg_set_value.cable_loss = atoi(Data_str);
		return 0;
	}//CFG_CABLE_LOSS

	if(strcmp(DataHead_str,"CFG_AT_FREQ") == 0)
	{
		cfg_set_value.at_freq = atoi(Data_str);
		return 0;
	}//CFG_AT_FREQ

	if(strcmp(DataHead_str,"CFG_AUTOPEAKDELAYMAX") == 0)
	{
		cfg_set_value.autoPeakDelayMax = atoi(Data_str);
		return 0;
	}//CFG_AT_FREQ










	if(strcmp(DataHead_str,"CFG_SYSCAL_VCOTUNE_OFFSET")==0)
	{
		cfg_set_value.cal_vco_tune_offset = atoi(Data_str);
		return 0;
	}//CFG_SYSCAL_VCOTUNE_OFFSET

	if(strcmp(DataHead_str,"CFG_CAL_TXRSP_TIMES") == 0)
	{
		cfg_set_value.cal_txrsp_times =  atoi(Data_str);
		return 0;
	}//CAL_TXRSP_TIMES







	return 0;
}

static int cfgMatchStrTempFile(void)
{
//	if(strcmp(DataHead_str,"SAVE_CURSOR_MARKER") == 0)
//	{
//		if(atoi(Data_str) >= 0 || atoi(Data_str) <= 100)
//			appcfg_leaveStatus.cursor_marker = atoi(Data_str);
//		return 0;
//	}
	return 0;
}

static int cfgMatchStruct(uint8_t style)
{
	int getstatus = 0;
	getstatus = cfgGetHeadStr(cfg_ini,Head_str,DataHead_str,Data_str);
//	printf_str("head =%s;\nheaddata=%s;\ndata_str=%s\n",Head_str,DataHead_str,Data_str);
	if(getstatus != 0)return getstatus;
	if(style == 0)
		cfgMatchStr();
	else if(style == 1)
		cfgMatchStrTempFile();
	return 0;
}

void cfgBootInitLanguage(void)
{
	str_config.en_lan = ENGLISH;
	cfg_set_value.language = 1;

#ifdef USE_SEC_NUM
 	 cfg_set_value.now_time = 0;
#else
	 time_t now_timer =time(NULL);
	 cfg_set_value.now_time = (uint64_t)now_timer;
#endif
}
static void cfg_fclose_fi(void)
{
	fclose(fpRead_cfg_fil);
}
static void cfgBootReadBasicParam(uint8_t style)
{
  if(cfg_fopen_fi(style) != 0)
	{
		return;
	}
	int getstatus = -1;

	do{
		if(fgets(cfg_ini,sizeof(cfg_ini) - 1,fpRead_cfg_fil) == NULL)
		{
			break;
		}
		getstatus = cfgMatchStruct(style);
		if(getstatus != 0)
		{
#ifdef READINIDEBUG
		if(getstatus != -3)
		{
			 printf_str("status = %d;head =%s;headdata=%s;data_str=%s\n",getstatus,Head_str,DataHead_str,Data_str);
		}
		else
		{
			if(strcmp(cfg_ini,"\n") != 0)
			printf_str("read data is NULL or >>:%s\n",cfg_ini);
		}
#endif
		}
	}while(feof(fpRead_cfg_fil) == 0);
	cfg_fclose_fi();
	checkcfgMatchStr();
}
char cfg_ini_path[100];
void cfgBootReadParam(void)
{
	cfgBootInitLanguage();
    snprintf(cfg_ini_path,100,"%s",itf_get_path_for_value());
	cfgBootReadBasicParam(0);

#ifdef use_pc_linux
	remove("./gui/app_cfg_temp_file.ini");//删除原文件
#else
	char cfg_ini_path_temp[SAVE_FILE_PATH_LEN];
	snprintf(cfg_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_cfg_temp_file.ini",cfg_ini_path);
	remove(cfg_ini_path_temp);
#endif
}

//cfgShutdownWriteParam
int cfg_set_save_config(void (*write_fun)( FILE *fp_Write_tp),uint8_t style)
{
	   FILE *fp_Write_tp;
#ifdef use_pc_linux
		fp_Write_tp = fopen("./gui/temp.ini","w");
#else
		char cfg_ini_path_temp[SAVE_FILE_PATH_LEN];
		char cfg_ini_path_temp_t[SAVE_FILE_PATH_LEN];
		snprintf(cfg_ini_path_temp_t,SAVE_FILE_PATH_LEN,"%stemp.ini",cfg_ini_path);
		fp_Write_tp = fopen(cfg_ini_path_temp_t,"w");
#endif
		if(fp_Write_tp == NULL)
		{
#ifdef READINIDEBUG
			printf_str("temp.ini is write error!");
#endif
			return -1;
		}
		write_fun(fp_Write_tp);
		fclose(fp_Write_tp);

#ifdef use_pc_linux
		if(style == 0)
		{
			remove("./gui/app_cfg.ini");//删除原文件
			rename("./gui/temp.ini","./gui/app_cfg.ini");//将临时文件名改为原文件名
		}
		else if(style == 1)
		{
			remove("./gui/app_cfg_temp_file.ini");
			rename("./gui/temp.ini","./gui/app_cfg_temp_file.ini");
		}
#else
		if(style == 0)
		{
			snprintf(cfg_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_cfg.ini",cfg_ini_path);
		}
		else if(style == 1)
		{
			snprintf(cfg_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_cfg_temp_file.ini",cfg_ini_path);
		}
	//snprintf(cfg_ini_path_temp_t,SAVE_FILE_PATH_LEN,"%stemp.ini",cfg_ini_path);
	remove(cfg_ini_path_temp);
	rename(cfg_ini_path_temp_t,cfg_ini_path_temp);
#endif
	return 0;
}
