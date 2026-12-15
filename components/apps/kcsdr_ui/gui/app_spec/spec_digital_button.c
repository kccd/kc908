
#include <stdlib.h>
#include <math.h>
#include "../common/menuBar.h"
#include "../common/common.h"
#include "spec_digital_button.h"
#include "spec_menuBar.h"
#include "spec_display.h"
#include "spec_ini.h"
#include "spec_field.h"
#include "semi_transparent.h"
#include "spec_peak_record.h"
#include "spec_trigger.h"

__strdigitalbatton spec_digital_button;



/**
 * 描述  ： 数字键盘功能 ， 将数字键盘输入的数据写入缓冲区
 * 参数  ： param 指向 __strparam 类型的指针 ，作为数据更改的中间量
 * 参数  ： chart 指向 char 类型的指针 ， 键盘的输入
 * 返回值： 指向 __strparam 类型的指针
 **/
static void digitalbattonfun(const char * add_char)
{
	if(((spec_unit == SPEC_VOLT || spec_unit == SPEC_WATT) && (spec_edit_flag == 15)) || spec_edit_flag == 25 || spec_edit_flag == 27 || spec_edit_flag == 31)
	{
		return;
	}
	if(spec_edit_obj_can_type == true)
	{
		if(spec_edit_flag == 1 && b_spec_zero_span_enable == false)	//jump zerospan
		{
			extern void spec_mx_edit_enterInit(void);
			spec_edit_flag = 2;
			into_mrkx_text_edit();
			spec_mx_edit_enterInit();
		}
		else if(spec_edit_flag == 3)
		{
			extern void spec_center_edit_enterInit(void);
			spec_edit_flag = 4;	//center into edit
			into_freq_text_edit();
			spec_center_edit_enterInit();
		}
		else if(spec_edit_flag == 5)
		{
			extern void spec_span_edit_enterInit(void);
			spec_edit_flag = 6;	//span into edit
			spec_span_edit_enterInit();
			into_span_text_edit();
		}
		else if(spec_edit_flag == 7)
		{
			void spec_reflev_edit_enterInit(void);
			spec_edit_flag = 8;	//reflev into edit
			spec_reflev_edit_enterInit();
			into_lab_set_edit(lab_right_reflev_val,&style_right_reflev_val);
		}
		else if(spec_edit_flag == 9)
		{
			extern void spec_rbw_edit_enterInit(void);
			spec_edit_flag = 10;	//rbw into edit
			into_lab_set_edit(lab_right_rbw_val,&style_right_rbw_val);
			spec_rbw_edit_enterInit();
		}
		else if(spec_edit_flag == 13)
		{
			spec_edit_flag = 14;	//sweep time into edit
			into_lab_set_edit(lab_right_sweeptime_val,&style_right_sweeptime_val);
		}
		else if(spec_edit_flag == 15)
		{
			void spec_refoffset_edit_enterInit(void);
			spec_edit_flag = 16;	//refoffset into edit
			spec_refoffset_edit_enterInit();
			into_lab_set_edit(lab_inchart_refoffset_val,&style_inchart_refoffset_val);
		}
		else if(spec_edit_flag == 17)
		{
			extern void spec_freq_step_custom_edit_enterInit(void);
			if(lab_current != NULL)
			{
				spec_edit_flag = 18;	//shift step into edit
				into_input_set_edit();
				spec_freq_step_custom_edit_enterInit();
			}
			else
			{
			}
		}
		else if(spec_edit_flag == 19)
		{
			void spec_gant_edit_enterInit(void);
			spec_edit_flag = 20;
			spec_gant_edit_enterInit();
			into_lab_set_edit(lab_inchart_Gant_val,&style_inchart_Gant_val);
		}
		else if(spec_edit_flag == 21)
		{
			void spec_trig_video_edit_enterInit(void);
			spec_edit_flag = 22;
			spec_trig_video_edit_enterInit();
			into_lab_set_edit(lab_inchart_trg_val,&style_inchart_trg_val);
		}
		else if(spec_edit_flag == 23)
		{
			extern void spec_peak_frqgap_custom_edit_enterInit(void);
			spec_edit_flag = 24;	//freqgap step into edit
			spec_peak_frqgap_custom_edit_enterInit();
			into_lab_set_edit(lab_inchart_peakfreqgap_val,&style_inchart_peakfreqgap_val);
		}
		else if(spec_edit_flag == 29)
		{
			void spec_peakthreshold_edit_enterInit(void);
			spec_edit_flag = 30;
			spec_peakthreshold_edit_enterInit();
			into_lab_set_edit(lab_inchart_peakthreshold_val,&style_inchart_peakthreshold_val);
		}
		else if(spec_edit_flag == 33)
		{
			extern void spec_rbw_step_custom_edit_enterInit(void);
			if(lab_current != NULL)
			{
				spec_edit_flag = 34;	//rbw step into edit
				into_input_set_edit();
				spec_rbw_step_custom_edit_enterInit();
			}
		}
		else if(spec_edit_flag == 35)
		{
			spec_edit_flag = 36;	//ofh step into edit
			into_lab_set_edit(lab_inchart_peakOFH_val,&style_inchart_peakOFH_val);
		}
		else if(spec_edit_flag == 37)
		{
			spec_edit_flag = 38;	//ofl step into edit
			into_lab_set_edit(lab_inchart_peakOFL_val,&style_inchart_peakOFL_val);
		}
		else if(spec_edit_flag == 39)
		{
			extern void spec_peak_startfreq_edit_enterInit(void);
			spec_edit_flag = 40;	//freqround startfreq step into edit
			spec_peak_startfreq_edit_enterInit();
			into_lab_set_edit(lab_inchart_peakstartfreq_val,&style_inchart_peakstartfreq_val);
		}
		else if(spec_edit_flag == 41)
		{
			extern void spec_peak_spacefreq_edit_enterInit(void);
			spec_edit_flag = 42;	//freqround spacefreq step into edit
			spec_peak_spacefreq_edit_enterInit();
			into_lab_set_edit(lab_inchart_peakspacefreq_val,&style_inchart_peakspacefreq_val);
		}
	}
	if(ta_current != NULL)
	{
		//judge input char numbers limit
		spec_edit_numcnt ++;
		if(spec_edit_numcnt < 13)	//15.000 000 000 GHz-->numbers:12
			lv_ta_add_text(ta_current,add_char);
	}
	else if(lab_current != NULL)
	{
		//judge input char numbers limit
		if((lab_current == lab_inchart_Gant_val || lab_current == lab_inchart_refoffset_val) && add_char[0] == '.')
			spec_edit_numcnt = 3;
		else
			spec_edit_numcnt ++;

		if(	(lab_current == lab_right_reflev_val && ((spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV || spec_unit == SPEC_dBuA) && spec_edit_numcnt > 3)) || \
			(lab_current == lab_right_reflev_val && ((spec_unit == SPEC_VOLT || spec_unit == SPEC_WATT) && spec_edit_numcnt > 7)) || \
			(lab_current == lab_right_rbw_val && spec_edit_numcnt > 8) || \
			(lab_current == lab_right_sweeptime_val && spec_edit_numcnt > 6) || \
			(lab_current == lab_inchart_Gant_val && spec_edit_numcnt > 5) || (lab_current == lab_inchart_refoffset_val && spec_edit_numcnt > 5) || \
			(lab_current == lab_inchart_peakthreshold_val && spec_edit_numcnt > 5)  || (lab_current == lab_inchart_trg_val && spec_edit_numcnt > 5) || \
			(lab_current == lab_inchart_peakOFH_val && spec_edit_numcnt > 4) || (lab_current == lab_inchart_peakOFL_val && spec_edit_numcnt > 4) )
			; // @suppress("Suspicious semicolon")
		else
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, add_char);
	}

	if(spec_edit_flag == 4)
	{
		center_param_align_left(ta_current);
	}
	else if(spec_edit_flag == 6)
	{
		span_param_align_right(ta_current);
	}
}

