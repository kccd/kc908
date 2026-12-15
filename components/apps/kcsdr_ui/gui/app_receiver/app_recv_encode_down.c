#include "app_recv_encode_down.h"
#include "../common/encodeDownVol.h"


extern uint8_t AFVol;
float recv_lev_sql_min = -160.0;


/*encode_status
 *  下面波轮的功能菜单选择
 *  0-》代表控制音量
 *  1-》代表控制电平静噪
 *  2-> 代表电平音
 */
static uint8_t encode_status = VOL_ENCODE;
extern UI_STATUS CUR_UI_STATUS;
//extern bool spec_peakrecord_hidden;

extern void recv_LevSql_refresh(void);

static char recvEncodeDown_buf[100];
void clear_encode_status(void)
{
	if(CUR_UI_STATUS == RECEIVER)
	{
		encode_status = VOL_ENCODE;
	}
	else if(CUR_UI_STATUS == SPECTRUM)//频谱状态转移
	{
		encode_status = THD_ENCODE;
	}

}

static char * recv_EncodeDownRefresh_displayBuf(void)
{
	if(CUR_UI_STATUS == RECEIVER)
	{
		switch(encode_status)
		{
			case VOL_ENCODE:{
				snprintf(recvEncodeDown_buf,100,"%s:%d%%",cp_recv_VOL[str_config.en_lan][APP_CONFIG_NAME],AFVol);break;
			}
			case LEVSQL_ENCODE:{
			switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
				{
					case 0:
					{
						snprintf(recvEncodeDown_buf,100,"%s:%.1fdBm",cp_recv_levSQL_demod[str_config.en_lan][APP_CONFIG_NAME],
								apprecvSaveValue[apprecv_base_chan].levsql);

					}break;
					case 1:
					{
						snprintf(recvEncodeDown_buf,100,"%s:%.1fdBμV",cp_recv_levSQL_demod[str_config.en_lan][APP_CONFIG_NAME],
								apprecvSaveValue[apprecv_base_chan].levsql);
					}break;
					case 2:
					{
						snprintf(recvEncodeDown_buf,100,"%s:%.1fdBμA",cp_recv_levSQL_demod[str_config.en_lan][APP_CONFIG_NAME],
								apprecvSaveValue[apprecv_base_chan].levsql);
					}break;
					case 3:
					{
						snprintf(recvEncodeDown_buf,100,"%s:%.1fdBμV/m",cp_recv_levSQL_demod[str_config.en_lan][APP_CONFIG_NAME],
								apprecvSaveValue[apprecv_base_chan].levsql);
					}break;
					case 4:
					{
						snprintf(recvEncodeDown_buf,100,"%s:%.1fdBW/m²",cp_recv_levSQL_demod[str_config.en_lan][APP_CONFIG_NAME],
								apprecvSaveValue[apprecv_base_chan].levsql);
					}break;
				}
			break;
		}
		case TONE_ENCODE:
		{
			switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
				{
					case 0:
					{
						snprintf(recvEncodeDown_buf,100,"%s:%.1fdBm",cp_recv_Tone[str_config.en_lan][APP_CONFIG_NAME],
								apprecvSaveValue[apprecv_base_chan].tone);

					}break;
					case 1:
					{
						snprintf(recvEncodeDown_buf,100,"%s:%.1fdBμV",cp_recv_Tone[str_config.en_lan][APP_CONFIG_NAME],
								apprecvSaveValue[apprecv_base_chan].tone);
					}break;
					case 2:
					{
						snprintf(recvEncodeDown_buf,100,"%s:%.1fdBμA",cp_recv_Tone[str_config.en_lan][APP_CONFIG_NAME],
								apprecvSaveValue[apprecv_base_chan].tone);
					}break;
					case 3:
					{
						snprintf(recvEncodeDown_buf,100,"%s:%.1fdBμV/m",cp_recv_Tone[str_config.en_lan][APP_CONFIG_NAME],
								apprecvSaveValue[apprecv_base_chan].tone);
					}break;
					case 4:
					{
						snprintf(recvEncodeDown_buf,100,"%s:%.1fdBW/m²",cp_recv_Tone[str_config.en_lan][APP_CONFIG_NAME],
								apprecvSaveValue[apprecv_base_chan].tone);
					}break;
				}
			break;
			}
			default:{
				snprintf(recvEncodeDown_buf,100,"%s:%d%%",cp_recv_VOL[str_config.en_lan][APP_CONFIG_NAME],AFVol);
				break;
			}
		}
	}
	else if(CUR_UI_STATUS == SPECTRUM)
		{
			switch(encode_status)
			{
				case THD_ENCODE:
				{
					extern float spec_peak_threshold;
					extern const char *cp_threshold[LANGUAGE_COUNT][THEME_COUNT];
					snprintf(recvEncodeDown_buf,100,"%s:%.0fdBm",cp_threshold[str_config.en_lan][APP_CONFIG_NAME],spec_peak_threshold);
					break;
				}
				default:{
					snprintf(recvEncodeDown_buf,100,"%s:%d%%",cp_recv_VOL[str_config.en_lan][APP_CONFIG_NAME],AFVol);
					break;
				}
			}
		}
	else
	{
		snprintf(recvEncodeDown_buf,100,"%s:%d%%",cp_recv_VOL[str_config.en_lan][APP_CONFIG_NAME],AFVol);
	}
	return recvEncodeDown_buf;
}


