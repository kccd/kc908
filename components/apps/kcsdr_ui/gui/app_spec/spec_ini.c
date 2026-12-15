
#include "../common/common.h"
#include "app_spec.h"
#include <string.h>
#include "spec_display.h"
#include "spec_ini.h"
#include "spec_field.h"
#include "semi_transparent.h"
#include "../common/statusBar.h"
#include "spec_peak_record.h"
#include "spec_constant_string.h"

static bool list_name_extract_date_to_uint64(const char *listname, uint64_t *ret_num);

char spec_peaklist_filename[10][SPEC_PEAK_LIST_NAME_STRLEN + 1];
uint32_t list_file_cnt = 0;



static bool int_cat_into_fbuffer(char * f_buffer, char * param_name, int64_t param_val)
{
	char a_param_val[50];
#if __SIZEOF_POINTER__ == 8
	sprintf(a_param_val,"%ld\r\n",param_val);
#else
	sprintf(a_param_val,"%lld\r\n",param_val);
#endif
	strcat(f_buffer,param_name);
	strcat(f_buffer,a_param_val);
	return true;
}
static bool float_cat_into_fbuffer(char * f_buffer, char * param_name, float param_val)
{
	char a_param_val[50];
	sprintf(a_param_val,"%f\r\n",param_val);
	strcat(f_buffer,param_name);
	strcat(f_buffer,a_param_val);
	return true;
}



bool spec_param_save(void)
{
	bool ret = true;
	char* file_buffer = NULL;
	FILE * file = NULL;
	char *file_path = itf_get_path_for_value();
	char file_path_name[strlen(file_path) + 32];
	snprintf(file_path_name,sizeof(file_path_name),"%sapp_spec_param.ini",file_path);
	file = fopen(file_path_name,"w");
	if(file == NULL)
	{
		return false;
	}
	else
	{
		file_buffer = (char *)malloc(2048);
		memset(file_buffer, 0, 2048);
//	notice:the write order must be the same as the read order
		int_cat_into_fbuffer(file_buffer,"spec_center =",spec_center);
		int_cat_into_fbuffer(file_buffer,"spec_span =",spec_span);
		int_cat_into_fbuffer(file_buffer,"spec_start =",spec_start);
		int_cat_into_fbuffer(file_buffer,"spec_stop =",spec_stop);
		int_cat_into_fbuffer(file_buffer,"spec_bw =",spec_bw);
		int_cat_into_fbuffer(file_buffer,"spec_rbw =",spec_rbw);
		int_cat_into_fbuffer(file_buffer,"spec_detect =",spec_detect);
		int_cat_into_fbuffer(file_buffer,"spec_trace =",spec_trace);
		float_cat_into_fbuffer(file_buffer,"spec_reflev =",spec_reflev);
		float_cat_into_fbuffer(file_buffer,"spec_dBdiv =",spec_dBdiv);
		int_cat_into_fbuffer(file_buffer,"spec_preatt =",spec_preatt);
		float_cat_into_fbuffer(file_buffer,"spec_sweeptime =",spec_sweeptime);
		int_cat_into_fbuffer(file_buffer,"spec_rbw_is_manual =",spec_rbw_is_manual);

		int_cat_into_fbuffer(file_buffer,"spec_preamp =",spec_preamp);
		float_cat_into_fbuffer(file_buffer,"spec_ref_offset =",spec_ref_offset_dB);
		int_cat_into_fbuffer(file_buffer,"b_spec_att_auto =",b_spec_att_auto);
		int_cat_into_fbuffer(file_buffer,"b_spec_amp_auto =",b_spec_amp_auto);
		int_cat_into_fbuffer(file_buffer,"b_spec_sweep_time_manual =",b_spec_sweep_time_manual);
		int_cat_into_fbuffer(file_buffer,"b_spec_sweep_single =",b_spec_sweep_single);

		int_cat_into_fbuffer(file_buffer,"b_spec_mrk_autopeak_enable =",(uint8_t)(b_spec_mrk_autopeak_enable[0] | (b_spec_mrk_autopeak_enable[1]<<1) | (b_spec_mrk_autopeak_enable[2]<<2) | (b_spec_mrk_autopeak_enable[3]<<3)));
		int_cat_into_fbuffer(file_buffer,"b_spec_step_center_div10 =",b_spec_step_center_div10);
		int_cat_into_fbuffer(file_buffer,"spec_freq_step =",spec_center_step);
		int_cat_into_fbuffer(file_buffer,"spec_freq_step_buttonindex =",semi_transp_step_win.button_index);
		int_cat_into_fbuffer(file_buffer,"b_spec_zero_span_enable =",b_spec_zero_span_enable);
		int_cat_into_fbuffer(file_buffer,"spec_trigger_mode =",spec_trigger_mode);
		float_cat_into_fbuffer(file_buffer,"spec_trig_level =",spec_trig_level);
		float_cat_into_fbuffer(file_buffer,"spec_GantdB =",spec_GantdB);
		int_cat_into_fbuffer(file_buffer,"spec_port =",spec_port);
		float_cat_into_fbuffer(file_buffer,"peak_VppdB =",peak_VppdB);
		int_cat_into_fbuffer(file_buffer,"peak_freq_gap =",peak_freq_gap);
		float_cat_into_fbuffer(file_buffer,"spec_peak_threshold =",spec_peak_threshold);
		int_cat_into_fbuffer(file_buffer,"spec_unit =",spec_unit);
		float_cat_into_fbuffer(file_buffer,"spec_reflev_dis =",spec_reflev_dis);
		int_cat_into_fbuffer(file_buffer,"mrk_onoff[0] =",mrk_onoff[0]);
		int_cat_into_fbuffer(file_buffer,"mrk_onoff[1] =",mrk_onoff[1]);
		int_cat_into_fbuffer(file_buffer,"mrk_onoff[2] =",mrk_onoff[2]);
		int_cat_into_fbuffer(file_buffer,"mrk_onoff[3] =",mrk_onoff[3]);
		int_cat_into_fbuffer(file_buffer,"mrk_xy_x[0] =",spec_mrk_xy[0].x);
		int_cat_into_fbuffer(file_buffer,"mrk_xy_x[1] =",spec_mrk_xy[1].x);
		int_cat_into_fbuffer(file_buffer,"mrk_xy_x[2] =",spec_mrk_xy[2].x);
		int_cat_into_fbuffer(file_buffer,"mrk_xy_x[3] =",spec_mrk_xy[3].x);
		int_cat_into_fbuffer(file_buffer,"b_spec_peak_record_enable =",b_spec_peak_record_enable);
		int_cat_into_fbuffer(file_buffer,"peakrecord_hidden =",spec_peakrecord_hidden);
		int_cat_into_fbuffer(file_buffer,"b_spec_step_span_div10 =",b_spec_step_span_div10);
		int_cat_into_fbuffer(file_buffer,"b_spec_step_start_div10 =",b_spec_step_start_div10);
		int_cat_into_fbuffer(file_buffer,"b_spec_step_stop_div10 =",b_spec_step_stop_div10);
		int_cat_into_fbuffer(file_buffer,"spec_span_step =",spec_span_step);
		int_cat_into_fbuffer(file_buffer,"spec_start_step =",spec_start_step);
		int_cat_into_fbuffer(file_buffer,"spec_stop_step =",spec_stop_step);
		int_cat_into_fbuffer(file_buffer,"spec_peak_freqround_onoff_enable =",spec_peak_freqround_onoff_enable);
		int_cat_into_fbuffer(file_buffer,"peak_occufilter_onoff_enable =",peak_occufilter_onoff_enable);
		int_cat_into_fbuffer(file_buffer,"peak_occufilter_mid_enable =",peak_occufilter_mid_enable);
		int_cat_into_fbuffer(file_buffer,"peak_freqround_start =",peak_freqround_start);
		int_cat_into_fbuffer(file_buffer,"peak_freqround_space =",peak_freqround_space);
		int_cat_into_fbuffer(file_buffer,"peak_occufilter_h =",peak_occufilter_h);
		int_cat_into_fbuffer(file_buffer,"peak_occufilter_l =",peak_occufilter_l);

		fputs(file_buffer,file);
		fclose(file);
		free(file_buffer);
	}
	return ret;
}