static int zerofun(void *parm)
{
	debug("'0'\n");
	digitalbattonfun("0");
	return 0;
}

static int onefun(void *parm)
{
	debug("'1'\n");
	digitalbattonfun("1");
	return 0;
}

static int twofun(void *parm)
{
	debug("'2'\n");
	digitalbattonfun("2");
	return 0;
}

static int threefun(void *parm)
{
	debug("'3'\n");
	digitalbattonfun("3");
	return 0;
}

static int fourfun(void *parm)
{
	debug("'4'\n");
	digitalbattonfun("4");
	return 0;
}

static int fivefun(void *parm)
{
	debug("'5'\n");
	digitalbattonfun("5");
	return 0;
}

static int sixfun(void *parm)
{
	debug("'6'\n");
	digitalbattonfun("6");
	return 0;
}

static int sevenfun(void *parm)
{
	debug("'7'\n");
	digitalbattonfun("7");
	return 0;
}

static int eightfun(void *parm)
{
	debug("'8'\n");
	digitalbattonfun("8");
	return 0;
}

static int ninefun(void *parm)
{
	debug("'9'\n");
	digitalbattonfun("9");
	return 0;
}

static int dotfun(void *parm)
{
	debug("'.'\n");
	if(spec_edit_flag == 1 || ((spec_edit_flag == 8 || spec_edit_flag == 7) && (spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV || spec_unit == SPEC_dBuA)) || spec_edit_flag == 13 || \
			spec_edit_flag == 35 || spec_edit_flag == 37 )
		return 0;
	digitalbattonfun(".");
	return 0;
}

static uint8_t spec_cal_mark_move_speed(bool add)
{
	float  step;
	if(add == true)
	{
		step = ((float)common_addkey_speed_value() / 15.2588) + 1.0593;
	}
	else
	{
		step = ((float)common_subkey_speed_value() / 15.2588) + 1.0593;
	}
	uint8_t step_fin = (uint8_t)(logf(step)/logf(1.6)*4.0);
	return step_fin;
}

