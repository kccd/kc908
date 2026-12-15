

#include <stdlib.h>
#include <math.h>
#include "../common/common.h"
#include "app_spec.h"
#include "spec_menuBar.h"
#include "spec_display.h"
#include "dotted_line.h"
#include "spec_peak_record.h"
#include "spec_ini.h"
#include <sys/time.h>
#include "spec_constant_string.h"

//RGB MODE:HSL2RGB--H是色相0~280(0~360度）,S是饱和度1（0到1）,L是亮度0.5（0到1）
uint32_t occu_rainbow[200] = {
		0x00a900ff,0x00a300ff,0x009e00ff,0x009800ff,0x009200ff,0x008c00ff,0x008600ff,0x008000ff,0x007a00ff,0x007400ff,
		0x006e00ff,0x006800ff,0x006200ff,0x005c00ff,0x005600ff,0x005000ff,0x004a00ff,0x004400ff,0x003e00ff,0x003800ff,
		0x003200ff,0x002c00ff,0x002600ff,0x002000ff,0x001a00ff,0x001400ff,0x000e00ff,0x000800ff,0x000200ff,0x000003ff,
		0x000009ff,0x00000fff,0x000015ff,0x00001bff,0x000021ff,0x000027ff,0x00002dff,0x000033ff,0x000039ff,0x00003fff,
		0x000045ff,0x00004bff,0x000051ff,0x000057ff,0x00005dff,0x000063ff,0x000069ff,0x00006fff,0x000075ff,0x00007bff,
		0x000081ff,0x000086ff,0x00008cff,0x000092ff,0x000098ff,0x00009eff,0x0000a4ff,0x0000aaff,0x0000b0ff,0x0000b6ff,
		0x0000bcff,0x0000c2ff,0x0000c8ff,0x0000ceff,0x0000d4ff,0x0000daff,0x0000e0ff,0x0000e6ff,0x0000ecff,0x0000f2ff,
		0x0000f8ff,0x0000feff,0x0000fff9,0x0000fff3,0x0000ffed,0x0000ffe7,0x0000ffe1,0x0000ffdb,0x0000ffd5,0x0000ffcf,
		0x0000ffc9,0x0000ffc3,0x0000ffbd,0x0000ffb7,0x0000ffb1,0x0000ffab,0x0000ffa5,0x0000ff9f,0x0000ff99,0x0000ff93,
		0x0000ff8d,0x0000ff87,0x0000ff81,0x0000ff7b,0x0000ff75,0x0000ff6f,0x0000ff69,0x0000ff63,0x0000ff5d,0x0000ff57,
		0x0000ff51,0x0000ff4c,0x0000ff46,0x0000ff40,0x0000ff3a,0x0000ff34,0x0000ff2e,0x0000ff28,0x0000ff22,0x0000ff1c,
		0x0000ff16,0x0000ff10,0x0000ff0a,0x0000ff04,0x0001ff00,0x0007ff00,0x000dff00,0x0013ff00,0x0019ff00,0x001fff00,
		0x0025ff00,0x002bff00,0x0031ff00,0x0037ff00,0x003dff00,0x0043ff00,0x0049ff00,0x004fff00,0x0055ff00,0x005bff00,
		0x0061ff00,0x0067ff00,0x006dff00,0x0073ff00,0x0079ff00,0x007fff00,0x0085ff00,0x008bff00,0x0091ff00,0x0097ff00,
		0x009dff00,0x00a3ff00,0x00a9ff00,0x00afff00,0x00b5ff00,0x00bbff00,0x00c1ff00,0x00c7ff00,0x00cdff00,0x00d3ff00,
		0x00d8ff00,0x00deff00,0x00e4ff00,0x00eaff00,0x00f0ff00,0x00f6ff00,0x00fcff00,0x00fffb00,0x00fff500,0x00ffef00,
		0x00ffe900,0x00ffe300,0x00ffdd00,0x00ffd700,0x00ffd100,0x00ffcb00,0x00ffc500,0x00ffbf00,0x00ffb900,0x00ffb300,
		0x00ffad00,0x00ffa700,0x00ffa100,0x00ff9b00,0x00ff9500,0x00ff8f00,0x00ff8900,0x00ff8300,0x00ff7d00,0x00ff7700,
		0x00ff7100,0x00ff6b00,0x00ff6500,0x00ff5f00,0x00ff5900,0x00ff5300,0x00ff4d00,0x00ff4700,0x00ff4100,0x00ff3b00,
		0x00ff3500,0x00ff2f00,0x00ff2900,0x00ff2300,0x00ff1d00,0x00ff1700,0x00ff1100,0x00ff0b00,0x00ff0500,0x00ff0000
};

peak_record20Str peak_record_read;		//read peak list
uint8_t peak_list_row_index = 0;
uint8_t peak_filename_row_index = 0;
lv_obj_t * peak_record_table = NULL;
lv_obj_t * peak_filename_table = NULL;
bool spec_peakrecord_hidden = true;
bool peakfilename_hidden = true;
bool backup_b_spec_peak_record_enable = false;
bool backup_peakrecord_hidden = true;
bool b_peak_list_read_display = false;

peak_occur_prob_list * occur_prob_array_list_head = NULL;
peak_occur_prob_list * occur_prob_list_poll = NULL;
uint32_t peak_occur_prob_list_cnt = 0;
//int64_t peak_freq_per_frame[400];
str_peak_occur_per_frame peak_occur_per_frame;
uint16_t pl_index_per_frame;

int8_t peak_start_jump_flag = 0;
uint8_t peak_threshold_modify_flag = 0;
bool spec_peak_freqround_onoff_enable = false;

//lv_obj_t * occufilter_slider = NULL;
str_peak_occur_rainbow peak_occur_rainbow;

static void spec_display_peakthreshold(bool enable);
static void peak_get_occur_off_time_stamp(void);
static void peak_get_occur_off_time_accum(void);
static void occufilter_rainbow_color_refresh(void);

void peak_record_table_create(void)
{
    /*Create a normal background style*/
    static lv_style_t style_cell1;
    lv_style_copy(&style_cell1, &lv_style_plain);
    style_cell1.body.border.width = 1;
    style_cell1.body.border.color = LV_COLOR_BLACK;
    style_cell1.body.opa = LV_OPA_40;
    style_cell1.body.padding.ver = 1;
    style_cell1.body.radius = 3;
    style_cell1.text.color = LV_COLOR_BLACK;
    /*Crealte a title style(the first row)*/
    static lv_style_t style_cell2;
    lv_style_copy(&style_cell2, &lv_style_plain);
    style_cell2.body.border.width = 1;
    style_cell2.body.border.color = LV_COLOR_BLACK;
    style_cell2.body.main_color = LV_COLOR_SILVER;
    style_cell2.body.grad_color = LV_COLOR_SILVER;
    style_cell2.body.opa = LV_OPA_40;
    style_cell2.body.padding.ver = 1;
    style_cell2.body.radius = 3;
    style_cell2.text.color = LV_COLOR_WHITE;
    static lv_style_t style_select;
	lv_style_copy(&style_select, &lv_style_plain);
	style_select.body.border.width = 1;
	style_select.body.border.color = LV_COLOR_BLACK;
	style_select.body.main_color = LV_COLOR_BLUE;
	style_select.body.grad_color = LV_COLOR_BLUE;
	style_select.body.opa = LV_OPA_40;
	style_select.body.padding.ver = 1;
	style_select.body.radius = 3;
	style_select.text.color = LV_COLOR_WHITE;

    if(peak_record_table == NULL)
    {
    	peak_record_table = lv_table_create(spec_chart, NULL);
//    	peakrecord_hidden = true;
    }
    lv_table_set_style(peak_record_table, LV_TABLE_STYLE_CELL1, &style_cell1);
    lv_table_set_style(peak_record_table, LV_TABLE_STYLE_CELL2, &style_cell2);
    lv_table_set_style(peak_record_table, LV_TABLE_STYLE_CELL3, &style_select);
    lv_table_set_style(peak_record_table, LV_TABLE_STYLE_BG, &lv_style_transp_tight);
    lv_table_set_col_cnt(peak_record_table, 4);
    lv_table_set_row_cnt(peak_record_table, 11);

    /*Make the cells of the first row center aligned */
    uint8_t i;
    for(i=0; i<11; i++)
    {
		lv_table_set_cell_align(peak_record_table, i, 0, LV_LABEL_ALIGN_CENTER);
		lv_table_set_cell_align(peak_record_table, i, 1, LV_LABEL_ALIGN_CENTER);
		lv_table_set_cell_align(peak_record_table, i, 2, LV_LABEL_ALIGN_CENTER);
		lv_table_set_cell_align(peak_record_table, i, 3, LV_LABEL_ALIGN_CENTER);
    }
    lv_table_set_col_width(peak_record_table, 0, 50);
    lv_table_set_col_width(peak_record_table, 1, 200);
    lv_table_set_col_width(peak_record_table, 2, 130);
    lv_table_set_col_width(peak_record_table, 3, 85);
    lv_obj_align(peak_record_table, NULL, LV_ALIGN_CENTER, 5, 0);

    /*Make the cells of the first row TYPE = 2 (use `style_cell2`) */
    lv_table_set_cell_type(peak_record_table, 0, 0, 2);
    lv_table_set_cell_type(peak_record_table, 0, 1, 2);
    lv_table_set_cell_type(peak_record_table, 0, 2, 2);
    lv_table_set_cell_type(peak_record_table, 0, 3, 2);

    /*Fill the first column*/
    lv_table_set_cell_value(peak_record_table, 0, 0, "No.");
    lv_table_set_cell_value(peak_record_table, 1, 0, "1");
    lv_table_set_cell_value(peak_record_table, 2, 0, "2");
    lv_table_set_cell_value(peak_record_table, 3, 0, "3");
    lv_table_set_cell_value(peak_record_table, 4, 0, "4");
    lv_table_set_cell_value(peak_record_table, 5, 0, "5");
    lv_table_set_cell_value(peak_record_table, 6, 0, "6");
    lv_table_set_cell_value(peak_record_table, 7, 0, "7");
    lv_table_set_cell_value(peak_record_table, 8, 0, "8");
    lv_table_set_cell_value(peak_record_table, 9, 0, "9");
    lv_table_set_cell_value(peak_record_table, 10, 0, "10");

    /*Fill the second column*/
    lv_table_set_cell_value(peak_record_table, 0, 1, "Frequency");
//    lv_table_set_cell_value(peak_record_table, 1, 1, "0.00 kHz");
//    lv_table_set_cell_value(peak_record_table, 2, 1, "0.00 kHz");
    /*Fill the third column*/
    lv_table_set_cell_value(peak_record_table, 0, 2, "AMP(dBm)");
//    lv_table_set_cell_value(peak_record_table, 1, 2, "-174");
//    lv_table_set_cell_value(peak_record_table, 2, 2, "-174");
    lv_table_set_cell_value(peak_record_table, 0, 3, "PoO(%)");
//    lv_table_set_cell_value(peak_record_table, 1, 2, "100");
//    lv_table_set_cell_value(peak_record_table, 2, 2, "100");

    if(b_spec_peak_record_enable == true)
	{
		str_peakrecord_onoff_Menu.background_color_index = 4;

	}
	else
	{
		str_peakrecord_onoff_Menu.background_color_index = 0;
	}
    lv_obj_set_hidden(peak_record_table,spec_peakrecord_hidden);
	if(spec_peakrecord_hidden == true)
	{
		str_peakrecord_hidden_Menu.background_color_index = 4;
		spec_display_peakthreshold(false);
	}
	else
	{
		str_peakrecord_hidden_Menu.background_color_index = 0;
		spec_display_peakthreshold(true);
	}

	if(non_firstboot_flag == 0)
		peak_record_clear();
    peak_filename_table_create();
}
void peak_filename_table_create(void)
{
    /*Create a normal background style*/
    static lv_style_t style_cell1;
    lv_style_copy(&style_cell1, &lv_style_plain);
    style_cell1.body.border.width = 1;
    style_cell1.body.border.color = LV_COLOR_BLACK;
    style_cell1.body.opa = LV_OPA_100;
    style_cell1.body.padding.ver = 1;
    style_cell1.body.radius = 3;
    style_cell1.text.color = LV_COLOR_BLACK;
    /*Crealte a title style(the first row)*/
    static lv_style_t style_cell2;
    lv_style_copy(&style_cell2, &lv_style_plain);
    style_cell2.body.border.width = 1;
    style_cell2.body.border.color = LV_COLOR_BLACK;
    style_cell2.body.main_color = LV_COLOR_SILVER;
    style_cell2.body.grad_color = LV_COLOR_SILVER;
    style_cell2.body.opa = LV_OPA_100;
    style_cell2.body.padding.ver = 1;
    style_cell2.body.radius = 3;
    style_cell2.text.color = LV_COLOR_BLACK;
    static lv_style_t style_select;
	lv_style_copy(&style_select, &lv_style_plain);
	style_select.body.border.width = 1;
	style_select.body.border.color = LV_COLOR_BLACK;
	style_select.body.main_color = LV_COLOR_BLUE;
	style_select.body.grad_color = LV_COLOR_BLUE;
	style_select.body.opa = LV_OPA_100;
	style_select.body.padding.ver = 1;
	style_select.body.radius = 3;
	style_select.text.color = LV_COLOR_WHITE;

    if(peak_filename_table == NULL)
    {
    	peak_filename_table = lv_table_create(spec_chart, NULL);
    	peakfilename_hidden = true;
    }
    lv_table_set_style(peak_filename_table, LV_TABLE_STYLE_CELL1, &style_cell1);
    lv_table_set_style(peak_filename_table, LV_TABLE_STYLE_CELL2, &style_cell2);
    lv_table_set_style(peak_filename_table, LV_TABLE_STYLE_CELL3, &style_select);
    lv_table_set_style(peak_filename_table, LV_TABLE_STYLE_BG, &lv_style_transp_tight);
    lv_table_set_col_cnt(peak_filename_table, 2);
    lv_table_set_row_cnt(peak_filename_table, 11);

    /*Make the cells of the first row center aligned */
    uint8_t i;
    for(i=0; i<11; i++)
    {
		lv_table_set_cell_align(peak_filename_table, i, 0, LV_LABEL_ALIGN_CENTER);
		lv_table_set_cell_align(peak_filename_table, i, 1, LV_LABEL_ALIGN_LEFT);
    }
    lv_table_set_col_width(peak_filename_table, 0, 50);
    lv_table_set_col_width(peak_filename_table, 1, 430);
    lv_obj_align(peak_filename_table, NULL, LV_ALIGN_CENTER, 0, 0);

    /*Make the cells of the first row TYPE = 2 (use `style_cell2`) */
    lv_table_set_cell_type(peak_filename_table, 0, 0, 2);
    lv_table_set_cell_type(peak_filename_table, 0, 1, 2);

    /*Fill the first column*/
    lv_table_set_cell_value(peak_filename_table, 0, 0, "No.");
    lv_table_set_cell_value(peak_filename_table, 1, 0, "1");
    lv_table_set_cell_value(peak_filename_table, 2, 0, "2");
    lv_table_set_cell_value(peak_filename_table, 3, 0, "3");
    lv_table_set_cell_value(peak_filename_table, 4, 0, "4");
    lv_table_set_cell_value(peak_filename_table, 5, 0, "5");
    lv_table_set_cell_value(peak_filename_table, 6, 0, "6");
    lv_table_set_cell_value(peak_filename_table, 7, 0, "7");
    lv_table_set_cell_value(peak_filename_table, 8, 0, "8");
    lv_table_set_cell_value(peak_filename_table, 9, 0, "9");
    lv_table_set_cell_value(peak_filename_table, 10, 0, "10");

    /*Fill the second column*/
    lv_table_set_cell_value(peak_filename_table, 0, 1, "File Name");
//    lv_table_set_cell_value(peak_filename_table, 1, 1, "---");
//    lv_table_set_cell_value(peak_filename_table, 2, 1, "---");

    lv_obj_set_hidden(peak_filename_table,peakfilename_hidden);
}

