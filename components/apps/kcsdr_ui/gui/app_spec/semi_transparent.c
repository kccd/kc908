
#include <stdlib.h>
#include <math.h>
#include "../common/common.h"
#include "app_spec.h"
#include "spec_menuBar.h"
#include "spec_display.h"
#include "semi_transparent.h"
#include "spec_peak_record.h"


semi_transparent_input semi_transp_input;

semi_transparent_win semi_transp_step_win;
//semi_transparent_win semi_transp_freqgap_win;
semi_transparent_win semi_transp_rbwstep_win;

static void inttostr_with_auto_unit(int64_t i_freq, char *a, uint8_t *unitflag);

bool spec_into_sft_step_flag = false;
bool spec_into_peak_freqgap_flag = false;
bool spec_into_rbw_step_flag = false;

uint8_t spec_step_flag = 0;	//0:center step; 1:span step; 2:start step; 3:stop step;


//------------common--------------------------
static void spec_semi_transp_init_style(void)
{
	static lv_style_t style_semi_transp_win;
	lv_style_copy(&style_semi_transp_win,&lv_style_plain);
	style_semi_transp_win.body.main_color = LV_COLOR_MAKE(0x00,0xC5,0xCD);
	style_semi_transp_win.body.grad_color = LV_COLOR_MAKE(0x00,0x8B,0x8B);
	style_semi_transp_win.body.radius = 10;
	style_semi_transp_win.body.opa = 150;

	//	semi_transp_step_win style
	lv_style_copy(&semi_transp_step_win.bankground_sty,&style_semi_transp_win);
	lv_style_copy(&semi_transp_step_win.button_sty,&lv_style_pretty);
	lv_style_copy(&semi_transp_step_win.button_sel_sty,&lv_style_btn_tgl_pr);

	//  semi_transp_rbwstep_win style
	lv_style_copy(&semi_transp_rbwstep_win.bankground_sty,&style_semi_transp_win);
	lv_style_copy(&semi_transp_rbwstep_win.button_sty,&lv_style_pretty);
	lv_style_copy(&semi_transp_rbwstep_win.button_sel_sty,&lv_style_btn_tgl_pr);
}

static void spec_semi_transp_input_init_style(void)
{
	lv_style_copy(&semi_transp_input.lab_semi_input_sty,&lv_style_pretty);
	lv_style_copy(&semi_transp_input.lab_semi_input_val_sty,&lv_style_pretty);
	semi_transp_input.lab_semi_input_val_sty.text.font = LV_FONT_DEFAULT;	//lv_font10 lv_font16 arial_18
}

void into_input_set_select(lv_obj_t * cur_lab)
{
	lab_current = cur_lab;
	lv_obj_set_hidden(lab_current,false);
	lv_label_set_text(lab_current,"Input Number");
}
void into_input_set_unselect(void)
{
	if(lab_current != NULL)
	{
		lv_obj_set_hidden(lab_current,true);
		lab_current = NULL;
	}
}
void into_input_set_edit(void)
{
	lv_label_set_text(lab_current,"");
	spec_edit_numcnt = 0;
}

