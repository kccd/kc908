#include "../app_config/app_config_ini.h"
#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"
#include "app_recv_vfo.h"

//#define READINIDEBUG  //该定义在app_config_ini.h中

extern apprecvSaveValue_t * recvChanPar_ptr[1000];
extern float recv_max_span;
extern int  recvCHNum;
extern int  recvPeakListNum;
char recv_ini[100];

const apprecvSaveValue_t recvStrDefaultPara =//A B两个通道的保存参数
		{
				"default",
				"0",
				PORT2,//input_port
				0,//levUnit_mode
				0,//modulevUnit_mode
				0.0,//uint8_t LevOffset;
				1.0,//uint8_t LevOffset_step;
				435,//center
				0.0125,//center_step//分开
				0.0125,//center_custom
				11,//center_step_mode//分开
				0.0,//antGain//分开
				1.0,//antGain_step
//				0,//stylel
				false,//Amp_manual_byRef
				20,//Amp_byRef
				20,//Amp_byRef_manual
				false,//Amp_manual_byAlc
				20,//Amp_byAlc
				20,//Amp_byAlc_manual
				0,//Amp_chg_status_alc
				0,//Amp_chg_status_ref

				40,	//uint8_t amp_auto_value_alc;//快捷切换的暂存值
				40,	//uint8_t amp_manual_value_alc;//快捷切换的暂存值
				true,	//bool amp_manual_flag_alc;//快捷切换的暂存值
					//
				40,	//uint8_t amp_auto_value_ref;//快捷切换的暂存值
				40,	//uint8_t amp_manual_value_ref;//快捷切换的暂存值
				true,	//bool amp_manual_flag_ref;//快捷切换的暂存值

				20,//Att_byRef
				20,//Att_byRef_manual
				false,//Att_manual_byRef
				20,//Att_byAlc
				20,//Att_byAlc_manual
				false,//Att_manual_byAlc
				-40,//RefLev
				10,//RefLev_step
				10,//Ref_scale
				1.0,//Ref_scale_step
				1.0,//rbw(kHz)
				1.0,//rbw_step

				1,//span
				0.1,//span_step
				false,//bool RBW_manual;
				DEMOD_FM,//	uint8_t demod_mode;//0->OFF 1->AM//分开
				DEMOD_FM,//demod_mode_temp
				1,//demod_mode_onoff
				DEMOD_FM,//	uint8_t demod_mode_analog;//0->OFF 1->AM//分开
				0,
				0,//	uint8_t det_mode;//0->peak 1->npeak 2->aver 3->rms 4->apeak 5->sample
				2,//lev_det_mode

				16,//demodbw//分开
				1,//demodbw_step
				16,//demodbw_old//分开
				16,//demodbw_custom;
				0,//demod_status
				16,//demodbw_mode
				1,//demodbw_dis_mode
				{0},
				1,//agc_mode_flag
				1,//vad_mode_flag
				1,//AFHBF_mode_flag
				6,//AFbw_mode
				12,//AFbw
				1,//AFbw_step
				12,//AFbw_custom
				-110,//levsql
				1,//levsql_step
				true,//levsql_flag
				0,// soundsql;
				1,// soundsql_step;
				false,// soundsql_flag;
				67,//ctdtsql_ct
				0.1,//ctdtsql_ct_step
				1,//ctsql_phase
				0,//ctdtsql_dt
				1,//ctdtsql_dt_step
				false,//ctdtsql_flag

				0,//ctdtsql_mode
				-100,//tone,
				1,//tone_step
				false,//tone_flag
				1,//dpx_default_color
				1,//default_color,
				1.0,//wf_div

				0,//float IFGain_byRef;
				0,//float IFGain_byRef_manual;
				false,//bool IFGain_manual_byRef;//false(auto)
				0,//float IFGain_byAlc;
				0,//float IFGain_byAlc_manual;
				false,//bool IFGain_manual_byAAlc;//false(auto)
				20,//Hyteresis_Gain
				1,//uint8_t use_ref_or_alc;0->ref 1->alc
				0,//gain_limit_onoff//限制增益的开关 ，0->关 1->开
				0,//uint8_t gain_limit_att;//最小衰减
				20,//uint8_t gain_limit_amp;//最大增益
				30,//uint8_t gain_limit_ifgain;//最大中频增益
				1,//mrk_step_by_normal
				1,//uint16_t mrk_step
				1.25,//float mark_step_freq (kHz)
				{1,0,0,0},//uint8_t mrk_OnOff_flag[4];
				{0,0,0,0},//ONOFF_fg mrkAutoOnOff_SAVE[4];
				{400,400,400,400},	//int16_t mrk_x[4];
				{0,0,0,0},//uint8_t mrk_trace_type[4];
				0,//mrk_delta_ref

				1,//uint8_t mrk_demod_round_onoff;
				1,//double mrk_demod_round_start;MHz
				0.001,//float mrk_demod_round_space;kHz

				{0,0,0},//trace_onoff
				0,//trace_type
				0,//dpx_onoff
				0,//dpx_colorline_onoff
				0,//dpx_peakline_onoff
				51,//dpx_color_index
				1700,//dpx_color_width
				1,//dpx_diff

				50,//Vol_num
				1000,//cwTone
				10,//cwTone_step
				0,//mute_flag
				435000000,//demod_freq
				0,//uint8_t ctcss_display;
				0,//uint8_t cdcss_display;
		};
static char Head_str[30];
static char DataHead_str[30];
static char Data_str[50];

static float UNIT_ADD_DBUV_M1_INIT(apprecvSaveValue_t * str)
{
	float freq = (float)str->center;
	int64_t freq_temp1 = (int64_t)(str->center *1e6);
	static int64_t freq_temp = -1;
	static float logfreq = -1;
	if(freq_temp != freq_temp1)
	{
		if(freq <= 0.000001)
		{
			freq = 0.000001;
		}
		logfreq = (77.23 + 20*log10f(freq));
		freq_temp = freq_temp1;
	}
	return logfreq - str->antGain;
}

static float UNIT_ADD_DBW_M2_INIT(apprecvSaveValue_t * str)
{
	float freq = (float)str->center;
	int64_t freq_temp1 = (int64_t)(str->center *1e6);
	static int64_t freq_temp = -1;
	static float logfreq = -1;
	if(freq_temp != freq_temp1)
	{
		if(freq <= 0.000001)
		{
			freq = 0.000001;
		}
		logfreq =  -68.55 + 20*log10f(freq);
		freq_temp = freq_temp1;
//		printf_str("-1-\n");
	}
	return logfreq - str->antGain ;
}


#ifndef use_pc_linux
	extern char cfg_ini_path[100];
#endif
static FILE *fpRead_recv_fi;
static int recv_fopen_fi(uint8_t style)
{
#ifdef use_pc_linux
	char recv_ini_path_temp[SAVE_FILE_PATH_LEN];
	if(style == 0)
		snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv.ini","./gui/");
	else if (style == 1)
		snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv_peak_list.ini","./gui/");
	else if(style == 2)
		snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv_winParam.ini","./gui/");
	else if(style == 3)
	{
		snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv_apeak_mask_list.ini","./gui/");
	}
	if(NULL == (fpRead_recv_fi = fopen(recv_ini_path_temp,"r")))
#else
	char recv_ini_path_temp[SAVE_FILE_PATH_LEN];
	if(style == 0)
		snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv.ini",cfg_ini_path);
	else if (style == 1)
		snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv_peak_list.ini",cfg_ini_path);
	else if(style == 2)
		snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv_winParam.ini",cfg_ini_path);
	else if(style == 3)
	{
		snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv_apeak_mask_list.ini",cfg_ini_path);
	}
	if(NULL == (fpRead_recv_fi = fopen(recv_ini_path_temp,"r")))
#endif
	{
		if(style == 0)
			printf_str("app_recv.ini is not exist!");
		else if (style == 1)
			printf_str("app_recv_peak_list.ini is not exist!");
		else if(style == 2)
			printf_str("app_recv_winParam.ini is not exist!");
		else if(style == 3)
			printf_str("app_recv_apeak_mask_list.ini is not exist!");
		return -1;
	}
	else
	{
		return 0;
	}
}
static void recv_fclose_fi(void)
{
	fclose(fpRead_recv_fi);
}
static bool recvRead_par(char *chanName,char*data_neame,char * Name_buf)
{
	char buf[200];
	snprintf(buf,200,"%s_%s",chanName,data_neame);
	if(strcmp(buf,Name_buf) == 0)
	return true;
    else return false;
}