static int addfun(void *parm)
{
//	printf_str("spec_edit_flag = %d\n",spec_edit_flag);
	debug("'+'\n");
	if(spec_switch_edit_obj == true)
	{
		spec_edit_obj_swtich_add();
	}
	else
	{
		if(spec_edit_flag == 1)
		{
			mrkx_freq_add(spec_cal_mark_move_speed(true));
		}
		else if(spec_edit_flag == 3 || spec_edit_flag == 4)
		{
			spec_center_add();
			spec_edit_flag = 3;
		}
		else if(spec_edit_flag == 5 || spec_edit_flag == 6)
		{
			spec_span_add();
			spec_edit_flag = 5;
		}
		else if(spec_edit_flag == 7 || spec_edit_flag == 8)
		{
			spec_reflev_add();
			spec_edit_flag = 7;
		}
		else if(spec_edit_flag == 9 || spec_edit_flag == 10)
		{
			spec_rbw_add();
			spec_edit_flag = 9;
		}
		else if(spec_edit_flag == 11 || spec_edit_flag == 12)
		{
			spec_edit_flag = 11;
		}
		else if(spec_edit_flag == 13 || spec_edit_flag == 14)
		{
			spec_sweeptime_add();
			spec_edit_flag = 13;
		}
		else if(spec_edit_flag == 15 || spec_edit_flag == 16)
		{
			spec_refoffset_add();
			spec_edit_flag = 15;
		}
		else if(spec_edit_flag == 17 || spec_edit_flag == 18)
		{
			spec_shift_step_add();
		}
		else if(spec_edit_flag == 19 || spec_edit_flag == 20)
		{
			spec_Gant_add();
			spec_edit_flag = 19;
		}
		else if(spec_edit_flag == 21 || spec_edit_flag == 22)
		{
			spec_trg_add();
			spec_edit_flag = 21;
		}
		else if(spec_edit_flag == 23 || spec_edit_flag == 24)
		{
			spec_peakfreqgap_add();
			spec_edit_flag = 23;
		}
		else if(spec_edit_flag == 25)
		{
			spec_peak_list_add();
		}
		else if(spec_edit_flag == 27)
		{
			spec_detect_method_add();
		}
		else if(spec_edit_flag == 29 || spec_edit_flag == 30)
		{
			spec_peakthreshold_add();
			spec_edit_flag = 29;
		}
		else if(spec_edit_flag == 31)
		{
			spec_peak_filename_add();
		}
		else if(spec_edit_flag == 35 || spec_edit_flag == 36)
		{
			spec_peakOFH_add();
			spec_edit_flag = 35;
		}
		else if(spec_edit_flag == 37 || spec_edit_flag == 38)
		{
			spec_peakOFL_add();
			spec_edit_flag = 37;
		}
		else if(spec_edit_flag == 39 || spec_edit_flag == 40)
		{
			spec_peakstartfreq_add();
			spec_edit_flag = 39;
		}
		else if(spec_edit_flag == 41 || spec_edit_flag == 42)
		{
			spec_peakspacefreq_add();
			spec_edit_flag = 41;
		}
		else
		{
			centerspan_setting_fault_handler();
		}
	}
	return 0;
}
static int encode_addfun(void *parm)
{
	debug("'+'\n");
	if(spec_switch_edit_obj == true)
	{
		spec_edit_obj_swtich_add();
	}
	else
	{
		if(spec_edit_flag == 1)
		{
			uint8_t encode_value = pow(2,common_encoder_up_value()) - 1;
			mrkx_freq_add(encode_value);
		}
		else if(spec_edit_flag == 3 || spec_edit_flag == 4)
		{
			spec_center_add();
			spec_edit_flag = 3;
		}
		else if(spec_edit_flag == 5 || spec_edit_flag == 6)
		{
			spec_span_add();
			spec_edit_flag = 5;
		}
		else if(spec_edit_flag == 7 || spec_edit_flag == 8)
		{
			spec_reflev_add();
			spec_edit_flag = 7;
		}
		else if(spec_edit_flag == 9 || spec_edit_flag == 10)
		{
			spec_rbw_add();
			spec_edit_flag = 9;
		}
		else if(spec_edit_flag == 11 || spec_edit_flag == 12)
		{
			spec_edit_flag = 11;
		}
		else if(spec_edit_flag == 13 || spec_edit_flag == 14)
		{
			spec_sweeptime_add();
			spec_edit_flag = 13;
		}
		else if(spec_edit_flag == 15 || spec_edit_flag == 16)
		{
			spec_refoffset_add();
			spec_edit_flag = 15;
		}
		else if(spec_edit_flag == 17 || spec_edit_flag == 18)
		{
			spec_shift_step_add();
		}
		else if(spec_edit_flag == 19 || spec_edit_flag == 20)
		{	
			spec_Gant_add();
			spec_edit_flag = 19;
		}
		else if(spec_edit_flag == 21 || spec_edit_flag == 22)
		{
			spec_trg_add();
			spec_edit_flag = 21;
		}
		else if(spec_edit_flag == 23 || spec_edit_flag == 24)
		{
			spec_peakfreqgap_add();
			spec_edit_flag = 23;
		}
		else if(spec_edit_flag == 25)
		{
			spec_peak_list_add();
		}
		else if(spec_edit_flag == 27)
		{
			spec_detect_method_add();
		}
		else if(spec_edit_flag == 29 || spec_edit_flag == 30)
		{
			spec_peakthreshold_add();
			spec_edit_flag = 29;
		}
		else if(spec_edit_flag == 31)
		{
			spec_peak_filename_add();
		}
		else if(spec_edit_flag == 35 || spec_edit_flag == 36)
		{
			spec_peakOFH_encode_add();
			spec_edit_flag = 35;
		}
		else if(spec_edit_flag == 37 || spec_edit_flag == 38)
		{
			spec_peakOFL_encode_add();
			spec_edit_flag = 37;
		}
		else if(spec_edit_flag == 39 || spec_edit_flag == 40)
		{
			spec_peakstartfreq_add();
			spec_edit_flag = 39;
		}
		else if(spec_edit_flag == 41 || spec_edit_flag == 42)
		{
			spec_peakspacefreq_add();
			spec_edit_flag = 41;
		}
		else
		{
			centerspan_setting_fault_handler();
		}
	}
	return 0;
}
static int long_addfun(void *parm)
{
	debug("long'+'\n");
	if(spec_switch_edit_obj == true)
	{
		spec_edit_obj_swtich_add();
	}
	else
	{
		if(spec_edit_flag == 1)
		{
			mrkx_freq_add(spec_cal_mark_move_speed(true));
		}
		else if(spec_edit_flag == 3 || spec_edit_flag == 4)
		{
			spec_center_add();
			spec_edit_flag = 3;
		}
		else if(spec_edit_flag == 5 || spec_edit_flag == 6)
		{
			spec_span_add();
			spec_edit_flag = 5;
		}
		else if(spec_edit_flag == 7 || spec_edit_flag == 8)
		{
			spec_reflev_add();
			spec_edit_flag = 7;
		}
		else if(spec_edit_flag == 9 || spec_edit_flag == 10)
		{
			spec_rbw_add();
			spec_edit_flag = 9;
		}
		else if(spec_edit_flag == 11 || spec_edit_flag == 12)
		{
			spec_edit_flag = 11;
		}
		else if(spec_edit_flag == 13 || spec_edit_flag == 14)
		{
			spec_sweeptime_add();
			spec_edit_flag = 13;
		}
		else if(spec_edit_flag == 15 || spec_edit_flag == 16)
		{
			spec_refoffset_add();
			spec_edit_flag = 15;
		}
		else if(spec_edit_flag == 17 || spec_edit_flag == 18)
		{
			spec_shift_step_add();
		}
		else if(spec_edit_flag == 19 || spec_edit_flag == 20)
		{
			spec_Gant_add();
			spec_edit_flag = 19;
		}
		else if(spec_edit_flag == 21 || spec_edit_flag == 22)
		{
			spec_trg_add();
			spec_edit_flag = 21;
		}
		else if(spec_edit_flag == 23 || spec_edit_flag == 24)
		{
			spec_peakfreqgap_add();
			spec_edit_flag = 23;
		}
		else if(spec_edit_flag == 25)
		{
			spec_peak_list_add();
		}
		else if(spec_edit_flag == 27)
		{
			spec_detect_method_add();
		}
		else if(spec_edit_flag == 29 || spec_edit_flag == 30)
		{
			spec_peakthreshold_add();
			spec_edit_flag = 29;
		}
		else if(spec_edit_flag == 31)
		{
			spec_peak_filename_add();
		}
		else if(spec_edit_flag == 35 || spec_edit_flag == 36)
		{
			spec_peakOFH_add();
			spec_edit_flag = 35;
		}
		else if(spec_edit_flag == 37 || spec_edit_flag == 38)
		{
			spec_peakOFL_add();
			spec_edit_flag = 37;
		}
		else if(spec_edit_flag == 39 || spec_edit_flag == 40)
		{
			spec_peakstartfreq_add();
			spec_edit_flag = 39;
		}
		else if(spec_edit_flag == 41 || spec_edit_flag == 42)
		{
			spec_peakspacefreq_add();
			spec_edit_flag = 41;
		}
		else
		{
			centerspan_setting_fault_handler();
		}
	}
	return 0;
}
static int continue_addfun(void *parm)
{
	debug("continue'+'\n");
	if(spec_switch_edit_obj == true)
	{
		spec_edit_obj_swtich_add();
	}
	else
	{
		if(spec_edit_flag == 1)
		{
			mrkx_freq_add(spec_cal_mark_move_speed(true));
		}
		else if(spec_edit_flag == 3 || spec_edit_flag == 4)
		{
			spec_center_add();
			spec_edit_flag = 3;
		}
		else if(spec_edit_flag == 5 || spec_edit_flag == 6)
		{
			spec_span_add();
			spec_edit_flag = 5;
		}
		else if(spec_edit_flag == 7 || spec_edit_flag == 8)
		{
			spec_reflev_add();
			spec_edit_flag = 7;
		}
		else if(spec_edit_flag == 9 || spec_edit_flag == 10)
		{
			spec_rbw_add();
			spec_edit_flag = 9;
		}
		else if(spec_edit_flag == 11 || spec_edit_flag == 12)
		{
			spec_edit_flag = 11;
		}
		else if(spec_edit_flag == 13 || spec_edit_flag == 14)
		{
			spec_sweeptime_add();
			spec_edit_flag = 13;
		}
		else if(spec_edit_flag == 15 || spec_edit_flag == 16)
		{
			spec_refoffset_add();
			spec_edit_flag = 15;
		}
		else if(spec_edit_flag == 17 || spec_edit_flag == 18)
		{
			spec_shift_step_add();
		}
		else if(spec_edit_flag == 19 || spec_edit_flag == 20)
		{
			spec_Gant_add();
			spec_edit_flag = 19;
		}
		else if(spec_edit_flag == 21 || spec_edit_flag == 22)
		{
			spec_trg_add();
			spec_edit_flag = 21;
		}
		else if(spec_edit_flag == 23 || spec_edit_flag == 24)
		{
			spec_peakfreqgap_add();
			spec_edit_flag = 23;
		}
		else if(spec_edit_flag == 25)
		{
			spec_peak_list_add();
		}
		else if(spec_edit_flag == 27)
		{
			spec_detect_method_add();
		}
		else if(spec_edit_flag == 29 || spec_edit_flag == 30)
		{
			spec_peakthreshold_add();
			spec_edit_flag = 29;
		}
		else if(spec_edit_flag == 31)
		{
			spec_peak_filename_add();
		}
		else if(spec_edit_flag == 35 || spec_edit_flag == 36)
		{
			spec_peakOFH_add();
			spec_edit_flag = 35;
		}
		else if(spec_edit_flag == 37 || spec_edit_flag == 38)
		{
			spec_peakOFL_add();
			spec_edit_flag = 37;
		}
		else if(spec_edit_flag == 39 || spec_edit_flag == 40)
		{
			spec_peakstartfreq_add();
			spec_edit_flag = 39;
		}
		else if(spec_edit_flag == 41 || spec_edit_flag == 42)
		{
			spec_peakspacefreq_add();
			spec_edit_flag = 41;
		}
		else
		{
			centerspan_setting_fault_handler();
		}
	}
	return 0;
}