//--------------------------------------------
static void spec_semi_input_DisInit(uint8_t cur_button_index)
{
	spec_semi_transp_input_init_style();

	if(semi_transp_input.lab_semi_input_val != NULL)
	{
		lv_obj_del(semi_transp_input.lab_semi_input_val);
		semi_transp_input.lab_semi_input_val = NULL;
	}
	semi_transp_input.lab_semi_input_val = lv_label_create(spec_chart,NULL);
	lv_obj_set_style(semi_transp_input.lab_semi_input_val,&semi_transp_input.lab_semi_input_val_sty);
	lv_label_set_body_draw(semi_transp_input.lab_semi_input_val,true);
	lv_obj_set_pos(semi_transp_input.lab_semi_input_val, 280, 300);
	lv_label_set_text(semi_transp_input.lab_semi_input_val,"");

	if(cur_button_index == 1 || cur_button_index == 11)
		into_input_set_select(semi_transp_input.lab_semi_input_val);
	else
		lv_obj_set_hidden(semi_transp_input.lab_semi_input_val,true);
}
void spec_semi_input_display(char *name,char *text)
{
	spec_semi_transp_input_init_style();

	if(semi_transp_input.lab_semi_input_val != NULL)
	{
		lv_obj_del(semi_transp_input.lab_semi_input_val);
		semi_transp_input.lab_semi_input_val = NULL;
	}
	semi_transp_input.lab_semi_input_val = lv_label_create(spec_chart,NULL);
	lv_obj_set_style(semi_transp_input.lab_semi_input_val,&semi_transp_input.lab_semi_input_val_sty);
	lv_label_set_body_draw(semi_transp_input.lab_semi_input_val,true);
	lv_obj_set_pos(semi_transp_input.lab_semi_input_val, 280, 300);
	lv_obj_set_hidden(semi_transp_input.lab_semi_input_val,false);

	lv_label_set_text(semi_transp_input.lab_semi_input_val, name);
	lv_label_ins_text(semi_transp_input.lab_semi_input_val, LV_LABEL_POS_LAST, text);
}