static void checkRecvBootReadParam(apprecvSaveValue_t *RecvSave,const apprecvSaveValue_t *DefaultRecvSave)
{
	float set_max_value = 0,set_min_value = 0;

	if(RecvSave->input_port != PORT1 && RecvSave->input_port != PORT2)
	{
		RecvSave->input_port = DefaultRecvSave->input_port;
	}

	if(RecvSave->levUnit_mode > 4)
	{
	    RecvSave->levUnit_mode = DefaultRecvSave->levUnit_mode;
	}

	if(RecvSave->modulevUnit_mode > 4)
	{
		RecvSave->modulevUnit_mode = DefaultRecvSave->modulevUnit_mode;
	}

	if(RecvSave->LevOffset < -100.0 || RecvSave->LevOffset > 100.0)
	{
		RecvSave->LevOffset = DefaultRecvSave->LevOffset;
	}

	if(RecvSave->LevOffset_step < 0.01 || RecvSave->LevOffset_step > 100.0)
	{
		RecvSave->LevOffset_step = DefaultRecvSave->LevOffset_step;
	}

	if((RecvSave->input_port == PORT1) && (RecvSave->center > KC908FreqRange.RX_PORT1_MAXFREQ || RecvSave->center < 0))
		RecvSave->center = DefaultRecvSave->center;
	else if((RecvSave->input_port == PORT2) && (RecvSave->center > KC908FreqRange.RX_PORT2_MAXFREQ || RecvSave->center < 0))
		RecvSave->center = DefaultRecvSave->center;

	if((RecvSave->input_port == PORT1) && (RecvSave->center_step > KC908FreqRange.RX_PORT1_MAXFREQ || RecvSave->center_step <= 0))
		RecvSave->center_step = DefaultRecvSave->center_step;
	else if((RecvSave->input_port == PORT2) && (RecvSave->center_step > KC908FreqRange.RX_PORT2_MAXFREQ || RecvSave->center_step <= 0))
		RecvSave->center_step = DefaultRecvSave->center_step;

	if((RecvSave->input_port == PORT1) && (RecvSave->center_custom > KC908FreqRange.RX_PORT1_MAXFREQ || RecvSave->center_custom < 0))
		RecvSave->center_custom = DefaultRecvSave->center_custom;
	else if((RecvSave->input_port == PORT2) && (RecvSave->center_custom > KC908FreqRange.RX_PORT2_MAXFREQ || RecvSave->center_custom < 0))
		RecvSave->center_custom = DefaultRecvSave->center_custom;

	if(RecvSave->center_step_mode > 17)
	{
		RecvSave->center_step_mode = DefaultRecvSave->center_step_mode;
	}
	if(RecvSave->antGain < -100.0 || RecvSave->antGain > 100.0)
	{
		RecvSave->antGain = DefaultRecvSave->antGain;
	}

	if(RecvSave->antGain_step <= 0.01 || RecvSave->antGain_step > 100.0)
	{
		RecvSave->antGain_step = DefaultRecvSave->antGain_step;
	}

	if(RecvSave->Amp_byRef == 0 || RecvSave->Amp_byRef == 20 || RecvSave->Amp_byRef == 40)
	{}
	else
		RecvSave->Amp_byRef = DefaultRecvSave->Amp_byRef;

	if(RecvSave->Amp_byRef_manual == 0 || RecvSave->Amp_byRef_manual == 20 || RecvSave->Amp_byRef_manual == 40)
	{}
	else
	RecvSave->Amp_byRef_manual = DefaultRecvSave->Amp_byRef_manual;

	if(RecvSave->Amp_byAlc == 0 || RecvSave->Amp_byAlc == 20 || RecvSave->Amp_byAlc == 40)
	{}
	else
		RecvSave->Amp_byAlc = DefaultRecvSave->Amp_byAlc;

	if(RecvSave->Amp_byAlc_manual == 0 || RecvSave->Amp_byAlc_manual == 20 || RecvSave->Amp_byAlc_manual == 40)
	{}
	else
	RecvSave->Amp_byAlc_manual = DefaultRecvSave->Amp_byAlc_manual;
	if(RecvSave->Amp_chg_status_alc != 0 && RecvSave->Amp_chg_status_alc != 1)
	{
		RecvSave->Amp_chg_status_alc = 0;
	}
	if(RecvSave->Amp_chg_status_ref!= 0 && RecvSave->Amp_chg_status_ref != 1)
	{
		RecvSave->Amp_chg_status_ref = 0;
	}

	if(RecvSave->amp_auto_value_alc == 0 || RecvSave->amp_auto_value_alc == 20 || RecvSave->amp_auto_value_alc == 40)
	{}
	else
	RecvSave->amp_auto_value_alc = DefaultRecvSave->amp_auto_value_alc;

	if(RecvSave->amp_manual_value_alc == 0 || RecvSave->amp_manual_value_alc == 20 || RecvSave->amp_manual_value_alc == 40)
	{}
	else
	RecvSave->amp_manual_value_alc = DefaultRecvSave->amp_manual_value_alc;

	if(RecvSave->amp_manual_flag_alc!= 0 && RecvSave->amp_manual_flag_alc != 1)
	{
		RecvSave->amp_manual_flag_alc = 0;
	}
	if(RecvSave->amp_auto_value_ref == 0 || RecvSave->amp_auto_value_ref == 20 || RecvSave->amp_auto_value_ref == 40)
	{}
	else
	RecvSave->amp_auto_value_ref = DefaultRecvSave->amp_auto_value_ref;

	if(RecvSave->amp_manual_value_ref == 0 || RecvSave->amp_manual_value_ref == 20 || RecvSave->amp_manual_value_ref == 40)
	{}
	else
	RecvSave->amp_manual_value_ref = DefaultRecvSave->amp_manual_value_ref;
	if(RecvSave->amp_manual_flag_ref!= 0 && RecvSave->amp_manual_flag_ref != 1)
	{
		RecvSave->amp_manual_flag_ref = 0;
	}

	if(RecvSave->Att_byRef < 0 || RecvSave->Att_byRef > 30)
	{
		RecvSave->Att_byRef = DefaultRecvSave->Att_byRef;
	}

	if(RecvSave->Att_byRef_manual < 0 || RecvSave->Att_byRef_manual > 30)
	{
		RecvSave->Att_byRef_manual = DefaultRecvSave->Att_byRef_manual;
	}

	if(RecvSave->Att_byAlc < 0 || RecvSave->Att_byAlc > 30)
	{
		RecvSave->Att_byAlc = DefaultRecvSave->Att_byAlc;
	}

	if(RecvSave->Att_byAlc_manual < 0 || RecvSave->Att_byAlc_manual > 30)
	{
		RecvSave->Att_byAlc_manual = DefaultRecvSave->Att_byAlc_manual;
	}


	switch(RecvSave->levUnit_mode)
	{
		case 0:
		{
			set_max_value = RECVMAXREF + RecvSave->LevOffset;
			set_min_value = RECVMINREF + RecvSave->LevOffset;
		}break;
		case 1:
		{
			set_max_value = RECVMAXREF + 107.0 + RecvSave->LevOffset;
			set_min_value = RECVMINREF + 107.0 + RecvSave->LevOffset;
		}break;
		case 2:
		{
			set_max_value = RECVMAXREF + 73.0 + RecvSave->LevOffset;
			set_min_value = RECVMINREF + 73.0 + RecvSave->LevOffset;
		}break;
		case 3:
		{
			set_max_value = RECVMAXREF + UNIT_ADD_DBUV_M1_INIT(RecvSave) + RecvSave->LevOffset;
			set_min_value = RECVMINREF + UNIT_ADD_DBUV_M1_INIT(RecvSave) + RecvSave->LevOffset;
		}break;
		case 4:
		{
			set_max_value = RECVMAXREF + UNIT_ADD_DBW_M2_INIT(RecvSave) + RecvSave->LevOffset;
			set_min_value = RECVMINREF + UNIT_ADD_DBW_M2_INIT(RecvSave) + RecvSave->LevOffset;
		}break;
	}

	if(RecvSave->RefLev < set_min_value || RecvSave->RefLev > set_max_value)
	{
		RecvSave->RefLev = DefaultRecvSave->RefLev;
	}


	if(RecvSave->RefLev_step <= 0 || RecvSave->RefLev_step > 160)
	{
		RecvSave->RefLev_step = DefaultRecvSave->RefLev_step;
	}

	if(RecvSave->Ref_scale < 1 || RecvSave->Ref_scale > 20)
	{
		RecvSave->Ref_scale = DefaultRecvSave->Ref_scale;
	}
	if(RecvSave->Ref_scale_step <= 0 || RecvSave->Ref_scale_step > 20)
	{
		RecvSave->Ref_scale_step = DefaultRecvSave->Ref_scale_step;
	}

	if(RecvSave->rbw <= 0 || RecvSave->rbw > 2000)
	{
		RecvSave->rbw = DefaultRecvSave->rbw;
	}

	if(RecvSave->rbw_step <= 0 || RecvSave->rbw_step > 2000)
	{
		RecvSave->rbw_step = DefaultRecvSave->rbw_step;
	}

	if(RecvSave->span < 0.001 || RecvSave->span > recv_max_span)
	{
		RecvSave->span = DefaultRecvSave->span;
	}

	if(RecvSave->span_step <= 0 || RecvSave->span_step > recv_max_span)
	{
		RecvSave->span_step = DefaultRecvSave->span_step;
	}



	  if(RecvSave->demod_mode_analog > MAX_ANALOG_MODE)
	  {
		  RecvSave->demod_mode_analog = DefaultRecvSave->demod_mode_analog;
	  }

	  if(RecvSave->demod_mode > DEMOD_IQ || RecvSave->demod_mode == 0)
	  {
		  RecvSave->demod_mode = DefaultRecvSave->demod_mode;
          RecvSave->demod_mode_onoff = 0;
	  }

	  if(RecvSave->demod_mode_temp > DEMOD_IQ || RecvSave->demod_mode_temp == 0)
	  {
		  RecvSave->demod_mode_temp = DefaultRecvSave->demod_mode_temp;
	  }

	  if(RecvSave->demod_mode_onoff > 1)
	  {
		  RecvSave->demod_mode_onoff = DefaultRecvSave->demod_mode_onoff;
	  }

	  if(RecvSave->det_mode > 5)
	  {
		  RecvSave->det_mode = DefaultRecvSave->det_mode;
	  }

	  if(RecvSave->lev_det_mode > 4)
	  {
		  RecvSave->lev_det_mode = DefaultRecvSave->lev_det_mode;
	  }

	  if(RecvSave->demodbw < 0.15 || RecvSave->demodbw > 300)
	  {
		  RecvSave->demodbw = DefaultRecvSave->demodbw;
	  }

	  if(RecvSave->demodbw_step <= 0 || RecvSave->demodbw_step > 300)
	  {
		   RecvSave->demodbw_step = DefaultRecvSave->demodbw_step;
	  }

	  if(RecvSave->demodbw_old < 0.15 || RecvSave->demodbw_old > 300)
	  {
		  RecvSave->demodbw_old = DefaultRecvSave->demodbw_old;
	  }


	  if(RecvSave->demodbw_custom < 0.15 || RecvSave->demodbw_custom > 300)
	  {
		   RecvSave->demodbw_custom = DefaultRecvSave->demodbw_custom;
      }

	  if(RecvSave->demod_status < 0 || RecvSave->demod_status > 5)
	  {
		   RecvSave->demod_status = DefaultRecvSave->demod_status;
		}

	  if(RecvSave->demodbw_mode >= 17)
	  {
		   RecvSave->demodbw_mode = DefaultRecvSave->demodbw_mode;
	  }

		if(RecvSave->demodbw_dis_mode > 3)
		{
			RecvSave->demodbw_dis_mode = DefaultRecvSave->demodbw_dis_mode;
		}

		if(RecvSave->agc_mode_flag > 3)
		{
			RecvSave->agc_mode_flag = DefaultRecvSave->agc_mode_flag;
		}

		if(RecvSave->vad_mode_flag > 1)
		{
			RecvSave->vad_mode_flag = DefaultRecvSave->vad_mode_flag;
		}

		if(RecvSave->AFHPF_mode_flag > 1)
		{
			RecvSave->AFHPF_mode_flag = DefaultRecvSave->AFHPF_mode_flag;
		}

		if(RecvSave->AFbw_mode > 20)
		{
			RecvSave->AFbw_mode = DefaultRecvSave->AFbw_mode;
		}

		if(RecvSave->AFbw < 0.3 || RecvSave->AFbw > 150)
		{
			RecvSave->AFbw = DefaultRecvSave->AFbw;
		}

		if(RecvSave->AFbw_step <= 0 || RecvSave->AFbw_step > 150)
		{
			RecvSave->AFbw_step = DefaultRecvSave->AFbw_step;
		}

		if(RecvSave->AFbw_custom < 0.3 || RecvSave->AFbw_custom > 150)
		{
			RecvSave->AFbw_custom = DefaultRecvSave->AFbw_custom;
		}

		 extern float recv_lev_sql_min;
		 switch(RecvSave->levUnit_mode)
		{
			case 0:
			{
				set_max_value = RECVMAXREF + RecvSave->LevOffset;
				set_min_value = recv_lev_sql_min + RecvSave->LevOffset;
			}break;
			case 1:
			{
				set_max_value = RECVMAXREF + 107.0 + RecvSave->LevOffset;
				set_min_value = recv_lev_sql_min + 107.0 + RecvSave->LevOffset;
			}break;
			case 2:
			{
				set_max_value = RECVMAXREF + 73.0 + RecvSave->LevOffset;
				set_min_value = recv_lev_sql_min + 73.0 + RecvSave->LevOffset;
			}break;
			case 3:
			{
				set_max_value = RECVMAXREF + UNIT_ADD_DBUV_M1_INIT(RecvSave) + RecvSave->LevOffset;
				set_min_value = recv_lev_sql_min + UNIT_ADD_DBUV_M1_INIT(RecvSave) + RecvSave->LevOffset;
			}break;
			case 4:
			{
				set_max_value = RECVMAXREF + UNIT_ADD_DBW_M2_INIT(RecvSave) + RecvSave->LevOffset;
				set_min_value = recv_lev_sql_min + UNIT_ADD_DBW_M2_INIT(RecvSave) + RecvSave->LevOffset;
			}break;
		}
		if(RecvSave->levsql < set_min_value || RecvSave->levsql > set_max_value)
		{
			RecvSave->levsql = DefaultRecvSave->levsql;
		}

		if(RecvSave->levsql_step <= 0 || RecvSave->levsql_step > 160)
		{
			RecvSave->levsql_step = DefaultRecvSave->levsql_step;
		}

		if(RecvSave->soundsql > 10)
		{
			RecvSave->soundsql = DefaultRecvSave->soundsql;
		}

		if(RecvSave->ctdtsql_ct < 50 || RecvSave->ctdtsql_ct > 400)
		{
			RecvSave->ctdtsql_ct = DefaultRecvSave->ctdtsql_ct;
		}

		if(RecvSave->ctdtsql_ct_step < 1 || RecvSave->ctdtsql_ct_step > 400)
		{
			RecvSave->ctdtsql_ct_step = DefaultRecvSave->ctdtsql_ct_step;
		}


		if(RecvSave->ctsql_phase < -180 || RecvSave->ctsql_phase > 180)
		{
			RecvSave->ctsql_phase = DefaultRecvSave->ctsql_phase;
		}

		if(RecvSave->ctdtsql_dt < 0 || RecvSave->ctdtsql_dt > 777)
		{
			RecvSave->ctdtsql_dt = DefaultRecvSave->ctdtsql_dt;
		}

		if(RecvSave->ctdtsql_dt_step < 1 || RecvSave->ctdtsql_dt_step > 777)
		{
			RecvSave->ctdtsql_dt_step = DefaultRecvSave->ctdtsql_dt_step;
		}

		if(RecvSave->ctdtsql_mode > 2)
		{
			RecvSave->ctdtsql_mode = DefaultRecvSave->ctdtsql_mode;
		}

		switch(RecvSave->levUnit_mode)
		{
			case 0:
			{
				set_max_value = RECVMAXREF + RecvSave->LevOffset;
				set_min_value = RECVMINREF + RecvSave->LevOffset;
			}break;
			case 1:
			{
				set_max_value = RECVMAXREF + 107.0 + RecvSave->LevOffset;
				set_min_value = RECVMINREF + 107.0 + RecvSave->LevOffset;
			}break;
			case 2:
			{
				set_max_value = RECVMAXREF + 73.0 + RecvSave->LevOffset;
				set_min_value = RECVMINREF + 73.0 + RecvSave->LevOffset;
			}break;
			case 3:
			{
				set_max_value = RECVMAXREF + UNIT_ADD_DBUV_M1_INIT(RecvSave) + RecvSave->LevOffset;
				set_min_value = RECVMINREF + UNIT_ADD_DBUV_M1_INIT(RecvSave) + RecvSave->LevOffset;
			}break;
			case 4:
			{
				set_max_value = RECVMAXREF + UNIT_ADD_DBW_M2_INIT(RecvSave) + RecvSave->LevOffset;
				set_min_value = RECVMINREF + UNIT_ADD_DBW_M2_INIT(RecvSave) + RecvSave->LevOffset;
			}break;
		}
		if(RecvSave->tone < set_min_value || RecvSave->tone > set_max_value)
		{
			RecvSave->tone = DefaultRecvSave->tone;
		}


		if(RecvSave->tone_step <= 0  || RecvSave->tone_step > 160)
		{
			RecvSave->tone_step = DefaultRecvSave->tone_step;
		}


	  if(RecvSave->dpx_default_color > 10)
	  {
		  RecvSave->dpx_default_color = DefaultRecvSave->dpx_default_color;
	  }


	  if(RecvSave->default_color  > 10)
	  {
		  RecvSave->default_color = DefaultRecvSave->default_color;
	  }

		if(RecvSave->wf_div < 0 || RecvSave->wf_div > 21)
		{
			RecvSave->wf_div = DefaultRecvSave->wf_div;
		}

		if(RecvSave->IFGain_byRef > 30)
		{
			RecvSave->IFGain_byRef = DefaultRecvSave->IFGain_byRef;
		}

		if(RecvSave->IFGain_byRef_manual > 30)
		{
			RecvSave->IFGain_byRef_manual = DefaultRecvSave->IFGain_byRef_manual;
		}

		if(RecvSave->IFGain_byAlc > 30)
		{
			RecvSave->IFGain_byAlc = DefaultRecvSave->IFGain_byAlc;
		}

		if(RecvSave->IFGain_byAlc_manual > 30)
		{
			RecvSave->IFGain_byAlc_manual = DefaultRecvSave->IFGain_byAlc_manual;
		}


		if(RecvSave->Hyteresis_Gain < 10 || RecvSave->Hyteresis_Gain > 40)
		{
			RecvSave->Hyteresis_Gain = DefaultRecvSave->Hyteresis_Gain;
		}

//		if(RecvSave->use_ref_or_alc > 3)
//		{
//			RecvSave->use_ref_or_alc = DefaultRecvSave->use_ref_or_alc;
//		}
		RecvSave->use_ref_or_alc = 1;

		if(RecvSave->gain_limit_onoff > 1)
		{
			RecvSave->gain_limit_onoff = DefaultRecvSave->gain_limit_onoff;
		}

		if(RecvSave->gain_limit_att > 30)
		{
			RecvSave->gain_limit_att = DefaultRecvSave->gain_limit_att;
		}

		if(RecvSave->gain_limit_amp > 40)
		{
			RecvSave->gain_limit_amp = DefaultRecvSave->gain_limit_amp;
		}

		if(RecvSave->gain_limit_ifgain > 30)
		{
			RecvSave->gain_limit_ifgain = DefaultRecvSave->gain_limit_ifgain;
		}
		if(RecvSave->mrk_step_by_normal == 0 || RecvSave->mrk_step_by_normal == 1)
		{
			RecvSave->mrk_step_by_normal = DefaultRecvSave->mrk_step_by_normal;
		}


		if(RecvSave->mrk_step <= 0 || RecvSave->mrk_step > 200)
		{
			RecvSave->mrk_step = DefaultRecvSave->mrk_step;
		}

		if(RecvSave->mrk_step_freq <= 0 || RecvSave->mrk_step_freq > 3750.0)
		{
			RecvSave->mrk_step_freq = DefaultRecvSave->mrk_step_freq;
		}

		for(int i = 0;i < 4;i++)
		{
			if(RecvSave->mrk_OnOff_flag[i] > 1)
			{
				RecvSave->mrk_OnOff_flag[i] = DefaultRecvSave->mrk_OnOff_flag[i];
			}

			if(RecvSave->mrkAutoOnOff_SAVE[i] > 1)
			{
				RecvSave->mrkAutoOnOff_SAVE[i] = DefaultRecvSave->mrkAutoOnOff_SAVE[i];
			}

			  if(RecvSave->mrk_x[i] < 0 || RecvSave->mrk_x[i] > 800)
			  {
				  RecvSave->mrk_x[i] = DefaultRecvSave->mrk_x[i];
			  }

			  if(RecvSave->mrk_trace_type[i] > 3)
			  {
				  RecvSave->mrk_trace_type[i] = DefaultRecvSave->mrk_trace_type[i];
			  }
//
			  if(i < 3)
			  {
//				  printf_str("RecvSave->trace_onoff[%d] =  %d\n",i,RecvSave->trace_onoff[i]);
				  if(RecvSave->trace_onoff[i] != 0 && RecvSave->trace_onoff[i] != 1)
				  {
					  RecvSave->trace_onoff[i] = DefaultRecvSave->trace_onoff[i];
				  }
			  }
		}




		  if(RecvSave->mrk_delta_ref > 4)
		  {
			  RecvSave->mrk_delta_ref = DefaultRecvSave->mrk_delta_ref;
		  }


		  if(RecvSave->mrk_demod_round_onoff > 1)
		  {
			  RecvSave->mrk_demod_round_onoff = DefaultRecvSave->mrk_demod_round_onoff;
		  }

		  if(RecvSave->mrk_demod_round_start < 0)
		  {
			  RecvSave->mrk_demod_round_start = DefaultRecvSave->mrk_demod_round_start;
		  }
		  if(RecvSave->mrk_demod_round_space > 15.0 || RecvSave->mrk_demod_round_space < 0.0001)
		  {
			  RecvSave->mrk_demod_round_space = DefaultRecvSave->mrk_demod_round_space;
		  }

		  if(RecvSave->trace_type > 3)
		  {
			  RecvSave->trace_type = DefaultRecvSave->trace_type;
		  }

		  if(RecvSave->cwTone < 500 || RecvSave->cwTone > 2000)
		  {
			  RecvSave->cwTone = DefaultRecvSave->cwTone;
		  }

		  if(RecvSave->cwTone_step > 2000 || RecvSave->cwTone_step == 0)
		  {
			  RecvSave->cwTone_step = DefaultRecvSave->cwTone_step;
		  }

		  if(RecvSave->ctcss_display > 2)
		  {
			  RecvSave->ctcss_display = 0;
		  }

		  if(RecvSave->cdcss_display > 2)
		  {
			  RecvSave->cdcss_display = 0;
		  }
}
static void checkRecvReadBootData(void)
{
	int i = 0;
	for(i = 0;i < 3;i++)
	{
		checkRecvBootReadParam(&apprecvSaveValue[i],&recvStrDefaultPara);
	}
	for(i = 0;i < DEMOD_CHANNUM;i++)
	{
		checkRecvBootReadParam(&apprecvSaveValueA[i],&recvStrDefaultPara);
		checkRecvBootReadParam(&apprecvSaveValueB[i],&recvStrDefaultPara);
	}

	for(i = 0;i < 1000;i++)
	{
		if(recvChanPar_ptr[i] != NULL)
		{
		checkRecvBootReadParam(recvChanPar_ptr[i],&recvStrDefaultPara);
		checkRecvBootReadParam(recvChanPar_ptr[i],&recvStrDefaultPara);
		}
	}
}