static void change_state_refresh(void)
{
	if(CUR_UI_STATUS == RECEIVER)
	{
//		switch(encode_status)
//		{
//			case LEVSQL_ENCODE:
//			{
//				if(apprecvSaveValue[apprecv_base_chan].levsql_flag == false)
//				{
//					if(apprecvSaveValue[apprecv_base_chan].tone_flag == false)
//					{
//						encode_status = VOL_ENCODE;
//					}
//					else
//					{
//						encode_status = TONE_ENCODE;
//					}
//				}
//				break;
//			}
//			case TONE_ENCODE:
//			{
//				if(apprecvSaveValue[apprecv_base_chan].tone_flag == false)
//				{
//					encode_status = VOL_ENCODE;
//				}
//				break;
//			}
//			default:encode_status = VOL_ENCODE;	break;
//		}
	}
	else if(CUR_UI_STATUS == SPECTRUM)//频谱状态转移
	{
//		switch(encode_status)
//		{
//			case VOL_ENCODE:	break;
//			case THD_ENCODE:	if(spec_peakrecord_hidden == true)	encode_status = VOL_ENCODE;break;
//			default:encode_status = VOL_ENCODE;	break;
//		}
	}
	else
	{
		encode_status = VOL_ENCODE;
	}
}

extern void itf_beep_sound(int type);

int recv_encode_down_down(void * param)
{
//	printf_str("down\n");
	if(encode_status == VOL_ENCODE)
	{
		if(CUR_UI_STATUS == RECEIVER)
		{
//			if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
//			{
				encode_status = LEVSQL_ENCODE;
				itf_beep_sound(2);
//			}
//			else if(apprecvSaveValue[apprecv_base_chan].tone_flag == true)
//			{
//				encode_status = TONE_ENCODE;
//				itf_beep_sound(3);
//			}
		}
		else if(CUR_UI_STATUS == SPECTRUM)
		{
//			if(spec_peakrecord_hidden == false)
//			{
				encode_status = THD_ENCODE;
				itf_beep_sound(2);
//			}
		}
	}
	else if(encode_status == LEVSQL_ENCODE)
	{
		if(CUR_UI_STATUS == RECEIVER)
		{
//			if(apprecvSaveValue[apprecv_base_chan].tone_flag == true)
//			{
				encode_status = TONE_ENCODE;
				itf_beep_sound(3);
//			}
//			else
//			{
//				encode_status = VOL_ENCODE;
//			}
		}
		else
		{
			encode_status = VOL_ENCODE;
		}
	}
	else if(encode_status == TONE_ENCODE)
	{
		encode_status = VOL_ENCODE;
	}
	else if(encode_status == THD_ENCODE)
	{
		encode_status = VOL_ENCODE;
	}
	encodeDownCrtBck_obj(recv_EncodeDownRefresh_displayBuf());
	return 0;
}