void spec_set_default_data(void)
{
//	int_cat_into_fbuffer(file_buffer,"spec_center =",spec_center);
//	int_cat_into_fbuffer(file_buffer,"spec_span =",spec_span);
//	int_cat_into_fbuffer(file_buffer,"spec_start =",spec_start);
//	int_cat_into_fbuffer(file_buffer,"spec_stop =",spec_stop);
//	int_cat_into_fbuffer(file_buffer,"spec_bw =",spec_bw);//拼接带宽
	spec_bw = SEG_MAX_BW;
//	int_cat_into_fbuffer(file_buffer,"spec_rbw =",spec_rbw);//分辨率带宽
//	int_cat_into_fbuffer(file_buffer,"spec_detect =",spec_detect);//检波方式
	spec_detect = SPEC_AVERAGE;
//	int_cat_into_fbuffer(file_buffer,"spec_trace =",spec_trace);//曲线AB
	spec_trace =  A;
//	float_cat_into_fbuffer(file_buffer,"spec_reflev =",spec_reflev);//ref
	spec_reflev = -10;
//	float_cat_into_fbuffer(file_buffer,"spec_dBdiv =",spec_dBdiv);//dbDIV
	spec_dBdiv = 10;
//	int_cat_into_fbuffer(file_buffer,"spec_preatt =",spec_preatt);//前置衰减
	spec_preatt = 0;
//	float_cat_into_fbuffer(file_buffer,"spec_sweeptime =",spec_sweeptime);//
	spec_sweeptime = 100;
//	int_cat_into_fbuffer(file_buffer,"spec_rbw_is_manual =",spec_rbw_is_manual);
	spec_rbw_is_manual = false;
//
//	int_cat_into_fbuffer(file_buffer,"spec_preamp =",spec_preamp);
	spec_preamp = 1;
//	float_cat_into_fbuffer(file_buffer,"spec_ref_offset =",spec_ref_offset_dB);
	spec_ref_offset_dB = 0;
//	int_cat_into_fbuffer(file_buffer,"b_spec_att_auto =",b_spec_att_auto);
	b_spec_att_auto = true;
//	int_cat_into_fbuffer(file_buffer,"b_spec_amp_auto =",b_spec_amp_auto);
	b_spec_amp_auto = true;
//	int_cat_into_fbuffer(file_buffer,"b_spec_sweep_time_manual =",b_spec_sweep_time_manual);
	b_spec_sweep_time_manual = false;
//	int_cat_into_fbuffer(file_buffer,"b_spec_sweep_single =",b_spec_sweep_single);
	b_spec_sweep_single = false;
//
//	int_cat_into_fbuffer(file_buffer,"b_spec_mrk_autopeak_enable =",(uint8_t)(b_spec_mrk_autopeak_enable[0] | (b_spec_mrk_autopeak_enable[1]<<1) | (b_spec_mrk_autopeak_enable[2]<<2) | (b_spec_mrk_autopeak_enable[3]<<3)));
//	int_cat_into_fbuffer(file_buffer,"b_spec_step_center_div10 =",b_spec_step_center_div10);
//	int_cat_into_fbuffer(file_buffer,"spec_freq_step =",spec_center_step);
//	int_cat_into_fbuffer(file_buffer,"spec_freq_step_buttonindex =",semi_transp_step_win.button_index);//半透明窗的索引
	semi_transp_step_win.button_index = 0;
//	int_cat_into_fbuffer(file_buffer,"b_spec_zero_span_enable =",b_spec_zero_span_enable);
//	int_cat_into_fbuffer(file_buffer,"spec_trigger_mode =",spec_trigger_mode);//
	spec_trigger_mode = SPEC_FREERUN;
//	float_cat_into_fbuffer(file_buffer,"spec_trig_level =",spec_trig_level);
	spec_trig_level = -120;
//	float_cat_into_fbuffer(file_buffer,"spec_GantdB =",spec_GantdB);
//	spec_GantdB = 0;
//	int_cat_into_fbuffer(file_buffer,"spec_port =",spec_port);
//	float_cat_into_fbuffer(file_buffer,"peak_VppdB =",peak_VppdB);//识别为波峰波谷的差值
	peak_VppdB = 10;
//	int_cat_into_fbuffer(file_buffer,"peak_freq_gap =",peak_freq_gap);//频率间隙
	peak_freq_gap = 9000;
//	float_cat_into_fbuffer(file_buffer,"spec_peak_threshold =",spec_peak_threshold);//门限
	spec_peak_threshold = -45;
//	int_cat_into_fbuffer(file_buffer,"spec_unit =",spec_unit);//单位
	spec_unit = SPEC_dBm;
//	float_cat_into_fbuffer(file_buffer,"spec_reflev_dis =",spec_reflev_dis);//单位显示值
	spec_reflev_dis = -10;
//	int_cat_into_fbuffer(file_buffer,"mrk_onoff[0] =",mrk_onoff[0]);
//	int_cat_into_fbuffer(file_buffer,"mrk_onoff[1] =",mrk_onoff[1]);
//	int_cat_into_fbuffer(file_buffer,"mrk_onoff[2] =",mrk_onoff[2]);
//	int_cat_into_fbuffer(file_buffer,"mrk_onoff[3] =",mrk_onoff[3]);
//	int_cat_into_fbuffer(file_buffer,"mrk_xy_x[0] =",spec_mrk_xy[0].x);
//	int_cat_into_fbuffer(file_buffer,"mrk_xy_x[1] =",spec_mrk_xy[1].x);
//	int_cat_into_fbuffer(file_buffer,"mrk_xy_x[2] =",spec_mrk_xy[2].x);
//	int_cat_into_fbuffer(file_buffer,"mrk_xy_x[3] =",spec_mrk_xy[3].x);
//	int_cat_into_fbuffer(file_buffer,"b_spec_peak_record_enable =",b_spec_peak_record_enable);//峰值表开关
//	b_spec_peak_record_enable = false;
//	int_cat_into_fbuffer(file_buffer,"peakrecord_hidden =",spec_peakrecord_hidden);//显示隐藏
//	spec_peakrecord_hidden = true;
//	int_cat_into_fbuffer(file_buffer,"b_spec_step_span_div10 =",b_spec_step_span_div10);//
//	int_cat_into_fbuffer(file_buffer,"b_spec_step_start_div10 =",b_spec_step_start_div10);
//	int_cat_into_fbuffer(file_buffer,"b_spec_step_stop_div10 =",b_spec_step_stop_div10);
//	int_cat_into_fbuffer(file_buffer,"spec_span_step =",spec_span_step);
//	int_cat_into_fbuffer(file_buffer,"spec_start_step =",spec_start_step);
//	int_cat_into_fbuffer(file_buffer,"spec_stop_step =",spec_stop_step);
//	int_cat_into_fbuffer(file_buffer,"spec_peak_freqround_onoff_enable =",spec_peak_freqround_onoff_enable);//取整间隔开关
	spec_peak_freqround_onoff_enable = false;
//	int_cat_into_fbuffer(file_buffer,"peak_occufilter_onoff_enable =",peak_occufilter_onoff_enable);//占用度开关
	peak_occufilter_onoff_enable = false;
//	int_cat_into_fbuffer(file_buffer,"peak_occufilter_mid_enable =",peak_occufilter_mid_enable);//占用度 开区间或者闭区间
	peak_occufilter_mid_enable = true;
//	int_cat_into_fbuffer(file_buffer,"peak_freqround_start =",peak_freqround_start);
	peak_freqround_start = 3000000;
//	int_cat_into_fbuffer(file_buffer,"peak_freqround_space =",peak_freqround_space);
	peak_freqround_space = 9000;
//	int_cat_into_fbuffer(file_buffer,"peak_occufilter_h =",peak_occufilter_h);//占用度上限,占用度下限
	peak_occufilter_h = 100;
//	int_cat_into_fbuffer(file_buffer,"peak_occufilter_l =",peak_occufilter_l);
	peak_occufilter_l = 0;

}

