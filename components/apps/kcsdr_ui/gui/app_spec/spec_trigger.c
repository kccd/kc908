/*
 * spec_trigger.c
 *
 *  Created on: Feb 26, 2020
 *      Author: kchsc
 */

#include <stdlib.h>
#include <math.h>
#include "../common/common.h"
#include "app_spec.h"
#include "spec_menuBar.h"
#include "spec_display.h"
#include "dotted_line.h"
#include "../app_interface/app_interface_spec.h"



//-----------------------------------------------------------------------
static float spec_trigger_line_update(uint16_t chart_height)
{
	float pos_sy_f;

	switch(spec_unit)
	{
	case SPEC_dBm:	pos_sy_f = (float)chart_height*(spec_reflev_dis - spec_trig_level) / (spec_dBdiv*(CHART_HDIV_LINES + 1));	break;
	case SPEC_dBuV:	pos_sy_f = (float)chart_height*(spec_reflev_dis - spec_trig_level) / (spec_dBdiv*(CHART_HDIV_LINES + 1));	break;
	case SPEC_dBuA:	pos_sy_f = (float)chart_height*(spec_reflev_dis - spec_trig_level) / (spec_dBdiv*(CHART_HDIV_LINES + 1));	break;
	case SPEC_dBuV_m:	pos_sy_f = (float)chart_height*(spec_reflev_dis - spec_trig_level) / (spec_dBdiv*(CHART_HDIV_LINES + 1));	break;
	case SPEC_dBW_mm:	pos_sy_f = (float)chart_height*(spec_reflev_dis - spec_trig_level) / (spec_dBdiv*(CHART_HDIV_LINES + 1));	break;
	case SPEC_VOLT:	pos_sy_f = -((float)chart_height)/spec_reflev_dis * spec_trig_level + 359;	break;
	case SPEC_WATT:	pos_sy_f = -((float)chart_height)/spec_reflev_dis * spec_trig_level + 359;	break;

	default:	break;
	}

	return pos_sy_f;
}
void spec_trigger_unit_update(void)
{
	switch(spec_unit)
		{
			case SPEC_dBm:	{
				switch(spec_last_unit){
					case SPEC_dBm:		break;//the last is dBm, do nothing
					case SPEC_dBuV:	spec_trig_level = spec_trig_level - 107;	break;	//the last is dBuV,dBm = dBuV - 107
					case SPEC_dBuA:	spec_trig_level = spec_trig_level - 73;	break;	//the last is dBuA,dBm = dBuV - 73
					case SPEC_VOLT:	spec_trig_level = 20*log10(spec_trig_level) - 107; break;	//the last is uvolt,dBm = dBuV -107 = 20log(volt)+0 -107
					case SPEC_WATT:	spec_trig_level = 10*log10(spec_trig_level);	break;	//the last is mW,dBm = 10*log(mW)
					case SPEC_dBuV_m: spec_trig_level = spec_trig_level - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB;	break;	//the last is dBuV/m, dBm = dBuVm - 77.2 - 20*log10((double)freq/1000000) + GantdB;
					case SPEC_dBW_mm: spec_trig_level = spec_trig_level + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB;	break;	//the last is dBW/mm, dBuVm = dBW_mm +145.8,So,dBWmm to dBuVm to dBm
					default:	break;}
				break;}
			case SPEC_dBuV:	{
				switch(spec_last_unit){
					case SPEC_dBm:	spec_trig_level = spec_trig_level + 107;	break;	//the last is dBm,dBuV = dBm + 107
					case SPEC_dBuV:		break;	//the last is dBuV, do nothing
					case SPEC_dBuA:	spec_trig_level = spec_trig_level + 34;	break;	//the last is dBuA,dBuV = dBuA + 34
					case SPEC_VOLT:	spec_trig_level = 20*log10(spec_trig_level) +0;	break;	//the last is uvolt,dBuV = 20log(volt)+0
					case SPEC_WATT:	spec_trig_level = 10*log10(spec_trig_level) + 107; break;	//the last is mW,dbuV = dBm +107 = 10*log(mW) +107
					case SPEC_dBuV_m: spec_trig_level = spec_trig_level - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB + 107; 	break;	//the last is dBuV/m, 1,dBuVm to dBm,2,dBm to dBuV;
					case SPEC_dBW_mm: spec_trig_level = spec_trig_level + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB + 107;	break;	//the last is dBW/mm, 1,dBWmm  to dBuVm to dBm,2,dBm to dBuV;
					default:	break;}
				break;}
			case SPEC_dBuA:	{
				switch(spec_last_unit){
					case SPEC_dBm:	spec_trig_level = spec_trig_level + 73;	break;	//the last is dBm,dBuA = dBm + 73
					case SPEC_dBuV:	spec_trig_level = spec_trig_level - 34;	break;	//the last is dBuV,dBuA = dBuV -34
					case SPEC_dBuA:		break;	//the last is dBuA, do nothing
					case SPEC_VOLT:	spec_trig_level = 20*log10(spec_trig_level) -34;	break;	//the last is uvolt,dBuA = dBuV-34 = 20log(volt)+0 -34
					case SPEC_WATT:	spec_trig_level = 10*log10(spec_trig_level) + 73; break;	//the last is mW,dbuA = dBm +107 = 10*log(mW) +73
					case SPEC_dBuV_m:	spec_trig_level = spec_trig_level - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB + 73; 	break;	//the last is dBuV/m, dBuA =
					case SPEC_dBW_mm:	spec_trig_level = spec_trig_level + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB + 73;	break;	//the last is dBW/mm, dBuA =
					default:	break;}
				break;}
			case SPEC_VOLT:	{	//spec_reflev's default unit is "mV", example:1234.567mV
				switch(spec_last_unit){
					case SPEC_dBm:	spec_trig_level = pow(10,(spec_trig_level +47)/20);	break;	//the last is dBm,volt = 10 exp(((dBm +107) - 60)/20)
					case SPEC_dBuV:	spec_trig_level = pow(10,(spec_trig_level -60)/20);	break;	//the last is dBuV,volt =10 exp((dBuV) - 60/20)
					case SPEC_dBuA:	spec_trig_level = pow(10,(spec_trig_level -26)/20);	break;	//the last is dBuA,volt =10 exp(((dBuA +34) - 60)/20)
					case SPEC_VOLT:	break;	//the last is volt, do nothing
					case SPEC_WATT:	spec_trig_level = pow(10,(10*log10(spec_trig_level) +47)/20);break;	//the last is mW, volt =SQRT(P/R) or volt = 10 exp((dBuV) - 60/20) = 10 exp(((dBm +107) - 60)/20)
					case SPEC_dBuV_m:	spec_trig_level = pow(10,((spec_trig_level - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB) + 47)/20);	break;	//the last is dBuV/m, dBuVm to dBm,dBm to mV
					case SPEC_dBW_mm:	spec_trig_level = pow(10,((spec_trig_level + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB) + 47)/20);	break;	//the last is dBW/mm, dBWmm to dBuVm to dBm,dBm to mV
					default:	break;}
				break;}
			case SPEC_WATT:{	//spec_reflev's default unit is "mW", example:12.34567mW
				switch(spec_last_unit){
					case SPEC_dBm:	spec_trig_level = pow(10,spec_trig_level/10);	break;	//the last is dBm,mW = 10 exp(dBm/10)
					case SPEC_dBuV:	spec_trig_level = pow(10,(spec_trig_level -107)/10);	break;	//the last is dBuV,mW =10 exp((dBuV) - 107/10)
					case SPEC_dBuA:	spec_trig_level = pow(10,(spec_trig_level -73)/10);	break;	//the last is dBuA,mW =10 exp((dBuA - 73)/10)
					case SPEC_VOLT:	spec_trig_level = pow(10,(20*log10(spec_trig_level) -107)/10);	break;	//the last is uvolt, P(mW) = U*U/R = U*U/50 = mV*mV/50/1000
					case SPEC_WATT:	break;	//the last is mW, do nothing
					case SPEC_dBuV_m:	spec_trig_level = pow(10,(spec_trig_level - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB)/10); 	break;	//the last is dBuV/m, dBuVm to dBm,dBm to mw
					case SPEC_dBW_mm:	spec_trig_level = pow(10,(spec_trig_level +145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB)/10);break;	//the last is dBW/mm, dBW_mm to dBuVm to dBm,dBm to mw
					default:	break;}
				break;}
			case SPEC_dBuV_m:{	//field strength unit:dBuV/m
				switch(spec_last_unit){
					case SPEC_dBm:		spec_trig_level = spec_trig_level + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;	//the last is dBm,dBm to dBuV/m
					case SPEC_dBuV:		spec_trig_level = spec_trig_level - 107 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;	//the last is dBuV,dBuV to dBm to dBuV/m
					case SPEC_dBuA:		spec_trig_level = spec_trig_level - 73 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;break;	//the last is dBuA,dBuA to dBm to dBuV/m
					case SPEC_VOLT:		spec_trig_level = (20*log10(spec_trig_level) - 107) + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;	//the last is uvolt, uV to dBm to dBuV/m
					case SPEC_WATT:		spec_trig_level = (10*log10(spec_trig_level)) + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;	//the last is mW, mW to dBm to dBuV/m
					case SPEC_dBuV_m:	break;	//the last is dBuV/m, do nothing
					case SPEC_dBW_mm:	spec_trig_level = spec_trig_level + 145.8;	break;	//the last is dBW/mm, dBW/mm to dBuV_m
					default:	break;}
				break;}
			case SPEC_dBW_mm:{	//field strength unit:dBW/mm
				switch(spec_last_unit){
					case SPEC_dBm:		spec_trig_level = spec_trig_level + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;			break;	//the last is dBm,dBm to dBuV/m to dBW/mm
					case SPEC_dBuV:		spec_trig_level = spec_trig_level - 107 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;	break;	//the last is dBuV,dBuV to dBm to dBuV/m to dBW/mm
					case SPEC_dBuA:		spec_trig_level = spec_trig_level - 73 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;		break;	//the last is dBuA,dBuA to dBm to dBuV/m to dBW/mm
					case SPEC_VOLT:		spec_trig_level = (20*log10(spec_trig_level) - 107) + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;	break;	//the last is uvolt, uV to dBm to dBuV/m to dBW/mm
					case SPEC_WATT:		spec_trig_level = (10*log10(spec_trig_level)) + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;	break;	//the last is mW, mW to dBm to dBuV/m to dBW/mm
					case SPEC_dBuV_m:	spec_trig_level = spec_trig_level - 145.8;	break;	//the last is dBuV/m, dBuV_m to dBW/mm
					case SPEC_dBW_mm:		break;	//the last is dBW/mm, do nothing
					default:	break;}
				break;}
			default:	break;
		}
}
void spec_trigger_and_line_update(void)
{
	if(spec_trigger_mode != SPEC_FREERUN)
	{
		float pos_sy_f = spec_trigger_line_update(spec_chart_height);
		if(pos_sy_f < 0)
			pos_sy_f = 0;
		else if(pos_sy_f > 359)
			pos_sy_f = 359;
		uint16_t pos_xy = (uint16_t) pos_sy_f;
		draw_dotted_line(&hor_tri_line1, LV_COLOR_RED, pos_xy, pos_xy);
	}
}
static void trigger_dis_volt_unit_process(double trig_val,char * a_trig, uint8_t *trig_linear_unit_flag)
{
	float f_trig_temp;
	//reflev_val:uV
	if(trig_val >= 1000000000)	// >= 1kV
	{
		f_trig_temp = (trig_val)/1000000000;
		sprintf(a_trig,"%.1f",f_trig_temp);
		*trig_linear_unit_flag = 4;	//unit:"kV"
	}
	else if(trig_val >= 100000000)	// >= 100V
	{
		f_trig_temp = (trig_val)/1000000;
		sprintf(a_trig,"%.1f",f_trig_temp);
		*trig_linear_unit_flag = 0;	//unit:"V"
	}
	else if(trig_val >= 10000000)	// >= 10V
	{
		f_trig_temp = (trig_val)/1000000;
		sprintf(a_trig,"%.2f",f_trig_temp);
		*trig_linear_unit_flag = 0;	//unit:"V"
	}
	else if(trig_val >= 1000000)	// >= 1V
	{
		f_trig_temp = (trig_val)/1000000;		//round off:(1234567uV + 0)/1000000 = 1.235 V
		sprintf(a_trig,"%.3f",f_trig_temp);
		*trig_linear_unit_flag = 0;	//unit:"V"
	}
	else if(trig_val >= 100000)	// >= 100mV
	{
		f_trig_temp = (trig_val)/1000;		//round off:
		sprintf(a_trig,"%.1f",f_trig_temp);
		*trig_linear_unit_flag = 1;	//unit:"mV"
	}
	else if(trig_val >= 10000)	// >= 10mV
	{
		f_trig_temp = (trig_val)/1000;		//round off:
		sprintf(a_trig,"%.2f",f_trig_temp);
		*trig_linear_unit_flag = 1;	//unit:"mV"
	}
	else if(trig_val >= 1000)	// >= 1mV
	{
		f_trig_temp = (trig_val)/1000;		//round off:
		sprintf(a_trig,"%.1f",f_trig_temp);
		*trig_linear_unit_flag = 1;	//unit:"mV"
	}
	else if(trig_val >= 1)	//>= 1uV
	{
		if(trig_val >= 100)	//>100mV
			sprintf(a_trig,"%.1f",trig_val);
		else
			sprintf(a_trig,"%.2f",(trig_val));
		*trig_linear_unit_flag = 2;//unit:"uV"
	}
	else
	{
		float temp_nV = (trig_val * 1000);
		if(temp_nV >= 100)	//>100nV
			sprintf(a_trig,"%.1f",temp_nV);
		else
			sprintf(a_trig,"%.2f",(temp_nV));
		*trig_linear_unit_flag = 3;//unit:"nV"
	}
}
static void trigger_dis_watt_unit_process(double trig_val,char * a_trig, uint8_t *trig_linear_unit_flag)
{
	double d_thr_temp;
	//reflev_val:mW
	if(trig_val >= 1000000000000)	// >= 1GW
	{
		d_thr_temp = (trig_val / 1000000000000);
		sprintf(a_trig,"%.1f",d_thr_temp);
		*trig_linear_unit_flag = 8;	//unit:"GW"
	}
	if(trig_val >= 1000000000)	// >= 1MW
	{
		d_thr_temp = (trig_val / 1000000000);
		sprintf(a_trig,"%.1f",d_thr_temp);
		*trig_linear_unit_flag = 7;	//unit:"MW"
	}
	if(trig_val >= 1000000)	// >= 1kW
	{
		d_thr_temp = (trig_val / 1000000);
		sprintf(a_trig,"%.1f",d_thr_temp);
		*trig_linear_unit_flag = 6;	//unit:"kW"
	}
	else if(trig_val >= 1000)	// >= 1W
	{
		d_thr_temp = (trig_val / 1000);
		sprintf(a_trig,"%.1f",d_thr_temp);
		*trig_linear_unit_flag = 5;	//unit:"W"
	}
	else if(trig_val >= 1)	// >= 1mW
	{
		sprintf(a_trig,"%.2f",trig_val);	//12.34mW 100.12mW
		*trig_linear_unit_flag = 0;	//unit:"mW"
	}
	else if((trig_val*1000) >= 1)	//>= 1uW
	{
		d_thr_temp = (trig_val * 1000);
		sprintf(a_trig,"%.2f",d_thr_temp);
		*trig_linear_unit_flag = 1;//unit:"uW"
	}
	else if((trig_val*1000000) >= 1)	//>= 1nW
	{
		d_thr_temp = (trig_val * 1000000);
		sprintf(a_trig,"%.2f",d_thr_temp);
		*trig_linear_unit_flag = 2;//unit:"nW"
	}
	else if((trig_val*1000000000) >= 1)	//>= 1pW
	{
		d_thr_temp = (trig_val * 1000000000);
		sprintf(a_trig,"%.2f",d_thr_temp);
		*trig_linear_unit_flag = 3;//unit:"pW"
	}
	else 	//>= 1fW
	{
		d_thr_temp = (trig_val * 1000000000000);
		sprintf(a_trig,"%.2f",d_thr_temp);
		*trig_linear_unit_flag = 4;//unit:"fW"
	}
}
void spec_trigger_display(void)
{
	char a_trig_level[11];

	uint8_t trig_linear_unit_flag;
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV || spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
	{
		sprintf(a_trig_level,"%.0f",spec_trig_level);
		lv_label_set_text(lab_inchart_trg_val, a_trig_level);
	}
	else if(spec_unit == SPEC_VOLT)
	{
		trigger_dis_volt_unit_process(spec_trig_level, a_trig_level, &trig_linear_unit_flag);
		lv_label_set_text(lab_inchart_trg_val, a_trig_level);
	}
	else	//unit: SPEC_WATT
	{
		trigger_dis_watt_unit_process(spec_trig_level, a_trig_level, &trig_linear_unit_flag);
		lv_label_set_text(lab_inchart_trg_val, a_trig_level);
	}

	switch(spec_unit)
	{
		case SPEC_dBm:	lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," dBm"); break;
		case SPEC_dBuV:	lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," dBμV"); break;
		case SPEC_dBuA:	lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," dBμA"); break;
		case SPEC_dBuV_m:	lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," dBμV/m"); break;
		case SPEC_dBW_mm:	lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," dBW/m²"); break;
		case SPEC_VOLT:	{
			switch(trig_linear_unit_flag)
			{
			case 0:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," V"); break;
			case 1:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," mV"); break;
			case 2:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," μV"); break;
			case 3:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," nV"); break;
			case 4:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," kV"); break;
			default:break;
			}
		}break;
		case SPEC_WATT:	{
			switch(trig_linear_unit_flag)
			{
			case 0:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," mW"); break;
			case 1:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," μW"); break;
			case 2:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," nW"); break;
			case 3:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," pW"); break;
			case 4:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," fW"); break;
			case 5:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," W"); break;
			case 6:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," kW"); break;
			case 7:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," MW"); break;
			case 8:lv_label_ins_text(lab_inchart_trg_val,LV_LABEL_POS_LAST," GW"); break;
			default:break;
			}
		}break;
		default:break;
	}
}