static int fast_addfun(void *parm)
{
	debug("fast'+'\n");
	if(spec_switch_edit_obj == true)
	{
		spec_edit_obj_swtich_add();
	}
	else
	{
		if(spec_edit_flag == 1)
		{
			mrkx_freq_add(spec_cal_mark_move_speed(true));
		}
		else if(spec_edit_flag == 3 || spec_edit_flag == 4)
		{
			spec_center_add();
			spec_edit_flag = 3;
		}
		else if(spec_edit_flag == 5 || spec_edit_flag == 6)
		{
			spec_span_add();
			spec_edit_flag = 5;
		}
		else if(spec_edit_flag == 7 || spec_edit_flag == 8)
		{
			spec_reflev_add();
			spec_edit_flag = 7;
		}
		else if(spec_edit_flag == 9 || spec_edit_flag == 10)
		{
			spec_rbw_add();
			spec_edit_flag = 9;
		}
		else if(spec_edit_flag == 11 || spec_edit_flag == 12)
		{
			spec_edit_flag = 11;
		}
		else if(spec_edit_flag == 13 || spec_edit_flag == 14)
		{
			spec_sweeptime_add();
			spec_edit_flag = 13;
		}
		else if(spec_edit_flag == 15 || spec_edit_flag == 16)
		{
			spec_refoffset_add();
			spec_edit_flag = 15;
		}
		else if(spec_edit_flag == 17 || spec_edit_flag == 18)
		{
			spec_shift_step_add();
		}
		else if(spec_edit_flag == 19 || spec_edit_flag == 20)
		{
			spec_Gant_add();
			spec_edit_flag = 19;
		}
		else if(spec_edit_flag == 21 || spec_edit_flag == 22)
		{
			spec_trg_add();
			spec_edit_flag = 21;
		}
		else if(spec_edit_flag == 23 || spec_edit_flag == 24)
		{
			spec_peakfreqgap_add();
			spec_edit_flag = 23;
		}
		else if(spec_edit_flag == 25)
		{
			spec_peak_list_add();
		}
		else if(spec_edit_flag == 27)
		{
			spec_detect_method_add();
		}
		else if(spec_edit_flag == 29 || spec_edit_flag == 30)
		{
			spec_peakthreshold_add();
			spec_edit_flag = 29;
		}
		else if(spec_edit_flag == 31)
		{
			spec_peak_filename_add();
		}
		else if(spec_edit_flag == 35 || spec_edit_flag == 36)
		{
			spec_peakOFH_add();
			spec_edit_flag = 35;
		}
		else if(spec_edit_flag == 37 || spec_edit_flag == 38)
		{
			spec_peakOFL_add();
			spec_edit_flag = 37;
		}
		else if(spec_edit_flag == 39 || spec_edit_flag == 40)
		{
			spec_peakstartfreq_add();
			spec_edit_flag = 39;
		}
		else if(spec_edit_flag == 41 || spec_edit_flag == 42)
		{
			spec_peakspacefreq_add();
			spec_edit_flag = 41;
		}
		else
		{
			centerspan_setting_fault_handler();
		}
	}
	return 0;
}