static bool string_extract_num(char * buff, char *r_buff)
{
//	char param_name[127];
	int i = 0,j = 0;
	while(buff[i] != '=')
	{

		if(buff[i] == '\r' || buff[i] == '\n' || j > 125)
		{
			return false;
		}
//		else
//			param_name[j++] = buff[i++];
		i++;
	}

//	param_name[j++] = '\0';
	//check param_name whether matching with the save parameter

	i++;
	j = 0;
	while(buff[i] != '\r' && buff[i] != '\n')
	{
		r_buff[j++] = buff[i++];
	}
	r_buff[j++] = '\0';

//	debug("load %s=%s\n",param_name,r_buff);
	return true;
}

static bool int64_limit_checked(int64_t param, int64_t min, int64_t max)
{
	bool ret = true;
	if(param < min)
		ret = false;
	else if(param > max)
		ret = false;
	return ret;
}


bool spec_param_load(void)
{
	FILE * file = NULL;
	char f_buff[255];
	char a_buff[127];
	int i=0;
	double temp;

	//preload parameter temporary variable define, if need add the save parameter,and add the temp_******* variable
	int64_t temp_spec_center;
	int64_t temp_spec_span;
	int64_t temp_spec_start;
	int64_t temp_spec_stop = 0;
	int64_t temp_spec_bw;
	int32_t temp_spec_rbw;
	SPEC_DETECT temp_spec_detect;
	SPEC_TRACE temp_spec_trace;
	double temp_spec_reflev;
	float temp_spec_dBdiv;
	int32_t temp_spec_preatt;
	float temp_spec_sweeptime;
	bool temp_spec_rbw_is_manual;
	uint8_t temp_spec_preamp;
	float temp_spec_ref_offset_dB;
	bool temp_b_spec_att_auto;
	bool temp_b_spec_amp_auto;
	bool temp_b_spec_sweep_time_manual;
	bool temp_b_spec_sweep_single;

	uint8_t temp_b_spec_mrk_autopeak_enable;
	uint8_t temp_b_spec_step_center_div10;
	int64_t temp_spec_freq_step;
	uint8_t temp_freq_step_buttonindex;
	bool temp_b_spec_zero_span_enable;
	SPEC_TRIG_MODE temp_spec_trigger_mode;
	float temp_spec_trig_level;
	float temp_spec_GantdB;
	PORT temp_spec_port;
	float temp_peak_VppdB;
	uint32_t temp_peak_freq_gap;
	float temp_spec_peak_threshold;
	SPEC_UNIT	temp_spec_unit;
	float temp_spec_reflev_dis;
	ONOFF_flag temp_mrk_onoff[4];
	lv_coord_t temp_mrk_xy_x[4];
	bool temp_b_spec_peak_record_enable;
	bool temp_peakrecord_hidden;
	uint8_t temp_b_spec_step_span_div10;
	uint8_t temp_b_spec_step_start_div10;
	uint8_t temp_b_spec_step_stop_div10 = 0;
	int64_t temp_spec_span_step;
	int64_t temp_spec_start_step;
	int64_t temp_spec_stop_step = 0;
	bool temp_spec_peak_freqround_onoff_enable;
	bool temp_peak_occufilter_onoff_enable;
	bool temp_peak_occufilter_mid_enable;
	int64_t temp_peak_freqround_start;
	int32_t temp_peak_freqround_space;
	float temp_peak_occufilter_h;
	float temp_peak_occufilter_l;

	//---------------------------------------------------------------------------------

	char *file_path = itf_get_path_for_value();
	char file_path_name[strlen(file_path) + 32];
	snprintf(file_path_name,sizeof(file_path_name),"%sapp_spec_param.ini",file_path);
	file = fopen(file_path_name,"r");
	if(file == NULL)
	{
		return false;
	}


	while(fgets(f_buff,255,file) != NULL)
	{
//		debug("%d:%s\n",i,f_buff);
		//	notice:the write order must be the same as the read order
		switch(i)
		{
			case 0:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp = atof(a_buff); 	temp_spec_center = (int64_t)temp;	break;	//spec_center	int64
			case 1:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp = atof(a_buff);	temp_spec_span = (int64_t)temp;	break;	//spec_span		int64
			case 2:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp = atof(a_buff);	temp_spec_start = (int64_t)temp;	break;	//spec_start	int64
			case 3:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp = atof(a_buff);	temp_spec_stop = (int64_t)temp; 	break;	//spec_stop		int64
			case 4:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp = atof(a_buff);	temp_spec_bw = (int64_t)temp;	break;	//spec_bw		int64
			case 5:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_spec_rbw = atoi(a_buff);	break;	//spec_rbw		int32
			case 6:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_spec_detect = atoi(a_buff);	break;	//spec_detect	enum
			case 7:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_spec_trace = atoi(a_buff);break;	//spec_trace	enum
			case 8:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_spec_reflev = atof(a_buff);	break;	//spec_reflev	float
			case 9:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_spec_dBdiv = atof(a_buff);	break;	//spec_dBdiv	float
			case 10:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_preatt = atoi(a_buff);	break;	//spec_preatt	int32_t
			case 11:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_sweeptime = atof(a_buff);	break;	//spec_sweeptime	float
			case 12:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_rbw_is_manual = atoi(a_buff);	break;		//spec_rbw_is_manual	bool
			case 13:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;} temp_spec_preamp = atoi(a_buff);	break;
			case 14:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_ref_offset_dB = atof(a_buff);	break;
			case 15:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_b_spec_att_auto = atoi(a_buff);	break;
			case 16:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_b_spec_amp_auto = atoi(a_buff);	break;
			case 17:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_b_spec_sweep_time_manual = atoi(a_buff);	break;
			case 18:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_b_spec_sweep_single = atoi(a_buff);	break;
			case 19:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_b_spec_mrk_autopeak_enable = atoi(a_buff);	break;
			case 20:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_b_spec_step_center_div10 = atoi(a_buff);	break;
			case 21:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_freq_step = atoi(a_buff);	break;
			case 22:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_freq_step_buttonindex = atof(a_buff);	break;
			case 23:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_b_spec_zero_span_enable = atoi(a_buff);	break;
			case 24:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_trigger_mode = atoi(a_buff);	break;
			case 25:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_trig_level = atof(a_buff);	break;
			case 26:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_GantdB = atof(a_buff);	break;
			case 27:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_port = atoi(a_buff);break;	//spec_port	enum
			case 28:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_peak_VppdB = atof(a_buff);	break;
			case 29:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_peak_freq_gap = atoi(a_buff);	break;
			case 30:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_peak_threshold = atof(a_buff);	break;	//float
			case 31:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_spec_unit = atoi(a_buff);	break;	//spec_unit	enum
			case 32:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_spec_reflev_dis = atof(a_buff);	break;	//spec_reflev_dis	float
			case 33:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_mrk_onoff[0] = atoi(a_buff);	break;	//mrk_onoff[]	enum
			case 34:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_mrk_onoff[1] = atoi(a_buff);	break;	//mrk_onoff[]	enum
			case 35:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_mrk_onoff[2] = atoi(a_buff);	break;	//mrk_onoff[]	enum
			case 36:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_mrk_onoff[3] = atoi(a_buff);	break;	//mrk_onoff[]	enum
			case 37:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_mrk_xy_x[0] = atoi(a_buff);	break;	//spec_mrk_xy[].x
			case 38:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_mrk_xy_x[1] = atoi(a_buff);	break;	//spec_mrk_xy[].x
			case 39:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_mrk_xy_x[2] = atoi(a_buff);	break;	//spec_mrk_xy[].x
			case 40:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_mrk_xy_x[3] = atoi(a_buff);	break;	//spec_mrk_xy[].x
			case 41:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_b_spec_peak_record_enable = atoi(a_buff);	break;	//bool b_spec_peak_record_enable
			case 42:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}		temp_peakrecord_hidden = atoi(a_buff);	break;	//bool temp_peakrecord_hidden
			case 43:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_b_spec_step_span_div10 = atoi(a_buff);	break;
			case 44:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_b_spec_step_start_div10 = atoi(a_buff);	break;
			case 45:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_b_spec_step_stop_div10 = atoi(a_buff);	break;
			case 46:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_span_step = atoi(a_buff);	break;
			case 47:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_start_step = atoi(a_buff);	break;
			case 48:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_stop_step = atoi(a_buff);	break;
			case 49:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_spec_peak_freqround_onoff_enable = atoi(a_buff);	break;
			case 50:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_peak_occufilter_onoff_enable = atoi(a_buff);	break;
			case 51:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_peak_occufilter_mid_enable = atoi(a_buff);	break;
			case 52:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_peak_freqround_start = atoi(a_buff);	break;
			case 53:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_peak_freqround_space = atoi(a_buff);	break;
			case 54:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_peak_occufilter_h = atof(a_buff);	break;
			case 55:	if(string_extract_num(f_buff,a_buff) == false) {fclose(file);return false;}	temp_peak_occufilter_l = atof(a_buff);	break;



			//if need add the save parameter,and add case **:***;
			default:	break;
		}