void spec_display_trigger(bool enable)
{
	lv_obj_set_hidden(lab_inchart_trg,!enable);
	lv_obj_set_hidden(lab_inchart_trg_val,!enable);
	hidden_dotted_line(&hor_tri_line1,!enable);
	fresh_inchart_param_pos();
	spec_trigger_and_line_update();
}

//-------------------------------------------------------------------------------
void spec_trig_video_func(void)
{
//	centerspan_setting_fault_handler();
	spec_trigger_mode = SPEC_VIDEO;
	dotted_line_set_solid(&hor_tri_line1,true);
	hidden_dotted_line(&hor_tri_line1,false);

	init_lab_set_step(lab_inchart_trg_val,&style_inchart_trg_val);
	lv_obj_set_hidden(lab_inchart_trg,false);
	lv_obj_set_hidden(lab_inchart_trg_val,false);
	spec_edit_flag = 21;
	spec_trigger_display();
	fresh_inchart_param_pos();
	float pos_sy_f = spec_trigger_line_update(spec_chart_height);
	if(pos_sy_f < 0)
		pos_sy_f = 0;
	else if(pos_sy_f > 359)
		pos_sy_f = 359;
	uint16_t pos_xy = (uint16_t) pos_sy_f;
	draw_dotted_line(&hor_tri_line1, LV_COLOR_RED, pos_xy, pos_xy);

	set_spec_trigger(spec_trigger_mode, spec_trig_level);
}