static bool recvBootReadParam(char *chanName,apprecvSaveValue_t *RecvSave,char * Name_buf,char *Data_buf)
{
	if(recvRead_par(chanName,"DATA_NAME",Name_buf) == true)
	{
		snprintf(RecvSave->data_name,20,"%s",Data_buf);
//		printf_str("dataName =%s;",Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"DATA_ID",Name_buf) == true)
	{
		snprintf(RecvSave->data_ID,5,"%s",Data_buf);
//		printf_str("dataID =%s;\n",Data_buf);
		return true;
	}


	if(recvRead_par(chanName,"INPUT_PORT",Name_buf)==true)
	{
		  RecvSave->input_port = atoi(Data_buf);
		  return true;
	}

	 if(recvRead_par(chanName,"LEVUNIT_MODE",Name_buf) == true)
	{
		  RecvSave->levUnit_mode = atoi(Data_buf);
		  return true;
	}

	 if(recvRead_par(chanName,"MODULEVUNIT_MODE",Name_buf) == true)
	{
		  RecvSave->modulevUnit_mode = atoi(Data_buf);
		  return true;
	}

	 if(recvRead_par(chanName,"LEVOFFSET",Name_buf) == true)
	{
		 RecvSave->LevOffset = atof(Data_buf);
		 return true;
	}
	 if(recvRead_par(chanName,"LEVOFFSET_STEP",Name_buf) == true)
	{
		 RecvSave->LevOffset_step = atof(Data_buf);
		 return true;
	}
	 if(recvRead_par(chanName,"CENTER",Name_buf) == true)
	{
		 RecvSave->center = atof(Data_buf);
		 return true;
	}
	if(recvRead_par(chanName,"CENTER_STEP",Name_buf) == true)
	{
		 RecvSave->center_step = atof(Data_buf);
		 return true;
	}
	if(recvRead_par(chanName,"CENTER_CUSTOM",Name_buf) == true)
	{
		RecvSave->center_custom = atof(Data_buf);
		return true;
	}

    if(recvRead_par(chanName,"CENTER_STEP_MODE",Name_buf) == true)
	{

		RecvSave->center_step_mode = atoi(Data_buf);
		return true;
	}
    if(recvRead_par(chanName,"ANT_GAIN",Name_buf) == true)
	{
		RecvSave->antGain = atof(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"ANT_GAIN_STEP",Name_buf) == true)
	{
		RecvSave->antGain_step = atof(Data_buf);
		return true;
	}
//	if(recvRead_par(chanName,"STYLE",Name_buf) == true)
//	{
//		RecvSave->style = atoi(Data_buf);
//		return true;
//	}
	if(recvRead_par(chanName,"AMP_MANUAL_BYREF",Name_buf) == true)
	{
		if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		{
			if(atoi(Data_buf) == 0)
				RecvSave->Amp_manual_byRef =false;
			else
				RecvSave->Amp_manual_byRef =true;
		}
		return true;
	}
	if(recvRead_par(chanName,"AMP_BYREF",Name_buf) == true)
	{
		RecvSave->Amp_byRef = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"AMP_BYREF_MANUAL",Name_buf) == true)
	{
		RecvSave->Amp_byRef_manual = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"AMP_MANUAL_BYALC",Name_buf) == true)
	{
		if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		{
//			if(atoi(Data_buf) == 0)
//				RecvSave->Amp_manual_byAlc =false;
//			else
				RecvSave->Amp_manual_byAlc = true;
		}
		return true;
	}
	if(recvRead_par(chanName,"AMP_BYALC",Name_buf) == true)
	{
		RecvSave->Amp_byAlc = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"AMP_BYALC_MANUAL",Name_buf) == true)
	{
		RecvSave->Amp_byAlc_manual = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"AMP_CHG_STATUS_ALC",Name_buf) == true)
	{
		RecvSave->Amp_chg_status_alc = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"AMP_CHG_STATUS_REF",Name_buf) == true)
	{
		RecvSave->Amp_chg_status_ref = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"AMP_AUTO_VALUE_ALC",Name_buf) == true)
	{
		RecvSave->amp_auto_value_alc = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"AMP_MANUAL_VALUE_ALC",Name_buf) == true)
	{
		RecvSave->amp_manual_value_alc = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"AMP_MANUAL_FLAG_ALC",Name_buf) == true)
	{
		RecvSave->amp_manual_flag_alc = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"AMP_AUTO_VALUE_REF",Name_buf) == true)
	{
		RecvSave->amp_auto_value_ref = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"AMP_MANUAL_VALUE_REF",Name_buf) == true)
	{
		RecvSave->amp_manual_value_ref = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"AMP_MANUAL_FLAG_REF",Name_buf) == true)
	{
		RecvSave->amp_manual_flag_ref = atoi(Data_buf);
		return true;
	}


	if(recvRead_par(chanName,"ATT_BYREF",Name_buf) == true)
	{
		RecvSave->Att_byRef = atof(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"ATT_BYREF_MANUAL",Name_buf) == true)
	{
		RecvSave->Att_byRef_manual = atof(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"ATT_MANUAL_BYREF",Name_buf) == true)
	{
		if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		{
			if(atoi(Data_buf) == 0)
				RecvSave->Att_manual_byRef =false;
			else
				RecvSave->Att_manual_byRef =true;
		}
		return true;
	}

	if(recvRead_par(chanName,"ATT_BYALC",Name_buf) == true)
	{
		RecvSave->Att_byAlc = atof(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"ATT_BYALC_MANUAL",Name_buf) == true)
	{
		RecvSave->Att_byAlc_manual = atof(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"ATT_MANUAL_BYALC",Name_buf) == true)
	{
		if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		{
			if(atoi(Data_buf) == 0)
				RecvSave->Att_manual_byAlc =false;
			else
				RecvSave->Att_manual_byAlc =true;
		}
		return true;
	}

	if(recvRead_par(chanName,"REFLEV",Name_buf) == true)
	{
		RecvSave->RefLev = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"REFLEV_STEP",Name_buf) == true)
	{
		RecvSave->RefLev_step = atof(Data_buf);
		return true;

	}
	 if(recvRead_par(chanName,"REF_SCALE",Name_buf) == true)
	{
		RecvSave->Ref_scale = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"REF_SCALE_STEP",Name_buf) == true)
	{
		RecvSave->Ref_scale_step = atof(Data_buf);
		return true;
	}

	 if(recvRead_par(chanName,"RBW",Name_buf) == true)
	{
		RecvSave->rbw = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"RBW_STEP",Name_buf) == true)
	{
		RecvSave->rbw_step = atof(Data_buf);
		return true;
	}

	 if(recvRead_par(chanName,"SPAN",Name_buf) == true)
	{
		RecvSave->span = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"SPAN_STEP",Name_buf) == true)
	{
		RecvSave->span_step = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"RBW_MANUAL",Name_buf) == true)
	{
		if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		{
			if(atoi(Data_buf) == 0)
				RecvSave->RBW_manual =false;
			else
				RecvSave->RBW_manual =true;
		}
		return true;
	}
	 if(recvRead_par(chanName,"DEMOD_MODE",Name_buf) == true)
	{
		RecvSave->demod_mode = atoi(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"DEMOD_MODE_ANALOG",Name_buf) == true)
	{
		RecvSave->demod_mode_analog = atoi(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"DEMOD_MODE_TEMP",Name_buf) == true)
	{
		RecvSave->demod_mode_temp = atoi(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"DEMOD_MODE_ONOFF",Name_buf) == true)
	{
		RecvSave->demod_mode_onoff = atoi(Data_buf);
		return true;
	}

	 if(recvRead_par(chanName,"DET_MODE",Name_buf) == true)
	{
		RecvSave->det_mode = atoi(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"LEV_DET_MODE",Name_buf) == true)
	{
	    RecvSave->lev_det_mode = atoi(Data_buf);
	    return true;
	}

	 if(recvRead_par(chanName,"DEMODBW",Name_buf) == true)
	{
		RecvSave->demodbw = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"DEMODBW_STEP",Name_buf) == true)
	{
		RecvSave->demodbw_step = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"DEMODBW_OLD",Name_buf) == true)
	{
		RecvSave->demodbw_old = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"DEMODBW_CUSTOM",Name_buf) == true)
	{
		RecvSave->demodbw_custom = atof(Data_buf);
		return true;
	}

	 if(recvRead_par(chanName,"DEMOD_STATUS",Name_buf) == true)
	{
		RecvSave->demod_status = atof(Data_buf);
		return true;
	}

	 if(recvRead_par(chanName,"DEMODBW_MODE",Name_buf) == true)
	{
		RecvSave->demodbw_mode = atoi(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"DEMODBW_DIS_MODE",Name_buf) == true)
	{
		RecvSave->demodbw_dis_mode = atoi(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"AGC_MODE_FLAG",Name_buf) == true)
	{
		RecvSave->agc_mode_flag =atoi(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"VAD_MODE_FLAG",Name_buf) == true)
	{
		 RecvSave->vad_mode_flag =atoi(Data_buf);
		 return true;
	}

	 if(recvRead_par(chanName,"AFHPF_MODE_FLAG",Name_buf) == true)
	{
		 RecvSave->AFHPF_mode_flag =atoi(Data_buf);
		 return true;
	}
	 if(recvRead_par(chanName,"AFBW_MODE",Name_buf) == true)
	{
		RecvSave->AFbw_mode = atoi(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"AFBW",Name_buf) == true)
	{
		RecvSave->AFbw = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"AFBW_STEP",Name_buf) == true)
	{
		RecvSave->AFbw_step = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"AFBW_CUSTOM",Name_buf) == true)
	{
		RecvSave->AFbw_custom = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"LEVSQL",Name_buf) == true)
	{
		RecvSave->levsql = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"LEVSQL_STEP",Name_buf) == true)
	{
		RecvSave->levsql_step = atof(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"LEVSQL_FLAG",Name_buf) == true)
	{
		if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		{
			if(atoi(Data_buf) == 0)
				RecvSave->levsql_flag =false;
			else
				RecvSave->levsql_flag =true;
		}
		return true;
	}
	 if(recvRead_par(chanName,"SOUNDSQL",Name_buf) == true)
	{
		RecvSave->soundsql = atoi(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"SOUNDSQL_FLAG",Name_buf) == true)
	{
		if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		{
			if(atoi(Data_buf) == 0)
				RecvSave->soundsql_flag =false;
			else
				RecvSave->soundsql_flag =true;
		}
		return true;
	}
	 if(recvRead_par(chanName,"CTDTSQL_CT",Name_buf) == true)
	{
		RecvSave->ctdtsql_ct = atof(Data_buf);
		return true;
	}

	 if(recvRead_par(chanName,"CTDTSQL_CT_STEP",Name_buf) == true)
	{
		RecvSave->ctdtsql_ct_step = atof(Data_buf);
		return true;
	}

	 if(recvRead_par(chanName,"CTSQL_PHASE",Name_buf) == true)
	{
		RecvSave->ctsql_phase = atoi(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"CTDTSQL_DT",Name_buf) == true)
	{
		RecvSave->ctdtsql_dt = atoi(Data_buf);
		return true;
	}
	 if(recvRead_par(chanName,"CTDTSQL_DT_STEP",Name_buf) == true)
	{
		RecvSave->ctdtsql_dt_step = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"DTSQLINV_FLAG",Name_buf) == true)
	{
		if(atoi(Data_buf) >= 0 || atoi(Data_buf) <= 2 )
		{
			RecvSave->dtsqlinv_flag =atoi(Data_buf);
		}
		return true;
	}
	if(recvRead_par(chanName,"CTDTSQL_MODE",Name_buf) == true)
	{
		RecvSave->ctdtsql_mode = atoi(Data_buf);
	}

	if(recvRead_par(chanName,"TONE",Name_buf) == true)
	{
		RecvSave->tone = atof(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"TONE_STEP",Name_buf) == true)
	{
		RecvSave->tone_step = atof(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"TONE_FLAG",Name_buf) == true)
	{
		if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		{
			if(atoi(Data_buf) == 0)
				RecvSave->tone_flag =false;
			else
				RecvSave->tone_flag =true;
		}
		return true;
	}
	if(recvRead_par(chanName,"DPX_DEFAULT_COLOR",Name_buf) == true)
	{
		RecvSave->dpx_default_color = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"DEFAULT_COLOR",Name_buf) == true)
	{
		RecvSave->default_color = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"WF_DIV",Name_buf) == true)
	{
		RecvSave->wf_div = atof(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"IFGAIN_BYREF",Name_buf) == true)
	{
		RecvSave->IFGain_byRef = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"IFGAIN_BYREF_MANUAL",Name_buf) == true)
	{
		RecvSave->IFGain_byRef_manual = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"IFGAIN_MANUAL_BYREF",Name_buf) == true)
	{
		if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		{
			if(atoi(Data_buf) == 0)
				RecvSave->IFGain_manual_byRef =false;
			else
				RecvSave->IFGain_manual_byRef =true;
		}
		return true;
	}
	if(recvRead_par(chanName,"IFGAIN_BYALC",Name_buf) == true)
	{
		RecvSave->IFGain_byAlc = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"IFGAIN_BYALC_MANUAL",Name_buf) == true)
	{
		RecvSave->IFGain_byAlc_manual = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"IFGAIN_MANUAL_BYALC",Name_buf) == true)
	{
		if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		{
			if(atoi(Data_buf) == 0)
				RecvSave->IFGain_manual_byAlc =false;
			else
				RecvSave->IFGain_manual_byAlc =true;
		}
		return true;
	}
	if(recvRead_par(chanName,"HYTERESIS_GAIN",Name_buf) == true)
	{
		RecvSave->Hyteresis_Gain = atoi(Data_buf);
		return true;
	}