void peak_record_table_delete(void)
{
	if(peak_record_table != NULL)
	{
		lv_obj_del(peak_record_table);
		peak_record_table = NULL;
		str_peakrecord_onoff_Menu.background_color_index = 0;
		str_peakrecord_hidden_Menu.background_color_index = 0;
		spec_peakrecord_hidden = false;
	}
}
void peak_filename_table_delete(void)
{
	if(peak_filename_table != NULL)
	{
		lv_obj_del(peak_filename_table);
		peak_filename_table = NULL;
		spec_peakrecord_hidden = true;
	}

}

static void spec_auto_unit_int64tostring(int64_t i_freq, char *a, uint8_t *r_unit_flag)
{
	double f_temp;

	if(i_freq >= 1000000000)
	{
		f_temp = (double)i_freq/1000000000;
		if(i_freq%1000000000 == 0)
			sprintf(a,"%12.9f",f_temp);
		else if(i_freq%100000000 == 0)
			sprintf(a,"%12.9f",f_temp);
		else if(i_freq%10000000 == 0)
			sprintf(a,"%12.9f",f_temp);
		else if(i_freq%1000000 == 0)
			sprintf(a,"%12.9f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(a,"%12.9f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(a,"%12.9f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(a,"%12.9f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%12.9f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%12.9f",f_temp);
		else
			sprintf(a,"%12.9f",f_temp);
		*r_unit_flag = 3;	//ghz
	}
	else if(i_freq >= 1000000)
	{
		f_temp = (double)i_freq/1000000;
		if(i_freq%1000000 == 0)
			sprintf(a,"%12.6f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(a,"%12.6f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(a,"%12.6f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(a,"%12.6f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%12.6f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%12.6f",f_temp);
		else
			sprintf(a,"%12.6f",f_temp);
		*r_unit_flag = 2;	//mhz
	}
	else
	{
		f_temp = (double)i_freq/1000;

		if(i_freq%1000 == 0)
			sprintf(a,"%12.3f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%12.3f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%12.3f",f_temp);
		else
			sprintf(a,"%12.3f",f_temp);
		*r_unit_flag = 1;	//khz
	}

}
void peak_record_table_reflesh(void)
{
	//peak_record
	uint8_t i;
	uint8_t unit_flag;
	char str_freq[18];
	char str_amp[20];
	char str_occur[5];

	if(peak_record_table != NULL)
	{
		for(i=0; i<10; i++)
		{
			if(peak_record.freq[i] == 0 && peak_record.amp[i] == SPEC_PEAKLIST_AMP_INF)
			{
				lv_table_set_cell_value(peak_record_table, i+1, 1, "---");
				lv_table_set_cell_value(peak_record_table, i+1, 2, "---");
				lv_table_set_cell_value(peak_record_table, i+1, 3, "---");
			}
			else
			{
				spec_auto_unit_int64tostring(peak_record.freq[i],str_freq, &unit_flag);
				switch(unit_flag)
				{
					case 1:	strcat(str_freq,"kHz"); break;
					case 2:	strcat(str_freq,"MHz");	break;
					case 3:	strcat(str_freq,"GHz");	break;
					default:strcat(str_freq,"MHz");	break;
				}
				lv_table_set_cell_value(peak_record_table, i+1, 1, str_freq);

				if(peak_record.amp[i] > 200.0)
					peak_record.amp[i] = 200.0;
				snprintf(str_amp,20,"%.2f",peak_record.amp[i]);

				lv_table_set_cell_value(peak_record_table, i+1, 2, str_amp);
				
				if(peak_record.occur_prob[i] < 0.01){//1
					snprintf(str_occur,10,"<0.01");//0.01
				}else if(peak_record.occur_prob[i] == 100.0){
					snprintf(str_occur,10,"100");
				}else{
				   snprintf(str_occur,10,"%.2f",peak_record.occur_prob[i]);
				}
				lv_table_set_cell_value(peak_record_table, i+1, 3, str_occur);
			}
		}
	}
}

static peak_occur_prob_list *  del_occur_prob_array_list(peak_occur_prob_list * pHead);
void peak_record_clear(void)
{
	uint8_t i;

	//clear table display to "---"
	if(peak_record_table != NULL)
	{
		for(i=0; i<10; i++)
		{
			lv_table_set_cell_value(peak_record_table, i+1, 1, "---");
			lv_table_set_cell_value(peak_record_table, i+1, 2, "---");
			lv_table_set_cell_value(peak_record_table, i+1, 3, "---");
			peak_record.amp[i] = SPEC_PEAKLIST_AMP_INF;
			peak_record.freq[i] = 0;
		}
	}

	if(b_peak_list_read_display == true)	//clear readlist display and recovery peaktable on or off status
	{
		b_peak_list_read_display = false;
		for(i=0; i<SPEC_PEAKLIST_NUM; i++)
		{
			peak_record_read.amp[i] = SPEC_PEAKLIST_AMP_INF;
			peak_record_read.freq[i] = 0;
		}
	}
	else
	{
		for(i=0; i<SPEC_PEAKLIST_NUM200; i++)
		{
			peak_record200.amp[i] = SPEC_PEAKLIST_AMP_INF;
			peak_record200.freq[i] = 0;
		}
	}
	if(occur_prob_array_list_head !=NULL)
		occur_prob_array_list_head = del_occur_prob_array_list(occur_prob_array_list_head);
}

void peak_record_spam_modify_refresh(float threshold_dBm)
{
	if(peak_threshold_modify_flag == 1)
	{
		occur_prob_list_poll = occur_prob_array_list_head;
		if(occur_prob_array_list_head == NULL)	return;
		while(1)
		{
			if(occur_prob_list_poll->occur_amp < threshold_dBm)

			occur_prob_list_poll->occcur_totalcnt_ignore = 1;

			if(occur_prob_list_poll->next == NULL)
				break;
			occur_prob_list_poll = occur_prob_list_poll->next;
		}
//		for(i=0; i<(SPEC_PEAKLIST_NUM - 1); i++)
//		{
//			if(peak_record20.amp[i] < threshold_dBm)
//			{
//				for(j= i+1; j<SPEC_PEAKLIST_NUM; j++)
//				{
//					peak_record20.freq[j-1] = peak_record20.freq[j];
//					peak_record20.amp[j-1] = peak_record20.amp[j];
//					peak_record20.occur_prob[j-1] = peak_record20.occur_prob[j];
//					peak_record20.monitor_time[j-1] = peak_record20.monitor_time[j];
//					peak_record20.occur_offaccum_time[j-1] = peak_record20.occur_offaccum_time[j];
//					peak_record20.occur_start_time[j-1] = peak_record20.occur_start_time[j];
//					peak_record20.occur_end_time[j-1] = peak_record20.occur_end_time[j];
//				}
//			}
//		}

		peak_threshold_modify_flag = 0;


//		if(occur_prob_array_list_head == NULL)
//			return;
//		peak_occur_prob_list * occur_poll = occur_prob_array_list_head;
//		if(occur_prob_array_list_head != NULL)
//		{
//			if(occur_prob_array_list_head->occur_amp < threshold_dBm)
//			{
//				occur_prob_array_list_head = del_occur_prob_array_list(occur_prob_array_list_head);
//			}
//			else
//			{
//				occur_poll = occur_prob_array_list_head;
//				while(occur_poll->next != NULL)
//				{
//					if(occur_poll->next->occur_amp < threshold_dBm)
//					{
//						occur_poll->next = del_occur_prob_array_list(occur_poll->next);
//						break;
//					}
//					occur_poll = occur_poll->next;
//				}
//			}
//		}
	}


}

static void spec_display_peakthreshold(bool enable)
{
	lv_obj_set_hidden(lab_inchart_peakthreshold,!enable);
	lv_obj_set_hidden(lab_inchart_peakthreshold_val,!enable);
	lv_obj_set_hidden(lab_inchart_peakfreqgap,!enable);
	lv_obj_set_hidden(lab_inchart_peakfreqgap_val,!enable);
	if(peak_occufilter_onoff_enable == false)
	{
		lv_obj_set_hidden(lab_inchart_peakOFH,true);
		lv_obj_set_hidden(lab_inchart_peakOFH_val,true);
		lv_obj_set_hidden(lab_inchart_peakOFL,true);
		lv_obj_set_hidden(lab_inchart_peakOFL_val,true);
		occufilter_rainbow_hidden(true);
	}
	else
	{
		lv_obj_set_hidden(lab_inchart_peakOFH,!enable);
		lv_obj_set_hidden(lab_inchart_peakOFH_val,!enable);
		lv_obj_set_hidden(lab_inchart_peakOFL,!enable);
		lv_obj_set_hidden(lab_inchart_peakOFL_val,!enable);
		occufilter_rainbow_hidden(!enable);
	}
	if(spec_peak_freqround_onoff_enable == false)
	{
		lv_obj_set_hidden(lab_inchart_peakstartfreq,true);
		lv_obj_set_hidden(lab_inchart_peakstartfreq_val,true);
		lv_obj_set_hidden(lab_inchart_peakspacefreq,true);
		lv_obj_set_hidden(lab_inchart_peakspacefreq_val,true);
	}
	else
	{
		lv_obj_set_hidden(lab_inchart_peakstartfreq,!enable);
		lv_obj_set_hidden(lab_inchart_peakstartfreq_val,!enable);
		lv_obj_set_hidden(lab_inchart_peakspacefreq,!enable);
		lv_obj_set_hidden(lab_inchart_peakspacefreq_val,!enable);
	}

	hidden_dotted_line(&hor_peakthreshold_line1,!enable);
	fresh_inchart_param_pos();
	spec_peak_threshold_and_line_update();
}

void peak_record_func(void)
{
	b_spec_peak_record_enable = !b_spec_peak_record_enable;
	if(b_spec_peak_record_enable == true)
	{
		peak_get_occur_off_time_accum();
		str_peakrecord_onoff_Menu.background_color_index = 4;
		if(spec_peakrecord_hidden == true)
		{
			peak_record_hidden();
		}
	}
	else
	{
		peak_get_occur_off_time_stamp();
		str_peakrecord_onoff_Menu.background_color_index = 0;
		spec_display_peakthreshold(false);
		if(spec_peakrecord_hidden == false)
		{
			peak_record_hidden();
		}
	}
}

void peak_record_hidden(void)
{
	if(peak_record_table != NULL)
	{
		spec_peakrecord_hidden = !spec_peakrecord_hidden;
		lv_obj_set_hidden(peak_record_table,spec_peakrecord_hidden);
		if(spec_peakrecord_hidden == true)
		{
			str_peakrecord_hidden_Menu.background_color_index = 4;
			spec_display_peakthreshold(false);
		}
		else
		{
			str_peakrecord_hidden_Menu.background_color_index = 0;
			spec_display_peakthreshold(true);
		}
	}
}

void peak_VppdB_xdB_func(float xdB)
{
	centerspan_setting_fault_handler();
	if(spec_unit == SPEC_VOLT || spec_unit == SPEC_WATT)
		return;
	peak_VppdB = xdB;
	debug("peak_VppdB =%.0f\n",peak_VppdB);
}
void peak_list_bg_clear(void)
{
	uint8_t i;
	for(i=1; i<11; i++)
	{
		lv_table_set_cell_type(peak_record_table, i, 0, LV_TABLE_STYLE_CELL1);
		lv_table_set_cell_type(peak_record_table, i, 1, LV_TABLE_STYLE_CELL1);
		lv_table_set_cell_type(peak_record_table, i, 2, LV_TABLE_STYLE_CELL1);
	}
}
static void peak_list_bg_select(uint8_t row_index)
{
	if(row_index < 1 || row_index > 11)		return;
	lv_table_set_cell_type(peak_record_table, row_index, 0, LV_TABLE_STYLE_CELL3);
	lv_table_set_cell_type(peak_record_table, row_index, 1, LV_TABLE_STYLE_CELL3);
	lv_table_set_cell_type(peak_record_table, row_index, 2, LV_TABLE_STYLE_CELL3);
}

void peak_toreceiver_func(void)
{
	extern void peak_toreceiver_menuBarUIInit(void);
	extern void peak_toreceiver_menuBar_listInit(void);
	if(spec_peakrecord_hidden == true)
		peak_record_hidden();
	backup_spec_edit_flag = spec_edit_flag;
	spec_edit_flag = 25;
	peak_list_bg_clear();
	peak_list_row_index = 1;
	lv_table_set_cell_type(peak_record_table, 1, 0, LV_TABLE_STYLE_CELL3);
	lv_table_set_cell_type(peak_record_table, 1, 1, LV_TABLE_STYLE_CELL3);
	lv_table_set_cell_type(peak_record_table, 1, 2, LV_TABLE_STYLE_CELL3);
	peak_toreceiver_menuBarUIInit();
	peak_toreceiver_menuBar_listInit();
	spec_disable_switch_edit();
}

void  spec_peak_list_add(void)
{
	peak_list_bg_clear();
	peak_list_row_index ++;
	if(peak_list_row_index == 11)
	{
		peak_list_row_index = 1;
	}

	peak_list_bg_select(peak_list_row_index);
}

void  spec_peak_list_sub(void)
{
	peak_list_bg_clear();
	peak_list_row_index --;
	if(peak_list_row_index == 0)
	{
		peak_list_row_index = 10;
	}

	peak_list_bg_select(peak_list_row_index);
}

uint8_t peak_toreceiver_comfirm_func(uint8_t row_index)
{
	if(peak_record.amp[row_index - 1] == SPEC_PEAKLIST_AMP_INF && peak_record.freq[row_index - 1] == 0)
	{
		statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_frequency_invalid[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return 1;
	}
	if(strcmp(lv_table_get_cell_value(peak_record_table, 1, 1), "") == 0)
	{
		statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_frequency_invalid[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return 1;
	}
	if(b_spec_peak_record_enable == false && spec_peakrecord_hidden == false)
		peak_record_hidden();
	toreceiver_comfirm_freq(peak_record.freq[row_index - 1]);

	peak_list_row_index = 1;
	spec_recovery_edit_bg_color();
	return 0;
}
void peak_toreceiver_back_func(void)
{
	peak_list_bg_clear();
	peak_list_row_index = 1;
	spec_recovery_edit_bg_color();
}

//----------------------------------------
static float spec_peak_threshold_line_update(uint16_t chart_height)
{
	float pos_sy_f;

	switch(spec_unit)
	{
	case SPEC_dBm:	pos_sy_f = (float)chart_height*(spec_reflev_dis - spec_peak_threshold) / (spec_dBdiv*(CHART_HDIV_LINES + 1));	break;
	case SPEC_dBuV:	pos_sy_f = (float)chart_height*(spec_reflev_dis - spec_peak_threshold) / (spec_dBdiv*(CHART_HDIV_LINES + 1));	break;
	case SPEC_dBuA:	pos_sy_f = (float)chart_height*(spec_reflev_dis - spec_peak_threshold) / (spec_dBdiv*(CHART_HDIV_LINES + 1));	break;
	case SPEC_dBuV_m:	pos_sy_f = (float)chart_height*(spec_reflev_dis - spec_peak_threshold) / (spec_dBdiv*(CHART_HDIV_LINES + 1));	break;
	case SPEC_dBW_mm:	pos_sy_f = (float)chart_height*(spec_reflev_dis - spec_peak_threshold) / (spec_dBdiv*(CHART_HDIV_LINES + 1));	break;
	case SPEC_VOLT:	pos_sy_f = -((float)chart_height)/spec_reflev_dis*spec_peak_threshold + 359;	break;
	case SPEC_WATT:	pos_sy_f = -((float)chart_height)/spec_reflev_dis*spec_peak_threshold + 359;	break;
	default:	break;
	}

	return pos_sy_f;
}
void spec_peak_threshold_unit_update(void)
{
	switch(spec_unit)
	{
		case SPEC_dBm:	{
			switch(spec_last_unit){
				case SPEC_dBm:		break;//the last is dBm, do nothing
				case SPEC_dBuV:	spec_peak_threshold = spec_peak_threshold - 107;	break;	//the last is dBuV,dBm = dBuV - 107
				case SPEC_dBuA:	spec_peak_threshold = spec_peak_threshold - 73;	break;	//the last is dBuA,dBm = dBuV - 73
				case SPEC_VOLT:	spec_peak_threshold = 20*log10(spec_peak_threshold) - 107; break;	//the last is uvolt,dBm = dBuV -107 = 20log(volt)+0 -107
				case SPEC_WATT:	spec_peak_threshold = 10*log10(spec_peak_threshold);	break;	//the last is mW,dBm = 10*log(mW)
				case SPEC_dBuV_m: spec_peak_threshold = spec_peak_threshold - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB;	break;	//the last is dBuV/m, dBm = dBuVm - 77.2 - 20*log10((double)freq/1000000) + GantdB;
				case SPEC_dBW_mm: spec_peak_threshold = spec_peak_threshold + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB;	break;	//the last is dBW/mm, dBuVm = dBW_mm +145.8,So,dBWmm to dBuVm to dBm
				default:	break;}
			break;}
		case SPEC_dBuV:	{
			switch(spec_last_unit){
				case SPEC_dBm:	spec_peak_threshold = spec_peak_threshold + 107;	break;	//the last is dBm,dBuV = dBm + 107
				case SPEC_dBuV:		break;	//the last is dBuV, do nothing
				case SPEC_dBuA:	spec_peak_threshold = spec_peak_threshold + 34;	break;	//the last is dBuA,dBuV = dBuA + 34
				case SPEC_VOLT:	spec_peak_threshold = 20*log10(spec_peak_threshold) +0;	break;	//the last is uvolt,dBuV = 20log(volt)+0
				case SPEC_WATT:	spec_peak_threshold = 10*log10(spec_peak_threshold) + 107; break;	//the last is mW,dbuV = dBm +107 = 10*log(mW) +107
				case SPEC_dBuV_m: spec_peak_threshold = spec_peak_threshold - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB + 107; 	break;	//the last is dBuV/m, 1,dBuVm to dBm,2,dBm to dBuV;
				case SPEC_dBW_mm: spec_peak_threshold = spec_peak_threshold + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB + 107;	break;	//the last is dBW/mm, 1,dBWmm  to dBuVm to dBm,2,dBm to dBuV;
				default:	break;}
			break;}
		case SPEC_dBuA:	{
			switch(spec_last_unit){
				case SPEC_dBm:	spec_peak_threshold = spec_peak_threshold + 73;	break;	//the last is dBm,dBuA = dBm + 73
				case SPEC_dBuV:	spec_peak_threshold = spec_peak_threshold - 34;	break;	//the last is dBuV,dBuA = dBuV -34
				case SPEC_dBuA:		break;	//the last is dBuA, do nothing
				case SPEC_VOLT:	spec_peak_threshold = 20*log10(spec_peak_threshold) -34;	break;	//the last is uvolt,dBuA = dBuV-34 = 20log(volt)+0 -34
				case SPEC_WATT:	spec_peak_threshold = 10*log10(spec_peak_threshold) + 73; break;	//the last is mW,dbuA = dBm +107 = 10*log(mW) +73
				case SPEC_dBuV_m:	spec_peak_threshold = spec_peak_threshold - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB + 73; 	break;	//the last is dBuV/m, dBuA =
				case SPEC_dBW_mm:	spec_peak_threshold = spec_peak_threshold + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB + 73;	break;	//the last is dBW/mm, dBuA =
				default:	break;}
			break;}
		case SPEC_VOLT:	{	//spec_reflev's default unit is "mV", example:1234.567mV
			switch(spec_last_unit){
				case SPEC_dBm:	spec_peak_threshold = pow(10,(spec_peak_threshold +107)/20);	break;	//the last is dBm,volt = 10 exp(((dBm +107) -0)/20)
				case SPEC_dBuV:	spec_peak_threshold = pow(10,(spec_peak_threshold )/20);	break;	//the last is dBuV,volt =10 exp((dBuV)/20)
				case SPEC_dBuA:	spec_peak_threshold = pow(10,(spec_peak_threshold +34)/20);	break;	//the last is dBuA,volt =10 exp(((dBuA +34) - 0)/20)
				case SPEC_VOLT:	break;	//the last is volt, do nothing
				case SPEC_WATT:	spec_peak_threshold = pow(10,(10*log10(spec_peak_threshold) +107)/20);break;	//the last is mW, volt =SQRT(P/R) or volt = 10 exp((dBuV) - 60/20) = 10 exp(((dBm +107) - 0)/20)
				case SPEC_dBuV_m:	spec_peak_threshold = pow(10,((spec_peak_threshold - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB) + 107)/20);	break;	//the last is dBuV/m, dBuVm to dBm,dBm to mV
				case SPEC_dBW_mm:	spec_peak_threshold = pow(10,((spec_peak_threshold + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB) + 107)/20);	break;	//the last is dBW/mm, dBWmm to dBuVm to dBm,dBm to mV
				default:	break;}
			break;}
		case SPEC_WATT:{	//spec_reflev's default unit is "mW", example:12.34567mW
			switch(spec_last_unit){
				case SPEC_dBm:	spec_peak_threshold = pow(10,spec_peak_threshold/10);	break;	//the last is dBm,mW = 10 exp(dBm/10)
				case SPEC_dBuV:	spec_peak_threshold = pow(10,(spec_peak_threshold -107)/10);	break;	//the last is dBuV,mW =10 exp((dBuV) - 107/10)
				case SPEC_dBuA:	spec_peak_threshold = pow(10,(spec_peak_threshold -73)/10);	break;	//the last is dBuA,mW =10 exp((dBuA - 73)/10)
				case SPEC_VOLT:	spec_peak_threshold = pow(10,(20*log10(spec_peak_threshold) -107)/10);	break;	//the last is uvolt, P(mW) = U*U/R = U*U/50 = mV*mV/50/1000
				case SPEC_WATT:	break;	//the last is mW, do nothing
				case SPEC_dBuV_m:	spec_peak_threshold = pow(10,(spec_peak_threshold - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB)/10); 	break;	//the last is dBuV/m, dBuVm to dBm,dBm to mw
				case SPEC_dBW_mm:	spec_peak_threshold = pow(10,(spec_peak_threshold +145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB)/10);break;	//the last is dBW/mm, dBW_mm to dBuVm to dBm,dBm to mw
				default:	break;}
			break;}
		case SPEC_dBuV_m:{	//field strength unit:dBuV/m
			switch(spec_last_unit){
				case SPEC_dBm:		spec_peak_threshold = spec_peak_threshold + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;	//the last is dBm,dBm to dBuV/m
				case SPEC_dBuV:		spec_peak_threshold = spec_peak_threshold - 107 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;	//the last is dBuV,dBuV to dBm to dBuV/m
				case SPEC_dBuA:		spec_peak_threshold = spec_peak_threshold - 73 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;break;	//the last is dBuA,dBuA to dBm to dBuV/m
				case SPEC_VOLT:		spec_peak_threshold = (20*log10(spec_peak_threshold) - 107) + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;	//the last is uvolt, uV to dBm to dBuV/m
				case SPEC_WATT:		spec_peak_threshold = (10*log10(spec_peak_threshold)) + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;	//the last is mW, mW to dBm to dBuV/m
				case SPEC_dBuV_m:	break;	//the last is dBuV/m, do nothing
				case SPEC_dBW_mm:	spec_peak_threshold = spec_peak_threshold + 145.8;	break;	//the last is dBW/mm, dBW/mm to dBuV_m
				default:	break;}
			break;}
		case SPEC_dBW_mm:{	//field strength unit:dBW/mm
			switch(spec_last_unit){
				case SPEC_dBm:		spec_peak_threshold = spec_peak_threshold + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;			break;	//the last is dBm,dBm to dBuV/m to dBW/mm
				case SPEC_dBuV:		spec_peak_threshold = spec_peak_threshold - 107 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;	break;	//the last is dBuV,dBuV to dBm to dBuV/m to dBW/mm
				case SPEC_dBuA:		spec_peak_threshold = spec_peak_threshold - 73 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;		break;	//the last is dBuA,dBuA to dBm to dBuV/m to dBW/mm
				case SPEC_VOLT:		spec_peak_threshold = (20*log10(spec_peak_threshold) - 107) + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;	break;	//the last is volt, uV to dBm to dBuV/m to dBW/mm
				case SPEC_WATT:		spec_peak_threshold = (10*log10(spec_peak_threshold)) + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;	break;	//the last is mW, mW to dBm to dBuV/m to dBW/mm
				case SPEC_dBuV_m:	spec_peak_threshold = spec_peak_threshold - 145.8;	break;	//the last is dBuV/m, dBuV_m to dBW/mm
				case SPEC_dBW_mm:		break;	//the last is dBW/mm, do nothing
				default:	break;}
			break;}
		default:	break;
	}
}
void spec_peak_threshold_and_line_update(void)
{
	if(spec_peakrecord_hidden == false)
	{
		float pos_sy_f = spec_peak_threshold_line_update(spec_chart_height);
		if(pos_sy_f < 0)
			pos_sy_f = 0;
		else if(pos_sy_f > 359)
			pos_sy_f = 359;
		uint16_t pos_xy = (uint16_t) pos_sy_f;
		draw_dotted_line(&hor_peakthreshold_line1, LV_COLOR_ORANGE, pos_xy, pos_xy);
	}
}
static void threshold_dis_volt_unit_process(double thr_val,char * a_thr, uint8_t *thr_linear_unit_flag)
{
	float f_thr_temp;
	//reflev_val:uV
	if(thr_val >= 1000000000)	// >= 1kV
	{
		f_thr_temp = (thr_val)/1000000000;
		sprintf(a_thr,"%.1f",f_thr_temp);
		*thr_linear_unit_flag = 4;	//unit:"V"
	}
	else if(thr_val >= 100000000)	// >= 100V
	{
		f_thr_temp = (thr_val)/1000000;
		sprintf(a_thr,"%.1f",f_thr_temp);
		*thr_linear_unit_flag = 0;	//unit:"V"
	}
	else if(thr_val >= 10000000)	// >= 10V
	{
		f_thr_temp = (thr_val)/1000000;
		sprintf(a_thr,"%.2f",f_thr_temp);
		*thr_linear_unit_flag = 0;	//unit:"V"
	}
	else if(thr_val >= 1000000)	// >= 1V
	{
		f_thr_temp = (thr_val)/1000000;		//round off:(1234567uV + 0)/1000000 = 1.235 V
		sprintf(a_thr,"%.3f",f_thr_temp);
		*thr_linear_unit_flag = 0;	//unit:"V"
	}
	else if(thr_val >= 100000)	// >= 100mV
	{
		f_thr_temp = (thr_val)/1000;		//round off:
		sprintf(a_thr,"%.1f",f_thr_temp);
		*thr_linear_unit_flag = 1;	//unit:"mV"
	}
	else if(thr_val >= 10000)	// >= 10mV
	{
		f_thr_temp = (thr_val)/1000;		//round off:
		sprintf(a_thr,"%.2f",f_thr_temp);
		*thr_linear_unit_flag = 1;	//unit:"mV"
	}
	else if(thr_val >= 1000)	// >= 1mV
	{
		f_thr_temp = (thr_val)/1000;		//round off:
		sprintf(a_thr,"%.1f",f_thr_temp);
		*thr_linear_unit_flag = 1;	//unit:"mV"
	}
	else if(thr_val >= 1)	//>= 1uV
	{
		if(thr_val >= 100)	//>100mV
			sprintf(a_thr,"%.1f",thr_val);
		else
			sprintf(a_thr,"%.2f",(thr_val));
		*thr_linear_unit_flag = 2;//unit:"uV"
	}
	else
	{
		float temp_nV = (thr_val * 1000);
		if(temp_nV >= 100)	//>100nV
			sprintf(a_thr,"%.1f",temp_nV);
		else
			sprintf(a_thr,"%.2f",(temp_nV));
		*thr_linear_unit_flag = 3;//unit:"nV"
	}
}
static void threshold_dis_watt_unit_process(double thr_val,char * a_thr, uint8_t *thr_linear_unit_flag)
{
	double d_thr_temp;
	//reflev_val:mW
	if(thr_val >= 1000000000000)	// >= 1GW
	{
		d_thr_temp = (thr_val / 1000000000000);
		sprintf(a_thr,"%.1f",d_thr_temp);
		*thr_linear_unit_flag = 8;	//unit:"GW"
	}
	else if(thr_val >= 1000000000)	// >= 1MW
	{
		d_thr_temp = (thr_val / 1000000000);
		sprintf(a_thr,"%.1f",d_thr_temp);
		*thr_linear_unit_flag = 7;	//unit:"MW"
	}
	else if(thr_val >= 1000000)	// >= 1kW
	{
		d_thr_temp = (thr_val / 1000000);
		sprintf(a_thr,"%.1f",d_thr_temp);
		*thr_linear_unit_flag = 6;	//unit:"kW"
	}
	else if(thr_val >= 1000)	// >= 1W
	{
		d_thr_temp = (thr_val / 1000);
		sprintf(a_thr,"%.1f",d_thr_temp);
		*thr_linear_unit_flag = 5;	//unit:"W"
	}
	else if(thr_val >= 1)	// >= 1mW
	{
		sprintf(a_thr,"%.2f",thr_val);
		*thr_linear_unit_flag = 0;	//unit:"mW"
	}
	else if((thr_val*1000) >= 1)	//>= 1uW
	{
		d_thr_temp = (thr_val * 1000);
		sprintf(a_thr,"%.2f",d_thr_temp);
		*thr_linear_unit_flag = 1;//unit:"uW"
	}
	else if((thr_val*1000000) >= 1)	//>= 1nW
	{
		d_thr_temp = (thr_val * 1000000);
		sprintf(a_thr,"%.2f",d_thr_temp);
		*thr_linear_unit_flag = 2;//unit:"nW"
	}
	else if((thr_val*1000000000) >= 1)	//>= 1pW
	{
		d_thr_temp = (thr_val * 1000000000);
		sprintf(a_thr,"%.2f",d_thr_temp);
		*thr_linear_unit_flag = 3;//unit:"pW"
	}
	else 	//>= 1fW
	{
		d_thr_temp = (thr_val * 1000000000000);
		sprintf(a_thr,"%.2f",d_thr_temp);
		*thr_linear_unit_flag = 4;//unit:"fW"
	}
}
void spec_peak_threshold_display(void)
{
	char a_thr_level[11];

	uint8_t thr_linear_unit_flag;
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV || spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
	{
		sprintf(a_thr_level,"%.0f",spec_peak_threshold);
		lv_label_set_text(lab_inchart_peakthreshold_val, a_thr_level);
	}
	else if(spec_unit == SPEC_VOLT)
	{
		threshold_dis_volt_unit_process(spec_peak_threshold, a_thr_level, &thr_linear_unit_flag);
		lv_label_set_text(lab_inchart_peakthreshold_val, a_thr_level);
	}
	else	//unit: SPEC_WATT
	{
		threshold_dis_watt_unit_process(spec_peak_threshold, a_thr_level, &thr_linear_unit_flag);
		lv_label_set_text(lab_inchart_peakthreshold_val, a_thr_level);
	}

	switch(spec_unit)
	{
		case SPEC_dBm:	lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," dBm"); break;
		case SPEC_dBuV:	lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," dBμV"); break;
		case SPEC_dBuA:	lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," dBμA"); break;
		case SPEC_dBuV_m:	lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," dBμV/m"); break;
		case SPEC_dBW_mm:	lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," dBW/m²"); break;
		case SPEC_VOLT:	{
			switch(thr_linear_unit_flag)
			{
			case 0:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," V"); break;
			case 1:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," mV"); break;
			case 2:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," μV"); break;
			case 3:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," nV"); break;
			case 4:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," kV"); break;
			default:break;
			}
		}break;
		case SPEC_WATT:	{
			switch(thr_linear_unit_flag)
			{
			case 0:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," mW"); break;
			case 1:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," μW"); break;
			case 2:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," nW"); break;
			case 3:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," pW"); break;
			case 4:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," fW"); break;
			case 5:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," W"); break;
			case 6:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," kW"); break;
			case 7:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," MW"); break;
			case 8:lv_label_ins_text(lab_inchart_peakthreshold_val,LV_LABEL_POS_LAST," GW"); break;
			default:break;
			}
		}break;
		default:break;
	}
}
void spec_peak_freqgap_display(void)
{
	double f_temp;
//	uint8_t freqgap__unit_flag;
	char *a = (char *)malloc(sizeof(char)*17);
	uint32_t i_freq = peak_freq_gap;
	if(i_freq >= 1000000000)
	{
		f_temp = (double)i_freq/1000000000;
		if(i_freq%1000000000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100000000 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10000000 == 0)
			sprintf(a,"%.2f",f_temp);
		else if(i_freq%1000000 == 0)
			sprintf(a,"%.3f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(a,"%.4f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(a,"%.5f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(a,"%.6f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.7f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.8f",f_temp);
		else
			sprintf(a,"%.9f",f_temp);
		strcat(a," GHz");
	}
	else if(i_freq >= 1000000)
	{
		f_temp = (double)i_freq/1000000;
		if(i_freq%1000000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(a,"%.2f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(a,"%.3f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.4f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.5f",f_temp);
		else
			sprintf(a,"%.6f",f_temp);
		strcat(a," MHz");
	}
	else
	{
		f_temp = (double)i_freq/1000;

		if(i_freq%1000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.2f",f_temp);
		else
			sprintf(a,"%.3f",f_temp);
		strcat(a," kHz");
	}
	lv_label_set_text(lab_inchart_peakfreqgap_val, a);
	free(a);
}
void spec_peak_startfreq_display(void)
{
	double f_temp;
	char *a = (char *)malloc(sizeof(char)*17);
	int64_t i_freq = peak_freqround_start;
	if(i_freq >= 1000000000)
	{
		f_temp = (double)i_freq/1000000000;
		if(i_freq%1000000000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100000000 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10000000 == 0)
			sprintf(a,"%.2f",f_temp);
		else if(i_freq%1000000 == 0)
			sprintf(a,"%.3f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(a,"%.4f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(a,"%.5f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(a,"%.6f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.7f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.8f",f_temp);
		else
			sprintf(a,"%.9f",f_temp);
		strcat(a," GHz");
	}
	else if(i_freq >= 1000000)
	{
		f_temp = (double)i_freq/1000000;
		if(i_freq%1000000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(a,"%.2f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(a,"%.3f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.4f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.5f",f_temp);
		else
			sprintf(a,"%.6f",f_temp);
		strcat(a," MHz");
	}
	else
	{
		f_temp = (double)i_freq/1000;

		if(i_freq%1000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.2f",f_temp);
		else
			sprintf(a,"%.3f",f_temp);
		strcat(a," kHz");
	}
	lv_label_set_text(lab_inchart_peakstartfreq_val, a);
	free(a);
}
void spec_peak_spacefreq_display(void)
{
	double f_temp;
	char *a = (char *)malloc(sizeof(char)*17);
	uint32_t i_freq = peak_freqround_space;
	if(i_freq >= 1000000000)
	{
		f_temp = (double)i_freq/1000000000;
		if(i_freq%1000000000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100000000 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10000000 == 0)
			sprintf(a,"%.2f",f_temp);
		else if(i_freq%1000000 == 0)
			sprintf(a,"%.3f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(a,"%.4f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(a,"%.5f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(a,"%.6f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.7f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.8f",f_temp);
		else
			sprintf(a,"%.9f",f_temp);
		strcat(a," GHz");
	}
	else if(i_freq >= 1000000)
	{
		f_temp = (double)i_freq/1000000;
		if(i_freq%1000000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(a,"%.2f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(a,"%.3f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.4f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.5f",f_temp);
		else
			sprintf(a,"%.6f",f_temp);
		strcat(a," MHz");
	}
	else
	{
		f_temp = (double)i_freq/1000;

		if(i_freq%1000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.2f",f_temp);
		else
			sprintf(a,"%.3f",f_temp);
		strcat(a," kHz");
	}
	lv_label_set_text(lab_inchart_peakspacefreq_val, a);
	free(a);
}
void spec_peak_highoccuset_display(void)
{
	char *a = (char *)malloc(sizeof(char)*11);
	float i_ofh = peak_occufilter_h;
	sprintf(a,"%.2f",i_ofh);
	strcat(a," %");

	lv_label_set_text(lab_inchart_peakOFH_val, a);
	free(a);
}
void spec_peak_lowoccuset_display(void)
{
	char *a = (char *)malloc(sizeof(char)*11);
	float i_ofl = peak_occufilter_l;
	sprintf(a,"%.2f",i_ofl);
	strcat(a," %");

	lv_label_set_text(lab_inchart_peakOFL_val, a);
	free(a);
}

void spec_peak_threshold_func(void)
{
	dotted_line_set_solid(&hor_peakthreshold_line1,true);
	hidden_dotted_line(&hor_peakthreshold_line1,false);

	init_lab_set_step(lab_inchart_peakthreshold_val,&style_inchart_peakthreshold_val);
	lv_obj_set_hidden(lab_inchart_peakthreshold,false);
	lv_obj_set_hidden(lab_inchart_peakthreshold_val,false);
	spec_edit_flag = 29;
	spec_peak_threshold_display();
	fresh_inchart_param_pos();
//	float pos_sy_f = (float)spec_chart_height*(spec_reflev_dis - spec_peak_threshold) / (spec_dBdiv*(CHART_HDIV_LINES + 1));
	float pos_sy_f = spec_peak_threshold_line_update(spec_chart_height);
	if(pos_sy_f < 0)
		pos_sy_f = 0;
	else if(pos_sy_f > 359)
		pos_sy_f = 359;
	uint16_t pos_xy = (uint16_t) pos_sy_f;
	draw_dotted_line(&hor_peakthreshold_line1, LV_COLOR_ORANGE, pos_xy, pos_xy);
}

//------------------------------------
static void spec_peak_threshold_check_limit(void)
{
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
	{
		if(spec_peak_threshold > spec_reflev_dis)
			spec_peak_threshold = spec_reflev_dis;
		else if(spec_peak_threshold < (spec_reflev_dis - spec_dBdiv*(CHART_HDIV_LINES + 1)))
			spec_peak_threshold = (spec_reflev_dis - spec_dBdiv*(CHART_HDIV_LINES + 1));
	}
	else
	{
		if(spec_peak_threshold > spec_reflev_dis)
			spec_peak_threshold = spec_reflev_dis;
		else if(spec_peak_threshold < 0)
			spec_peak_threshold = 0;
	}
}
void exit_peakthreshold_lab_set_text(uint8_t uint_dbm)
{
	if(lab_current == NULL)	return ;
	int16_t backup_threshold = spec_peak_threshold;
	const char * a_setval = lv_label_get_text(lab_current);
	uint8_t i = 0;
	while(a_setval[i] != '\0' )
	{
		if(a_setval[i] == '.' && a_setval[i+1] == '\0')
		{
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, "0");	//add char '0' if the tail is '.'
			break;
		}
		else
		{
			i++;
		}
	}
	spec_peak_threshold = atof(a_setval);

	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m ||spec_unit == SPEC_dBW_mm)
	{
		if(uint_dbm == 1)	//0:dBm;	1:-dBm
		{
			spec_peak_threshold = 0 - spec_peak_threshold;
		}
	}
	else if(spec_unit == SPEC_VOLT)	// default: 0:'mV';1:'V';2:'uV';
	{
		//order:1,linear(uV) to dBm;2,integer(dBm+0.5;3,dBm to linear(uV)
		switch(uint_dbm)
		{
			case 0: spec_peak_threshold = spec_peak_threshold * 1000; break;		//"mV"
			case 1: spec_peak_threshold = spec_peak_threshold * 1000000; break;	//"V"
			case 2: break;	//"uV"
			case 3: spec_peak_threshold = spec_peak_threshold / 1000;break;	//"nV"
			case 4: spec_peak_threshold = spec_peak_threshold * 1000000000;break;	//"kV"
			default:break;
		}
//		float temp_dBm = 20*log10(spec_peak_threshold) - 107;
//		if(temp_dBm > 0)
//			temp_dBm = (int)(temp_dBm + 0.5);	// + 0.5dBm
//		else
//			temp_dBm = (int)(temp_dBm - 0.5);	// - 0.5dBm
//		spec_peak_threshold = pow(10,(temp_dBm +107)/20);	// + 0.05uV
	}
	else
	{
		//order:1,linear(mW) to dBm;2,integer(dBm+0.5);3,dBm to linear(mW)
		switch(uint_dbm)
		{
			case 0:  break;	//"mW"
			case 1: spec_peak_threshold = spec_peak_threshold / 1000; break;	//"uW"
			case 2: spec_peak_threshold = spec_peak_threshold / 1000000; break;	//"nW"
			case 3: spec_peak_threshold = spec_peak_threshold / 1000000000; break;	//"pW"
			case 4: spec_peak_threshold = spec_peak_threshold / 1000000000000; break;	//"fW"
			case 5: spec_peak_threshold = spec_peak_threshold * 1000; break;	//"W"
			case 6: spec_peak_threshold = spec_peak_threshold * 1000000; break;	//"kW"
			case 7: spec_peak_threshold = spec_peak_threshold * 1000000000; break;	//"MW"
			case 8: spec_peak_threshold = spec_peak_threshold * 1000000000000; break;	//"GW"
			default:break;
		}
//		float temp_dBm = 10*log10(spec_peak_threshold);
//		if(temp_dBm > 0)
//			temp_dBm = (int)(temp_dBm + 0.5);	// + 0.5dBm
//		else
//			temp_dBm = (int)(temp_dBm - 0.5);	// - 0.5dBm
//		spec_peak_threshold = pow(10,temp_dBm/10);	// + 0.005fW
	}

	spec_peak_threshold_check_limit();
	spec_peak_threshold_display();

	uint16_t pos_xy = (uint16_t)spec_peak_threshold_line_update(spec_chart_height-1);
	draw_dotted_line(&hor_peakthreshold_line1, LV_COLOR_ORANGE, pos_xy, pos_xy);

	style_inchart_peakthreshold_val.body.main_color = LV_COLOR_BLACK;
	style_inchart_peakthreshold_val.body.grad_color = LV_COLOR_BLACK;
	style_inchart_peakthreshold_val.text.color = LV_COLOR_WHITE;
	lab_current = NULL;
	if(backup_threshold != spec_peak_threshold)
	{
		peak_threshold_modify_flag = 1;
	}
}


void spec_peakthreshold_add(void)
{
	int16_t backup_threshold = spec_peak_threshold;

	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
	{
		spec_peak_threshold = spec_peak_threshold + 1;
	}
	else if(spec_unit == SPEC_VOLT)
	{
		spec_peak_threshold = spec_peak_threshold * SPEC_REF_OFFSET_VOLT_STEP;	// 1dB:1.122018454;	2dB:1.122018454*1.122018454; ...
	}
	else	//SPEC_WATT
	{
		spec_peak_threshold = spec_peak_threshold * SPEC_REF_OFFSET_WATT_STEP;	// 1dB:1.258925412;	2dB:1.258925412*1.258925412; ...
	}
	spec_peak_threshold_check_limit();
	spec_peak_threshold_display();

//	uint16_t pos_xy = (uint16_t)( (float)(spec_chart_height-1)*(spec_reflev_dis - spec_peak_threshold) / (spec_dBdiv*(CHART_HDIV_LINES + 1)) );
	uint16_t pos_xy = (uint16_t)spec_peak_threshold_line_update(spec_chart_height-1);
	draw_dotted_line(&hor_peakthreshold_line1, LV_COLOR_ORANGE, pos_xy, pos_xy);

	if(backup_threshold != spec_peak_threshold)
	{
		peak_threshold_modify_flag = 1;
	}

	extern int encode_down_exit(void * param);
	encode_down_exit(NULL);
}
void spec_peakthreshold_sub(void)
{
	int16_t backup_threshold = spec_peak_threshold;
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
	{
		spec_peak_threshold = spec_peak_threshold - 1;
	}
	else if(spec_unit == SPEC_VOLT)
	{
		spec_peak_threshold = spec_peak_threshold / SPEC_REF_OFFSET_VOLT_STEP;	// 1dB:1.122018454;	2dB:1.122018454*1.122018454; ...
	}
	else	//SPEC_WATT
	{
		spec_peak_threshold = spec_peak_threshold / SPEC_REF_OFFSET_WATT_STEP;	// 1dB:1.258925412;	2dB:1.258925412*1.258925412; ...
	}
	spec_peak_threshold_check_limit();
	spec_peak_threshold_display();

//	uint16_t pos_xy = (uint16_t)( (float)(spec_chart_height-1)*(spec_reflev_dis - spec_peak_threshold) / (spec_dBdiv*(CHART_HDIV_LINES + 1)) );
	uint16_t pos_xy = (uint16_t)spec_peak_threshold_line_update(spec_chart_height-1);
	draw_dotted_line(&hor_peakthreshold_line1, LV_COLOR_ORANGE, pos_xy, pos_xy);
	if(backup_threshold != spec_peak_threshold)
	{
		peak_threshold_modify_flag = 1;
	}

	extern int encode_down_exit(void * param);
	encode_down_exit(NULL);
}


//-----------------------peak file name of the peak read -------------------
void peak_filename_table_reflesh(void)
{
	uint8_t i;
	if(peak_filename_table != NULL)
	{
		for(i=0; i<10 && i<list_file_cnt; i++)
		{
				lv_table_set_cell_value(peak_filename_table, i+1, 1, spec_peaklist_filename[i]);
		}
	}
}

void spec_peak_filename_table_hidden(bool hid)
{
	lv_obj_set_hidden(peak_filename_table,hid);
}

void peak_filename_bg_clear(void)
{
	uint8_t i;
	for(i=1; i<11; i++)
	{
		lv_table_set_cell_type(peak_filename_table, i, 0, LV_TABLE_STYLE_CELL1);
		lv_table_set_cell_type(peak_filename_table, i, 1, LV_TABLE_STYLE_CELL1);
	}
}
static void peak_filename_bg_select(uint8_t row_index)
{
	if(row_index < 1 || row_index > 11)		return;
	lv_table_set_cell_type(peak_filename_table, row_index, 0, LV_TABLE_STYLE_CELL3);
	lv_table_set_cell_type(peak_filename_table, row_index, 1, LV_TABLE_STYLE_CELL3);
}

void peak_readlist_func(void)
{
	extern void peak_readlist_menuBarUIInit(void);
	extern void peak_readlist_menuBar_listInit(void);

	backup_spec_edit_flag = spec_edit_flag;
	spec_edit_flag = 31;
	peak_filename_bg_clear();
	spec_peak_filename_table_hidden(false);
	peak_filename_row_index = 1;
	lv_table_set_cell_type(peak_filename_table, 1, 0, LV_TABLE_STYLE_CELL3);
	lv_table_set_cell_type(peak_filename_table, 1, 1, LV_TABLE_STYLE_CELL3);
	peak_readlist_menuBarUIInit();
	peak_readlist_menuBar_listInit();
	spec_disable_switch_edit();
	uint8_t i;
	for(i=1; i<11; i++)
	{
		lv_table_set_cell_value(peak_filename_table, i, 1, "");
	}
	spec_peak_listread();
}

void  spec_peak_filename_add(void)
{
	peak_filename_bg_clear();
	peak_filename_row_index ++;
	if(peak_filename_row_index == 11 || peak_filename_row_index == (list_file_cnt+1) )
	{
		peak_filename_row_index = 1;
	}
	peak_filename_bg_select(peak_filename_row_index);
}

void  spec_peak_filename_sub(void)
{
	peak_filename_bg_clear();
	peak_filename_row_index --;
	if(peak_filename_row_index == 0)
	{
		if(list_file_cnt < 10)
			peak_filename_row_index = list_file_cnt;
		else
			peak_filename_row_index = 10;
	}
	peak_filename_bg_select(peak_filename_row_index);
}

void peak_filename_comfirm_func(uint8_t row_index)
{
	if(row_index > list_file_cnt)
	{
		peak_readlist_back_func();
		return;
	}
//	backup_b_spec_peak_record_enable = b_spec_peak_record_enable;
//	b_spec_peak_record_enable = false;
//	str_peakrecord_onoff_Menu.background_color_index = 0;
//	backup_peakrecord_hidden = peakrecord_hidden;
	if(spec_peakrecord_hidden == true)
		peak_record_hidden();

	bool ret = spec_peak_file_load_to_table(spec_peaklist_filename[row_index-1]);

	if(ret == true)
	{
		peak_record_table_reflesh();
		b_peak_list_read_display = true;
	}
	else		//return failed and recovery before status
	{
//		if(backup_b_spec_peak_record_enable == true)
//		{
//			peak_record_func();
//		}
//		if(backup_peakrecord_hidden == true)
//		{
//			peak_record_hidden();
//		}
		debug("Read peak list failed!");
	}

	peak_readlist_back_func();
}

void power_on_read_peaklist(void)
{
	if(spec_peak_listread() == true)
	{
		if(spec_peak_file_load_to_table(spec_peaklist_filename[0]) == true)
			peak_record_table_reflesh();
	}
}

void peak_readlist_back_func(void)
{
	peak_filename_bg_clear();
	spec_peak_filename_table_hidden(true);
	peak_filename_row_index = 1;
	spec_recovery_edit_bg_color();
}

//------------------------------------------------------
void spec_peak_freqgap_func(void)
{
	centerspan_setting_fault_handler();
	init_lab_set_step(lab_inchart_peakfreqgap_val,&style_inchart_peakfreqgap_val);
	lv_obj_set_hidden(lab_inchart_peakfreqgap,false);
	lv_obj_set_hidden(lab_inchart_peakfreqgap_val,false);
	spec_edit_flag = 23;
	fresh_inchart_param_pos();
}

void exit_peakfreqgap_lab_set_text(uint32_t mult)
{
//	uint32_t backup_freqgap = peak_freq_gap;

	peak_freqgap_limit(mult);
	spec_peak_freqgap_display();

	style_inchart_peakfreqgap_val.body.main_color = LV_COLOR_BLACK;
	style_inchart_peakfreqgap_val.body.grad_color = LV_COLOR_BLACK;
	style_inchart_peakfreqgap_val.text.color = LV_COLOR_WHITE;
	lab_current = NULL;
//	if(backup_freqgap != peak_freq_gap)
//	{
//		peak_record_clear();
//	}
	spec_edit_flag_clear();
}

void spec_peakfreqgap_add(void)
{
//	uint32_t backup_freqgap = peak_freq_gap;
	peak_freq_gap = peak_freq_gap + 1000;
	if(peak_freq_gap > PEAK_FREQGAP_MAX)
	{
		debug("error:gap overflow!\n");
		peak_freq_gap = PEAK_FREQGAP_MAX;
	}
	else if(peak_freq_gap < FREQ_STEP_MIN)
	{
		debug("error:gap overflow!\n");
		peak_freq_gap = FREQ_STEP_MIN;
	}
	spec_peak_freqgap_display();
//	if(backup_freqgap != peak_freq_gap)
//	{
//		peak_record_clear();
//	}
}
void spec_peakfreqgap_sub(void)
{
//	uint32_t backup_freqgap = peak_freq_gap;
	peak_freq_gap = peak_freq_gap - 1000;
	if(peak_freq_gap > PEAK_FREQGAP_MAX)
	{
		debug("error:gap overflow!\n");
		peak_freq_gap = PEAK_FREQGAP_MAX;
	}
	else if(peak_freq_gap < FREQ_STEP_MIN)
	{
		debug("error:gap overflow!\n");
		peak_freq_gap = FREQ_STEP_MIN;
	}
	spec_peak_freqgap_display();
//	if(backup_freqgap != peak_freq_gap)
//	{
//		peak_record_clear();
//	}
}


//------------highoccuset--------------------------------------
static void peak_OFH_limit(void)
{
	uint8_t j = 0;
	if(lab_current == NULL)
		return;
	const char * a_step = lv_label_get_text(lab_current);

	while(a_step[j] != '\0' )
	{
		if(a_step[j] == '.' && a_step[j+1] == '\0')
		{
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, "0");	//add char '0' if the tail is '.'
			break;
		}
		else
		{
			j++;
		}
	}
	double ofh_temp = atof(a_step);
	if(ofh_temp > 100)	//>100%
	{
		debug("error:OFH overflow!\n");
		peak_occufilter_h = 100;
	}
	else if(ofh_temp < peak_occufilter_l)
	{
		debug("error:OFH overflow!\n");
		peak_occufilter_h = peak_occufilter_l;
	}
	else
	{
		peak_occufilter_h = ofh_temp;
		debug("peak_occufilter_h = %d%%\n",peak_occufilter_h);
	}
}
void spec_peak_highoccuset_func(void)
{
	centerspan_setting_fault_handler();
	init_lab_set_step(lab_inchart_peakOFH_val,&style_inchart_peakOFH_val);
	lv_obj_set_hidden(lab_inchart_peakOFH,false);
	lv_obj_set_hidden(lab_inchart_peakOFH_val,false);
	occufilter_rainbow_hidden(false);
	spec_edit_flag = 35;
	fresh_inchart_param_pos();
}

void exit_peakOFH_lab_set_text(void)
{
	peak_OFH_limit();
	spec_peak_highoccuset_display();

	style_inchart_peakOFH_val.body.main_color = LV_COLOR_BLACK;
	style_inchart_peakOFH_val.body.grad_color = LV_COLOR_BLACK;
	style_inchart_peakOFH_val.text.color = LV_COLOR_WHITE;
	lab_current = NULL;
	spec_edit_flag_clear();
	occufilter_rainbow_color_refresh();
}

void spec_peakOFH_add(void)
{
	peak_occufilter_h = peak_occufilter_h + 1;
	if(peak_occufilter_h > 100)
	{
		debug("error:OFH overflow!\n");
		peak_occufilter_h = 100;
	}
	else if(peak_occufilter_h < peak_occufilter_l)
	{
		debug("error:OFH overflow!\n");
		peak_occufilter_h = peak_occufilter_l;
	}
	spec_peak_highoccuset_display();
	occufilter_rainbow_color_refresh();
}
void spec_peakOFH_encode_add(void)
{
	peak_occufilter_h = peak_occufilter_h + 0.01;
	if(peak_occufilter_h > 100)
	{
		debug("error:OFH overflow!\n");
		peak_occufilter_h = 100;
	}
	else if(peak_occufilter_h < peak_occufilter_l)
	{
		debug("error:OFH overflow!\n");
		peak_occufilter_h = peak_occufilter_l;
	}
	spec_peak_highoccuset_display();
	occufilter_rainbow_color_refresh();
}
void spec_peakOFH_sub(void)
{
	peak_occufilter_h = peak_occufilter_h - 1;
	if(peak_occufilter_h > 100)
	{
		debug("error:OFH overflow!\n");
		peak_occufilter_h = 100;
	}
	else if(peak_occufilter_h <= peak_occufilter_l)
	{
		debug("error:OFH overflow!\n");
		peak_occufilter_h = peak_occufilter_l;
	}
	spec_peak_highoccuset_display();
	occufilter_rainbow_color_refresh();
}
void spec_peakOFH_encode_sub(void)
{
	peak_occufilter_h = peak_occufilter_h - 0.01;
	if(peak_occufilter_h > 100)
	{
		debug("error:OFH overflow!\n");
		peak_occufilter_h = 100;
	}
	else if(peak_occufilter_h <= peak_occufilter_l)
	{
		debug("error:OFH overflow!\n");
		peak_occufilter_h = peak_occufilter_l;
	}
	spec_peak_highoccuset_display();
	occufilter_rainbow_color_refresh();
}
//------------lowoccuset--------------------------------------
static void peak_OFL_limit(void)
{
	uint8_t j = 0;
	if(lab_current == NULL)
		return;
	const char * a_step = lv_label_get_text(lab_current);

	while(a_step[j] != '\0' )
	{
		if(a_step[j] == '.' && a_step[j+1] == '\0')
		{
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, "0");	//add char '0' if the tail is '.'
			break;
		}
		else
		{
			j++;
		}
	}
	double ofl_temp = atof(a_step);
	if(ofl_temp > peak_occufilter_h)	//>100%
	{
		debug("error:OFL overflow!\n");
		peak_occufilter_l = peak_occufilter_h;
	}
	else if(ofl_temp <= 0)
	{
		debug("error:OFH overflow!\n");
		peak_occufilter_l = 0;
	}
	else
	{
		peak_occufilter_l = ofl_temp;
		debug("peak_occufilter_l = %d%%\n",peak_occufilter_l);
	}
}
void spec_peak_lowoccuset_func(void)
{
	centerspan_setting_fault_handler();
	init_lab_set_step(lab_inchart_peakOFL_val,&style_inchart_peakOFL_val);
	lv_obj_set_hidden(lab_inchart_peakOFL,false);
	lv_obj_set_hidden(lab_inchart_peakOFL_val,false);
	occufilter_rainbow_hidden(false);
	spec_edit_flag = 37;
	fresh_inchart_param_pos();
}

void exit_peakOFL_lab_set_text(void)
{
	peak_OFL_limit();
	spec_peak_lowoccuset_display();

	style_inchart_peakOFL_val.body.main_color = LV_COLOR_BLACK;
	style_inchart_peakOFL_val.body.grad_color = LV_COLOR_BLACK;
	style_inchart_peakOFL_val.text.color = LV_COLOR_WHITE;
	lab_current = NULL;
	spec_edit_flag_clear();
	occufilter_rainbow_color_refresh();
}

void spec_peakOFL_add(void)
{
	peak_occufilter_l = peak_occufilter_l + 1;
	if(peak_occufilter_l > peak_occufilter_h)
	{
		debug("error:OFL overflow!\n");
		peak_occufilter_l = peak_occufilter_h;
	}
	else if(peak_occufilter_l <= 0)
	{
		debug("error:OFL overflow!\n");
		peak_occufilter_l = 0;
	}
	spec_peak_lowoccuset_display();
	occufilter_rainbow_color_refresh();
}
void spec_peakOFL_encode_add(void)
{
	peak_occufilter_l = peak_occufilter_l + 0.01;
	if(peak_occufilter_l > peak_occufilter_h)
	{
		debug("error:OFL overflow!\n");
		peak_occufilter_l = peak_occufilter_h;
	}
	else if(peak_occufilter_l <= 0)
	{
		debug("error:OFL overflow!\n");
		peak_occufilter_l = 0;
	}
	spec_peak_lowoccuset_display();
	occufilter_rainbow_color_refresh();
}
void spec_peakOFL_sub(void)
{
	peak_occufilter_l = peak_occufilter_l - 1;
	if(peak_occufilter_l > peak_occufilter_h)
	{
		debug("error:OFL overflow!\n");
		peak_occufilter_l = peak_occufilter_h;
	}
	else if(peak_occufilter_l <= 0)
	{
		debug("error:OFL overflow!\n");
		peak_occufilter_l = 0;
	}
	spec_peak_lowoccuset_display();
	occufilter_rainbow_color_refresh();
}

void spec_peakOFL_encode_sub(void)
{
	peak_occufilter_l = peak_occufilter_l - 0.01;
	if(peak_occufilter_l > peak_occufilter_h)
	{
		debug("error:OFL overflow!\n");
		peak_occufilter_l = peak_occufilter_h;
	}
	else if(peak_occufilter_l <= 0)
	{
		debug("error:OFL overflow!\n");
		peak_occufilter_l = 0;
	}
	spec_peak_lowoccuset_display();
	occufilter_rainbow_color_refresh();
}
//----------------------freqround on off--------------------
void spec_peak_freqround_onoff_func(void)
{
	centerspan_setting_fault_handler();
	spec_peak_freqround_onoff_enable = !spec_peak_freqround_onoff_enable;
	if(spec_peak_freqround_onoff_enable == true)
		str_freqround_on_off_Menu.background_color_index = 4;
	else
		str_freqround_on_off_Menu.background_color_index = 0;
	fresh_inchart_param_val();
}

//----------------------freqround start freq--------------------------------
void spec_peak_startfreq_func(void)
{
	centerspan_setting_fault_handler();
	init_lab_set_step(lab_inchart_peakstartfreq_val,&style_inchart_peakstartfreq_val);
	lv_obj_set_hidden(lab_inchart_peakstartfreq,false);
	lv_obj_set_hidden(lab_inchart_peakstartfreq_val,false);
	spec_edit_flag = 39;
	fresh_inchart_param_pos();
}

void exit_peakstartfreq_lab_set_text(uint32_t mult)
{

	peak_startfreq_limit(mult);
	spec_peak_startfreq_display();

	style_inchart_peakstartfreq_val.body.main_color = LV_COLOR_BLACK;
	style_inchart_peakstartfreq_val.body.grad_color = LV_COLOR_BLACK;
	style_inchart_peakstartfreq_val.text.color = LV_COLOR_WHITE;
	lab_current = NULL;
	spec_edit_flag_clear();
}

void spec_peakstartfreq_add(void)
{
	peak_freqround_start = peak_freqround_start + 1000;
	if(peak_freqround_start > PEAK_ROUNDFREQ_START_MAX)
	{
		debug("error:start overflow!\n");
		peak_freqround_start = PEAK_ROUNDFREQ_START_MAX;
	}
	else if(peak_freqround_start < 0)
	{
		debug("error:start overflow!\n");
		peak_freqround_start = 0;
	}
	spec_peak_startfreq_display();
}
void spec_peakstartfreq_sub(void)
{
	peak_freqround_start = peak_freqround_start - 1000;
	if(peak_freqround_start > PEAK_ROUNDFREQ_START_MAX)
	{
		debug("error:start overflow!\n");
		peak_freqround_start = PEAK_ROUNDFREQ_START_MAX;
	}
	else if(peak_freqround_start < 0)
	{
		debug("error:start overflow!\n");
		peak_freqround_start = 0;
	}
	spec_peak_startfreq_display();
}

//----------------------freqround space freq--------------------------------
void spec_peak_spacefreq_func(void)
{
	centerspan_setting_fault_handler();
	init_lab_set_step(lab_inchart_peakspacefreq_val,&style_inchart_peakspacefreq_val);
	lv_obj_set_hidden(lab_inchart_peakspacefreq,false);
	lv_obj_set_hidden(lab_inchart_peakspacefreq_val,false);
	spec_edit_flag = 41;
	fresh_inchart_param_pos();
}

void exit_peakspacefreq_lab_set_text(uint32_t mult)
{

	peak_spacefreq_limit(mult);
	spec_peak_spacefreq_display();

	style_inchart_peakspacefreq_val.body.main_color = LV_COLOR_BLACK;
	style_inchart_peakspacefreq_val.body.grad_color = LV_COLOR_BLACK;
	style_inchart_peakspacefreq_val.text.color = LV_COLOR_WHITE;
	lab_current = NULL;
	spec_edit_flag_clear();
}

void spec_peakspacefreq_add(void)
{
	peak_freqround_space = peak_freqround_space + 1000;
	if(peak_freqround_space > PEAK_FREQGAP_MAX)
	{
		debug("error:start overflow!\n");
		peak_freqround_space = PEAK_FREQGAP_MAX;
	}
	else if(peak_freqround_space < FREQ_STEP_MIN)
	{
		debug("error:start overflow!\n");
		peak_freqround_space = FREQ_STEP_MIN;
	}
	spec_peak_spacefreq_display();
}
void spec_peakspacefreq_sub(void)
{
	peak_freqround_space = peak_freqround_space - 1000;
	if(peak_freqround_space > PEAK_FREQGAP_MAX)
	{
		debug("error:start overflow!\n");
		peak_freqround_space = PEAK_FREQGAP_MAX;
	}
	else if(peak_freqround_space < FREQ_STEP_MIN)
	{
		debug("error:start overflow!\n");
		peak_freqround_space = FREQ_STEP_MIN;
	}
	spec_peak_spacefreq_display();
}
//----------------------freqround end-----------------

//----------------occurrence probability----------------------
/**
 * @brief create trace array one-way loop list,list head -> str_plot_array
 */
peak_occur_prob_list * create_occur_prob_array_list(void)
{
	peak_occur_prob_list * p_head = (peak_occur_prob_list *)malloc(sizeof(peak_occur_prob_list));
	if(p_head == NULL)	return NULL;

	p_head->next = NULL;
	peak_occur_prob_list_cnt++;
	p_head->occur_freq = peak_occur_per_frame.peak_freq_per_frame[0];
	p_head->occur_amp = peak_occur_per_frame.peak_amp_per_frame[0];
	p_head->occur_cnted_flag = 0;
	p_head->occur_cnt = 0;
	p_head->total_cnt = 0;
	p_head->occcur_totalcnt_ignore = 0;

	struct timeval tv;
	gettimeofday(&tv,NULL);
	p_head->occur_start_time = tv.tv_sec;
//	debug("occu_freq=%ld Hz,start_time=%ld sec\n",p_head->occur_freq, p_head->occur_start_time);
	p_head->occur_off_time = 0;
	p_head->occur_offaccum_time = 0;
	return p_head;
}
/**
 * @brief add tail on the list,list head -> str_plot_array
 * @param trace_plot_array:it was added content on the add node
 */
static void addtail_occur_prob_array_list(peak_occur_prob_list * pHead, int64_t occu_freq, float occu_amp)
{
	peak_occur_prob_list * p_new = NULL;
	peak_occur_prob_list * temp_pPoll = pHead;
	p_new = (peak_occur_prob_list *)malloc(sizeof(peak_occur_prob_list));
	if (p_new == NULL)	return;

	while (temp_pPoll->next != NULL)
	{
		temp_pPoll = temp_pPoll->next;
	}
	temp_pPoll->next = p_new;
	p_new->next = NULL;
	peak_occur_prob_list_cnt++;
	p_new->occur_freq = occu_freq;
	p_new->occur_amp = occu_amp;
	p_new->occur_cnt = 1;
	p_new->total_cnt = 0;
	p_new->occur_cnted_flag = 1;
	p_new->occcur_totalcnt_ignore = 0;

	struct timeval tv;
	gettimeofday(&tv,NULL);
	p_new->occur_start_time = tv.tv_sec;
//	debug("occu_freq=%ld Hz,start_time=%ld sec\n",p_new->occur_freq, p_new->occur_start_time);
	p_new->occur_off_time = 0;
	p_new->occur_offaccum_time = 0;
}
/**
 * @brief add tail on the list,list head -> str_plot_array
 * @param trace_plot_array:it was deleted content on the delete node
 */
static peak_occur_prob_list *  del_occur_prob_array_list(peak_occur_prob_list * pHead)
{
	peak_occur_prob_list * temp_p;
	peak_occur_prob_list * temp_pPoll = pHead;
	while (pHead->next != NULL)
	{
		while(temp_pPoll->next->next != NULL)
			temp_pPoll = temp_pPoll->next;
		//loop delete list tail
		temp_p = temp_pPoll->next;
		temp_pPoll->next = NULL;
		free(temp_p);
		temp_pPoll = pHead;
	}
	free(pHead);
	pHead = NULL;
	peak_occur_prob_list_cnt = 0;
	return NULL;
}
peak_occur_prob_list * peak_delete_occur_prob_list(peak_occur_prob_list * pHead)
{
	if(pHead != NULL)
	{
		pHead = del_occur_prob_array_list(pHead);
		debug("delete occur prob list\n");
	}
	return pHead;
}

void peak_occurrence_probability_counter(float threshold_dBm)
{
	uint16_t i;
	uint8_t occur_flag;
	if(occur_prob_array_list_head == NULL && peak_occur_per_frame.peak_freq_per_frame[0] != 0 && peak_occur_per_frame.peak_amp_per_frame[0] > threshold_dBm)
	{
		occur_prob_array_list_head = create_occur_prob_array_list();
	}
	if(occur_prob_array_list_head == NULL)	return;

	occur_prob_list_poll = occur_prob_array_list_head;
	while(occur_prob_list_poll != NULL)
	{
		occur_prob_list_poll->occur_cnted_flag = 0;
		occur_prob_list_poll = occur_prob_list_poll->next;
	}

	//occur counter
	for(i=0; i<pl_index_per_frame; i++)
	{
		occur_prob_list_poll = occur_prob_array_list_head;
		occur_flag = 0;
		while(1)
		{
			if(peak_occur_per_frame.peak_freq_per_frame[i] != 0 )
			{
				if(labs(peak_occur_per_frame.peak_freq_per_frame[i] - occur_prob_list_poll->occur_freq) < peak_freq_gap)
				{
					if(occur_prob_list_poll->occur_cnted_flag == 0)
					{
						occur_prob_list_poll->occur_cnt++;
						occur_prob_list_poll->occur_cnted_flag = 1;
						occur_prob_list_poll->occcur_totalcnt_ignore = 0;
					}
					occur_flag = 1;
					if(peak_occur_per_frame.peak_amp_per_frame[i] > occur_prob_list_poll->occur_amp)
					{
						occur_prob_list_poll->occur_amp = peak_occur_per_frame.peak_amp_per_frame[i];
						occur_prob_list_poll->occur_freq = peak_occur_per_frame.peak_freq_per_frame[i];
					}
					break;
				}
			}
			if(occur_prob_list_poll->next == NULL)
				break;
			occur_prob_list_poll = occur_prob_list_poll->next;
		}
		if(occur_flag == 0)
		{
			addtail_occur_prob_array_list(occur_prob_array_list_head, peak_occur_per_frame.peak_freq_per_frame[i], peak_occur_per_frame.peak_amp_per_frame[i]);
		}
	}
	//total counter
	occur_prob_list_poll = occur_prob_array_list_head;
	while(1)
	{
		if(occur_prob_list_poll->occcur_totalcnt_ignore == 0)
			occur_prob_list_poll->total_cnt++;

		if(occur_prob_list_poll->next == NULL)
			break;
		occur_prob_list_poll = occur_prob_list_poll->next;
	}

	//printf_str peak_list occurrence probability
	struct timeval tv;
	gettimeofday(&tv,NULL);
	for(i=0; i<SPEC_PEAKLIST_NUM200; i++)
	{
		occur_prob_list_poll = occur_prob_array_list_head;
		if(peak_record200.freq[i] == 0 && peak_record200.amp[i] == SPEC_PEAKLIST_AMP_INF)
			break;
		while(1)
		{
			if(peak_record200.freq[i] == occur_prob_list_poll->occur_freq)
			{
				peak_record200.occur_prob[i] = (float)occur_prob_list_poll->occur_cnt/occur_prob_list_poll->total_cnt * 100;
				peak_record200.occur_start_time[i] = occur_prob_list_poll->occur_start_time;
				peak_record200.occur_end_time[i] = tv.tv_sec;
				peak_record200.occur_offaccum_time[i] = occur_prob_list_poll->occur_offaccum_time;
				peak_record200.monitor_time[i] = (peak_record200.occur_end_time[i] - peak_record200.occur_start_time[i] - peak_record200.occur_offaccum_time[i]);
				if(peak_record200.monitor_time[i] < 0)
					peak_record200.monitor_time[i] = 0;
				break;
			}
			if(occur_prob_list_poll->next == NULL)
				break;
			occur_prob_list_poll = occur_prob_list_poll->next;
		}
	}

//	if(b_peak_list_read_display == false)
//		{
//			for(i=0; i<10; i++)
//			{
//				peak_record.occur_prob[i] = peak_record200.occur_prob[i];
//				peak_record.monitor_time[i] = peak_record200.monitor_time[i];
//			}
//		}
}

static void peak_get_occur_off_time_stamp(void)
{
	struct timeval tv;

	if(occur_prob_array_list_head == NULL)
		return;
	gettimeofday(&tv,NULL);
	occur_prob_list_poll = occur_prob_array_list_head;
	while(1)
	{
		occur_prob_list_poll->occur_off_time = tv.tv_sec;
//		debug("occu_freq=%ld Hz,off_time=%ldsec\n",occur_prob_list_poll->occur_freq, occur_prob_list_poll->occur_off_time);
		if(occur_prob_list_poll->next == NULL)
			break;
		occur_prob_list_poll = occur_prob_list_poll->next;
	}
}

static void peak_get_occur_off_time_accum(void)
{
	struct timeval tv;

	if(occur_prob_array_list_head == NULL)
		return;
	gettimeofday(&tv,NULL);
	occur_prob_list_poll = occur_prob_array_list_head;
	while(1)
	{
		occur_prob_list_poll->occur_offaccum_time += tv.tv_sec - occur_prob_list_poll->occur_off_time;
//		debug("occu_freq=%ld Hz,offaccum_time=%dsec\n",occur_prob_list_poll->occur_freq, occur_prob_list_poll->occur_offaccum_time);
		occur_prob_list_poll->occur_off_time = 0;
		if(occur_prob_list_poll->next == NULL)
			break;
		occur_prob_list_poll = occur_prob_list_poll->next;
	}
}

//static void peak_get_occur_end_time_stamp(void)
//{
//	struct timeval tv;
//
//	if(occur_prob_array_list_head == NULL)
//		return;
//	gettimeofday(&tv,NULL);
//	occur_prob_list_poll = occur_prob_array_list_head;
//	while(1)
//	{
//		occur_prob_list_poll->occur_end_time = tv.tv_sec;
////		debug("occu_freq=%ld Hz,end_time=%ldsec\n",occur_prob_list_poll->occur_freq, occur_prob_list_poll->occur_end_time);
//		if(occur_prob_list_poll->next == NULL)
//			break;
//		occur_prob_list_poll = occur_prob_list_poll->next;
//	}
//}

//static lv_style_t style_bg;
//static lv_style_t style_indic;
//static lv_style_t style_knob;
//-----------------------occupancy filter--------------------
void spec_peak_occurfilter_onoff_func(void)
{
	centerspan_setting_fault_handler();
	peak_occufilter_onoff_enable = !peak_occufilter_onoff_enable;
	fresh_inchart_param_val();
	if(peak_occufilter_onoff_enable == true)
	{
		str_occufilter_filtermid_Menu.background_color_index = 4;
		occufilter_rainbow_hidden(false);
	}
	else
	{
		str_occufilter_filtermid_Menu.background_color_index = 0;
		occufilter_rainbow_hidden(true);
	}
	occufilter_rainbow_color_refresh();

//	void rgb_rainbow_create(void);
//    rgb_rainbow_create();
}
void spec_peak_filter_midorside_func(void)
{
	peak_occufilter_mid_enable = !peak_occufilter_mid_enable;
	occufilter_rainbow_color_refresh();
}


static void occufilter_rainbow_color_refresh(void)
{
	int8_t i=0;
	if(peak_occufilter_onoff_enable == true)
	{
		if(peak_occufilter_mid_enable == true)
		{
			for(i=0; i<peak_occufilter_l; i++)
			{
				lv_obj_set_hidden(peak_occur_rainbow.line[i*2],true);
				lv_obj_set_hidden(peak_occur_rainbow.line[i*2+1],true);
			}
			for(; i<peak_occufilter_h; i++)
			{
				lv_obj_set_hidden(peak_occur_rainbow.line[i*2],false);
				lv_obj_set_hidden(peak_occur_rainbow.line[i*2+1],false);
				lv_line_set_points(peak_occur_rainbow.line[i*2], peak_occur_rainbow.line_points[i*2], 2);
				lv_line_set_points(peak_occur_rainbow.line[i*2+1], peak_occur_rainbow.line_points[i*2+1], 2);
			}
			for(; i<100; i++)
			{
				lv_obj_set_hidden(peak_occur_rainbow.line[i*2],true);
				lv_obj_set_hidden(peak_occur_rainbow.line[i*2+1],true);
			}
		}
		else
		{
			for(i=0; i<peak_occufilter_l; i++)
			{
				lv_obj_set_hidden(peak_occur_rainbow.line[i*2],false);
				lv_obj_set_hidden(peak_occur_rainbow.line[i*2+1],false);
				lv_line_set_points(peak_occur_rainbow.line[i*2], peak_occur_rainbow.line_points[i*2], 2);
				lv_line_set_points(peak_occur_rainbow.line[i*2+1], peak_occur_rainbow.line_points[i*2+1], 2);
			}
			for(; i<peak_occufilter_h; i++)
			{
				lv_obj_set_hidden(peak_occur_rainbow.line[i*2],true);
				lv_obj_set_hidden(peak_occur_rainbow.line[i*2+1],true);
			}
			for(; i<100; i++)
			{
				lv_obj_set_hidden(peak_occur_rainbow.line[i*2],false);
				lv_obj_set_hidden(peak_occur_rainbow.line[i*2+1],false);
				lv_line_set_points(peak_occur_rainbow.line[i*2], peak_occur_rainbow.line_points[i*2], 2);
				lv_line_set_points(peak_occur_rainbow.line[i*2+1], peak_occur_rainbow.line_points[i*2+1], 2);
			}
		}
	}
}

void occufilter_rainbow_hidden(bool hidden)
{
	uint8_t i;
	if(hidden ==true)
	{
		lv_obj_set_hidden(peak_occur_rainbow.line_boder,true);
		for(i=0; i<RAINBOW_H; i++)
		{
			lv_obj_set_hidden(peak_occur_rainbow.line[i],true);
		}
	}
	else
	{
		lv_obj_set_hidden(peak_occur_rainbow.line_boder,false);
		occufilter_rainbow_color_refresh();
	}
}
void occufilter_rainbow_init(void)
{
	uint8_t i;
	//create raibow border line
	peak_occur_rainbow.line_boder = lv_line_create(spec_chart,NULL);
	lv_style_copy(&peak_occur_rainbow.line_boder_style, &lv_style_plain);
	peak_occur_rainbow.line_boder_style.line.width = 1;
	peak_occur_rainbow.line_boder_style.line.color = LV_COLOR_GRAY;
	lv_obj_set_style(peak_occur_rainbow.line_boder, &peak_occur_rainbow.line_boder_style);
	peak_occur_rainbow.line_boder_points[0].x = RAINBOW_START_POS_X;
	peak_occur_rainbow.line_boder_points[0].y = RAINBOW_START_POS_Y;
	peak_occur_rainbow.line_boder_points[1].x = RAINBOW_START_POS_X;
	peak_occur_rainbow.line_boder_points[1].y = RAINBOW_START_POS_Y - RAINBOW_H + 1;
	peak_occur_rainbow.line_boder_points[2].x = RAINBOW_START_POS_X + RAINBOW_W;
	peak_occur_rainbow.line_boder_points[2].y = RAINBOW_START_POS_Y - RAINBOW_H + 1;
	peak_occur_rainbow.line_boder_points[3].x = RAINBOW_START_POS_X + RAINBOW_W;
	peak_occur_rainbow.line_boder_points[3].y = RAINBOW_START_POS_Y;
	peak_occur_rainbow.line_boder_points[4].x = RAINBOW_START_POS_X;
	peak_occur_rainbow.line_boder_points[4].y = RAINBOW_START_POS_Y;
	lv_line_set_points(peak_occur_rainbow.line_boder, peak_occur_rainbow.line_boder_points, 5);
	//create raibow line
	for(i=0; i<RAINBOW_H; i++)
	{
		peak_occur_rainbow.line[i] = lv_line_create(spec_chart,NULL);
		lv_style_copy(&peak_occur_rainbow.line_style[i], &lv_style_plain);
		peak_occur_rainbow.line_style[i].line.width = 1;
		peak_occur_rainbow.line_style[i].line.color = (lv_color_t)occu_rainbow[i];
		lv_obj_set_style(peak_occur_rainbow.line[i], &peak_occur_rainbow.line_style[i]);
		peak_occur_rainbow.line_points[i][0].x = RAINBOW_START_POS_X;
		peak_occur_rainbow.line_points[i][0].y = RAINBOW_START_POS_Y - i;
		peak_occur_rainbow.line_points[i][1].x = RAINBOW_START_POS_X + RAINBOW_W;
		peak_occur_rainbow.line_points[i][1].y = RAINBOW_START_POS_Y - i;
		lv_line_set_points(peak_occur_rainbow.line[i], peak_occur_rainbow.line_points[i], 2);
	}
}

//--------HLStoRGB-----test----------
static double HLS2RGBvalue(double n1,double n2, double hue)
{
    if(hue > 360)
        hue -= 360;
    else if(hue < 0)
        hue += 360;
    if(hue < 60)
        return n1+(n2-n1)*hue/60;
    else if(hue < 180)
        return n2;
    else if(hue < 240)
        return n1+(n2-n1)*(240-hue)/60;
    else
        return n1;
}
//HSL--H是色相(0到360度）,S是饱和度（0到1）,L是亮度（0到1）
static void HLS2RGB( uint8_t *r, uint8_t *g, uint8_t *b, double h, double l, double s)
{
    double cmax,cmin;

    if(l <= 0.5)
        cmax = l*(1+s);
    else
        cmax = l*(1-s)+s;
    cmin = 2*l-cmax;

    if(s == 0){
        *r = *g = *b = l*255;
    }else{
        *r = HLS2RGBvalue(cmin,cmax,h+120)*255;
        *g = HLS2RGBvalue(cmin,cmax,h)*255;
        *b = HLS2RGBvalue(cmin,cmax,h-120)*255;
    }
}
//use 0~280度
void rgb_rainbow_create(void)
{
	uint8_t i;
	uint8_t temp_r,temp_g,temp_b;
	for(i=0; i<200; i++)
	{
		HLS2RGB( &temp_r, &temp_g, &temp_b,1.407*(float)(199-i), 0.5, 1);	//280/199 = 1.407
		occu_rainbow[i] = (uint32_t)(temp_r<<16) | (uint32_t)(temp_g<<8) | (temp_b);
		if(i%10 == 0)
			printf_str("\n");
		printf_str("0x%08x,",occu_rainbow[i]);
	}
}
//--------HLStoRGB-----test----------
