void spec_trig_ifpower_func(void)
{
	spec_trigger_mode = SPEC_IFPOWER;
	dotted_line_set_solid(&hor_tri_line1,true);
	hidden_dotted_line(&hor_tri_line1,false);

	init_lab_set_step(lab_inchart_trg_val,&style_inchart_trg_val);
	lv_obj_set_hidden(lab_inchart_trg,false);
	lv_obj_set_hidden(lab_inchart_trg_val,false);
	spec_edit_flag = 21;
	spec_trigger_display();
	fresh_inchart_param_pos();
	float pos_sy_f = spec_trigger_line_update(spec_chart_height);
	if(pos_sy_f < 0)
		pos_sy_f = 0;
	else if(pos_sy_f > 359)
		pos_sy_f = 359;
	uint16_t pos_xy = (uint16_t) pos_sy_f;
	draw_dotted_line(&hor_tri_line1, LV_COLOR_RED, pos_xy, pos_xy);

	set_spec_trigger(spec_trigger_mode, spec_trig_level);
}

void spec_trig_freerun_func(void)
{
	spec_trigger_mode = SPEC_FREERUN;
	hidden_dotted_line(&hor_tri_line1,true);
	lv_obj_set_hidden(lab_inchart_trg,true);
	lv_obj_set_hidden(lab_inchart_trg_val,true);
	fresh_inchart_param_pos();

	spec_edit_flag = 5;		//force modify the edit flag bind to span
	add_hotkey_status_display(ta_span,&style_ta_span);

	set_spec_trigger(spec_trigger_mode, spec_trig_level);
}