//----------------shift step----------------------------
static void spec_shift_step_DisInit(void)
{
	centerspan_setting_fault_handler();
	if(semi_transp_step_win.bankground_obj != NULL)
	{
		lv_obj_del(semi_transp_step_win.bankground_obj);
		semi_transp_step_win.bankground_obj = NULL;
	}
	spec_semi_transp_init_style();
	semi_transp_step_win.bankground_obj = lv_obj_create(spec_chart,NULL);
	lv_obj_set_style(semi_transp_step_win.bankground_obj,&semi_transp_step_win.bankground_sty);
	lv_obj_set_size(semi_transp_step_win.bankground_obj ,SPEC_SHIFT_STEP_BK_SIZE_X - 140, 50);
	lv_obj_align(semi_transp_step_win.bankground_obj,NULL,LV_ALIGN_CENTER,0,0);

	int i = 0;
	int num_button = 2;
	for(i = 0; i < num_button; i ++)
	{
		semi_transp_step_win.button_obj[i] = lv_obj_create(semi_transp_step_win.bankground_obj,NULL);

		lv_obj_set_size(semi_transp_step_win.button_obj[i] ,SPEC_SHIFT_STEP_LAB_SIZE_X, 30);
		if(i < 3)
		{
			lv_obj_set_pos(semi_transp_step_win.button_obj[i],SPEC_SEMI_SPACE_SIZE_X + i*(SPEC_SHIFT_STEP_LAB_SIZE_X + SPEC_SEMI_SPACE_SIZE_X),10);
		}
		else if(i < 6)
		{
			lv_obj_set_pos(semi_transp_step_win.button_obj[i],SPEC_SEMI_SPACE_SIZE_X + (i - 3)*(SPEC_SHIFT_STEP_LAB_SIZE_X + SPEC_SEMI_SPACE_SIZE_X),50);
		}
		else if(i < 9)
		{
			lv_obj_set_pos(semi_transp_step_win.button_obj[i],SPEC_SEMI_SPACE_SIZE_X + (i - 6)*(SPEC_SHIFT_STEP_LAB_SIZE_X + SPEC_SEMI_SPACE_SIZE_X),90);
		}
		else if(i < 12)
		{
			lv_obj_set_pos(semi_transp_step_win.button_obj[i],SPEC_SEMI_SPACE_SIZE_X + (i - 9)*(SPEC_SHIFT_STEP_LAB_SIZE_X + SPEC_SEMI_SPACE_SIZE_X),130);
		}

		lv_obj_set_style(semi_transp_step_win.button_obj[i],&semi_transp_step_win.button_sty);
		semi_transp_step_win.on_button_lab[i] = lv_label_create(semi_transp_step_win.button_obj[i],NULL);
	}

	i = 0;

//	lv_label_set_text(semi_transp_step_win.on_button_lab[i],"[1] 1kHz");i++;	//index = 0;
//	lv_label_set_text(semi_transp_step_win.on_button_lab[i],"[2] 2kHz");i++;
//	lv_label_set_text(semi_transp_step_win.on_button_lab[i],"[3] 5kHz");i++;
//	lv_label_set_text(semi_transp_step_win.on_button_lab[i],"[4] 1MHz");i++;
//	lv_label_set_text(semi_transp_step_win.on_button_lab[i],"[5] 2MHz");i++;
//	lv_label_set_text(semi_transp_step_win.on_button_lab[i],"[6] 5MHz");i++;
//	lv_label_set_text(semi_transp_step_win.on_button_lab[i],"[7] 10MHz");i++;
//	lv_label_set_text(semi_transp_step_win.on_button_lab[i],"[8] 20MHz");i++;
//	lv_label_set_text(semi_transp_step_win.on_button_lab[i],"[9] 50MHz");i++;
//	lv_label_set_text(semi_transp_step_win.on_button_lab[i],"[.] 100MHz");i++;
	lv_label_set_text(semi_transp_step_win.on_button_lab[i],"SPAN/10");i++;
	lv_label_set_text(semi_transp_step_win.on_button_lab[i],"Custom");

	for(i = 0;i < num_button; i ++)
	{
		lv_obj_align(semi_transp_step_win.on_button_lab[i],semi_transp_step_win.button_obj[i],LV_ALIGN_CENTER,4,0);
	}
	if(semi_transp_step_win.button_index > 1)
		semi_transp_step_win.button_index = 0;
//	if(str_spec_backup_menuHead == str_bw_menuBar.pstr_menuHead->next)	//rbw step
//	{
//		if(semi_transp_step_win.button_index == 10)
//		{
//			b_spec_freq_step_rbwdiv10 = true;
//		}
//		else
//		{
//			b_spec_freq_step_rbwdiv10 = false;
//		}
//	}
//	else
	if(semi_transp_step_win.button_index == 0)
	{
		if(spec_step_flag == 0)
			b_spec_step_center_div10 = true;
		else if(spec_step_flag == 1)
			b_spec_step_span_div10 = 1;
		else if(spec_step_flag == 2)
			b_spec_step_start_div10 = true;
		else
			b_spec_step_stop_div10 = true;
	}
	else
	{
		if(spec_step_flag == 0)
			b_spec_step_center_div10 = false;
		else if(spec_step_flag == 1)
//			b_spec_step_span_div10 = 0;
			b_spec_step_span_div10 = 1;//ys
		else if(spec_step_flag == 2)
			b_spec_step_start_div10 = false;
		else
			b_spec_step_stop_div10 = false;
	}
	lv_obj_set_style(semi_transp_step_win.button_obj[semi_transp_step_win.button_index],&semi_transp_step_win.button_sel_sty);
}


void spec_shift_step_exit(void)
{
	if(spec_into_sft_step_flag == true)
	{
		if(semi_transp_step_win.bankground_obj != NULL)
		{
			lv_obj_del(semi_transp_step_win.bankground_obj);
			semi_transp_step_win.bankground_obj = NULL;
		}
	}
	if(semi_transp_input.lab_semi_input_val != NULL)
	{
		lv_obj_del(semi_transp_input.lab_semi_input_val);
		semi_transp_input.lab_semi_input_val = NULL;
	}
	lab_current = NULL;
	spec_into_sft_step_flag = false;
	spec_recovery_edit_bg_color();
}
void spec_step_exit_active_centerorspan_type(void)
{
	if(spec_edit_flag == 3 || backup_spec_edit_flag == 3)
	{
		spec_switch_edit_obj = false;
		into_freq_text_step();
		spec_edit_obj_can_type = true;
	}
	else if(spec_edit_flag == 5 || backup_spec_edit_flag == 5)
	{
		spec_switch_edit_obj = false;
		into_span_text_step();
		spec_edit_obj_can_type = true;
	}
	else
	{
		spec_switch_edit_obj = false;
		into_freq_text_step();
		spec_edit_obj_can_type = true;
	}
}
void spec_step_exit_active_rbw_type(void)
{
	if(spec_edit_flag == 9 || backup_spec_edit_flag == 9)
	{
		spec_switch_edit_obj = false;
		init_lab_set_step(lab_right_rbw_val,&style_right_rbw_val);
		spec_edit_obj_can_type = true;
	}
}