//		debug("%s\n",a_buff);
		i++;
	}

	fclose(file);

	//-------check the boundary  conditions-------------------
	if(temp_spec_port == PORT1)
	{

//		spec_freq_max = PORT1_FREQUENCY_MAX;
		spec_freq_max = spec_port1_freq_max;
	}
	else if(temp_spec_port == PORT2)
	{
//		spec_freq_max = PORT2_FREQUENCY_MAX;
		spec_freq_max = spec_port2_freq_max;
	}
	else
	{
		return false;
	}
	if(int64_limit_checked(temp_spec_center, SPEC_CENTER_MIN, spec_freq_max + SPEC_FREQ_BORDER_EXTEND) == false)	return false;
	if(int64_limit_checked(temp_spec_span, 0, spec_freq_max + (SPEC_FREQ_BORDER_EXTEND<<1)) == false)	return false;
	if(int64_limit_checked(temp_spec_start, -SPEC_FREQ_BORDER_EXTEND, spec_freq_max) == false)	return false;
	if(int64_limit_checked(temp_spec_stop, SPEC_CENTER_MIN, spec_freq_max + SPEC_FREQ_BORDER_EXTEND) == false)	return false;
	if(temp_spec_center + (temp_spec_span>>1) > (spec_freq_max + SPEC_FREQ_BORDER_EXTEND) || (temp_spec_stop - temp_spec_start) > (spec_freq_max + SPEC_FREQ_BORDER_EXTEND))return false;
	if(int64_limit_checked(temp_spec_bw, 0, SEG_MAX_BW) == false)	return false;

	if(temp_spec_rbw_is_manual < 0 || temp_spec_rbw_is_manual > 1)	return false;
	if(temp_b_spec_att_auto < 0 || temp_b_spec_att_auto > 1)	return false;
	if(temp_b_spec_amp_auto < 0 || temp_b_spec_amp_auto > 1)	return false;
	if(temp_b_spec_sweep_time_manual < 0 || temp_b_spec_sweep_time_manual > 1)	return false;
	if(temp_b_spec_sweep_single < 0 || temp_b_spec_sweep_single > 1)	return false;
	if(temp_b_spec_mrk_autopeak_enable < 0 || temp_b_spec_mrk_autopeak_enable > 15)	return false;
	if(temp_b_spec_zero_span_enable < 0 || temp_b_spec_zero_span_enable > 1)	return false;
	if(temp_b_spec_step_center_div10 < 0 || temp_b_spec_step_center_div10 > 3)	return false;
