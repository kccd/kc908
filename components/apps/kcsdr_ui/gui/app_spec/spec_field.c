
#include <stdlib.h>
#include <math.h>
#include "../common/common.h"
#include "app_spec.h"
#include "spec_menuBar.h"
#include "spec_display.h"
#include "spec_field.h"
#include "dotted_line.h"

LV_FONT_DECLARE(kcfont24equaldgt);

float spec_GantdB = 0;


static lv_obj_t * spec_field_unit_lab[4];
static lv_obj_t * spec_field_dBuVm_lab[4];

static 	lv_style_t style_field_lab[4];
ONOFF_flag field_onoff[4] ={OFF,OFF,OFF,OFF};
bool b_spec_field_enable = false;
extern menuStr str_mrkx_field_Menu;





static float spec_field_cal_dBmtodBuVm(float amp, int64_t freq, float GantdB)
{
	float dBuVm;

	switch(spec_unit)
	{
		case SPEC_dBm: dBuVm = amp + 77.2 + 20*log10((double)freq/1000000) - GantdB;	break;
		case SPEC_dBuV: dBuVm = amp -29.8 + 20*log10((double)freq/1000000) - GantdB;	break;	//dBm = dBuV -107
		case SPEC_dBuA: dBuVm = amp +4.2 + 20*log10((double)freq/1000000) - GantdB;	break;	//dBm = dBuA -73
		case SPEC_VOLT: dBuVm = 20*log10(amp) - 30.2 + 20*log10((double)freq/1000000) - GantdB;	break;	//uV to dBuV to dBuV/m
		case SPEC_WATT: dBuVm = 10*log10(amp) + 77.2 + 20*log10((double)freq/1000000) - GantdB;	break;	//mW to dBm to dBuV/m
		case SPEC_dBuV_m:dBuVm = amp;			break;
		case SPEC_dBW_mm:dBuVm = amp + 145.8; 	break;
		default: break;
	}

	return dBuVm;
}

void update_fieldx_dBuVm(uint8_t mrk_x, float dBm, int64_t freq, float GantdB)
{
//	if(spec_unit != SPEC_dBm)
//		return;
//	else
	{
		if(field_onoff[mrk_x] == ON)
		{
			float dBuVm;
			char str_mrk_dBuVm[11];	//[10]='\0'

			dBuVm = spec_field_cal_dBmtodBuVm(dBm, freq, GantdB);

		//	if(spec_unit == SPEC_dBm)
			{
				sprintf(str_mrk_dBuVm,"%7.2f",dBuVm);
			}
			lv_label_set_text(spec_field_dBuVm_lab[mrk_x], str_mrk_dBuVm);
		}
	}
}

static void init_fieldx_lab(uint8_t mrk_x)
{
	uint8_t i,j=0;
	if(spec_field_dBuVm_lab[mrk_x] != NULL)
		return;
	spec_field_dBuVm_lab[mrk_x] = lv_label_create(spec_chart, NULL);
	spec_field_unit_lab[mrk_x] = lv_label_create(spec_chart, NULL);

	for(i=0; i<4; i++)
	{
		lv_style_copy(&style_field_lab[i], &lv_style_plain);
		style_field_lab[i].text.font = &kcfont24equaldgt;	//kcfont24_genp,arial_18
		style_field_lab[i].text.letter_space = 1;
		style_field_lab[i].text.line_space = 1;
		switch(i)
		{
			case 0:	style_field_lab[i].text.color = LV_COLOR_MRK1;	break;
			case 1:	style_field_lab[i].text.color = LV_COLOR_MRK2;	break;
			case 2:	style_field_lab[i].text.color = LV_COLOR_MRK3;  break;
			case 3:	style_field_lab[i].text.color = LV_COLOR_MRK4;	break;
			default:break;
		}
	}
	lv_obj_set_style(spec_field_dBuVm_lab[mrk_x], &style_field_lab[mrk_x]);
	lv_obj_set_style(spec_field_unit_lab[mrk_x], &style_field_lab[mrk_x]);
	lv_label_set_text(spec_field_unit_lab[mrk_x], "dBμV/m");

	for(i=0; i<4; i++)
	{
		if(field_onoff[i] == ON)
		{
			lv_obj_set_pos(spec_field_dBuVm_lab[i],SPEC_FIELD_DBUVM_POS_X,j*24  + SPEC_MRK_POS_Y_OFFSET);
			lv_obj_set_pos(spec_field_unit_lab[i],SPEC_FIELD_UNIT_POS_X,j*24  + SPEC_MRK_POS_Y_OFFSET);
		}
		if(mrk_onoff[i] == ON)
			j++;
	}	

	update_fieldx_dBuVm(mrk_x, p_mrk_plot_array[mrk_x]->amp[((mrk_x+1)*30)<<1], p_mrk_plot_array[marker_cnt]->freq[(mrk_x+1)*30], 0);
}


void spec_field_lab_pos_refresh(void)
{
	uint8_t i,j=0;

	for(i=0; i<4; i++)
	{
		if(field_onoff[i] == ON)
		{
			lv_obj_set_pos(spec_field_dBuVm_lab[i],SPEC_FIELD_DBUVM_POS_X,j*24  + SPEC_MRK_POS_Y_OFFSET);
			lv_obj_set_pos(spec_field_unit_lab[i],SPEC_FIELD_UNIT_POS_X,j*24  + SPEC_MRK_POS_Y_OFFSET);
		}
		if(mrk_onoff[i] == ON)
			j++;
	}
}