//	if(recvRead_par(chanName,"USE_REF_OR_ALC",Name_buf) == true)
//	{
//		RecvSave->use_ref_or_alc = atoi(Data_buf);
//		return true;
//	}
	if(recvRead_par(chanName,"GAIN_LIMIT_ONOFF",Name_buf) == true)
	{
		RecvSave->gain_limit_onoff = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"GAIN_LIMIT_ATT",Name_buf) == true)
	{
		RecvSave->gain_limit_att = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"GAIN_LIMIT_AMP",Name_buf) == true)
	{
		RecvSave->gain_limit_amp = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"GAIN_LIMIT_IFGAIN",Name_buf) == true)
	{
		RecvSave->gain_limit_ifgain = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"MRK_STEP_BY_NORMAL",Name_buf) == true)
	{
		RecvSave->mrk_step_by_normal = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"MRK_STEP",Name_buf) == true)
	{
		RecvSave->mrk_step = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"MRK_STEP_FREQ",Name_buf) == true)
	{
		RecvSave->mrk_step_freq = atof(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"M1_FLAG",Name_buf) == true)
	{
		RecvSave->mrk_OnOff_flag[0] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"M2_FLAG",Name_buf) == true)
	{
		RecvSave->mrk_OnOff_flag[1] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"M3_FLAG",Name_buf) == true)
	{
		RecvSave->mrk_OnOff_flag[2] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"M4_FLAG",Name_buf) == true)
	{
		RecvSave->mrk_OnOff_flag[3] = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"M1_AUTO_FLAG",Name_buf) == true)
	{
		RecvSave->mrkAutoOnOff_SAVE[0] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"M2_AUTO_FLAG",Name_buf) == true)
	{
		RecvSave->mrkAutoOnOff_SAVE[1] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"M3_AUTO_FLAG",Name_buf) == true)
	{
		RecvSave->mrkAutoOnOff_SAVE[2] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"M4_AUTO_FLAG",Name_buf) == true)
	{
		RecvSave->mrkAutoOnOff_SAVE[3] = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"M1_POS_X",Name_buf) == true)
	{
		RecvSave->mrk_x[0] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"M2_POS_X",Name_buf) == true)
	{
		RecvSave->mrk_x[1] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"M3_POS_X",Name_buf) == true)
	{
		RecvSave->mrk_x[2] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"M4_POS_X",Name_buf) == true)
	{
		RecvSave->mrk_x[3] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"M1_TRACE_TYPE",Name_buf) == true)
	{
		RecvSave->mrk_trace_type[0] = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"M2_TRACE_TYPE",Name_buf) == true)
	{
		RecvSave->mrk_trace_type[1] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"M3_TRACE_TYPE",Name_buf) == true)
	{
		RecvSave->mrk_trace_type[2] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"M4_TRACE_TYPE",Name_buf) == true)
	{
		RecvSave->mrk_trace_type[3] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"MRK_DELTA_REF",Name_buf) == true)
	{
		RecvSave->mrk_delta_ref = atoi(Data_buf);
		return true;
	}//mrk_delta_ref

	if(recvRead_par(chanName,"MRK_DEMOD_ROUND_ONOFF",Name_buf) == true)
	{
		RecvSave->mrk_demod_round_onoff = atoi(Data_buf);
		return true;
	}//uint8_t mrk_demod_round_onoff; //0-1 0->off

	if(recvRead_par(chanName,"MRK_DEMOD_ROUND_START",Name_buf) == true)
	{
		RecvSave->mrk_demod_round_start = atof(Data_buf);
		return true;
	}//double mrk_demod_round_start; //MHz


	if(recvRead_par(chanName,"MRK_DEMOD_ROUND_SPACE",Name_buf) == true)
	{
		RecvSave->mrk_demod_round_space = atof(Data_buf);
		return true;
	}//	float mrk_demod_round_space;//kHz

	if(recvRead_par(chanName,"TRACE1_ONOFF",Name_buf) == true)
	{
		RecvSave->trace_onoff[0] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"TRACE2_ONOFF",Name_buf) == true)
	{
		RecvSave->trace_onoff[1] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"TRACE3_ONOFF",Name_buf) == true)
	{
		RecvSave->trace_onoff[2] = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"TRACE_TYPE",Name_buf) == true)
	{
		RecvSave->trace_type = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"CWTONE",Name_buf) == true)
	{
		RecvSave->cwTone = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"CWTONE_STEP",Name_buf) == true)
	{
		RecvSave->cwTone_step = atoi(Data_buf);
		return true;
	}

	if(recvRead_par(chanName,"DEMOD_FREQ",Name_buf) == true)
	{
		RecvSave->demod_freq = atoi(Data_buf);

//		printf_str("now demod_freq = %ld\n",apprecvSaveValue[apprecv_base_chan].demod_freq);
//		apprecvSaveValue[apprecv_base_chan].demod_freq = (int64_t)(appRecv_demod_freq * 1e6 + 0.5);
		return true;
	}

	if(recvRead_par(chanName,"CTCSS_DISPLAY",Name_buf) == true)
	{
		RecvSave->ctcss_display = atoi(Data_buf);
		RecvSave->cdcss_display = atoi(Data_buf);
		return true;
	}
	if(recvRead_par(chanName,"CDCSS_DISPLAY",Name_buf) == true)
	{
		RecvSave->cdcss_display = atoi(Data_buf);

		return true;
	}