//	if(temp_b_spec_step_span_div10 < 0 || temp_b_spec_step_span_div10 > 3)	return false;
	if(temp_b_spec_step_span_div10 != 1)	return false;
	if(temp_b_spec_step_start_div10 < 0 || temp_b_spec_step_start_div10 > 3)	return false;
	if(temp_b_spec_step_stop_div10 < 0 || temp_b_spec_step_stop_div10 > 3)	return false;

	if(temp_peak_VppdB < 5.5 || temp_spec_detect > 35.5)	return false;
	if(temp_spec_detect < 1 || temp_spec_detect > 7)	return false;
	if(temp_spec_trace < 1 || temp_spec_trace > 2)	return false;
	if(temp_spec_preatt < 0 || temp_spec_preatt > 30)	return false;
	if(temp_spec_ref_offset_dB < SPEC_REF_OFFSET_MIN || temp_spec_ref_offset_dB > SPEC_REF_OFFSET_MAX)	return false;
	if(temp_spec_trigger_mode < 1 || temp_spec_trigger_mode > 3)	return false;
	if(temp_spec_trig_level < -200 || temp_spec_trig_level > 100)	return false;
	if(temp_freq_step_buttonindex > 11)			return false;
	if(temp_spec_unit < 1 || temp_spec_unit > 7)	return false;
	if((temp_mrk_onoff[0] > 2 || temp_mrk_onoff[0] < 1) || (temp_mrk_onoff[1] > 2 || temp_mrk_onoff[1] < 1) || (temp_mrk_onoff[2] > 2 || temp_mrk_onoff[2] < 1) || (temp_mrk_onoff[3] > 2 || temp_mrk_onoff[3] < 1))
		return false;
	if((temp_mrk_xy_x[0] > 799 || temp_mrk_xy_x[0] < 0) || (temp_mrk_xy_x[1] > 799 || temp_mrk_xy_x[1] < 0) || (temp_mrk_xy_x[2] > 799 || temp_mrk_xy_x[2] < 0) || (temp_mrk_xy_x[3] > 799 || temp_mrk_xy_x[3] < 0))
		return false;
	if(temp_b_spec_peak_record_enable < 0 || temp_b_spec_peak_record_enable > 1)	return false;
	if(temp_peakrecord_hidden < 0 || temp_peakrecord_hidden > 1)	return false;

	if(temp_spec_peak_freqround_onoff_enable < 0 || temp_spec_peak_freqround_onoff_enable > 1)	return false;
	if(temp_peak_occufilter_onoff_enable < 0 || temp_peak_occufilter_onoff_enable > 1)	return false;
	if(temp_peak_occufilter_mid_enable < 0 || temp_peak_occufilter_mid_enable > 1)	return false;
	if(temp_peak_freqround_start < 0) return false;
	if(temp_peak_freqround_space < 0) return false;
	if(temp_peak_occufilter_h < 0 || temp_peak_occufilter_h > 100) return false;
	if(temp_peak_occufilter_l < 0 || temp_peak_occufilter_l > 100 || temp_peak_occufilter_l > temp_peak_occufilter_h) return false;



	//load memory parameter to global variable
	spec_center = temp_spec_center;
	spec_span = temp_spec_span;
	spec_start = temp_spec_start;
	spec_stop = temp_spec_stop;
	spec_bw = temp_spec_bw;
	spec_rbw = temp_spec_rbw;
	spec_detect = temp_spec_detect;
	spec_trace = temp_spec_trace;
	spec_reflev = temp_spec_reflev;
	spec_dBdiv = temp_spec_dBdiv;
	spec_preatt = temp_spec_preatt;
	spec_sweeptime = temp_spec_sweeptime;
	spec_rbw_is_manual = temp_spec_rbw_is_manual;
	spec_preamp = temp_spec_preamp;
	spec_ref_offset_dB = temp_spec_ref_offset_dB;
	b_spec_att_auto = temp_b_spec_att_auto;
	b_spec_amp_auto = temp_b_spec_amp_auto;
	b_spec_sweep_time_manual = temp_b_spec_sweep_time_manual;
	b_spec_sweep_single = temp_b_spec_sweep_single;
	b_spec_mrk_autopeak_enable[0] = ((temp_b_spec_mrk_autopeak_enable & 0x01) == 0x01)? true : false;
	b_spec_mrk_autopeak_enable[1] = ((temp_b_spec_mrk_autopeak_enable & 0x02) == 0x02)? true : false;
	b_spec_mrk_autopeak_enable[2] = ((temp_b_spec_mrk_autopeak_enable & 0x04) == 0x04)? true : false;
	b_spec_mrk_autopeak_enable[3] = ((temp_b_spec_mrk_autopeak_enable & 0x08) == 0x08)? true : false;
	b_spec_step_center_div10 = temp_b_spec_step_center_div10;
	b_spec_step_span_div10 = temp_b_spec_step_span_div10;
	b_spec_step_start_div10 = temp_b_spec_step_start_div10;
	b_spec_step_stop_div10 = temp_b_spec_step_stop_div10;
	spec_center_step	= temp_spec_freq_step;
	spec_span_step	= temp_spec_span_step;
	spec_start_step	= temp_spec_start_step;
	spec_stop_step	= temp_spec_stop_step;
	semi_transp_step_win.button_index = temp_freq_step_buttonindex;
	b_spec_zero_span_enable	= temp_b_spec_zero_span_enable;
	spec_trigger_mode	= temp_spec_trigger_mode;
	spec_trig_level	= temp_spec_trig_level;
	spec_GantdB	= temp_spec_GantdB;
	spec_port = temp_spec_port;
	peak_VppdB = temp_peak_VppdB;
	peak_freq_gap = temp_peak_freq_gap;
	spec_peak_threshold = temp_spec_peak_threshold;
	spec_unit = temp_spec_unit;
	spec_reflev_dis = temp_spec_reflev_dis;
	mrk_onoff[0] = temp_mrk_onoff[0]; mrk_onoff[1] = temp_mrk_onoff[1]; mrk_onoff[2] = temp_mrk_onoff[2]; mrk_onoff[3] = temp_mrk_onoff[3];
	read_spec_mrk_xy_x[0] = temp_mrk_xy_x[0]; read_spec_mrk_xy_x[1] = temp_mrk_xy_x[1]; read_spec_mrk_xy_x[2] = temp_mrk_xy_x[2]; read_spec_mrk_xy_x[3] = temp_mrk_xy_x[3];
	b_spec_peak_record_enable = temp_b_spec_peak_record_enable;
	spec_peakrecord_hidden = temp_peakrecord_hidden;
	spec_peak_freqround_onoff_enable = temp_spec_peak_freqround_onoff_enable;
	peak_occufilter_onoff_enable = temp_peak_occufilter_onoff_enable;
	peak_occufilter_mid_enable = temp_peak_occufilter_mid_enable;
	peak_freqround_start = temp_peak_freqround_start;
	peak_freqround_space = temp_peak_freqround_space;
	peak_occufilter_h = temp_peak_occufilter_h;
	peak_occufilter_l = temp_peak_occufilter_l;

	//if need add the save parameter,and add case **:***;
	//--------------------------------------------------------


	return true;
}