void spec_field_alloff(void)
{
	uint8_t i;
	for(i=0; i<4; i++)
	{
		if(field_onoff[i] == ON)
		{
			lv_obj_del(spec_field_dBuVm_lab[i]);
			lv_obj_del(spec_field_unit_lab[i]);
			spec_field_dBuVm_lab[i] = NULL;
			spec_field_unit_lab[i] = NULL;
			field_onoff[i] = OFF;

		}
	}
	b_spec_field_enable = false;
	str_mrkx_field_Menu.background_color_index = 0;
	fresh_inchart_param_val();
}
void spec_mrk_field_alloff(void)
{
	spec_field_alloff();
	b_spec_field_enable = false;
	str_mrkx_field_Menu.background_color_index = 0;
}

void off_current_field(uint8_t x)
{
	if(field_onoff[x] == ON)
	{
		lv_obj_del(spec_field_dBuVm_lab[x]);
		lv_obj_del(spec_field_unit_lab[x]);
		spec_field_dBuVm_lab[x] = NULL;
		spec_field_unit_lab[x] = NULL;
		field_onoff[x] = OFF;
	}
	if(field_onoff[0] == OFF && field_onoff[1] == OFF && field_onoff[2] == OFF && field_onoff[3] == OFF)
		fresh_inchart_param_val();
}

void field_func(uint8_t x, menuStr * cur_menu)
{
	if(mrk_onoff[x] == ON)
	{
		if(field_onoff[x] == ON)
		{
			off_current_field(x);
			cur_menu->background_color_index = 0;
		}
		else
		{
			field_onoff[x] = ON;
			init_fieldx_lab(x);
			fresh_inchart_param_val();
			cur_menu->background_color_index = 4;
		}
	}
}
void on_current_field(uint8_t x)
{
	if(b_spec_field_enable == true && field_onoff[x] == OFF)
	{
		field_onoff[x] = ON;
		init_fieldx_lab(x);
		fresh_inchart_param_val();
	}
}
void mrk_field_func(void)
{
	uint8_t i;
	if(b_spec_field_enable == false)
	{
		if(mrk_onoff[0] == OFF && mrk_onoff[1] == OFF && mrk_onoff[2] == OFF && mrk_onoff[3] == OFF)
		{
			return;
		}
		//field on
		for(i=0; i<4; i++)
		{
			if(mrk_onoff[i] == ON)
			{
				field_onoff[i] = ON;
				init_fieldx_lab(i);
				fresh_inchart_param_val();
				b_spec_field_enable = true;
				str_mrkx_field_Menu.background_color_index = 4;
			}
		}
	}
	else	//field off
	{
		spec_mrk_field_alloff();
	}
}

//------------------------------------------------------
void exit_Gant_lab_set_text(bool sign_db)
{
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
	float set_gant_dB = atof(a_setval);
	if(sign_db == false)
		set_gant_dB = 0 - set_gant_dB;
	if(set_gant_dB > 50)
		set_gant_dB = 50;
	else if(set_gant_dB < -50)
		set_gant_dB = -50;
	spec_GantdB = set_gant_dB;

	char a_gant[7];
	if((int)(spec_GantdB * 100) % 10 != 0)
		sprintf(a_gant,"%.2f",spec_GantdB);
	else if((int)(spec_GantdB * 10) % 10 != 0)
		sprintf(a_gant,"%.1f",spec_GantdB);
	else
		sprintf(a_gant,"%.0f",spec_GantdB);
	lv_label_set_text(lab_inchart_Gant_val, a_gant);
	lv_label_ins_text(lab_inchart_Gant_val,LV_LABEL_POS_LAST," dB");

	style_inchart_Gant_val.body.main_color = LV_COLOR_BLACK;
	style_inchart_Gant_val.body.grad_color = LV_COLOR_BLACK;
	style_inchart_Gant_val.text.color = LV_COLOR_WHITE;
	lab_current = NULL;
}


void spec_Gant_add(void)
{
	spec_GantdB = spec_GantdB + 0.1;
	if(spec_GantdB > 50)
	{
		spec_GantdB = 50;
		return;
	}
	char a_gant[7];
	if((int)(spec_GantdB * 100) % 10 != 0)
		sprintf(a_gant,"%.2f",spec_GantdB);
	else if((int)(spec_GantdB * 10) % 10 != 0)
		sprintf(a_gant,"%.1f",spec_GantdB);
	else
		sprintf(a_gant,"%.0f",spec_GantdB);
	lv_label_set_text(lab_inchart_Gant_val, a_gant);
	lv_label_ins_text(lab_inchart_Gant_val,LV_LABEL_POS_LAST," dB");
}
void spec_Gant_sub(void)
{
	spec_GantdB = spec_GantdB - 0.1;
	if(spec_GantdB < -50)
	{
		spec_GantdB = -50;
		return;
	}
	char a_gant[7];
	if((int)(spec_GantdB * 100) % 10 != 0)
		sprintf(a_gant,"%.2f",spec_GantdB);
	else if((int)(spec_GantdB * 10) % 10 != 0)
		sprintf(a_gant,"%.1f",spec_GantdB);
	else
		sprintf(a_gant,"%.0f",spec_GantdB);
	lv_label_set_text(lab_inchart_Gant_val, a_gant);
	lv_label_ins_text(lab_inchart_Gant_val,LV_LABEL_POS_LAST," dB");
}




//------------------------------------