static void refresh_af_vol(void)
{
	char buf_num[20];
	int baseID = 1;
	snprintf(buf_num,100,"%d",AFVol);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,buf_num);
//	lv_obj_align(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->AFms_obj[baseID].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
//	lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	if(pubNumKey != NULL)
	{
		if(pubNumKey->numObj == apprecv_bsc->AFms_obj[baseID].num_txt)
		{
			pubNumKey->set_value = (double)AFVol;
		}
	}
}

void refresh_af_levsql(void)
{
	char buf_num[20];
	int baseID = 3;
	if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
	{
		snprintf(buf_num,100,"%.1f",apprecvSaveValue[apprecv_base_chan].levsql);
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,buf_num);
	}
	lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	if(pubNumKey != NULL)
	{
		if(pubNumKey->numObj == apprecv_bsc->AFms_obj[baseID].num_txt)
		{
			pubNumKey->set_value = (double)apprecvSaveValue[apprecv_base_chan].levsql;
		}
	}
}

void refresh_af_tone(void)
{
	char buf_num[20];
	int baseID = 2;
	if(apprecvSaveValue[apprecv_base_chan].tone_flag == true)
	{
	snprintf(buf_num,100,"%.1f",apprecvSaveValue[apprecv_base_chan].tone);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,buf_num);
	}

	lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	if(pubNumKey != NULL)
	{
		if(pubNumKey->numObj == apprecv_bsc->AFms_obj[baseID].num_txt)
		{
			pubNumKey->set_value = (double)apprecvSaveValue[apprecv_base_chan].tone;
		}
	}
	itf_rec_AFTone_set(apprecvSaveValue[apprecv_base_chan].tone,apprecvSaveValue[apprecv_base_chan].tone_flag);
}


//extern void recv_shift_mute_cancal(void);