if(strcmp(chanName,"VFOA") == 0)
{
#ifdef READINIDEBUG
	printf_str("enter VFOA COMMON %s = %s \n",chanName,Name_buf);
#endif
	if(recvRead_par(chanName,"STYLE",Name_buf) == true)
	{
		  if(atoi(Data_buf) <= 10)
		  {
			  appRecv_WinStyle = atoi(Data_buf);
			  return true;
		  }
#ifdef READINIDEBUG
	   else
	   {
		   printf_str("debug read error %s = %s\n",Name_buf,Data_buf);
	   }
#endif
	}

	if(recvRead_par(chanName,"DPX_ONOFF",Name_buf) == true)
	{
		  if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		  {
			  RecvSave->dpx_onoff = atoi(Data_buf);
			  return true;
		  }
#ifdef READINIDEBUG
	   else
	   {
		   printf_str("debug read error %s = %s\n",Name_buf,Data_buf);
	   }
#endif
	}
	if(recvRead_par(chanName,"DPXCL_ONOFF",Name_buf) == true)
	{
		  if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		  {
			  RecvSave->dpx_colorline_onoff = atoi(Data_buf);
			  return true;
		  }
#ifdef READINIDEBUG
	   else
	   {
		   printf_str("debug read error %s = %s\n",Name_buf,Data_buf);
	   }
#endif
	}
	if(recvRead_par(chanName,"DPXPL_ONOFF",Name_buf) == true)
	{
		  if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		  {
			  RecvSave->dpx_peakline_onoff = atoi(Data_buf);
			  return true;
		  }
#ifdef READINIDEBUG
	   else
	   {
		   printf_str("debug read error %s = %s\n",Name_buf,Data_buf);
	   }
#endif
	}
	if(recvRead_par(chanName,"DPXC_IDX",Name_buf) == true)
	{
		  if(atoi(Data_buf) >= 0 || atoi(Data_buf) <= 1100)
		  {
			  RecvSave->dpx_color_index = atoi(Data_buf);
			  return true;
		  }
#ifdef READINIDEBUG
	   else
	   {
		   printf_str("debug read error %s = %s\n",Name_buf,Data_buf);
	   }
#endif
	}
	if(recvRead_par(chanName,"DPXC_WID",Name_buf) == true)
	{
		  if(atoi(Data_buf) >= 0 || atoi(Data_buf) <= 150)
		  {
			  RecvSave->dpx_color_width = atoi(Data_buf);
			  return true;
		  }
#ifdef READINIDEBUG
	   else
	   {
		   printf_str("debug read error %s = %s\n",Name_buf,Data_buf);
	   }
#endif
	}
	if(recvRead_par(chanName,"DPX_DIFF",Name_buf) == true)
	{
		  if(atoi(Data_buf) >= 0 || atoi(Data_buf) <= 10)
		  {
			  RecvSave->dpx_diff = atoi(Data_buf);
			  return true;
		  }
#ifdef READINIDEBUG
	   else
	   {
		   printf_str("debug read error %s = %s\n",Name_buf,Data_buf);
	   }
#endif
	}
	if(recvRead_par(chanName,"VOL_NUM",Name_buf) == true)
	{
		  if(atoi(Data_buf) >= 0 || atoi(Data_buf) <= 100)
		  {
			  RecvSave->Vol_num = atoi(Data_buf);
			  return true;
		  }
#ifdef READINIDEBUG
	   else
	   {
		   printf_str("debug read error %s = %s\n",Name_buf,Data_buf);
	   }
#endif
	}

	if(recvRead_par(chanName,"MUTE_FLAG",Name_buf) == true)
	{
		  if(atoi(Data_buf) == 0 || atoi(Data_buf) == 1)
		  {
			  RecvSave->mute_flag = atoi(Data_buf);
			  return true;
		  }
#ifdef READINIDEBUG
	   else
	   {
		   printf_str("debug read error %s = %s\n",Name_buf,Data_buf);
	   }
#endif
	}
}
	return true;
}
static int recvMatchStruct(void)
{
	int getstatus = 0;
	getstatus = cfgGetHeadStr(recv_ini,Head_str,DataHead_str,Data_str);
	if(getstatus != 0)return getstatus;
    int chan = 0;
	if(strcmp(DataHead_str,"apprecv_base_chan")==0)
	{
//		printf_str("head =%s;\nheaddata=%s;\ndata_str=%s\n",Head_str,DataHead_str,Data_str);
		chan = atoi(Data_str);
		if(chan == 0 || chan == 1 || chan == 2 || chan == 3)
		{
			apprecv_base_chan = chan;
		}
		return 0;
	}

	if(strcmp(DataHead_str,"now_chan")==0)
	{
//		printf_str("head =%s;\nheaddata=%s;\ndata_str=%s\n",Head_str,DataHead_str,Data_str);
		chan = atoi(Data_str);
		recvCHNum = chan;
		return 0;
	}

	if(strcmp(DataHead_str,"now_peakListID")==0)
	{
//		printf_str("head =%s;\nheaddata=%s;\ndata_str=%s\n",Head_str,DataHead_str,Data_str);
		chan = atoi(Data_str);
		recvPeakListNum = chan;
		return 0;
	}


	if(strcmp(Head_str,"VFOA") == 0)
	{
//		printf_str("openfileA\n");
		recvBootReadParam(Head_str,&apprecvSaveValue[0],DataHead_str,Data_str);
	}
	else if(strcmp(Head_str,"VFOB") == 0)
	{
//		printf_str("openfileB\n");
		recvBootReadParam(Head_str,&apprecvSaveValue[1],DataHead_str,Data_str);
	}
	else if(strcmp(Head_str,"VFOC") == 0)
	{
		recvBootReadParam(Head_str,&apprecvSaveValue[2],DataHead_str,Data_str);
	}
	else if(strcmp(Head_str,"VFOD") == 0)
	{
		recvBootReadParam(Head_str,&apprecvSaveValue[3],DataHead_str,Data_str);
	}
	else
	{
		char Head_ch[10];uint16_t id = 0;
		if((sscanf(Head_str,"%[^0-9]",Head_ch) == 1))
		{
			if(strcmp(Head_ch,"CH") == 0)
			{
				id = cfgGetCHNumID(Head_str,30);
				if(id >=0 && id <=999)
				{
//					printf_str("%d\n",id);
					if(recvChanPar_ptr[id] != NULL)
					{
						recvBootReadParam(Head_str,recvChanPar_ptr[id],DataHead_str,Data_str);
					}
					else
					{
						recvChanPar_ptr[id] = (apprecvSaveValue_t *)malloc(sizeof(apprecvSaveValue_t));
						*recvChanPar_ptr[id] = recvStrDefaultPara;
						recvBootReadParam(Head_str,recvChanPar_ptr[id],DataHead_str,Data_str);
					}
				}
				else {
//					printf_str("3head =%s;headdata=%s;data_str=%s\n",Head_str,DataHead_str,Data_str);
					return 3;
				}
			}
			else if(strcmp(Head_ch,"VFOA") == 0)
			{
				id = cfgGetCHNumID(Head_str,30);
				if(id >=0 && id <=DEMOD_CHANNUM)
				{
					recvBootReadParam(Head_str,&apprecvSaveValueA[id],DataHead_str,Data_str);
				}
				else {
//					printf_str("3head =%s;headdata=%s;data_str=%s\n",Head_str,DataHead_str,Data_str);
					return 3;
				}
			}
			else if(strcmp(Head_ch,"VFOB") == 0)
			{
				id = cfgGetCHNumID(Head_str,30);
				if(id >=0 && id <=DEMOD_CHANNUM)
				{
					recvBootReadParam(Head_str,&apprecvSaveValueB[id],DataHead_str,Data_str);
				}
				else {
//					printf_str("3head =%s;headdata=%s;data_str=%s\n",Head_str,DataHead_str,Data_str);
					return 3;
				}
			}
			else if(strcmp(Head_ch,"VFOD") == 0)
			{
				id = cfgGetCHNumID(Head_str,30);
				if(id >=0 && id <=DEMOD_CHANNUM)
				{
					recvBootReadParam(Head_str,&apprecvSaveValueD[id],DataHead_str,Data_str);
				}
				else {
//					printf_str("3head =%s;headdata=%s;data_str=%s\n",Head_str,DataHead_str,Data_str);
					return 3;
				}
			}
			else {
//				printf_str("2head =%s;headdata=%s;data_str=%s\n",Head_str,DataHead_str,Data_str);
				return 2;
			}
		}
		else {
//			printf_str("1head =%s;headdata=%s;data_str=%s\n",Head_str,DataHead_str,Data_str);
			return 1;
		}
	}
	return 0;
}