//static void spec_refresh_freq_step(void)
//{
////	if(str_spec_backup_menuHead == str_bw_menuBar.pstr_menuHead->next)
////	{
////		switch(semi_transp_step_win.button_index)
////		{
////			case 0:	spec_rbw_step = 100;	break;
////			case 1:	spec_rbw_step = 1000;	break;
////			case 2: spec_rbw_step = 3000;	break;
////			case 3:	spec_rbw_step = 10000;	break;
////			case 4:	spec_rbw_step = 30000;	break;
////			case 5:	spec_rbw_step = 50000;	break;
////			case 6:	spec_rbw_step = 100000;	break;
////			case 7:	spec_rbw_step = 300000;	break;
////			case 8:	spec_rbw_step = 500000;	break;
////			case 9:	spec_rbw_step = 1000000;	break;
////			case 10:	break;	//span/10
////			case 11:	break;	//custom
////			default:spec_rbw_step = 30000;	break;
////		}
////		if(semi_transp_step_win.button_index == 10)
////			b_spec_freq_step_rbwdiv10 = true;
////		else
////			b_spec_freq_step_rbwdiv10 = false;
////		debug("spec_rbw_step =%d\n",spec_rbw_step);
////	}
////	else
//	{
//		switch(semi_transp_step_win.button_index)
//		{
////			case 0:	spec_freq_step = 1000;	break;
////			case 1:	spec_freq_step = 2000;	break;
////			case 2: spec_freq_step = 5000;	break;
////			case 3:	spec_freq_step = 1000000;	break;
////			case 4:	spec_freq_step = 2000000;	break;
////			case 5:	spec_freq_step = 5000000;	break;
////			case 6:	spec_freq_step = 10000000;	break;
////			case 7:	spec_freq_step = 20000000;	break;
////			case 8:	spec_freq_step = 50000000;	break;
////			case 9:	spec_freq_step = 100000000;	break;
////			case 10:	break;	//span/10
////			case 11:	break;	//custom
//			case 0:	break;	//span/10
//			case 1:	break;	//custom
//			default:spec_center_step = 1000000;	break;
//		}
//		if(semi_transp_step_win.button_index == 0)
//			b_spec_step_center_div10 = true;
//		else
//			b_spec_step_center_div10 = false;
//		debug("spec_freq_step =%ld\n",spec_center_step);
//	}
//}
void spec_shift_step_add(void)
{
	spec_step_sub_back_func();
	if(spec_edit_flag == 3)
	{
		spec_center_add();
	}
	else if(spec_edit_flag == 5)
	{
		spec_span_add();
	}
}
void spec_shift_step_sub(void)
{
	spec_step_sub_back_func();
	if(spec_edit_flag == 3)
	{
		spec_center_sub();
	}
	else if(spec_edit_flag == 5)
	{
		spec_span_sub();
	}
}

