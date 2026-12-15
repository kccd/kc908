#include "app_recv.h"
#include "app_recv_basic.h"
#include "app_receiver.h"

static lv_obj_t * ctcss_freq_obj[4];

static float ctcss_freq[4];
static int16_t DCS[8];
static lv_style_t ctcss_cnt_style;

void display_for_ctcss_init(lv_obj_t * farther_obj)
{
	lv_style_copy(&ctcss_cnt_style,&lv_style_plain);
	ctcss_cnt_style.text.font = LV_FONT_DEFAULT;
	ctcss_cnt_style.text.color = LV_COLOR_SILVER;

	for(int i = 0;i < 4;i++)
	{
		ctcss_freq_obj[i] = lv_label_create(farther_obj,NULL);
		lv_obj_set_style(ctcss_freq_obj[i],&ctcss_cnt_style);
		lv_obj_set_hidden(ctcss_freq_obj[i], true);
	}
}
void display_for_ctcss_refresh(lv_obj_t * farther_obj,uint8_t dis_style,uint8_t dis_onoff)
{
	for(int i = 0;i < 4;i++)
	{
		lv_obj_set_hidden(ctcss_freq_obj[i], true);
	}

	if(dis_onoff == 0)
	{
		return;
	}

	int j = 0;
	itf_recv_get_ctcss_freq_list(ctcss_freq);

	for(int i = 0;i < 4;i++)
	{
		if(ctcss_freq[i] == 0.0)
		{
			break;
		}
		j++;
	}

	int j_temp = j;
	char buf[20];

	for(int i = 0;i < 4;i++)
	{
		if(j_temp == i)break;
		j--;
		lv_obj_set_hidden(ctcss_freq_obj[i], false);
		snprintf(buf,20,"%.1fHz",ctcss_freq[i]);
		lv_label_set_text(ctcss_freq_obj[i],buf);
		lv_obj_align(ctcss_freq_obj[i],farther_obj,LV_ALIGN_IN_BOTTOM_RIGHT,0,-j*23);

	}

}


static lv_style_t ctdt_chart_style;
static lv_obj_t * ctdt_TopBck_obj[14];
static lv_obj_t * ctdt_TopNum_obj[14];
void CTDT_display_OnOff(bool onoff)
{

	for(int i = 0;i < 14;i++)
	{
		if(onoff == true)
		{
			lv_obj_set_hidden(ctdt_TopBck_obj[i], false);
		}
		else
		{
			lv_obj_set_hidden(ctdt_TopBck_obj[i], true);
		}
	}
}
extern uint8_t apprecv_getVFOchanEnterMode(void);
bool CTDT_display_isRefresh(void)
{

	bool onoff = false;

	if(apprecvSaveValue[apprecv_base_chan].ctcss_display == 1 &&
	apprecvSaveValue[apprecv_base_chan].cdcss_display == 1)
	{
		if(appRecv_win_mode_now_dis != 0 || apprecv_getVFOchanEnterMode() != 0)
		{
			onoff = false;
		}
		else
		{
			onoff = true;
		}


		for(int i = 0;i < 14;i++)
		{
			if(onoff == true)
			{
				lv_obj_set_hidden(ctdt_TopBck_obj[i], false);
			}
			else
			{
				lv_obj_set_hidden(ctdt_TopBck_obj[i], true);
			}
		}
	}
	return onoff;
}
void display_for_ctdt_init(lv_obj_t * farther_obj,bool display)
{
	lv_style_copy(&ctdt_chart_style, &lv_style_plain);	//lv_style_plain
	ctdt_chart_style.text.font = &kcfont24_genp;	//lv_font10 lv_font16 arial_18 LV_FONT_DEFAULT arial_18
	ctdt_chart_style.text.letter_space = 2;
	ctdt_chart_style.text.line_space = 1;
	ctdt_chart_style.line.width = 1;
	ctdt_chart_style.text.color = LV_COLOR_WHITE;
	ctdt_chart_style.text.opa = LV_OPA_COVER;
	ctdt_chart_style.body.empty = false;
	ctdt_chart_style.body.main_color = LV_COLOR_SILVER;
	ctdt_chart_style.body.grad_color = LV_COLOR_SILVER;
	ctdt_chart_style.body.border.color = LV_COLOR_CYAN;
	ctdt_chart_style.body.opa = LV_OPA_20;
	ctdt_chart_style.body.border.opa = LV_OPA_80;
	ctdt_chart_style.body.border.width = 0;
	ctdt_chart_style.body.padding.hor = 2;
	ctdt_chart_style.body.padding.ver = 1;
	ctdt_chart_style.body.radius = 1;

	for(int i = 0;i < 14;i++)
	{
		ctdt_TopBck_obj[i] = lv_obj_create(farther_obj,NULL);
		lv_obj_set_style(ctdt_TopBck_obj[i], &ctdt_chart_style);
		lv_obj_set_size(ctdt_TopBck_obj[i],56,30);

		ctdt_TopNum_obj[i] = lv_label_create(ctdt_TopBck_obj[i],NULL);
		lv_obj_set_style(ctdt_TopNum_obj[i], &ctdt_chart_style);
	}

	lv_obj_set_pos(ctdt_TopBck_obj[0],50,340-50);
	lv_label_set_text(ctdt_TopNum_obj[0],"CTS");
	for(int i = 0;i < 4;i++)
	{
		lv_obj_align(ctdt_TopBck_obj[i+1] ,ctdt_TopBck_obj[i],LV_ALIGN_OUT_RIGHT_MID,0,0);
		lv_label_set_text(ctdt_TopNum_obj[i+1],"---");
		lv_obj_set_size(ctdt_TopBck_obj[i+1],56*2,30);
	}
	lv_obj_set_pos(ctdt_TopBck_obj[5],50,370-50);
	lv_label_set_text(ctdt_TopNum_obj[5],"DCS");
	for(int i = 5;i < 13;i++)
	{
		lv_obj_align(ctdt_TopBck_obj[i+1] ,ctdt_TopBck_obj[i],LV_ALIGN_OUT_RIGHT_MID,0,0);
		lv_label_set_text(ctdt_TopNum_obj[i+1],"---");
	}

	for(int i = 0;i< 14;i++)
	{
//		lv_label_set_text(ctdt_TopNum_obj[i],"---");
		lv_obj_align(ctdt_TopNum_obj[i] ,ctdt_TopBck_obj[i],LV_ALIGN_CENTER,0,0);
	}
	CTDT_display_OnOff(display);
}