//------------------------------------
static void spec_trigger_check_limit(void)
{
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA  || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
	{
		if(spec_trig_level > spec_reflev_dis)
			spec_trig_level = spec_reflev_dis;
		else if(spec_trig_level < (spec_reflev_dis - spec_dBdiv*(CHART_HDIV_LINES + 1)))
			spec_trig_level = (spec_reflev_dis - spec_dBdiv*(CHART_HDIV_LINES + 1));
	}
	else
	{
		if(spec_trig_level > spec_reflev_dis)
			spec_trig_level = spec_reflev_dis;
		else if(spec_trig_level < 0)
			spec_trig_level = 0;
	}
}
void exit_trg_lab_set_text(uint8_t uint_dbm)
{
	if(lab_current == NULL) return ;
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
	spec_trig_level = atof(a_setval);

	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m ||spec_unit == SPEC_dBW_mm)
	{
		if(uint_dbm == 1)	//0:dBm;	1:-dBm
		{
			spec_trig_level = 0 - spec_trig_level;
		}
	}
	else if(spec_unit == SPEC_VOLT)	// default: 0:'mV';1:'V';2:'uV';
	{
		//order:1,linear(uV) to dBm;2,integer(dBm+0.5;3,dBm to linear(uV)
		switch(uint_dbm)
		{
			case 0: spec_trig_level = spec_trig_level * 1000; break;		//"mV"
			case 1: spec_trig_level = spec_trig_level * 1000000; break;	//"V"
			case 2: break;	//"uV"
			case 3: spec_trig_level = spec_trig_level / 1000;break;	//"nV"
			case 4: spec_trig_level = spec_trig_level * 1000000000;break;	//"kV"
			default:break;
		}
//		float temp_dBm = 20*log10(spec_trig_level) - 107;
//		if(temp_dBm > 0)
//			temp_dBm = (int)(temp_dBm + 0.5);	// + 0.5dBm
//		else
//			temp_dBm = (int)(temp_dBm - 0.5);	// - 0.5dBm
//		spec_trig_level = pow(10,(temp_dBm +107)/20);	// + 0.05uV
	}
	else
	{
		//order:1,linear(mW) to dBm;2,integer(dBm+0.5);3,dBm to linear(mW)
		switch(uint_dbm)
		{
			case 0:  break;	//"mW"
			case 1: spec_trig_level = spec_trig_level / 1000; break;	//"uW"
			case 2: spec_trig_level = spec_trig_level / 1000000; break;	//"nW"
			case 3: spec_trig_level = spec_trig_level / 1000000000; break;	//"pW"
			case 4: spec_trig_level = spec_trig_level / 1000000000000; break;	//"fW"
			case 5: spec_trig_level = spec_trig_level * 1000; break;	//"W"
			case 6: spec_trig_level = spec_trig_level * 1000000; break;	//"kW"
			case 7: spec_trig_level = spec_trig_level * 1000000000; break;	//"MW"
			case 8: spec_trig_level = spec_trig_level * 1000000000000; break;	//"GW"
			default:break;
		}
//		float temp_dBm = 10*log10(spec_trig_level);
//		if(temp_dBm > 0)
//			temp_dBm = (int)(temp_dBm + 0.5);	// + 0.5dBm
//		else
//			temp_dBm = (int)(temp_dBm - 0.5);	// - 0.5dBm
//		spec_trig_level = pow(10,temp_dBm/10);	// + 0.005fW
	}

	spec_trigger_check_limit();
	spec_trigger_display();
	uint16_t pos_xy = (uint16_t)spec_trigger_line_update(spec_chart_height-1);
	draw_dotted_line(&hor_tri_line1, LV_COLOR_RED, pos_xy, pos_xy);

	style_inchart_trg_val.body.main_color = LV_COLOR_BLACK;
	style_inchart_trg_val.body.grad_color = LV_COLOR_BLACK;
	style_inchart_trg_val.text.color = LV_COLOR_WHITE;
	lab_current = NULL;

	if(spec_trigger_mode == SPEC_IFPOWER)
		set_spec_trigger(spec_trigger_mode, spec_trig_level);
}