int spec_shift_step_func(void)
{
	if(spec_edit_flag == 5) return 0;
//	extern struct list_head str_freq_span_menuHead;
	struct list_head *temp_backup_menuHead = get_str_menubar_menuhead();
	if(spec_into_sft_step_flag == true && temp_backup_menuHead == str_spec_center_step_menuBar.pstr_menuHead->next)
	{
		spec_shift_step_exit();
		strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
		spec_edit_flag_clear();
//		spec_step_exit_active_centerorspan_type();
		if(spec_edit_flag == 3 || spec_edit_flag == 5)
		{
			spec_switch_edit_obj = false;
			invert_edit_val_background_color(true);
			spec_edit_obj_can_type = true;
		}
	}
	else
	{
//		spec_shift_step_DisInit();
//		spec_semi_input_DisInit(semi_transp_step_win.button_index);
//		spec_edit_flag = 17;
		spec_into_sft_step_flag = true;
//		spec_disable_switch_edit();
		spec_center_step_menu_enterInit(0);
//		str_spec_backup_menuHead = str_freq_span_menuHead.next;	//afresh fix the menu of back
	}

	return 0;
}
//----------------the end of the shift step--------------------------------------------------------------------------------------------------
/*
 * i_freq:intput value;
 * *a:return string;
 * *x:return unit flag;
 * */
static void inttostr_with_auto_unit(int64_t i_freq, char *a, uint8_t *unitflag)
{
	double f_temp;
	uint8_t r_falg;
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
		r_falg = 3;	//GHz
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
		r_falg = 2;	//MHz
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
		r_falg = 1;	//kHz
	}
	*unitflag = r_falg;
}

uint8_t spec_step_multdiv10_pressed_flag =0;
uint8_t spec_semi_input_delay_cnt = 0;
void spec_center_step_mult10_func(void)
{
	char str[20];
	uint8_t step_unit;
	int64_t temp;

	if(spec_step_flag == 0)	//center div10
	{
		temp = spec_center_step*10;
	}
	else if(spec_step_flag == 1)	//span div10
	{
		temp = spec_span_step*10;
	}
	else if(spec_step_flag == 2)		//start  div10
	{
		temp = spec_start_step*10;
	}
	else		// stop div10
	{
		temp = spec_stop_step*10;
	}

	if((temp) > FREQ_STEP_MAX)
		temp = FREQ_STEP_MAX;

	inttostr_with_auto_unit(temp, str, &step_unit);
	spec_semi_input_display("Step:",str);

	if(spec_step_flag == 0)	//center div10
	{
		spec_center_step = temp;
		b_spec_step_center_div10 = false;		//disable center/10
	}
	else if(spec_step_flag == 1)	//span div10
	{
		spec_span_step = temp;
//		b_spec_step_span_div10 = 0;		//disable span/10
		b_spec_step_span_div10 = 1;		//disable span/10 ys
	}
	else if(spec_step_flag == 2)	//span div10
	{
		spec_start_step = temp;
		b_spec_step_start_div10 = false;		//disable span/10
	}
	else		// stop div10
	{
		spec_stop_step = temp;
		b_spec_step_stop_div10 = false;		//disable startstop/10
	}

	str_step_sub_center_10_Menu.background_color_index = 0;
	str_step_sub_cetner_custom_Menu.background_color_index = 4;
	spec_step_multdiv10_pressed_flag = 1;
	spec_semi_input_delay_cnt = 0;
}

void spec_center_step_div10_func(void)
{
	char str[20];
	uint8_t step_unit;
	int64_t temp;
	if(spec_step_flag == 0)	//center div10
	{
		temp = spec_center_step/10;
	}
	else if(spec_step_flag == 1)	//span div10
	{
		temp = spec_span_step/10;
	}
	else if(spec_step_flag == 2)	//span div10
	{
		temp = spec_start_step/10;
	}
	else		// stop div10
	{
		temp = spec_stop_step/10;
	}

	if((temp) < 1)
		temp = 1;

	inttostr_with_auto_unit(temp, str, &step_unit);
	spec_semi_input_display("Step:",str);

	if(spec_step_flag == 0)	//center div10
	{
		spec_center_step = temp;
		b_spec_step_center_div10 = false;		//disable center/10
	}
	else if(spec_step_flag == 1)	//span div10
	{
		spec_span_step = temp;
//		b_spec_step_span_div10 = 0;		//disable span/10
		b_spec_step_span_div10 = 1;		//disable span/10 ys
	}
	else if(spec_step_flag == 2)	//span div10
	{
		spec_start_step = temp;
		b_spec_step_start_div10 = false;		//disable span/10
	}
	else		// stop div10
	{
		spec_stop_step = temp;
		b_spec_step_stop_div10 = false;		//disable startstop/10
	}

	str_step_sub_center_10_Menu.background_color_index = 0;
	str_step_sub_cetner_custom_Menu.background_color_index = 4;
	spec_step_multdiv10_pressed_flag = 1;
	spec_semi_input_delay_cnt = 0;
}