static int subfun(void *parm)
{
	debug("'-'\n");
	if(spec_switch_edit_obj == true)
	{
		spec_edit_obj_swtich_sub();
	}
	else
	{
		if(spec_edit_flag == 1)
		{
			mrkx_freq_sub(spec_cal_mark_move_speed(false));
		}
		else if(spec_edit_flag == 3 || spec_edit_flag == 4)
		{
			spec_center_sub();
			spec_edit_flag = 3;
		}
		else if(spec_edit_flag == 5 || spec_edit_flag == 6)
		{
			spec_span_sub();
			spec_edit_flag = 5;
		}
		else if(spec_edit_flag == 7 || spec_edit_flag == 8)
		{
			spec_reflev_sub();
			spec_edit_flag = 7;
		}
		else if(spec_edit_flag == 9 || spec_edit_flag == 10)
		{
			spec_rbw_sub();
			spec_edit_flag = 9;
		}
		else if(spec_edit_flag == 11 || spec_edit_flag == 12)
		{
			spec_edit_flag = 11;
		}
		else if(spec_edit_flag == 13 || spec_edit_flag == 14)
		{
			spec_sweeptime_sub();
			spec_edit_flag = 13;
		}
		else if(spec_edit_flag == 15 || spec_edit_flag == 16)
		{
			spec_refoffset_sub();
			spec_edit_flag = 15;
		}
		else if(spec_edit_flag == 17 || spec_edit_flag == 18)
		{
			spec_shift_step_sub();
		}
		else if(spec_edit_flag == 19 || spec_edit_flag == 20)
		{
			spec_Gant_sub();
			spec_edit_flag = 19;
		}
		else if(spec_edit_flag == 21 || spec_edit_flag == 22)
		{
			spec_trg_sub();
			spec_edit_flag = 21;
		}
		else if(spec_edit_flag == 23 || spec_edit_flag == 24)
		{
			spec_peakfreqgap_sub();
			spec_edit_flag = 23;
		}
		else if(spec_edit_flag == 25)
		{
			spec_peak_list_sub();
		}
		else if(spec_edit_flag == 27)
		{
			spec_detect_method_sub();
		}
		else if(spec_edit_flag == 29 || spec_edit_flag == 30)
		{
			spec_peakthreshold_sub();
			spec_edit_flag = 29;
		}
		else if(spec_edit_flag == 31)
		{
			spec_peak_filename_sub();
		}
		else if(spec_edit_flag == 35 || spec_edit_flag == 36)
		{
			spec_peakOFH_sub();
			spec_edit_flag = 35;
		}
		else if(spec_edit_flag == 37 || spec_edit_flag == 38)
		{
			spec_peakOFL_sub();
			spec_edit_flag = 37;
		}
		else if(spec_edit_flag == 39 || spec_edit_flag == 40)
		{
			spec_peakstartfreq_sub();
			spec_edit_flag = 39;
		}
		else if(spec_edit_flag == 41 || spec_edit_flag == 42)
		{
			spec_peakspacefreq_sub();
			spec_edit_flag = 41;
		}
		else
		{
			centerspan_setting_fault_handler();
		}
	}
	return 0;
}
static int encode_subfun(void *parm)
{
	debug("'-'\n");
	if(spec_switch_edit_obj == true)
	{
		spec_edit_obj_swtich_sub();
	}
	else
	{
		if(spec_edit_flag == 1)
		{
			uint8_t encode_value = pow(2,common_encoder_up_value()) - 1;
			mrkx_freq_sub(encode_value);
		}
		else if(spec_edit_flag == 3 || spec_edit_flag == 4)
		{
			spec_center_sub();
			spec_edit_flag = 3;
		}
		else if(spec_edit_flag == 5 || spec_edit_flag == 6)
		{
			spec_span_sub();
			spec_edit_flag = 5;
		}
		else if(spec_edit_flag == 7 || spec_edit_flag == 8)
		{
			spec_reflev_sub();
			spec_edit_flag = 7;
		}
		else if(spec_edit_flag == 9 || spec_edit_flag == 10)
		{
			spec_rbw_sub();
			spec_edit_flag = 9;
		}
		else if(spec_edit_flag == 11 || spec_edit_flag == 12)
		{
			spec_edit_flag = 11;
		}
		else if(spec_edit_flag == 13 || spec_edit_flag == 14)
		{
			spec_sweeptime_sub();
			spec_edit_flag = 13;
		}
		else if(spec_edit_flag == 15 || spec_edit_flag == 16)
		{
			spec_refoffset_sub();
			spec_edit_flag = 15;
		}
		else if(spec_edit_flag == 17 || spec_edit_flag == 18)
		{
			spec_shift_step_sub();
		}
		else if(spec_edit_flag == 19 || spec_edit_flag == 20)
		{
			spec_Gant_sub();
			spec_edit_flag = 19;
		}
		else if(spec_edit_flag == 21 || spec_edit_flag == 22)
		{
			spec_trg_sub();
			spec_edit_flag = 21;
		}
		else if(spec_edit_flag == 23 || spec_edit_flag == 24)
		{
			spec_peakfreqgap_sub();
			spec_edit_flag = 23;
		}
		else if(spec_edit_flag == 25)
		{
			spec_peak_list_sub();
		}
		else if(spec_edit_flag == 27)
		{
			spec_detect_method_sub();
		}
		else if(spec_edit_flag == 29 || spec_edit_flag == 30)
		{
			spec_peakthreshold_sub();
			spec_edit_flag = 29;
		}
		else if(spec_edit_flag == 31)
		{
			spec_peak_filename_sub();
		}
		else if(spec_edit_flag == 35 || spec_edit_flag == 36)
		{
			spec_peakOFH_encode_sub();
			spec_edit_flag = 35;
		}
		else if(spec_edit_flag == 37 || spec_edit_flag == 38)
		{
			spec_peakOFL_encode_sub();
			spec_edit_flag = 37;
		}
		else if(spec_edit_flag == 39 || spec_edit_flag == 40)
		{
			spec_peakstartfreq_sub();
			spec_edit_flag = 39;
		}
		else if(spec_edit_flag == 41 || spec_edit_flag == 42)
		{
			spec_peakspacefreq_sub();
			spec_edit_flag = 41;
		}
		else
		{
			centerspan_setting_fault_handler();
		}
	}
	return 0;
}
static int long_subfun(void *parm)
{
	debug("long'c-'\n");
	if(spec_switch_edit_obj == true)
	{
		spec_edit_obj_swtich_sub();
	}
	else
	{
		if(spec_edit_flag == 1)
		{
			mrkx_freq_sub(spec_cal_mark_move_speed(false));
		}
		else if(spec_edit_flag == 3 || spec_edit_flag == 4)
		{
			spec_center_sub();
			spec_edit_flag = 3;
		}
		else if(spec_edit_flag == 5 || spec_edit_flag == 6)
		{
			spec_span_sub();
			spec_edit_flag = 5;
		}
		else if(spec_edit_flag == 7 || spec_edit_flag == 8)
		{
			spec_reflev_sub();
			spec_edit_flag = 7;
		}
		else if(spec_edit_flag == 9 || spec_edit_flag == 10)
		{
			spec_rbw_sub();
			spec_edit_flag = 9;
		}
		else if(spec_edit_flag == 11 || spec_edit_flag == 12)
		{
			spec_edit_flag = 11;
		}
		else if(spec_edit_flag == 13 || spec_edit_flag == 14)
		{
			spec_sweeptime_sub();
			spec_edit_flag = 13;
		}
		else if(spec_edit_flag == 15 || spec_edit_flag == 16)
		{
			spec_refoffset_sub();
			spec_edit_flag = 15;
		}
		else if(spec_edit_flag == 17 || spec_edit_flag == 18)
		{
			spec_shift_step_sub();
		}
		else if(spec_edit_flag == 19 || spec_edit_flag == 20)
		{
			spec_Gant_sub();
			spec_edit_flag = 19;
		}
		else if(spec_edit_flag == 21 || spec_edit_flag == 22)
		{
			spec_trg_sub();
			spec_edit_flag = 21;
		}
		else if(spec_edit_flag == 23 || spec_edit_flag == 24)
		{
			spec_peakfreqgap_sub();
			spec_edit_flag = 23;
		}
		else if(spec_edit_flag == 25)
		{
			spec_peak_list_sub();
		}
		else if(spec_edit_flag == 27)
		{
			spec_detect_method_sub();
		}
		else if(spec_edit_flag == 29 || spec_edit_flag == 30)
		{
			spec_peakthreshold_sub();
			spec_edit_flag = 29;
		}
		else if(spec_edit_flag == 31)
		{
			spec_peak_filename_sub();
		}
		else if(spec_edit_flag == 35 || spec_edit_flag == 36)
		{
			spec_peakOFH_sub();
			spec_edit_flag = 35;
		}
		else if(spec_edit_flag == 37 || spec_edit_flag == 38)
		{
			spec_peakOFL_sub();
			spec_edit_flag = 37;
		}
		else if(spec_edit_flag == 39 || spec_edit_flag == 40)
		{
			spec_peakstartfreq_sub();
			spec_edit_flag = 39;
		}
		else if(spec_edit_flag == 41 || spec_edit_flag == 42)
		{
			spec_peakspacefreq_sub();
			spec_edit_flag = 41;
		}
		else
		{
			centerspan_setting_fault_handler();
		}
	}
	return 0;
}
static int continue_subfun(void *parm)
{
	debug("continue'c-'\n");
	if(spec_switch_edit_obj == true)
	{
		spec_edit_obj_swtich_sub();
	}
	else
	{
		if(spec_edit_flag == 1)
		{
			mrkx_freq_sub(spec_cal_mark_move_speed(false));
		}
		else if(spec_edit_flag == 3 || spec_edit_flag == 4)
		{
			spec_center_sub();
			spec_edit_flag = 3;
		}
		else if(spec_edit_flag == 5 || spec_edit_flag == 6)
		{
			spec_span_sub();
			spec_edit_flag = 5;
		}
		else if(spec_edit_flag == 7 || spec_edit_flag == 8)
		{
			spec_reflev_sub();
			spec_edit_flag = 7;
		}
		else if(spec_edit_flag == 9 || spec_edit_flag == 10)
		{
			spec_rbw_sub();
			spec_edit_flag = 9;
		}
		else if(spec_edit_flag == 11 || spec_edit_flag == 12)
		{
			spec_edit_flag = 11;
		}
		else if(spec_edit_flag == 13 || spec_edit_flag == 14)
		{
			spec_sweeptime_sub();
			spec_edit_flag = 13;
		}
		else if(spec_edit_flag == 15 || spec_edit_flag == 16)
		{
			spec_refoffset_sub();
			spec_edit_flag = 15;
		}
		else if(spec_edit_flag == 17 || spec_edit_flag == 18)
		{
			spec_shift_step_sub();
		}
		else if(spec_edit_flag == 19 || spec_edit_flag == 20)
		{
			spec_Gant_sub();
			spec_edit_flag = 19;
		}
		else if(spec_edit_flag == 21 || spec_edit_flag == 22)
		{
			spec_trg_sub();
			spec_edit_flag = 21;
		}
		else if(spec_edit_flag == 23 || spec_edit_flag == 24)
		{
			spec_peakfreqgap_sub();
			spec_edit_flag = 23;
		}
		else if(spec_edit_flag == 25)
		{
			spec_peak_list_sub();
		}
		else if(spec_edit_flag == 27)
		{
			spec_detect_method_sub();
		}
		else if(spec_edit_flag == 29 || spec_edit_flag == 30)
		{
			spec_peakthreshold_sub();
			spec_edit_flag = 29;
		}
		else if(spec_edit_flag == 31)
		{
			spec_peak_filename_sub();
		}
		else if(spec_edit_flag == 35 || spec_edit_flag == 36)
		{
			spec_peakOFH_sub();
			spec_edit_flag = 35;
		}
		else if(spec_edit_flag == 37 || spec_edit_flag == 38)
		{
			spec_peakOFL_sub();
			spec_edit_flag = 37;
		}
		else if(spec_edit_flag == 39 || spec_edit_flag == 40)
		{
			spec_peakstartfreq_sub();
			spec_edit_flag = 39;
		}
		else if(spec_edit_flag == 41 || spec_edit_flag == 42)
		{
			spec_peakspacefreq_sub();
			spec_edit_flag = 41;
		}
		else
		{
			centerspan_setting_fault_handler();
		}
	}
	return 0;
}
static int fast_subfun(void *parm)
{
	debug("fast'c-'\n");
	if(spec_switch_edit_obj == true)
	{
		spec_edit_obj_swtich_sub();
	}
	else
	{
		if(spec_edit_flag == 1)
		{
			mrkx_freq_sub(spec_cal_mark_move_speed(false));
		}
		else if(spec_edit_flag == 3 || spec_edit_flag == 4)
		{
			spec_center_sub();
			spec_edit_flag = 3;
		}
		else if(spec_edit_flag == 5 || spec_edit_flag == 6)
		{
			spec_span_sub();
			spec_edit_flag = 5;
		}
		else if(spec_edit_flag == 7 || spec_edit_flag == 8)
		{
			spec_reflev_sub();
			spec_edit_flag = 7;
		}
		else if(spec_edit_flag == 9 || spec_edit_flag == 10)
		{
			spec_rbw_sub();
			spec_edit_flag = 9;
		}
		else if(spec_edit_flag == 11 || spec_edit_flag == 12)
		{
			spec_edit_flag = 11;
		}
		else if(spec_edit_flag == 13 || spec_edit_flag == 14)
		{
			spec_sweeptime_sub();
			spec_edit_flag = 13;
		}
		else if(spec_edit_flag == 15 || spec_edit_flag == 16)
		{
			spec_refoffset_sub();
			spec_edit_flag = 15;
		}
		else if(spec_edit_flag == 17 || spec_edit_flag == 18)
		{
			spec_shift_step_sub();
		}
		else if(spec_edit_flag == 19 || spec_edit_flag == 20)
		{
			spec_Gant_sub();
			spec_edit_flag = 19;
		}
		else if(spec_edit_flag == 21 || spec_edit_flag == 22)
		{
			spec_trg_sub();
			spec_edit_flag = 21;
		}
		else if(spec_edit_flag == 23 || spec_edit_flag == 24)
		{
			spec_peakfreqgap_sub();
			spec_edit_flag = 23;
		}
		else if(spec_edit_flag == 25)
		{
			spec_peak_list_sub();
		}
		else if(spec_edit_flag == 27)
		{
			spec_detect_method_sub();
		}
		else if(spec_edit_flag == 29 || spec_edit_flag == 30)
		{
			spec_peakthreshold_sub();
			spec_edit_flag = 29;
		}
		else if(spec_edit_flag == 31)
		{
			spec_peak_filename_sub();
		}
		else if(spec_edit_flag == 35 || spec_edit_flag == 36)
		{
			spec_peakOFH_sub();
			spec_edit_flag = 35;
		}
		else if(spec_edit_flag == 37 || spec_edit_flag == 38)
		{
			spec_peakOFL_sub();
			spec_edit_flag = 37;
		}
		else if(spec_edit_flag == 39 || spec_edit_flag == 40)
		{
			spec_peakstartfreq_sub();
			spec_edit_flag = 39;
		}
		else if(spec_edit_flag == 41 || spec_edit_flag == 42)
		{
			spec_peakspacefreq_sub();
			spec_edit_flag = 41;
		}
		else
		{
			centerspan_setting_fault_handler();
		}
	}
	return 0;
}

