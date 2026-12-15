

#include <stdlib.h>
#include <math.h>
#include "../common/common.h"
#include "app_spec.h"
#include "spec_menuBar.h"
#include "spec_display.h"
#include "spec_field.h"
#include "dotted_line.h"
#include "spec_obw.h"

bool spec_meas_obw_enable = false;

plot_arrayStr * str_obw_array;	//amp:linear unit
_spec_obw_data_str spec_obw_data_str;
str_dotted_line obw_meas_low_verline;
str_dotted_line obw_meas_up_verline;

static lv_style_t style_spec_obw_lab_name;
static lv_style_t style_spec_obw_lab_val;

static lv_obj_t * spec_obw_occbw;
static lv_obj_t * spec_obw_occbw_val;
static lv_obj_t * spec_obw_bwcenter;
static lv_obj_t * spec_obw_bwcenter_val;



static void label_freq_auto_unit_judge(lv_obj_t * lab, int64_t i_freq)
{
	double f_temp;
	char str_mrk_freq[18];	//[17]='\0'

	if(i_freq >= 1000000000)
	{
		f_temp = (double)i_freq/1000000000;
		if(i_freq%1000000000 == 0)
			sprintf(str_mrk_freq,"%.9f",f_temp);
		else if(i_freq%100000000 == 0)
			sprintf(str_mrk_freq,"%.9f",f_temp);
		else if(i_freq%10000000 == 0)
			sprintf(str_mrk_freq,"%.9f",f_temp);
		else if(i_freq%1000000 == 0)
			sprintf(str_mrk_freq,"%.9f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(str_mrk_freq,"%.9f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(str_mrk_freq,"%.9f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(str_mrk_freq,"%.9f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(str_mrk_freq,"%.9f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(str_mrk_freq,"%.9f",f_temp);
		else
			sprintf(str_mrk_freq,"%.9f",f_temp);
		lv_label_set_text(lab, str_mrk_freq);
		lv_label_ins_text(lab,LV_LABEL_POS_LAST," GHz");
	}
	else if(i_freq >= 1000000)
	{
		f_temp = (double)i_freq/1000000;
		if(i_freq%1000000 == 0)
			sprintf(str_mrk_freq,"%.6f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(str_mrk_freq,"%.6f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(str_mrk_freq,"%.6f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(str_mrk_freq,"%.6f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(str_mrk_freq,"%.6f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(str_mrk_freq,"%.6f",f_temp);
		else
			sprintf(str_mrk_freq,"%.6f",f_temp);
		lv_label_set_text(lab, str_mrk_freq);
		lv_label_ins_text(lab,LV_LABEL_POS_LAST," MHz");
	}
	else
	{
		f_temp = (double)i_freq/1000;

		if(i_freq%1000 == 0)
			sprintf(str_mrk_freq,"%.3f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(str_mrk_freq,"%.3f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(str_mrk_freq,"%.3f",f_temp);
		else
			sprintf(str_mrk_freq,"%.3f",f_temp);
		lv_label_set_text(lab, str_mrk_freq);
		lv_label_ins_text(lab,LV_LABEL_POS_LAST," kHz");
	}
}

static void spec_obw_style_init(void)
{
	lv_style_copy(&style_spec_meas_disbk_obj, &lv_style_plain);	//label bk object style
	style_spec_meas_disbk_obj.body.shadow.width = 1;
	style_spec_meas_disbk_obj.body.main_color = LV_COLOR_BLACK;
	style_spec_meas_disbk_obj.body.grad_color = LV_COLOR_BLACK;
	style_spec_meas_disbk_obj.body.shadow.color = LV_COLOR_GRAY;
	style_spec_meas_disbk_obj.body.border.color = LV_COLOR_GRAY;
	style_spec_meas_disbk_obj.body.border.opa = LV_OPA_100;
	style_spec_meas_disbk_obj.body.border.width = 3;
	style_spec_meas_disbk_obj.line.opa = LV_OPA_100;

	lv_style_copy(&style_spec_obw_lab_name, &lv_style_plain);	//label name style
	style_spec_obw_lab_name.text.font = LV_FONT_DEFAULT;
	style_spec_obw_lab_name.text.letter_space = 2;
	style_spec_obw_lab_name.text.line_space = 1;
	style_spec_obw_lab_name.text.color = LV_COLOR_WHITE;
	style_spec_obw_lab_name.body.empty = true;
	style_spec_obw_lab_name.body.main_color = LV_COLOR_BLACK;
	style_spec_obw_lab_name.body.grad_color = LV_COLOR_BLACK;
	style_spec_obw_lab_name.body.border.opa = LV_OPA_100;
	style_spec_obw_lab_name.body.border.width = 1;
	style_spec_obw_lab_name.body.padding.hor = 3;
	style_spec_obw_lab_name.body.padding.ver = 3;
	style_spec_obw_lab_name.body.radius = 3;

	lv_style_copy(&style_spec_obw_lab_val, &lv_style_plain);	//label value style
	style_spec_obw_lab_val.text.font = &kcfont24equaldgt;
	style_spec_obw_lab_val.text.letter_space = 2;
	style_spec_obw_lab_val.text.line_space = 1;
	style_spec_obw_lab_val.text.color = LV_COLOR_WHITE;
	style_spec_obw_lab_val.body.empty = true;
	style_spec_obw_lab_val.body.main_color = LV_COLOR_BLACK;
	style_spec_obw_lab_val.body.grad_color = LV_COLOR_BLACK;
	style_spec_obw_lab_val.body.border.opa = LV_OPA_100;
	style_spec_obw_lab_val.body.border.width = 1;
	style_spec_obw_lab_val.body.padding.hor = 3;
	style_spec_obw_lab_val.body.padding.ver = 3;
	style_spec_obw_lab_val.body.radius = 3;

}


void spec_meas_obw_init(void)
{
	if(spec_meas_disbk_obj != NULL)	return;

	spec_obw_style_init();

	spec_meas_disbk_obj = lv_obj_create(app_father_obj_lab, NULL);
	lv_obj_set_size(spec_meas_disbk_obj, CHART_WIDTH, CHART_HEIGHT - spec_chart_height);
	lv_obj_set_pos(spec_meas_disbk_obj,0,spec_chart_height + 30);
	lv_obj_set_style(spec_meas_disbk_obj,&style_spec_meas_disbk_obj);

	spec_obw_occbw = lv_label_create(spec_meas_disbk_obj, NULL);
	lv_obj_set_pos(spec_obw_occbw, 10,10);
	lv_label_set_style(spec_obw_occbw,&style_spec_obw_lab_name);
	lv_label_set_text(spec_obw_occbw, "Occupied Bandwidth");

	spec_obw_occbw_val = lv_label_create(spec_meas_disbk_obj, NULL);
	lv_obj_set_pos(spec_obw_occbw_val, 10,40);
	lv_label_set_style(spec_obw_occbw_val, &style_spec_obw_lab_val);
	lv_label_set_text(spec_obw_occbw_val, "14.444444 MHz");

	spec_obw_bwcenter = lv_label_create(spec_meas_disbk_obj, NULL);
	lv_obj_set_pos(spec_obw_bwcenter, 410,10);
	lv_label_set_style(spec_obw_bwcenter,&style_spec_obw_lab_name);
	lv_label_set_text(spec_obw_bwcenter, "Bandwidth Center");

	spec_obw_bwcenter_val = lv_label_create(spec_meas_disbk_obj, NULL);
	lv_obj_set_pos(spec_obw_bwcenter_val, 410,40);
	lv_label_set_style(spec_obw_bwcenter_val, &style_spec_obw_lab_val);
	lv_label_set_text(spec_obw_bwcenter_val, "950.012345 MHz");

	init_dotted_line(&obw_meas_low_verline, LV_COLOR_RED, 15, 5, spec_chart_height, false, 0, 0, "O1", 6, true);
	init_dotted_line(&obw_meas_up_verline, LV_COLOR_RED, 15, 5, spec_chart_height, false, 0, 0, "O2", 6, true);

	if(str_obw_array == NULL)
	{
		str_obw_array = (plot_arrayStr *)malloc(sizeof(plot_arrayStr));
		debug("str_obw_array malloc\n");
	}
}

void spec_meas_obw_deinit(void)
{
	if(spec_meas_disbk_obj == NULL)	return;

	lv_obj_del(spec_meas_disbk_obj);
	spec_meas_disbk_obj = NULL;
	delete_dotted_line(&obw_meas_low_verline);
	delete_dotted_line(&obw_meas_up_verline);
//	free(str_obw_array);
}


void spec_meas_obw_cal(void)
{
	uint16_t i;
	float low_sum = 0;
	float up_sum = 0;

	spec_obw_data_str.total_power = 0;
	spec_obw_data_str.upper_power = 0;
	spec_obw_data_str.lower_power = 0;

	for(i=0; i<CHART_WIDTH; i++)
	{
		str_obw_array->amp[i*2] = pow(10,(str_plot_array->amp[i*2])/10);
		str_obw_array->freq[i] = str_plot_array->freq[i];

		spec_obw_data_str.total_power += str_obw_array->amp[i*2];

//		debug("str_obw_array->amp[%d] = %f\n", i*2, str_obw_array->amp[i*2]);
	}
	spec_obw_data_str.lower_power = spec_obw_data_str.total_power * 0.01;
	spec_obw_data_str.upper_power = spec_obw_data_str.total_power - spec_obw_data_str.lower_power;
//	debug("total power = %f\n",spec_obw_data_str.total_power);
//	debug("lower power = %f\n",spec_obw_data_str.lower_power);
//	debug("upper power = %f\n",spec_obw_data_str.upper_power);

	i = 0;
	while(up_sum < spec_obw_data_str.upper_power && i < 799)
	{
		up_sum += str_obw_array->amp[i*2];
		i++;
	}
	spec_obw_data_str.upper_freq = str_obw_array->freq[i];
	spec_obw_data_str.upper_freq_posx = i;
	i = 0;
	while(low_sum < spec_obw_data_str.lower_power  && i < 798)
	{
		low_sum += str_obw_array->amp[i*2];
		i++;
	}
	spec_obw_data_str.lower_freq = str_obw_array->freq[i];
	spec_obw_data_str.lower_freq_posx = i;

	spec_obw_data_str.obw_bw_freq = spec_obw_data_str.upper_freq - spec_obw_data_str.lower_freq;
	spec_obw_data_str.obw_center_freq = str_obw_array->freq[spec_obw_data_str.lower_freq_posx + (spec_obw_data_str.upper_freq_posx - spec_obw_data_str.lower_freq_posx) / 2];

//	debug("lower_freq = %ld,posx = %d\n",spec_obw_data_str.lower_freq,spec_obw_data_str.lower_freq_posx);
//	debug("upper_freq = %ld,posx = %d\n",spec_obw_data_str.upper_freq,spec_obw_data_str.upper_freq_posx);
//	debug("Occupled bandwidth = %ld\n",spec_obw_data_str.obw_bw_freq);

	label_freq_auto_unit_judge(spec_obw_occbw_val, spec_obw_data_str.obw_bw_freq);
	label_freq_auto_unit_judge(spec_obw_bwcenter_val, spec_obw_data_str.obw_center_freq);

	draw_dotted_line(&obw_meas_low_verline, LV_COLOR_RED, spec_obw_data_str.lower_freq_posx , 0);
	draw_dotted_line(&obw_meas_up_verline, LV_COLOR_RED, spec_obw_data_str.upper_freq_posx , 0);
}





void spec_meas_obw_func(void)
{
	spec_meas_obw_enable = !spec_meas_obw_enable;
	if(spec_meas_obw_enable == true)
	{
		spec_chart_height_change(280);
		spec_meas_obw_init();

		spec_meas_obw_cal();
	}
	else
	{
		spec_meas_obw_deinit();
		spec_chart_height_change(360);
	}

}



