void spec_param_bound_check(void)
{
	extern int64_t	last_spec_span;
	if(spec_stop > (spec_freq_max + SPEC_FREQ_BORDER_EXTEND) || (spec_start < -SPEC_FREQ_BORDER_EXTEND))
	{
		debug("error:span overflow!\n");
		statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_freq_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		if(spec_stop > (spec_freq_max + SPEC_FREQ_BORDER_EXTEND))
		{
			spec_stop = spec_freq_max + SPEC_FREQ_BORDER_EXTEND;
		}
		if(spec_start < -SPEC_FREQ_BORDER_EXTEND)
		{
			spec_start = -SPEC_FREQ_BORDER_EXTEND;
		}

		spec_center = spec_start + (spec_span>>1);
		if(spec_center < 0 || spec_center > spec_freq_max || spec_span < SPAN_MIN)
		{
			spec_center = 1000000000;
			spec_span = 100000000;
			spec_start = spec_center - (spec_span>>1);
			spec_stop = spec_center + (spec_span>>1);
		}
		spec_span = spec_stop - spec_start;
		last_spec_span = spec_span;
	}
}


#include   <time.h>
#include "../app_receiver/app_recv_vfo.h"
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include "../app_config/app_cfg_dcmt_basic.h"
//-------------------------------the start of peak list save---------------------------------------