void spec_semi_input_display_delay_off(void)
{

	if(spec_step_multdiv10_pressed_flag == 1)
	{
		spec_semi_input_delay_cnt++;
		if(spec_semi_input_delay_cnt > 15)
		{
			spec_semi_input_delay_cnt = 0;
			spec_step_multdiv10_pressed_flag = 0;

			if(str_spec_step_sub_menuBar.pstr_menuHead == NULL || (str_spec_step_sub_menuBar.pstr_menuHead != NULL && get_str_menubar_menuhead() != str_spec_step_sub_menuBar.pstr_menuHead->next))
			{
				spec_semi_transp_input_hidden();
			}
		}
	}
}

void spec_step_step_func(void)
{
	b_spec_step_center_div10 = false;		//disable span/10

	semi_transp_step_win.button_index = 1;	//into custom
	spec_shift_step_DisInit();
	spec_semi_input_DisInit(semi_transp_step_win.button_index);

	spec_edit_flag = 17;
	spec_into_sft_step_flag = true;
	spec_disable_switch_edit();
}

/*
 * 0->by step
 * 1-> by GHz
 * 2-> by MHz
 * 3-> by kHz
 */
void spec_center_step_round_func(uint8_t style)
{
	//center and span round number to integer multiple of center and span.
	spec_step_round(style);
}