void recvReadFile(void)
{
	memset(recvChanPar_ptr,0,sizeof(recvChanPar_ptr));
	if(recv_fopen_fi(0) != 0)
	{
		return;
	}

	int getstatus = -1;

	do{
		if(fgets(recv_ini,sizeof(recv_ini) - 1,fpRead_recv_fi) == NULL)
		{
			break;
		}
		getstatus = recvMatchStruct();
		if(getstatus != 0)
		{
#ifdef READINIDEBUG
		if(getstatus != -3)
		{
			 printf_str("status = %d;head =%s;headdata=%s;data_str=%s\n",getstatus,Head_str,DataHead_str,Data_str);
		}
		else
		{
			if(strcmp(recv_ini,"\n") != 0)
			printf_str("read data is NULL or >>:%s\n",recv_ini);
		}
#endif
		}
	}while(feof(fpRead_recv_fi) == 0);
	recv_fclose_fi();

	checkRecvReadBootData();

	appRecv_demod_freq = (double)apprecvSaveValue[apprecv_base_chan].demod_freq / 1e6;
//	printf_str("appRecv_demod_freq = %f\napprecvSaveValue[apprecv_base_chan].demod_freq  = %d\n",appRecv_demod_freq,apprecvSaveValue[apprecv_base_chan].demod_freq );
}