void recv_encode_down_add_en(uint8_t speed_lev)
{
	change_state_refresh();
		switch(encode_status)
		{
			case VOL_ENCODE:{
					if(AFVol <= 100 - speed_lev)
					{
						AFVol+=speed_lev;
						itf_RecvAFvol_set(AFVol);
					}
				break;
			}
			case LEVSQL_ENCODE:{
				float max_value = 0.0;
				switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
					{
						case 0:
						{
							max_value = RECVMAXREF + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 1:
						{
							max_value = RECVMAXREF + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 2:
						{
							max_value = RECVMAXREF + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 3:
						{
							max_value = RECVMAXREF + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 4:
						{
							max_value = RECVMAXREF + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
					}

					if(apprecvSaveValue[apprecv_base_chan].levsql <= max_value - apprecvSaveValue[apprecv_base_chan].levsql_step * speed_lev)
					{
						apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql + apprecvSaveValue[apprecv_base_chan].levsql_step * speed_lev;
					}
					else
					{
						apprecvSaveValue[apprecv_base_chan].levsql = max_value;
					}
					if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
					recv_LevSql_refresh();
				break;
			}
			case TONE_ENCODE:
			{
				float max_value = 0.0;
	//			float min_value = 0.0;
				switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
					{
						case 0:
						{
							max_value = RECVMAXREF + apprecvSaveValue[apprecv_base_chan].LevOffset;

						}break;
						case 1:
						{
							max_value = RECVMAXREF + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 2:
						{
							max_value = RECVMAXREF + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 3:
						{
							max_value = RECVMAXREF + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 4:
						{
							max_value = RECVMAXREF + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
					}

					if(apprecvSaveValue[apprecv_base_chan].tone <= max_value -  apprecvSaveValue[apprecv_base_chan].tone_step * speed_lev)
					{
						apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone + apprecvSaveValue[apprecv_base_chan].tone_step;
					}
					else
					{
						apprecvSaveValue[apprecv_base_chan].tone = max_value;
					}
				break;
			}
			case THD_ENCODE://add
			{
				extern void spec_peakthreshold_add(void);
				spec_peakthreshold_add();
				break;
			}
			default:{
				if(AFVol <= 100 - speed_lev)
				{
					AFVol += speed_lev;
//					recv_shift_mute_cancal();
					itf_RecvAFvol_set(AFVol);
				}
				break;
			}
		}
		encodeDownCrtBck_obj(recv_EncodeDownRefresh_displayBuf());
		if(CUR_UI_STATUS == RECEIVER)
		{
			refresh_af_vol();
			if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
			refresh_af_levsql();
			if(apprecvSaveValue[apprecv_base_chan].tone_flag == true)
			refresh_af_tone();
		}
}

void recv_encode_down_sub_en(uint8_t speed_lev)
{
	change_state_refresh();
		switch(encode_status)
		{
			case VOL_ENCODE:{
					if(AFVol >= speed_lev)
					{
						AFVol -= speed_lev;
//						recv_shift_mute_cancal();
						itf_RecvAFvol_set(AFVol);
					}
				break;
			}
			case LEVSQL_ENCODE:{
	//			float max_value = 0.0;
				float min_value = 0.0;
				switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
					{
						case 0:
						{

							min_value = recv_lev_sql_min + apprecvSaveValue[apprecv_base_chan].LevOffset;

						}break;
						case 1:
						{

							min_value = recv_lev_sql_min + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 2:
						{

							min_value = recv_lev_sql_min + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 3:
						{
							min_value = recv_lev_sql_min + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 4:
						{
							min_value = recv_lev_sql_min + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
					}

					if(apprecvSaveValue[apprecv_base_chan].levsql >= min_value + apprecvSaveValue[apprecv_base_chan].levsql_step * speed_lev)
					{
						apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql - apprecvSaveValue[apprecv_base_chan].levsql_step * speed_lev;
					}
					else
					{
						apprecvSaveValue[apprecv_base_chan].levsql = min_value;
					}
					if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
					recv_LevSql_refresh();
				break;
			}
			case TONE_ENCODE:
			{
				float min_value = 0.0;
				switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
					{
						case 0:
						{

							min_value = RECVMINREF + apprecvSaveValue[apprecv_base_chan].LevOffset;

						}break;
						case 1:
						{

							min_value = RECVMINREF + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 2:
						{

							min_value = RECVMINREF + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 3:
						{
							min_value = RECVMINREF + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
						case 4:
						{
							min_value = RECVMINREF + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;
						}break;
					}

					if(apprecvSaveValue[apprecv_base_chan].tone >= min_value + apprecvSaveValue[apprecv_base_chan].tone_step * speed_lev)
					{
						apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone - apprecvSaveValue[apprecv_base_chan].tone_step * speed_lev;
					}
					else
					{
						apprecvSaveValue[apprecv_base_chan].tone = min_value;
					}
				break;
			}
			case THD_ENCODE://sub
			{
				extern void spec_peakthreshold_sub(void);
				spec_peakthreshold_sub();
				break;
			}
			default:{
					if(AFVol >= speed_lev)
					{
						AFVol -= speed_lev;
//						recv_shift_mute_cancal();
						itf_RecvAFvol_set(AFVol);
					}
				break;
			}
		}
		encodeDownCrtBck_obj(recv_EncodeDownRefresh_displayBuf());
		if(CUR_UI_STATUS == RECEIVER)
		{
			refresh_af_vol();
			if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
			refresh_af_levsql();
			if(apprecvSaveValue[apprecv_base_chan].tone_flag == true)
			refresh_af_tone();
		}
}





/**************************************
 *
 *
 *
 *
 *
 *
 * *******/



uint8_t recv_encode_freq_step = 1;
extern void recv_fast_changecenter_refresh(void);
static void encode_up_add(uint8_t step)
{
//	printf_str("apprecvSaveValue[apprecv_base_chan].center_step = %f\n",apprecvSaveValue[apprecv_base_chan].center_step);
	if(apprecvSaveValue[apprecv_base_chan].input_port == PORT2)
	{
		if(step == 1)
		{
			if(apprecvSaveValue[apprecv_base_chan].center <= KC908FreqRange.RX_PORT2_MAXFREQ - apprecvSaveValue[apprecv_base_chan].center_step)
			{
				apprecvSaveValue[apprecv_base_chan].center += apprecvSaveValue[apprecv_base_chan].center_step;
			}
		}
		else if(step == 2)
		{
			if(apprecvSaveValue[apprecv_base_chan].center <= KC908FreqRange.RX_PORT2_MAXFREQ - apprecvSaveValue[apprecv_base_chan].center_step * 3)
			{
				apprecvSaveValue[apprecv_base_chan].center += apprecvSaveValue[apprecv_base_chan].center_step * 3;
			}
		}
		else if(step == 3)
		{
			if(apprecvSaveValue[apprecv_base_chan].center <= KC908FreqRange.RX_PORT2_MAXFREQ - apprecvSaveValue[apprecv_base_chan].center_step * 6)
			{
				apprecvSaveValue[apprecv_base_chan].center += apprecvSaveValue[apprecv_base_chan].center_step * 6;
			}
		}
	}
	else
	{
		if(step == 1)
		{
			if(apprecvSaveValue[apprecv_base_chan].center <= KC908FreqRange.RX_PORT1_MAXFREQ - apprecvSaveValue[apprecv_base_chan].center_step)
			{
				apprecvSaveValue[apprecv_base_chan].center += apprecvSaveValue[apprecv_base_chan].center_step;
			}
		}
		else if(step == 2)
		{
			if(apprecvSaveValue[apprecv_base_chan].center <= KC908FreqRange.RX_PORT1_MAXFREQ - apprecvSaveValue[apprecv_base_chan].center_step * 3)
			{
				apprecvSaveValue[apprecv_base_chan].center += apprecvSaveValue[apprecv_base_chan].center_step * 3;
			}
		}
		else if(step == 3)
		{
			if(apprecvSaveValue[apprecv_base_chan].center <= KC908FreqRange.RX_PORT1_MAXFREQ - apprecvSaveValue[apprecv_base_chan].center_step * 6)
			{
				apprecvSaveValue[apprecv_base_chan].center += apprecvSaveValue[apprecv_base_chan].center_step * 6;
			}
		}
	}

	recv_fast_changecenter_refresh();
	if(pubNumKey != NULL)
	{
		if(pubNumKey->numObj == apprecv_bsc->freq_obj.num_txt)
		{
			pubNumKey->set_value = apprecvSaveValue[apprecv_base_chan].center;
		}
	}
}
static void encode_up_sub(uint8_t step)
{
	if(step == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].center - apprecvSaveValue[apprecv_base_chan].center_step >= 0)
		{
			apprecvSaveValue[apprecv_base_chan].center -= apprecvSaveValue[apprecv_base_chan].center_step;
		}
	}
	else if(step == 2)
	{
		if(apprecvSaveValue[apprecv_base_chan].center - apprecvSaveValue[apprecv_base_chan].center_step * 3 >= 0)
		{
			apprecvSaveValue[apprecv_base_chan].center -= apprecvSaveValue[apprecv_base_chan].center_step * 3;
		}
	}
	else if(step == 3)
	{
		if(apprecvSaveValue[apprecv_base_chan].center - apprecvSaveValue[apprecv_base_chan].center_step * 6 >= 0)
		{
			apprecvSaveValue[apprecv_base_chan].center -= apprecvSaveValue[apprecv_base_chan].center_step * 6;
		}
	}
	recv_fast_changecenter_refresh();
	if(pubNumKey != NULL)
	{
		if(pubNumKey->numObj == apprecv_bsc->freq_obj.num_txt)
		{
			pubNumKey->set_value = apprecvSaveValue[apprecv_base_chan].center;
		}
	}
}

int recv_encode_up_add(void * param)
{
	uint8_t encode_index = common_encoder_up_value();
	if(encode_index >= 0 && encode_index <= 2)
		encode_up_add(1);
	else if(encode_index >= 3 && encode_index <= 5)
		encode_up_add(2);
	else
		encode_up_add(3);
	return 0;
}

int recv_encode_up_sub(void * param)
{
	uint8_t encode_index = common_encoder_up_value();
	if(encode_index >= 0 && encode_index <= 2)
		encode_up_sub(1);
	else if(encode_index >= 3 && encode_index <= 5)
		encode_up_sub(2);
	else
		encode_up_sub(3);
	return 0;
}