static int enterfun(void *parm)
{	
	debug("'enter'\n");
	uint8_t spec_mask_marker_move_next = 0;
	if((spec_unit == SPEC_VOLT || spec_unit == SPEC_WATT) && spec_edit_flag == 15)	//mask ref offset linear unit
	{
		if(spec_edit_flag == 7)
		{
			exit_lab_set_step(&style_right_reflev_val);
		}
		else if(spec_edit_flag == 15)
		{
			exit_lab_set_step(&style_inchart_refoffset_val);
		}
		spec_recovery_edit_bg_color();
		return 0;
	}
				printf_str("spec_edit_flag == %d\n",spec_edit_flag);
	if(spec_edit_obj_can_type == true)
	{
		if(spec_edit_flag == 1)
		{
		}
		else if(spec_edit_flag == 2)
		{
			exit_mrkx_text_edit(1000000);
//			strfunc_menuBar.changeHead(str_spec_menuBar.pstr_menuHead->next, MENU_LEV2);
			strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
			spec_mask_marker_move_next = 1;
		}
		else if(spec_edit_flag == 3)
		{
			exit_freq_text_edit();
			strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
		}
		else if(spec_edit_flag == 4)
		{
			center_freq_limit(1000000);
			exit_freq_text_edit();
			strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);

		}
		else if(spec_edit_flag == 5)
		{
			exit_span_text_edit();
//			strfunc_menuBar.changeHead(str_span_menuBar.pstr_menuHead->next, MENU_LEV2);
			strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
		}
		else if(spec_edit_flag == 6)
		{
			span_bandwidth_limit(1000000);
			exit_span_text_edit();
//			strfunc_menuBar.changeHead(str_span_menuBar.pstr_menuHead->next, MENU_LEV2);
			strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
		}
		else if(spec_edit_flag == 7)
		{
			exit_lab_set_step(&style_right_reflev_val);
			strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 8)
		{
			exit_reflev_lab_set_text(0);
			strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 9)
		{
			exit_lab_set_step(&style_right_rbw_val);
			strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 10)
		{
			rbw_bandwidth_limit(1000000);
			exit_rbw_lab_set_text();
			strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
		}
		else if(spec_edit_flag == 12)
		{
			exit_scale_ta_set_text();
			strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 13)
		{
			exit_lab_set_step(&style_right_sweeptime_val);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 14)
		{
			exit_sweeptime_lab_set_text();
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 15)
		{
			exit_lab_set_step(&style_inchart_refoffset_val);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 16)
		{
			exit_refoffset_lab_set_text(true);
			strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 17)	//shitf step ++/-- enter
		{
//			spec_shift_step_exit();
//			spec_edit_flag_clear();
//			spec_switch_edit_obj = false;
//			spec_step_exit_active_centerorspan_type();
			spec_step_sub_back_func();
			return 0;
		}
		else if(spec_edit_flag == 18)	//shitf step edit enter
		{
			freq_step_limit(1000000);
//			spec_shift_step_exit();
			strfunc_menuBar.changeHead(str_spec_step_sub_menuBar.pstr_menuHead->next, MENU_LEV2);
			spec_step_sub_center_custom_func();
			spec_edit_flag_clear();
//			spec_switch_edit_obj = false;
//			spec_step_exit_active_centerorspan_type();
			return 0;
		}
		else if(spec_edit_flag == 19)
		{	
			exit_lab_set_step(&style_inchart_Gant_val);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 20)
		{
			exit_Gant_lab_set_text(true);
			//strfunc_menuBar.changeHead(str_spec_menu_more1_menuBar.pstr_menuHead->next, MENU_LEV2);
			strfunc_menuBar.changeHead(str_spec_menu_Advanced_menuBar.pstr_menuHead->next, MENU_LEV2);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 21)
		{
			exit_lab_set_step(&style_inchart_trg_val);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 22)
		{
			exit_trg_lab_set_text(0);
			strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 23)
		{
			exit_lab_set_step(&style_inchart_peakfreqgap_val);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 24)	//peak freqgap edit enter
		{
			exit_peakfreqgap_lab_set_text(1000);
			strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
//			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 25)
		{
			if(peak_toreceiver_comfirm_func(peak_list_row_index) == 1)
				return 0;
		}
		else if(spec_edit_flag == 27)
		{
			exit_lab_set_step(&style_right_detection_val);
		}
		else if(spec_edit_flag == 29)
		{
			exit_lab_set_step(&style_inchart_peakthreshold_val);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 30)
		{
			exit_peakthreshold_lab_set_text(0);
			strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 31)
		{
			peak_filename_comfirm_func(peak_filename_row_index);
			return 0;
		}
		else if(spec_edit_flag == 33)	//rbw step edit ++/-- enter
		{
			spec_rbw_step_exit();
			spec_edit_flag_clear();
			spec_switch_edit_obj = false;
		}
		else if(spec_edit_flag == 34)	//rbw step edit enter
		{
			rbw_step_limit(1000000);
			spec_rbw_step_exit();
			strfunc_menuBar.changeHead(str_spec_rbw_step_menuBar.pstr_menuHead->next, MENU_LEV2);
			spec_edit_flag_clear();
			spec_step_exit_active_rbw_type();
		}
		else if(spec_edit_flag == 35)
		{
			exit_lab_set_step(&style_inchart_peakOFH_val);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 36)	//peak OFH edit enter
		{
			exit_peakOFH_lab_set_text();
		}
		else if(spec_edit_flag == 37)
		{
			exit_lab_set_step(&style_inchart_peakOFL_val);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 38)	//peak OFH edit enter
		{
			exit_peakOFL_lab_set_text();
		}
		else if(spec_edit_flag == 39)
		{
			exit_lab_set_step(&style_inchart_peakstartfreq_val);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 40)	//peak startfreq edit enter
		{
			exit_peakstartfreq_lab_set_text(1000000);
			strfunc_menuBar.changeHead(str_freqround_menuBar.pstr_menuHead->next, MENU_LEV2);
//			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 41)
		{
			exit_lab_set_step(&style_inchart_peakspacefreq_val);
			spec_edit_flag_clear();
		}
		else if(spec_edit_flag == 42)	//peak spacefreq edit enter
		{
			exit_peakspacefreq_lab_set_text(1000);
			strfunc_menuBar.changeHead(str_freqround_menuBar.pstr_menuHead->next, MENU_LEV2);
//			spec_edit_flag_clear();
		}
		else
		{
		}

	}
	else
	{

	}

	if((spec_edit_flag >= 3 && spec_edit_flag <= 10) || spec_edit_flag == 27)
	{
		spec_switch_edit_obj = !spec_switch_edit_obj;
		if(spec_switch_edit_obj == false)
		{
			invert_edit_val_background_color(true);
			spec_edit_obj_can_type = true;
		}
		else
		{
			//cancel value's background color
		}
	}
	else if(spec_edit_flag == 15 || spec_edit_flag == 19 || spec_edit_flag == 21 || spec_edit_flag == 23 || spec_edit_flag == 29 || spec_edit_flag == 35 || spec_edit_flag == 37 || \
			spec_edit_flag == 39 || spec_edit_flag == 41)
	{
		spec_switch_edit_obj = !spec_switch_edit_obj;
		if(spec_switch_edit_obj == false)
		{
			invert_edit_val_background_color_inchart(true);
			spec_edit_obj_can_type = true;
		}
	}
	else
	{
		if(spec_mask_marker_move_next == 0)
		{
			if(spec_edit_flag == 1)
			{
				debug("it is marker menu");
				marker_move_to_next();	//switch between m1 to m4
	//			centerspan_setting_fault_handler();
			}
			else
				spec_switch_addsub_and_type_true();
		}
	}

	return 0;
}
void spec_enter_func(void)
{
	enterfun(NULL);
}


#include "../common/statusBar.h"
static warnStr warn_no_mapping =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};