void display_for_ctdt_exit(void)
{
	for(int i = 0;i < 14;i++)
	{
		lv_obj_del(ctdt_TopBck_obj[i]);
		ctdt_TopBck_obj[i] = NULL;
	}
}



void display_for_CTDT_refresh(uint8_t dis_style,uint8_t dis_onoff)
{

	if(dis_onoff == 0)
	{
		return;
	}

	if(CTDT_display_isRefresh() == false)
	{
		return;
	}

	for(int i = 0;i < 4;i++)
	{
		lv_label_set_text(ctdt_TopNum_obj[i+1],"---");
	}
	for(int i = 5;i < 13;i++)
	{
		lv_label_set_text(ctdt_TopNum_obj[i+1],"---");
	}



	itf_recv_get_ctcss_freq_list(ctcss_freq);
	itf_recv_get_cdcss_freq_list(DCS);

	int j = 1;
	char buf[20];
	for(int i = 1;i < 5;i++)
	{
		if(ctcss_freq[i-1] == 0.0)
		{
			break;
		}
		j++;
	}

	for(int i = 1;i < 5;i++)
	{
		if(j == i)break;
//		lv_obj_set_hidden(ctdt_TopBck_obj[i], false);
		snprintf(buf,20,"%.1fHz",ctcss_freq[i-1]);
		lv_label_set_text(ctdt_TopNum_obj[i],buf);
		lv_obj_align(ctdt_TopNum_obj[i] ,ctdt_TopBck_obj[i],LV_ALIGN_CENTER,0,0);
	}
	j = 6;
	for(int i = 6;i < 14;i++)
	{
		if(DCS[i-6] == 0)
		{
			break;
		}
		j++;
	}
	for(int i = 6;i < 14;i++)
	{
		if(j == i)break;
//		lv_obj_set_hidden(ctdt_TopBck_obj[i], false);
		snprintf(buf,20,"%d",DCS[i-6]);
		lv_label_set_text(ctdt_TopNum_obj[i],buf);
		lv_obj_align(ctdt_TopNum_obj[i] ,ctdt_TopBck_obj[i],LV_ALIGN_CENTER,0,0);
	}

	if(dis_style > 3)
	{
		lv_obj_set_pos(ctdt_TopBck_obj[0],50,340-50);
		for(int i = 0;i < 4;i++)
		{
			lv_obj_align(ctdt_TopBck_obj[i+1] ,ctdt_TopBck_obj[i],LV_ALIGN_OUT_RIGHT_MID,0,0);
		}
		lv_obj_set_pos(ctdt_TopBck_obj[5],50,370-50);
		for(int i = 5;i < 13;i++)
		{
			lv_obj_align(ctdt_TopBck_obj[i+1] ,ctdt_TopBck_obj[i],LV_ALIGN_OUT_RIGHT_MID,0,0);
		}
	}
	else
	{
		lv_obj_set_pos(ctdt_TopBck_obj[0],150,340-50);
		for(int i = 0;i < 4;i++)
		{
			lv_obj_align(ctdt_TopBck_obj[i+1] ,ctdt_TopBck_obj[i],LV_ALIGN_OUT_RIGHT_MID,0,0);
		}
		lv_obj_set_pos(ctdt_TopBck_obj[5],150,370-50);
		for(int i = 5;i < 13;i++)
		{
			lv_obj_align(ctdt_TopBck_obj[i+1] ,ctdt_TopBck_obj[i],LV_ALIGN_OUT_RIGHT_MID,0,0);
		}
	}

}