extern void recvInitABChanParam(apprecvSaveValue_t *A,apprecvSaveValue_t *B,apprecvSaveValue_t *D);
void resetRecvNochan(void)
{
	apprecv_base_chan = 0;
	apprecvSaveValue[0]= recvStrDefaultPara;
	apprecvSaveValue[1]= recvStrDefaultPara;
	apprecvSaveValue[3]= recvStrDefaultPara;

	int i = 0;
	for(i = 0;i< DEMOD_CHANNUM;i++)
	{
		apprecvSaveValueA[i] = recvStrDefaultPara;
		apprecvSaveValueB[i] = recvStrDefaultPara;
		apprecvSaveValueD[i] = recvStrDefaultPara;
	}
	recvInitABChanParam(apprecvSaveValueA,apprecvSaveValueB,apprecvSaveValueD);
	for(i = 0;i < CHAN_NUM; i++)
	{
		if(recvChanPar_ptr[i] != NULL)
		{
			apprecvSaveValue[2] = *recvChanPar_ptr[i];
			break;
		}
	}
	if(i == CHAN_NUM)
	{
		apprecvSaveValue[2]= recvStrDefaultPara;
//		printf_str("initapprecvSaveValue[2]\n ");
	}
}
static int recvMatchStruct_peaklist(void)
{
	int getstatus = 0;
	getstatus = cfgGetHeadStr(recv_ini,Head_str,DataHead_str,Data_str);
//	printf_str("head =%s;\nheaddata=%s;\ndata_str=%s\n",Head_str,DataHead_str,Data_str);
	if(getstatus != 0)return getstatus;
	if(strcmp(Head_str,"peak") == 0)
	{
		char Head_ch[20];uint16_t id = 0;
		if((sscanf(DataHead_str,"%[^0-9]",Head_ch) == 1))
		{
			if(strcmp(Head_ch,"peak_list_center_") == 0)
			{
				id = cfgGetCHNumID(DataHead_str,30);
				if(id < PEAKLIST_NUM)
				{
					if((apprecv_peaklist[id].port == PORT1)&& atof(Data_str) <= KC908FreqRange.RX_PORT1_MAXFREQ)
						apprecv_peaklist[id].center = atof(Data_str);
					else if((apprecv_peaklist[id].port == PORT2)&& atof(Data_str) <= KC908FreqRange.RX_PORT2_MAXFREQ)
						apprecv_peaklist[id].center = atof(Data_str);
					return 0;
				}
			}

			if(strcmp(Head_ch,"peak_list_port_") == 0)
			{
				id = cfgGetCHNumID(DataHead_str,30);
				if(id < PEAKLIST_NUM)
				{
					if(atoi(Data_str) == PORT1 || atoi(Data_str) == PORT2)
					apprecv_peaklist[id].port = atoi(Data_str);
					return 0;
				}
			}

			if(strcmp(Head_ch,"peak_list_lev_") == 0)
			{
				id = cfgGetCHNumID(DataHead_str,30);
				if(id < PEAKLIST_NUM)
				{
					apprecv_peaklist[id].lev = atof(Data_str);
					return 0;
				}
			}
		}
	}
	return 0;
}