static int do_NULL(void *parm)
{
	static int i=0;
	strfunc_statusBar.warn_on(&warn_no_mapping, "No mapping");
	itf_beep_sound(1);
	debug("press wheel time:%d\n",i++);
	return 0;
}

//static int shiftzerofun(void *parm)
//{
//	debug("shift_0\n");
//	return 0;
//}

#include "../common/statusBar.h"
static warnStr warn_Saving =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};
static int shiftzerofun(void *parm)
{
	debug("shift_0\n");
//	spec_param_save();
//	strfunc_statusBar.warn_on(&warn_Saving, "Saving . . .");
//	itf_beep_sound(1);
	return 0;
}



static int shiftonefun(void *parm)
{
	debug("shift_1\n");
	spec_param_save();
	strfunc_statusBar.warn_on(&warn_Saving, "Saving . . .");
	itf_beep_sound(1);
	return 0;
}
//static int shifttwofun(void *parm)
//{
//	debug("shift_2\n");
//	return 0;
//}
//static int shiftthreefun(void *parm)
//{
//	debug("shift_3\n");
//	return 0;
//}
//static int shiftfourfun(void *parm)
//{
//	debug("shift_4\n");
//	return 0;
//}
static int shiftfivefun(void *parm)
{
	debug("shift_5\n");
	void spec_peakrecord_enterInit(void);
	spec_peakrecord_enterInit();
	return 0;
}
//static int shiftsixfun(void *parm)
//{
//	debug("shift_6\n");
//	return 0;
//}
static int shiftsevenfun(void *parm)
{
//	centerspan_setting_fault_handler();
	debug("shift_7\n");
	spec_shift_step_func();
	return 0;
}
static int shifteightfun(void *parm)
{
	centerspan_setting_fault_handler();
	spec_shift_att();
	debug("shift_8\n");
	return 0;
}
//static int shiftninefun(void *parm)
//{
//	debug("shift_9\n");
//	return 0;
//}
//static int shiftdotfun(void *parm)
//{
//	debug("shift_.\n");
//	return 0;
//}
//static int shiftenterfun(void *parm)
//{
//	debug("shift_enter\n");
//	return 0;
//}
static int spec_mode_shiftfunc(void *parm)
{
//	centerspan_setting_fault_handler();
	spec_portswitch_func();
	debug("shift_mode\n");
	return 0;
}

/**
 * 描述  ： 数字键按键初始化
 * 参数  ： menu 指向 menuStr 类型的指针
 * 参数  ： batton 按键值
 * 返回值： 指向 menuStr 类型的指针
**/
static menuStr* spec_dig_btn_strinit(menuStr* menu, uint16_t nor_button, int (*fun)(void* param) ,uint16_t shift_button, int (*shiftfun)(void* param))	//,uint16_t shift_button, int (*shiftfun)(void* param)
{
	menu->func = fun;
	menu->shiftfunc = shiftfun;
	menu->pi8_text = NULL;
	menu->u16_keyBind = nor_button;
	menu->u16_shiftkeyBind = shift_button;
	strfunc_menuBar.add(menu,&spec_digital_button.head);
	return menu;
}
static menuStr* spec_addsub_btn_strinit(menuStr* menu, uint16_t button, int (*fun)(void* param), uint16_t longbutton, int (*longfun)(void* param), uint16_t cbutton, int (*cfun)(void* param))
{
	menu->pi8_text = NULL;
	menu->func = fun;
	menu->u16_keyBind = button;
	menu->longfunc = longfun;
	menu->u16_longkeyBind = longbutton;
	menu->cfun = cfun;
	menu->u16_continue = cbutton;
	strfunc_menuBar.add(menu,&spec_digital_button.head);
	return menu;
}

int spec_af_func(void *param)
{
	extern void spec_span_enterInit(void);
	debug("spec af func\n");
	spec_span_enterInit();
	return 0;
}
int spec_af_longfunc(void *param)
{
	debug("spec af longfunc\n");
//	centerspan_setting_fault_handler();
	return 0;
}
int spec_af_shiftfunc(void *param)
{
	int spec_bw_enter(void *parameter);
	debug("spec af shiftfunc\n");
	if(spec_key_isnew == true)
	{
		centerspan_setting_fault_handler();
		spec_bw_enter(NULL);
	}
	return 0;
}
int spec_rfcf_func(void *param)
{
	void spec_freq_span_enterInit(void);
	debug("spec rfcf func\n");
	centerspan_setting_fault_handler();
	spec_freq_span_enterInit();
	into_freq_text_step();
	return 0;
}
int spec_rfcf_longfunc(void *param)
{
	debug("spec rfcf longfunc\n");
	return 0;
}
int spec_rfcf_shiftfunc(void *param)
{
	int spec_bw_enter(void *parameter);
	if(spec_key_isnew == false)
	{
		debug("spec rfcf shiftfunc\n");
		spec_bw_enter(NULL);
	}
	return 0;
}
void spec_marker_enterInit(void);
int spec_modu_func(void *param)
{
	debug("spec modu func\n");
	if(spec_key_isnew == false)
	{
		centerspan_setting_fault_handler();
		spec_marker_enterInit();
	}
	else
	{
		spec_trigger_enterInit();
	}
	return 0;
}
int spec_marker_func(void *param)
{
	debug("spec marker func\n");
	centerspan_setting_fault_handler();
//	if(spec_key_isnew == true)
	{
		spec_marker_enterInit();
	}
	return 0;
}
int spec_marker_shift_func(void *param)
{
	debug("spec marker shiftfunc\n");
	if(spec_key_isnew == true)
	{
		centerspan_setting_fault_handler();
		spec_trigger_enterInit();
	}
	return 0;
}
int spec_modu_longfunc(void *param)
{
	debug("spec modu longfunc\n");
//	centerspan_setting_fault_handler();
	return 0;
}
int spec_lev_func(void *param)
{
	void spec_amp_enterInit(void);
	void spec_reflev_enterInit(void);
	debug("spec lev func\n");
	centerspan_setting_fault_handler();
	spec_amp_enterInit();
	spec_reflev_enterInit();
	return 0;
}
int spec_lev_longfunc(void *param)
{
	debug("spec lev longfunc\n");
//	centerspan_setting_fault_handler();
	return 0;
}
int spec_lev_shiftfunc(void *param)
{
	debug("spec levshiftfunc/marker\n");
	centerspan_setting_fault_handler();
//	if(spec_key_isnew == true)
//	{
//		spec_shift_amp();
//	}
//	else
	{
		spec_marker_enterInit();
	}
	return 0;
}