bool spec_peak_listsave(void)
{


	if(b_spec_peak_record_enable == false)
	{
		statueBar_spec_warn_Set_real(&spec_warn_prompt, spec_cp_peakrecord_not_enable[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return false;
	}
	if(b_peak_list_read_display == true)
	{
		statueBar_spec_warn_Set_real(&spec_warn_prompt, spec_cp_list_has_been_saved[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return false;
	}

	uint8_t i;
	//------------------save to receiver,the start-------------
	for(i=0; i<(PEAKLIST_NUM); i++)
	{
		apprecv_peaklist[i].center = (double)peak_record20.freq[i]/1000000;
		apprecv_peaklist[i].lev = peak_record20.amp[i];
		apprecv_peaklist[i].port = spec_port;
//		printf_str("apprecv_peaklist[i].center = %f\n",apprecv_peaklist[i].center );
	}
	statueBar_spec_warn_Set_real(&spec_warn_prompt, spec_cp_save_to_receiver[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
	//------------------save to receiver,the end---------------

	if(itf_sdCard_status() == false)
	{
		statueBar_spec_warn_Set_real(&spec_warn_warning, spec_cp_SDcard_does_not_exist[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return false;
	}


	char a_time[15]= {'\0'};
	char temp_time[5];
	time_t timep;
	struct tm *p;
	time(&timep);
	p = localtime(&timep);
	sprintf(temp_time,"%d",(1900+p->tm_year));
	strcat(a_time,temp_time);
	sprintf(temp_time,"%02d",(1+p->tm_mon));
	strcat(a_time,temp_time);
	sprintf(temp_time,"%02d",p->tm_mday);
	strcat(a_time,temp_time);
	sprintf(temp_time,"%02d",p->tm_hour);
	strcat(a_time,temp_time);
	sprintf(temp_time,"%02d",p->tm_min);
	strcat(a_time,temp_time);
	sprintf(temp_time,"%02d",p->tm_sec);
	strcat(a_time,temp_time);
	debug("%s\n",a_time);

	bool ret = true;
	char* file_buffer = NULL;
	FILE * file = NULL;

	dcmt_mag SD_spec_path;
	itf_get_now_dcmt_path(&SD_spec_path);
	strcat(SD_spec_path.now_path,"SPECTRUM/");
//	debug("now_dcmt_str.now_path = %s\n",SD_spec_path.now_path);
	mkdir(SD_spec_path.now_path,0777);
	DIR * dir = opendir(SD_spec_path.now_path);
	if(dir == NULL)
	{
		statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_failed_to_open_directory[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return false;
	}
	closedir(dir);
	char *file_path = SD_spec_path.now_path;
//	debug("strlen(file_path) = %d\n",strlen(file_path));

	char file_path_name[strlen(file_path) + 64 + 14];
	int ret1 = snprintf(file_path_name,sizeof(file_path_name),"%sspec_peak_list_%s.csv", file_path, a_time);
	debug("%s\n",file_path_name);
	file = fopen(file_path_name,"w");
	if(file == NULL || ret1 == -1)
	{
//		debug("peak list save is failed!\n");
		statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_failed_to_write_file[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return false;
	}
	else
	{
		//------------------save to files,the start------------------
		file_buffer = (char *)malloc(10240);
		memset(file_buffer, 0, 10240);
		char number[10];
		char freq[30];
		char amp[30];
		char PoO[30];
//		char start_time[30];
//		char ent_time[30];
		char * start_time = NULL;
		char * end_time = NULL;
		char monitor_time[30];
//		char offaccum_time[30];

		strcat(file_buffer,"No.,Frequency(Hz),Amplitude(dBm),Probability of Occurrence(%),Starting Time,End Time,Monitor Time(sec)\r\n");
		for(i=0; i<(SPEC_PEAKLIST_NUM-10); i++)
		{
			sprintf(number,"%d,",i+1);
#if __SIZEOF_POINTER__ == 8
			sprintf(freq,"%ld,",peak_record20.freq[i]);
#else
			sprintf(freq,"%lld,",peak_record20.freq[i]);
#endif
			sprintf(amp,"%.2f,",peak_record20.amp[i]);
			sprintf(PoO,"%.2f,",peak_record20.occur_prob[i]);
			start_time = ctime(&peak_record20.occur_start_time[i]);
			uint8_t j = 0;
			while(start_time[j] !='\n')
				j++;
			start_time[j] = ',';
			end_time = ctime(&peak_record20.occur_end_time[i]);
			j = 0;
			while(end_time[j] !='\n')
				j++;
			end_time[j] = ',';

			sprintf(monitor_time,"%d\r\n",peak_record20.monitor_time[i]);
//			sprintf(offaccum_time,"%d\r\n",peak_record20.occur_offaccum_time[i]);

			strcat(file_buffer,number);
			strcat(file_buffer,freq);
			strcat(file_buffer,amp);
			strcat(file_buffer,PoO);
			strcat(file_buffer,start_time);
			strcat(file_buffer,end_time);
			strcat(file_buffer,monitor_time);
//			strcat(file_buffer,offaccum_time);
		}

		fputs(file_buffer,file);
		fclose(file);
		free(file_buffer);
		//------------------save to files,the end------------------
		statueBar_spec_warn_Set_real(&spec_warn_prompt, spec_cp_save_to_file[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		sync();	//sd card active sync
	}
	return ret;
}
//--------------------------the end of peak list save-----------------------------------------------------------
#include <errno.h>
bool spec_peak_listread(void)
{
	uint32_t all_file_cnt = 0;

	dcmt_mag SD_spec_path;
	itf_get_now_dcmt_path(&SD_spec_path);
	strcat(SD_spec_path.now_path,"SPECTRUM/");
//	debug("now_dcmt_str.now_path = %s\n",SD_spec_path.now_path);
	char *file_path = SD_spec_path.now_path;
//	debug("strlen(file_path) = %d\n",strlen(file_path));

	DIR *dir=opendir(file_path);
	struct dirent *ptr;
	if(dir==NULL)
	{
		debug("%s\n",strerror(errno));
		statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_failed_to_open_directory[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return false;
	}
	while ((ptr=readdir(dir)) != NULL)
	{
		if(strcmp(ptr->d_name,".")==0 || strcmp(ptr->d_name,"..")==0)    ///current directory OR parent directory
			continue;
		else if(ptr->d_type == 8)    //file
		{
//			debug("d_name:%s\n",ptr->d_name);
			all_file_cnt++;
		}
		else if(ptr->d_type == 10) {}   	//link file
		else if(ptr->d_type == 4)  {}	    //directory
	}
//	debug("all_file_cnt = %d\n",all_file_cnt);
	closedir(dir);

	uint32_t i;
	char **peaklist_str = (char **)malloc(sizeof(char *)*all_file_cnt);
	uint64_t *date_num = (uint64_t *)malloc(sizeof(uint64_t)*all_file_cnt);
	for(i=0; i<all_file_cnt; i++)
	{
		peaklist_str[i] = (char*)malloc(sizeof(char)*(SPEC_PEAK_LIST_NAME_STRLEN + 1));
	}
	dir=opendir(file_path);
	if(dir==NULL){
		debug("%s\n",strerror(errno));
		for(i=0; i<all_file_cnt; i++)
		{
			free(peaklist_str[i]);
		}
		free(peaklist_str);
		free(date_num);
		statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_failed_to_open_directory[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return false;
	}
	list_file_cnt = 0;
	while ((ptr=readdir(dir)) != NULL)
	{
		if(strcmp(ptr->d_name,".")==0 || strcmp(ptr->d_name,"..")==0)    ///current directory OR parent directory
			continue;
		else if(ptr->d_type == 8)    //file
		{
			if(strncmp (ptr->d_name, "spec_peak_list_", 15) == 0 && strlen(ptr->d_name) == SPEC_PEAK_LIST_NAME_STRLEN && (ptr->d_name[30] == 'c' && ptr->d_name[31] == 's' && ptr->d_name[32] == 'v'))	//it is the spec_peak_list_************.csv
			{
				strcpy(peaklist_str[list_file_cnt], ptr->d_name);
				if(list_name_extract_date_to_uint64(peaklist_str[list_file_cnt], &date_num[list_file_cnt]) == true)
				{
					debug("ret_num =%ld\n",date_num[list_file_cnt]);
					list_file_cnt++;
				}
			}
		}
		else if(ptr->d_type == 10) {}   	//link file
		else if(ptr->d_type == 4)  {}	    //directory
	}
//	debug("list_file_cnt = %d\n",list_file_cnt);
	closedir(dir);

	uint32_t j;
//	for(j=0; j<list_file_cnt; j++)
//	{
//		debug("%d:%s\n", j, peaklist_str[j]);
//	}

	//bubble sort by the last date
	uint64_t temp;
	char *temp_filename_str = (char*)malloc(sizeof(char)*(SPEC_PEAK_LIST_NAME_STRLEN + 1));
	j = 0;
	for(i=0; i<list_file_cnt; i++)
	{
		for(j= i+1; j<list_file_cnt; j++)
		{
			if(date_num[i] < date_num[j])
			{
				temp = date_num[i];
				date_num[i] = date_num[j];
				date_num[j] = temp;

				strcpy(temp_filename_str, peaklist_str[i]);
				strcpy(peaklist_str[i], peaklist_str[j]);
				strcpy(peaklist_str[j], temp_filename_str);
			}
		}
	}
	free(temp_filename_str);
//	for(j=0; j<list_file_cnt; j++)
//	{
//		debug("bubble ret_num =%ld\n",date_num[j]);
//	}

	for(j=0; j<list_file_cnt && j<10; j++)
	{
		strcpy(spec_peaklist_filename[j], peaklist_str[j]);
//		debug("bubble %d:%s\n", j, spec_peaklist_filename[j]);
	}


	//free memory
	for(i=0; i<all_file_cnt; i++)
	{
		free(peaklist_str[i]);
	}
	free(peaklist_str);
	free(date_num);

	peak_filename_table_reflesh();

	return true;
}

bool peaklist_string_extract_freqamp(char * buff, int64_t *freq, float *amp, float *PoO)
{
	int i = 0, j = 0;
	uint8_t tab_cnt = 0;
	char asc_freq[12];	//22GHz = "22000000000\0"
	char asc_amp[8];	//123.45dBm = "-123.45\0"
	char asc_PoO[8];
	while(buff[i] != ',')	//jump No.
	{

		if(buff[i] == '\r' || buff[i] == '\n')
		{
			statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_illegal_character[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
			return false;
		}
		i++;
	}

	while(buff[i] == ',')	//Jump the first 2*Tab
	{
		if(buff[i] == '\r' || buff[i] == '\n')
		{
			statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_illegal_character[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
			return false;
		}
		i++;	tab_cnt++;
	}
	if(tab_cnt != 1 || i > 4)
		return false;
	while(buff[i] != ',')
	{
		if((buff[i] < 48 && buff[i] != 45) || buff[i] > 57)
		{
			statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_illegal_character[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);	//"Incorrect frequency!"
			return false;
		}
		asc_freq[j] = buff[i];
		j++;	i++;
	}
	asc_freq[j] = '\0';
//	debug("asc_freq = %s\n",asc_freq);

	while(buff[i] == ',')	//Jump the second 3*Tab
	{
		if(buff[i] == '\r' || buff[i] == '\n')
		{
			statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_illegal_character[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
			return false;
		}
		i++;	tab_cnt++;
	}
	if(tab_cnt != 2)
	{
		statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_illegal_character[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return false;
	}
	j = 0;
	while(buff[i] != ',' && buff[i] != '\r' && buff[i] != '\n')
	{
		if((buff[i] > 47 && buff[i] < 58) || buff[i] == '-' || buff[i] == '.')
		{
			asc_amp[j] = buff[i];
			j++; i++;
			if(j > 7)
			{
				statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_illegal_character[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);		//"Incorrect Amplitude!"
				return false;
			}
		}
		else
		{
			statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_illegal_character[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);	//"Incorrect Amplitude!"
			return false;
		}
	}
	asc_amp[j] = '\0';
//	debug("asc_amp = %s\n",asc_amp);

	while(buff[i] == ',')	//Jump the third 3*Tab
		{
			if(buff[i] == '\r' || buff[i] == '\n')
			{
				statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_illegal_character[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
				return false;
			}
			i++;	tab_cnt++;
		}
		if(tab_cnt != 3)
		{
			statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_illegal_character[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
			return false;
		}
		j = 0;
		while(buff[i] != ',' && buff[i] != '\r' && buff[i] != '\n')
		{
			if((buff[i] > 47 && buff[i] < 58) || buff[i] == '.')
			{
				asc_PoO[j] = buff[i];
				j++; i++;
				if(j > 7)
				{
					statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_illegal_character[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);	//"Incorrect Probability!"
					return false;
				}
			}
			else
			{
				statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_illegal_character[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);	//"Incorrect Probability!"
				return false;
			}
		}
		asc_PoO[j] = '\0';
	//	debug("asc_PoO = %s\n",asc_PoO);

	*freq = (int64_t)atof(asc_freq);
//	if(*freq < -SPEC_FREQ_BORDER_EXTEND || *freq > (PORT2_FREQUENCY_MAX + SPEC_FREQ_BORDER_EXTEND))
	if(*freq < -SPEC_FREQ_BORDER_EXTEND || *freq > (spec_port2_freq_max + SPEC_FREQ_BORDER_EXTEND))
	{
		statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_freq_out_of_range[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return false;
	}
	*amp = atof(asc_amp);
	*PoO = atof(asc_PoO);
	if(*PoO < 0 || *PoO > 100)
	{
		statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_probability_out_of_range[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return false;
	}
	return true;
}
bool spec_peak_file_load_to_table(const char *filename)
{
	peak_record20Str peak_list50;		//temp data
	char f_buff[255];
	int i=0;
	FILE * file = NULL;
	dcmt_mag SD_spec_path;
	itf_get_now_dcmt_path(&SD_spec_path);
	strcat(SD_spec_path.now_path,"SPECTRUM/");
//	debug("now_dcmt_str.now_path = %s\n",SD_spec_path.now_path);
	char *file_path = SD_spec_path.now_path;
//	debug("strlen(file_path) = %d\n",strlen(file_path));

	char file_path_name[strlen(file_path) + 64 + 14];
	snprintf(file_path_name,sizeof(file_path_name),"%s%s", file_path, filename);
	file = fopen(file_path_name,"r");
//	debug("%s\n",file_path_name);
	if(file == NULL)
	{
		debug("Open file failed!\n");
		statueBar_spec_warn_Set_real(&spec_warn_error, spec_cp_failed_to_open_the_file[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return false;
	}


	while(fgets(f_buff,255,file) != NULL)
	{
		if(i != 0)
		{
			if(peaklist_string_extract_freqamp(f_buff, &peak_list50.freq[i-1], &peak_list50.amp[i-1], &peak_list50.occur_prob[i-1]) == false)
			{
				fclose(file);
				return false;
			}
		}
		i++;
	}
	fclose(file);

	if(i == 0)	return false;

	for(i=0; i<(SPEC_PEAKLIST_NUM-10); i++)
	{
		if(i < 10)
		{
			peak_record_read.amp[i] = peak_list50.amp[i];
			peak_record_read.freq[i] = peak_list50.freq[i];
			peak_record_read.occur_prob[i] = peak_list50.occur_prob[i];
			peak_record.amp[i] = peak_record_read.amp[i];
			peak_record.freq[i] = peak_record_read.freq[i];
			peak_record.occur_prob[i] = peak_record_read.occur_prob[i];
		}
		else
		{
			peak_record_read.amp[i] = peak_list50.amp[i];
			peak_record_read.freq[i] = peak_list50.freq[i];
			peak_record_read.occur_prob[i] = peak_list50.occur_prob[i];
		}
	}

	return true;
}



static bool list_name_extract_date_to_uint64(const char *listname, uint64_t *ret_num)
{
	char date_asc[15];
	uint8_t i;
	for(i=0; i<14; i++)
	{
		if(listname[i+15] < 48 || listname[i+15] > 57)
			return false;
		date_asc[i] = listname[i+15];
	}
	date_asc[14] = '\0';
	*ret_num = (uint64_t) atof(date_asc);

	return true;
}