void recvReadFilePeakList(void)
{
	if(recv_fopen_fi(1) != 0)
	{
		return;
	}
	int getstatus = -1;

	do{
		if(fgets(recv_ini,sizeof(recv_ini) - 1,fpRead_recv_fi) == NULL)
		{
			break;
		}
		getstatus = recvMatchStruct_peaklist();
		if(getstatus != 0)
		{
#ifdef READINIDEBUG
		if(getstatus != -3)
		{
			 printf_str("status = %d;head =%s;headdata=%s;data_str=%s\n",getstatus,Head_str,DataHead_str,Data_str);
		}
		else
		{
			if(strcmp(recv_ini,"\n") != 0)
			printf_str("read data is NULL or >>:%s\n",recv_ini);
		}
#endif
		}
	}while(feof(fpRead_recv_fi) == 0);
	recv_fclose_fi();
}

static int recvMatchStruct_winParam(void)
{
	int getstatus = 0;
	getstatus = cfgGetHeadStr(recv_ini,Head_str,DataHead_str,Data_str);
//	printf_str("head =%s;\nheaddata=%s;\ndata_str=%s\n",Head_str,DataHead_str,Data_str);
	if(getstatus != 0)return getstatus;
	if(strcmp(DataHead_str,"win_status") == 0)
	{
		if(atoi(Data_str) > 0 && atoi(Data_str) < 100)
		apprecv_leaveStr.win_status = atoi(Data_str);
	}

	if(strcmp(DataHead_str,"cursor_marker") == 0)
	{
		if(atoi(Data_str) > 0 && atoi(Data_str) < 100)
			apprecv_leaveStr.cursor_marker = atoi(Data_str);
	}

	if(strcmp(DataHead_str,"is_demod_af") == 0)
	{
		if(atoi(Data_str) > 0 && atoi(Data_str) < 100)
			apprecv_leaveStr.is_demod_af = atoi(Data_str);
	}

	if(strcmp(DataHead_str,"vfo_status") == 0)
	{
		if(atoi(Data_str) > 0 && atoi(Data_str) < 100)
			apprecv_leaveStr.vfo_status = atoi(Data_str);
	}

	return 0;
}
void recvReadFileWinParam(void)
{
	if(recv_fopen_fi(2) != 0)
	{
		return;
	}
	int getstatus = -1;

	do{
		if(fgets(recv_ini,sizeof(recv_ini) - 1,fpRead_recv_fi) == NULL)
		{
			break;
		}
		getstatus = recvMatchStruct_winParam();
		if(getstatus != 0)
		{
#ifdef READINIDEBUG
		if(getstatus != -3)
		{
			 printf_str("status = %d;head =%s;headdata=%s;data_str=%s\n",getstatus,Head_str,DataHead_str,Data_str);
		}
		else
		{
			if(strcmp(recv_ini,"\n") != 0)
			printf_str("read data is NULL or >>:%s\n",recv_ini);
		}
#endif
		}
	}while(feof(fpRead_recv_fi) == 0);
	recv_fclose_fi();
#ifdef use_pc_linux
	remove("./gui/app_recv_winParam.ini");//删除原文件
#else
	char recv_ini_path_temp[SAVE_FILE_PATH_LEN];
	snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv_winParam.ini",cfg_ini_path);
	remove(recv_ini_path_temp);
#endif
}


static int recvMatchStruct_apeak_mask_list(void)
{
	int getstatus = 0;
	getstatus = cfgGetHeadStr(recv_ini,Head_str,DataHead_str,Data_str);
//	printf_str("head =%s;\nheaddata=%s;\ndata_str=%s\n",Head_str,DataHead_str,Data_str);
	if(getstatus != 0)return getstatus;
	if(strcmp(Head_str,"MASK") == 0)
	{
		char Head_ch[20];uint16_t id = 0;
		if((sscanf(DataHead_str,"%[^0-9]",Head_ch) == 1))
		{
			if(strcmp(Head_ch,"MASK_VFO_A_") == 0)
			{
				id = cfgGetCHNumID(DataHead_str,30);
				if(id < RECVDISLEN)
				{
					recv_apeak_mask_list_init_write(VFO_A,id,atoi(Data_str));
					return 0;
				}
			}

			if(strcmp(Head_ch,"MASK_VFO_B_") == 0)
			{
				id = cfgGetCHNumID(DataHead_str,30);
				if(id < RECVDISLEN)
				{
					recv_apeak_mask_list_init_write(VFO_B,id,atoi(Data_str));
					return 0;
				}
			}

			if(strcmp(Head_ch,"MASK_CH_C_") == 0)
			{
				id = cfgGetCHNumID(DataHead_str,30);
				if(id < RECVDISLEN)
				{
					recv_apeak_mask_list_init_write(CH_C,id,atoi(Data_str));
					return 0;
				}
			}

			if(strcmp(Head_ch,"MASK_PEAK_P_") == 0)
			{
				id = cfgGetCHNumID(DataHead_str,30);
				if(id < RECVDISLEN)
				{
					recv_apeak_mask_list_init_write(PEAK_P,id,atoi(Data_str));
					return 0;
				}
			}
		}
	}
	return 0;
}
void recvReadFileApeak_mask_list(void)
{
	if(recv_fopen_fi(3) != 0)
	{
		return;
	}
	int getstatus = -1;

	do{
		if(fgets(recv_ini,sizeof(recv_ini) - 1,fpRead_recv_fi) == NULL)
		{
			break;
		}
		getstatus = recvMatchStruct_apeak_mask_list();
		if(getstatus != 0)
		{
#ifdef READINIDEBUG
		if(getstatus != -3)
		{
			 printf_str("status = %d;head =%s;headdata=%s;data_str=%s\n",getstatus,Head_str,DataHead_str,Data_str);
		}
		else
		{
			if(strcmp(recv_ini,"\n") != 0)
			printf_str("read data is NULL or >>:%s\n",recv_ini);
		}
#endif
		}
	}while(feof(fpRead_recv_fi) == 0);
	recv_fclose_fi();
}

//recvShutdownWriteParam
int recv_set_save_config(void (*write_fun)( FILE *fp_Write_tp),uint8_t style)
{
	   FILE *fp_Write_tp;
#ifdef use_pc_linux
		fp_Write_tp = fopen("./gui/temp.txt","w");
#else
		char recv_ini_path_temp[SAVE_FILE_PATH_LEN];
		char recv_ini_path_temp_t[SAVE_FILE_PATH_LEN];
		snprintf(recv_ini_path_temp_t,SAVE_FILE_PATH_LEN,"%stemp.txt",cfg_ini_path);
		fp_Write_tp = fopen(recv_ini_path_temp_t,"w");
#endif
		if( fp_Write_tp == NULL)
		{
			printf_str("temp.txt is write error!");
			return -1;
		}
		write_fun(fp_Write_tp);
		fclose(fp_Write_tp);

#ifdef use_pc_linux
		if(style == 0)
		{
			remove("./gui/app_recv.ini");//删除原文件
			rename("./gui/temp.txt","./gui/app_recv.ini");//将临时文件名改为原文件名
		}
		else if(style == 1)
		{
			remove("./gui/app_recv_peak_list.ini");//删除原文件
			rename("./gui/temp.txt","./gui/app_recv_peak_list.ini");//将临时文件名改为原文件名
		}
		else if(style == 2)
		{
			remove("./gui/app_recv_winParam.ini");//删除原文件
			rename("./gui/temp.txt","./gui/app_recv_winParam.ini");//将临时文件名改为原文件名
		}
		else if(style == 3)
		{
			remove("./gui/app_recv_apeak_mask_list.ini");//删除原文件
			rename("./gui/temp.txt","./gui/app_recv_apeak_mask_list.ini");//将临时文件名改为原文件名
		}

#else
	if(style == 0)
		snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv.ini",cfg_ini_path);
	else if(style == 1)
		snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv_peak_list.ini",cfg_ini_path);
	else if(style == 2)
		snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv_winParam.ini",cfg_ini_path);
	else if(style == 3)
		snprintf(recv_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_recv_apeak_mask_list.ini",cfg_ini_path);

	snprintf(recv_ini_path_temp_t,SAVE_FILE_PATH_LEN,"%stemp.txt",cfg_ini_path);
	remove(recv_ini_path_temp);
	rename(recv_ini_path_temp_t,recv_ini_path_temp);
#endif
	return 0;
}

