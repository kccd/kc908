
/***************************
 * Screenshot
 *****************************/

#include "app_config.h"
#include "../common/statusBar.h"
#include "app_cfg_common.h"
#include <time.h>
#include "../app_interface/app_interface_config.h"

extern uint8_t sd_card_status;

static warnStr warn_find_SD =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};

static void cfg_out_put(char * txt,int time,int beep_type)
{
	strfunc_statusBar.warn_on(&warn_find_SD, txt);
	itf_beep_sound(beep_type);
}
int find_sd_card(void)
{
	if(sd_card_status == 0)
	{
		cfg_out_put(config_cp_lan_sd_Card_notFind[str_config.en_lan][APP_CONFIG_NAME],40,1);
		return 1;
	}
	return 0;
}

typedef struct{
lv_style_t win_top_style;
lv_style_t win_cnt_style;

lv_style_t CutScr_style;

lv_obj_t * win_topBck_obj;
lv_obj_t * win_topLab_obj;

lv_obj_t * win_cntBck_obj;
lv_obj_t * win_cntLab_obj;

lv_obj_t * CutScr_window_obj;
lv_obj_t * CutScr_window_txt_obj;
}Screenshot_t;
static Screenshot_t  *CutScr = NULL;

void CutScr_exit(void)
{
	if(CutScr != NULL)
	{
		lv_obj_del(CutScr->win_topBck_obj);
		lv_obj_del(CutScr->win_cntBck_obj);
		free(CutScr);
		CutScr = NULL;
	}
}
///*
extern UI_STATUS CUR_UI_STATUS;
char * CutScr_CulName(void)
{
	static char buf[100];
	time_t t_t = time(NULL);
	struct tm *str_tm = localtime(&t_t);
	int tim_year=str_tm->tm_year+1900;
	int tim_mon=str_tm->tm_mon+1;

	int tim_mday=str_tm->tm_mday;
	int tim_hour=str_tm->tm_hour;

	int tim_min=str_tm->tm_min;
	int tim_sec=str_tm->tm_sec;

	switch(CUR_UI_STATUS)
	{
		case CONFIG:
		{
			snprintf(buf,100,"%s%04d%02d%02d_%02d%02d%02d","CFG",
						tim_year,tim_mon,tim_mday,
						tim_hour,tim_min,tim_sec);
			break;
		}
		case SPECTRUM:
		{
			snprintf(buf,100,"%s%04d%02d%02d_%02d%02d%02d","SPEC",
									tim_year,tim_mon,tim_mday,
									tim_hour,tim_min,tim_sec);
			break;
		}
		case RECEIVER:
		{
			snprintf(buf,100,"%s%04d%02d%02d_%02d%02d%02d","RECV",
									tim_year,tim_mon,tim_mday,
									tim_hour,tim_min,tim_sec);
			break;
		}
		case SOURCE:
		{
			snprintf(buf,100,"%s%04d%02d%02d_%02d%02d%02d","SRC",
									tim_year,tim_mon,tim_mday,
									tim_hour,tim_min,tim_sec);
			break;
		}
		case INTERFEROMETER:
		{
			snprintf(buf,100,"%s%04d%02d%02d_%02d%02d%02d","CRLT",
									tim_year,tim_mon,tim_mday,
									tim_hour,tim_min,tim_sec);
			break;
		}
		default:
		{
			snprintf(buf,100,"%s%04d%02d%02d_%02d%02d%02d","OTHER",
												tim_year,tim_mon,tim_mday,
												tim_hour,tim_min,tim_sec);
			break;
		}
	}
	return buf;
}

char * CutScr_CulFileName(void)
{
	static char buf[20];

	switch(CUR_UI_STATUS)
	{
		case CONFIG:
		{
			snprintf(buf,100,"%s","CONFIG");
			break;
		}
		case SPECTRUM:
		{
			snprintf(buf,100,"%s","SPECTRUM");
			break;
		}
		case RECEIVER:
		{
			snprintf(buf,100,"%s","RECEIVER");
			break;
		}
		case SOURCE:
		{
			snprintf(buf,100,"%s","SOURCE");
			break;
		}
		case INTERFEROMETER:
		{
			snprintf(buf,100,"%s","CORRELATOR");
			break;
		}
		default:
		{
			snprintf(buf,100,"%s","OTHER");
			break;
		}
	}
	return buf;
}

// */
void CutScrKC908(lv_obj_t *father_obj,char * file_name)
{
	if(CutScr == NULL)
	{
		CutScr = (Screenshot_t*)malloc(sizeof(Screenshot_t));
		memset(CutScr, 0, sizeof(Screenshot_t));
	}
	lv_style_copy(&CutScr->win_top_style, &lv_style_pretty);
	CutScr->win_top_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	CutScr->win_top_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	CutScr->win_top_style.text.letter_space = 2;
	CutScr->win_top_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	CutScr->win_top_style.body.border.width = 0;
	CutScr->win_top_style.body.padding.hor = 0;
	CutScr->win_top_style.body.padding.ver = 0;
	CutScr->win_top_style.body.radius = 0;

	lv_style_copy(&CutScr->win_cnt_style, &CutScr->win_top_style);
	CutScr->win_cnt_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);

	CutScr->win_topBck_obj = lv_obj_create(father_obj,NULL);
	lv_obj_set_style(CutScr->win_topBck_obj, &CutScr->win_top_style);
	lv_obj_set_size(CutScr->win_topBck_obj, 800, 30);

	lv_obj_set_pos(CutScr->win_topBck_obj,0,290);

	CutScr->win_topLab_obj = lv_label_create(CutScr->win_topBck_obj,NULL);
	lv_obj_set_style(CutScr->win_topLab_obj, &CutScr->win_top_style);
	lv_obj_set_pos(CutScr->win_topLab_obj,10,3);

	lv_label_set_text(CutScr->win_topLab_obj,config_cp_lan_screenShot[str_config.en_lan][APP_CONFIG_NAME]);

	CutScr->win_cntBck_obj = lv_obj_create(father_obj,NULL);
	lv_obj_set_style(CutScr->win_cntBck_obj, &lv_style_plain);
	lv_obj_set_size(CutScr->win_cntBck_obj, 800, 420 - 260 -30);

	lv_obj_set_pos(CutScr->win_cntBck_obj,0,320);

	CutScr->win_cntLab_obj = lv_label_create(CutScr->win_cntBck_obj,NULL);
	lv_obj_set_style(CutScr->win_cntLab_obj, &CutScr->win_cnt_style);

	char buf[200];
	snprintf(buf,200,"%s:%s.png",config_cp_lan_screenShot_msg[str_config.en_lan][APP_CONFIG_NAME],file_name);
	lv_label_set_text(CutScr->win_cntLab_obj,buf);

	lv_obj_set_pos(CutScr->win_cntLab_obj,10,10);
}

void CutScrRefresh_CntTxt(char * file_name)
{
	char buf[200];
	snprintf(buf,200,"%s:%s.png",config_cp_lan_screenShot_msg[str_config.en_lan][APP_CONFIG_NAME],file_name);
	lv_label_set_text(CutScr->win_cntLab_obj,buf);

	lv_obj_set_pos(CutScr->win_cntLab_obj,10,10);
}