void spec_step_back_func(void)
{
	if(semi_transp_input.lab_semi_input_val != NULL)
		lv_obj_set_hidden(semi_transp_input.lab_semi_input_val,true);
	if(str_spec_backup_menuHead == str_span_menuBar.pstr_menuHead->next)
		strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
	else
		strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
void spec_step_sub_back_func(void)
{
	if(semi_transp_input.lab_semi_input_val != NULL)
		lv_obj_set_hidden(semi_transp_input.lab_semi_input_val,true);
	strfunc_menuBar.changeHead(str_spec_center_step_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_step_exit_active_centerorspan_type();
}
void spec_semi_transp_input_hidden(void)
{
	if(semi_transp_input.lab_semi_input_val != NULL)
		lv_obj_set_hidden(semi_transp_input.lab_semi_input_val,true);
}

void spec_step_sub_center_custom_func(void)
{
	char str[20];
	uint8_t step_unit;
	int64_t temp;
	str_step_sub_center_10_Menu.background_color_index = 0;
	str_step_sub_center_20_Menu.background_color_index = 0;
	str_step_sub_center_50_Menu.background_color_index = 0;
	str_step_sub_cetner_custom_Menu.background_color_index = 4;

	if(spec_step_flag == 0)	//center div10
	{
		b_spec_step_center_div10 = false;		//disable center/10
		temp = spec_center_step;
	}
	else if(spec_step_flag == 1)	//span div10
	{
//		b_spec_step_span_div10 = 0;		//disable span/10
		b_spec_step_span_div10 = 1;		//disable span/10
		temp = spec_span_step;
	}
	else if(spec_step_flag == 2)	//span div10
	{
		b_spec_step_start_div10 = false;		//disable span/10
		temp = spec_start_step;
	}
	else		// stop div10
	{
		b_spec_step_stop_div10 = false;		//disable startstop/10
		temp = spec_stop_step;
	}

	semi_transp_step_win.button_index = 1;	//into custom
	centerspan_setting_fault_handler();
	spec_semi_input_DisInit(semi_transp_step_win.button_index);

	inttostr_with_auto_unit(temp, str, &step_unit);
	spec_semi_input_display("Step:",str);
	spec_edit_flag = 17;
	spec_disable_switch_edit();
}
void spec_step_sub_center_10_func(uint8_t span_div_x)
{
	char str[20];
	uint8_t step_unit;
	int64_t temp;
	str_step_sub_center_10_Menu.background_color_index = 0;
	str_step_sub_center_20_Menu.background_color_index = 0;
	str_step_sub_center_50_Menu.background_color_index = 0;
	str_step_sub_cetner_custom_Menu.background_color_index = 0;
	switch(span_div_x)
	{
		case 1:str_step_sub_center_10_Menu.background_color_index = 4;	break;
		case 2:str_step_sub_center_20_Menu.background_color_index = 4;	break;
		case 3:str_step_sub_center_50_Menu.background_color_index = 4;	break;
		default:break;
	}

	if(spec_step_flag == 0)	//center div10
	{

		b_spec_step_center_div10 = span_div_x;	//enable span/10
	}
	else if(spec_step_flag == 1)	//span div10
	{
//		b_spec_step_span_div10 = span_div_x;		//enable span/10
		b_spec_step_span_div10 = 1;		//enable span/10
	}
	else if(spec_step_flag == 2)	//span div10
	{
		b_spec_step_start_div10 = span_div_x;		//enable span/10
	}
	else		// stop div10
	{
		b_spec_step_stop_div10 = span_div_x;		//enable span/10
	}

	semi_transp_step_win.button_index = 0;	//into span/10
	spec_semi_input_DisInit(1);

	switch(span_div_x)
	{
		case 1:temp = spec_span / 10;	break;
		case 2:temp = spec_span / 20;	break;
		case 3:temp = spec_span / 50;	break;
		default:break;
	}
	inttostr_with_auto_unit(temp, str, &step_unit);
	spec_semi_input_display("Step:",str);

	spec_edit_flag = 17;
	spec_disable_switch_edit();
}


//----------------rbw step-------------------------------



//static void spec_refresh_rbw_step(void)
//{
//	switch(semi_transp_rbwstep_win.button_index)
//	{
//		case 0:	spec_rbw_step = 100;	break;
//		case 1:	spec_rbw_step = 200;	break;
//		case 2: spec_rbw_step = 500;	break;
//		case 3:	spec_rbw_step = 1000;	break;
//		case 4:	spec_rbw_step = 2000;	break;
//		case 5:	spec_rbw_step = 5000;	break;
//		case 6:	spec_rbw_step = 10000;	break;
//		case 7:	spec_rbw_step = 20000;	break;
//		case 8:	spec_rbw_step = 50000;	break;
//		case 9:	spec_rbw_step = 100000;	break;
//		case 10:spec_rbw_step = 200000;	break;
//		case 11:	break;	//custom
//		default:spec_rbw_step = 100000;	break;
//	}
//	debug("spec_rbw_step =%d\n",spec_rbw_step);
//}
//void spec_rbw_step_add(void)
//{
//	if(spec_edit_flag == 34)
//	{
//		lv_obj_set_hidden(semi_transp_input.lab_semi_input_val,true);
//		strfunc_menuBar.changeHead(str_bw_menuBar.pstr_menuHead->next, MENU_LEV2);
//	}
//	lv_obj_set_style(semi_transp_rbwstep_win.button_obj[semi_transp_rbwstep_win.button_index],&semi_transp_rbwstep_win.button_sty);
//	semi_transp_rbwstep_win.button_index++;
//	if(semi_transp_rbwstep_win.button_index > 11)
//	{
//		semi_transp_rbwstep_win.button_index = 0;
//	}
//	lv_obj_set_style(semi_transp_rbwstep_win.button_obj[semi_transp_rbwstep_win.button_index],&semi_transp_rbwstep_win.button_sel_sty);
//
//	if(semi_transp_rbwstep_win.button_index == 11)	//custom step
//	{
//		debug("into Custom\n");
//		into_input_set_select(semi_transp_input.lab_semi_input_val);
//	}
//	else	//enter and exit
//	{
//		debug("freqgap++\n");
//		into_input_set_unselect();
//	}
//	spec_refresh_rbw_step();
//	char str[20];
//	uint8_t step_unit;
//	if(semi_transp_freqgap_win.button_index != 11)
//	{
//		inttostr_with_auto_unit(spec_rbw_step, str, &step_unit);
//		spec_semi_input_display("Step:",str);
//	}
//}
//void spec_rbw_step_sub(void)
//{
//	if(spec_edit_flag == 34)
//	{
//		lv_obj_set_hidden(semi_transp_input.lab_semi_input_val,true);
//		strfunc_menuBar.changeHead(str_bw_menuBar.pstr_menuHead->next, MENU_LEV2);
//	}
//	lv_obj_set_style(semi_transp_rbwstep_win.button_obj[semi_transp_rbwstep_win.button_index],&semi_transp_rbwstep_win.button_sty);
//	if(semi_transp_rbwstep_win.button_index == 0)
//	{
//		semi_transp_rbwstep_win.button_index = 11;
//	}
//	else
//	{
//		semi_transp_rbwstep_win.button_index --;
//	}
//	lv_obj_set_style(semi_transp_rbwstep_win.button_obj[semi_transp_rbwstep_win.button_index],&semi_transp_rbwstep_win.button_sel_sty);
//
//	if(semi_transp_rbwstep_win.button_index == 11)	//custom step
//	{
//		debug("into Custom\n");
//		into_input_set_select(semi_transp_input.lab_semi_input_val);
//	}
//	else	//enter and exit
//	{
//		debug("freqgap--\n");
//		into_input_set_unselect();
//	}
//	spec_refresh_rbw_step();
//	char str[20];
//	uint8_t step_unit;
//	if(semi_transp_freqgap_win.button_index != 11)
//	{
//		inttostr_with_auto_unit(spec_rbw_step, str, &step_unit);
//		spec_semi_input_display("Step:",str);
//	}
//}

void spec_rbw_step_exit(void)
{
	if(spec_edit_flag == 33 || spec_edit_flag == 34)
	{
		lv_obj_set_hidden(semi_transp_input.lab_semi_input_val,true);
	}
	lab_current = NULL;
	spec_into_rbw_step_flag = false;
	spec_recovery_edit_bg_color();
}

int spec_rbw_step_func(void)
{
	centerspan_setting_fault_handler();
	semi_transp_rbwstep_win.button_index = 1;
	spec_semi_input_DisInit(semi_transp_rbwstep_win.button_index);
	spec_edit_flag = 33;
	spec_disable_switch_edit();
	return 0;
}

void spec_rbw_step_mult10_func(void)
{

	char str[20];
	uint8_t step_unit;
	int64_t temp;
	temp = spec_rbw_step*10;
	if((temp) > RBW_MAX)
		temp = RBW_MAX;

	inttostr_with_auto_unit(temp, str, &step_unit);
	spec_semi_input_display("Step:",str);
	spec_rbw_step = temp;

}

void spec_rbw_step_div10_func(void)
{
	char str[20];
	uint8_t step_unit;
	int64_t temp;
	temp = spec_rbw_step/10;
	if((temp) < 1)
		temp = 1;

	inttostr_with_auto_unit(temp, str, &step_unit);
	spec_semi_input_display("Step:",str);
	spec_rbw_step = temp;

}

void spec_rbw_step_round_func(void)
{
	spec_rbw_step_round();
}

void spec_rbw_step_back_func(void)
{
	if(semi_transp_input.lab_semi_input_val != NULL)
		lv_obj_set_hidden(semi_transp_input.lab_semi_input_val,true);
	strfunc_menuBar.changeHead(str_bw_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_step_exit_active_rbw_type();
}
//----------------the end of the rbw step------------