/**
 * 描述  ： 设置键盘上 RF/CF AF MODU LEV 的功能 initial on the spectrum stitch mode
 * 参数  ： 空参数
 * 返回值： 无返回值
**/
static void spec_basic_button_func_init(void)
{
	extern void SetShiftModefun(int (*fun)(void*));
	modebasicparamset.AF.func = spec_af_func;
	modebasicparamset.AF.longfunc = spec_af_longfunc;
	modebasicparamset.RFCF.func = spec_rfcf_func;
	modebasicparamset.RFCF.longfunc = spec_rfcf_func;	//spec_rfcf_longfunc
	modebasicparamset.RFCF.shiftfunc = spec_rfcf_shiftfunc;
	modebasicparamset.Modu.func = spec_modu_func;
	modebasicparamset.Modu.longfunc = spec_modu_longfunc;
	modebasicparamset.LEV.func = spec_lev_func;
	modebasicparamset.LEV.longfunc = spec_lev_func;	//spec_lev_longfunc
	modebasicparamset.LEV.shiftfunc = spec_lev_shiftfunc;
	modebasicparamset.Span.func = spec_af_func;
	modebasicparamset.Span.longfunc = NULL;
	modebasicparamset.Span.shiftfunc = spec_af_shiftfunc;

	modebasicparamset.Marker.func = spec_marker_func;
	modebasicparamset.Marker.longfunc = NULL;
	modebasicparamset.Marker.shiftfunc = spec_marker_shift_func;

	modebasicparamset.User1.func = NULL;
	modebasicparamset.User1.cfun = NULL;
	modebasicparamset.User1.shiftfunc = NULL;

	modebasicparamset.User2.func = NULL;
	modebasicparamset.User2.cfun = NULL;
	modebasicparamset.User2.shiftfunc = NULL;

	SetShiftModefun(spec_mode_shiftfunc);
}


/**
 * 描述  ： 初始化数字键盘
 * 参数  ： batton 指向 __strdigitalbatton 类型的指针
 * 返回值： 指向 __strdigitalbatton 类型的指针
**/
extern int kc908_picker_open(void *);
void spec_dig_btn_init(void)
{
	strfunc_list.head_init(&spec_digital_button.head);

	spec_dig_btn_strinit(&spec_digital_button.Digital0,KEY_NOR_ZERO_DOWN,zerofun,KEY_MUX_ZERO_DOWN,shiftzerofun);		//function: CAL(reserved)
	spec_dig_btn_strinit(&spec_digital_button.Digital1,KEY_NOR_ONE_DOWN,onefun,KEY_MUX_ONE_DOWN,shiftonefun);			//function: save
	spec_dig_btn_strinit(&spec_digital_button.Digital2,KEY_NOR_TWO_DOWN,twofun,KEY_MUX_TWO_DOWN,kc908_picker_open);			//function: FPGA picker
	spec_dig_btn_strinit(&spec_digital_button.Digital3,KEY_NOR_THREE_DOWN,threefun,KEY_MUX_THREE_DOWN,NULL);	//function: reserved
	spec_dig_btn_strinit(&spec_digital_button.Digital4,KEY_NOR_FOUR_DOWN,fourfun,KEY_MUX_FOUR_DOWN,NULL);				//global function: lcd bright light
	spec_dig_btn_strinit(&spec_digital_button.Digital5,KEY_NOR_FIVE_DOWN,fivefun,KEY_MUX_FIVE_DOWN,shiftfivefun);		//function: reserved
	spec_dig_btn_strinit(&spec_digital_button.Digital6,KEY_NOR_SIX_DOWN,sixfun,KEY_MUX_SIX_DOWN,NULL);			//function: reserved
	spec_dig_btn_strinit(&spec_digital_button.Digital7,KEY_NOR_SEVEN_DOWN,sevenfun,KEY_MUX_SEVEN_DOWN,shiftsevenfun);	//function: center/span step
	spec_dig_btn_strinit(&spec_digital_button.Digital8,KEY_NOR_EIGHT_DOWN,eightfun,KEY_MUX_EIGHT_DOWN,shifteightfun);	//function: ATT
	spec_dig_btn_strinit(&spec_digital_button.Digital9,KEY_NOR_NINE_DOWN,ninefun,KEY_MUX_NINE_DOWN,NULL);		//function: reserved
	spec_dig_btn_strinit(&spec_digital_button.DigitalDot,KEY_NOR_DOT_DOWN,dotfun,KEY_MUX_DOT_DOWN,NULL);			//function: LOCAL(reserved)
	spec_addsub_btn_strinit(&spec_digital_button.Add,KEY_NOR_ADD_DOWN,addfun, KEY_NOR_ADD_LONG,long_addfun, KEY_NOR_ADD_CONTINUE,continue_addfun);
	spec_addsub_btn_strinit(&spec_digital_button.Sub,KEY_NOR_SUB_DOWN,subfun, KEY_NOR_SUB_LONG,long_subfun, KEY_NOR_SUB_CONTINUE,continue_subfun);
	spec_dig_btn_strinit(&spec_digital_button.Enter,KEY_NOR_ENTER_DOWN,enterfun,KEY_MUX_ENTER_DOWN,	NULL);	//global function: button lock/unlock

	spec_dig_btn_strinit(&spec_digital_button.Add_up,KEY_ENCODER_UP_BACKWARD,encode_addfun,0,NULL);
	spec_dig_btn_strinit(&spec_digital_button.Sub_up,KEY_ENCODER_UP_FORWARD,encode_subfun,0,NULL);
	spec_dig_btn_strinit(&spec_digital_button.Add_up_mid,KEY_ENCODER_UP_BACKWARD_MID,continue_addfun,0,NULL);
	spec_dig_btn_strinit(&spec_digital_button.Sub_up_mid,KEY_ENCODER_UP_FORWARD_MID,continue_subfun,0,NULL);
	spec_dig_btn_strinit(&spec_digital_button.Add_up_fast,KEY_ENCODER_UP_BACKWARD_FAST,fast_addfun,0,NULL);
	spec_dig_btn_strinit(&spec_digital_button.Sub_up_fast,KEY_ENCODER_UP_FORWARD_FAST,fast_subfun,0,NULL);
	spec_dig_btn_strinit(&spec_digital_button.enter_up,KEY_NOR_ENCODER_UP_DOWN,enterfun,0,NULL);

	spec_dig_btn_strinit(&spec_digital_button.Add_front,KEY_ENCODER_USER_BACKWARD,encode_addfun,0,NULL);
	spec_dig_btn_strinit(&spec_digital_button.Sub_front,KEY_ENCODER_USER_FORWARD,encode_subfun,0,NULL);
	spec_dig_btn_strinit(&spec_digital_button.enter_front,KEY_NOR_ENCODER_USER_DOWN,enterfun,0,NULL);

	spec_dig_btn_strinit(&spec_digital_button.Add_down,KEY_ENCODER_DOWN_FORWARD,do_NULL,0,NULL);
	spec_dig_btn_strinit(&spec_digital_button.Sub_down,KEY_ENCODER_DOWN_BACKWARD,do_NULL,0,NULL);
	spec_dig_btn_strinit(&spec_digital_button.enter_down,KEY_NOR_ENCODER_DOWN_DOWN,do_NULL,0,NULL);

	spec_digital_button.temphead = spec_digital_button.head.next;
	//更改数字键盘指向
	digital_head = spec_digital_button.temphead;

	ta_current = NULL;

	spec_basic_button_func_init();
}