void spec_trg_add(void)
{
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
	{
		spec_trig_level = spec_trig_level + 1;
	}
	else if(spec_unit == SPEC_VOLT)
	{
		spec_trig_level = spec_trig_level * SPEC_REF_OFFSET_VOLT_STEP;	// 1dB:SPEC_REF_OFFSET_VOLT_STEP;	2dB:1.122018454*1.122018454; ...
	}
	else	//SPEC_WATT
	{
		spec_trig_level = spec_trig_level * SPEC_REF_OFFSET_WATT_STEP;	// 1dB:1.258925412;	2dB:1.258925412*1.258925412; ...
	}
	spec_trigger_check_limit();
	spec_trigger_display();

	uint16_t pos_xy = (uint16_t)spec_trigger_line_update(spec_chart_height-1);
	draw_dotted_line(&hor_tri_line1, LV_COLOR_RED, pos_xy, pos_xy);

	if(spec_trigger_mode == SPEC_IFPOWER)
		set_spec_trigger(spec_trigger_mode, spec_trig_level);
}
void spec_trg_sub(void)
{
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
	{
		spec_trig_level = spec_trig_level - 1;
	}
	else if(spec_unit == SPEC_VOLT)
	{
		spec_trig_level = spec_trig_level / SPEC_REF_OFFSET_VOLT_STEP;	// 1dB:1.122018454;	2dB:1.122018454*1.122018454; ...
	}
	else	//SPEC_WATT
	{
		spec_trig_level = spec_trig_level / SPEC_REF_OFFSET_WATT_STEP;	// 1dB:1.258925412;	2dB:1.258925412*1.258925412; ...
	}
	spec_trigger_check_limit();
	spec_trigger_display();

	uint16_t pos_xy = (uint16_t)spec_trigger_line_update(spec_chart_height-1);
	draw_dotted_line(&hor_tri_line1, LV_COLOR_RED, pos_xy, pos_xy);

	if(spec_trigger_mode == SPEC_IFPOWER)
		set_spec_trigger(spec_trigger_mode, spec_trig_level);
}


uint8_t spec_trigger_compare(void)
{
	uint32_t i;

//	if(spec_trigger_mode == SPEC_VIDEO)
	{
		for(i=0; i<DB_CHART_WIDTH; i++,i++)
		{
			if(str_plot_array->amp[i] >= spec_trig_level)
			{
				return 1;
			}
		}
	}

	return 0;
}
