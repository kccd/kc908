#include "num_key.h"
#include "../common/statusBar.h"
#include <math.h>
#define PUBBUFSIZE 300
//static uint8_t dgt_key_ID = 0;
static lv_style_t strStyle;
static lv_style_t stepStyle;
static lv_style_t numStyle;
static lv_style_t numStyleN;
static lv_obj_t * display_str_obj = NULL;
static lv_style_t display_str_style;
static bool autoStep_flag = false;
typedef struct{
bool enter_flag;
bool str_flag;
bool symbol_flag;
bool step_flag;
bool exit_flag;
char bufstr[PUBBUFSIZE];
char bufstrtemp[PUBBUFSIZE];
char bufStr_display[PUBBUFSIZE];
int nowStrNum;
}pubdgtKey_t;
static pubdgtKey_t * dgtKey=NULL;
PubNumkey_t * pubNumKey=NULL;
static void pubGetStr(char str);
static int strDelete(void * param);
static int numAdd(void * param);
static void refreashButton(void);
static void refreshAddSubButton(void);
static int numKeyStepBack(void * param);
static double RoundForModuFreq(double setValue);
static double CheckStepIsLegitimateForModuFreq(double setValue,double setStep,bool is_add,bool *step_chgd_flag);
static uint8_t isEnter_flag = 0;//用于接收机频道模式切换频段，识别是enter 进入还是add sub进入
//static uint8_t isEnter_flag_temp = 0;//用于接收机频道模式切换频段，识别是enter 进入还是add sub进入
static warnStr warn_num_key =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};

static void warning(char *str)
{
	strfunc_statusBar.warn_on(&warn_num_key,str);
	itf_beep_sound(1);
}
char *pub_lang_delete[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
{
	/// English
	{"Delete"},
	/// Chinese simplified
	{"删除"},
	/// Chinese traditional
	{""},
};
char *pub_lang_step[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
{
	/// English
	{"Step"},
	/// Chinese simplified
	{"步进"},
	/// Chinese traditional
	{""},
};
char *pub_lang_round[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
{
	/// English
	{"Round"},
	/// Chinese simplified
	{"取整"},
	/// Chinese traditional
	{""},
};
char *pub_lang_back[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
{
	/// English
	{"Back"},
	/// Chinese simplified
	{"返回"},
	/// Chinese traditional
	{""},
};
char *pub_lang_input[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
{
	/// English
	{"Input"},
	/// Chinese simplified
	{"输入"},
	/// Chinese traditional
	{""},
};
//接收机专用
char *pub_lang_fullSpan[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
{
	/// English
	{"Full Span"},
	/// Chinese simplified
	{"满带宽"},
	/// Chinese traditional
	{""},
};

//接收机专用
char *pub_lang_step_changed[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
{
	/// English
	{"Step Changed"},
	/// Chinese simplified
	{"步进已改变"},
	/// Chinese traditional
	{""},
};
static void ReturnButtonColor(void)
{
	pubNumKey->pubMainMenu->button1->background_color_index = 0;
	pubNumKey->pubMainMenu->button2->background_color_index = 0;
	pubNumKey->pubMainMenu->button3->background_color_index = 0;
	pubNumKey->pubMainMenu->button4->background_color_index = 0;
	pubNumKey->pubMainMenu->button5->background_color_index = 0;
}
static void change_point(int(**oldfun)(void * param),int(*newfun)(void * param))
{
	*oldfun = newfun;
}
/*
 * 对齐风格说明：pubNumKey->align_style
 * ->4:代表输入自定义单位，对齐方式左对齐，(输入数据无背景,接收机的ref专用，隐藏单位显示)
 * ->5：代表输入频率，左对齐方式，单位MHZ,(输入数据无背景接收机span 专用)
 * ->6：代表输入频率，左对齐方式，单位MHZ,(输入数据无背景)
 * ->7:代表输入频率，对齐方式右对齐，单位MHz，(输入数据无背景)（比如扫宽）
 * ->8:代表输入频率，对齐方式右对齐，单位MHz，(输入数据无背景)（比如center）
 * ->9:代表输入自定义单位，对齐方式左对齐-->没有步进输入接口，(输入数据无背景 (KHZ,因为KHZ比较特殊，所以独立) 有on/off按键专用(目前就soundsql))
 * ->10:代表输入自定义单位，对齐方式左对齐，(输入数据无背景 有on/off按键专用)
 * ->11:代表输入自定义单位，对齐方式左对齐，(输入数据无背景)
 * ->12:代表输入自定义单位，对齐方式左对齐，(输入数据无背景 (KHZ,因为KHZ比较特殊，所以独立))
 * ->13:代表输入自定义单位，对齐方式左对齐-->没有步进输入接口，(输入数据无背景 (KHZ,因为KHZ比较特殊，所以独立))
 * ->14:代表输入频率，对齐方式右对齐，单位自定义，(输入数据无背景)（在系统设置中使用）
 * ->15:代表输入maker  -->无对齐，只管数据输入
 * ->16: 弹窗：LEVoffset, AntGan专用;
 * ->17:和11类似 ，代表输入自定义单位，对齐方式左对齐-->没有步进输入接口，(输入数据无背景 (HZ,因为HZ比较特殊，所以独立) 有on/off按键专用(目前就soundsql))
 *
 *现在的对其方式是发射机用的。
 * ->20 //设置频率或者幅度等，频率单位MHz
 * ->21 //设置频率 单位kHz
 * ->22 //晶振校准专用
 * ->23 //设置频率 单位kHz(设置调制频率专用)
 *
 * 干涉仪专用对齐方式
 * ->30 //设置干涉仪频率部分（和20相同，不同的是对齐方式）
 * ->31 //设置干涉仪频谱的补偿设置，和（20 30 相同，仅仅对其方式不同）
 *
 *发射机部分专用对其方式
 *->40 主要是设置 ampTrigKeyAutoWpm
 */
static void obj_style_align(void)
{
	if((pubNumKey->align_style == 4) ||(pubNumKey->align_style == 5) ||(pubNumKey->align_style == 6)
		||(pubNumKey->align_style == 9)||(pubNumKey->align_style == 10)||(pubNumKey->align_style == 11)
		||(pubNumKey->align_style == 12)||(pubNumKey->align_style == 13)||(pubNumKey->align_style == 16)
		||(pubNumKey->align_style == 17))
	{
		if(pubNumKey->enableNumUnitBck == false)
		{
			if(pubNumKey->topObjBck != NULL)
			{
				if((pubNumKey->align_style != 5) && (pubNumKey->align_style != 12))
					lv_obj_align(pubNumKey->numObj,pubNumKey->topObjBck,LV_ALIGN_OUT_RIGHT_MID,10,0);
				else
					lv_obj_align(pubNumKey->numObj,pubNumKey->topObjBck,LV_ALIGN_OUT_RIGHT_MID,7,0);
			}
			if(pubNumKey->unitObj != NULL)
			{
				if(pubNumKey->align_style != 5)
					lv_obj_align(pubNumKey->unitObj,pubNumKey->numObj,LV_ALIGN_OUT_RIGHT_MID,4,0);
				else
					lv_obj_align(pubNumKey->unitObj,pubNumKey->numObj,LV_ALIGN_OUT_RIGHT_MID,3,0);
			}
			lv_label_set_body_draw(pubNumKey->numObj,true);
		}
		else
		{
			if(pubNumKey->numUnitBck_obj != NULL && pubNumKey->unitObj != NULL)
			{
				if((pubNumKey->align_style == 4) || (pubNumKey->align_style == 9) ||(pubNumKey->align_style == 16)
						)
				{
//					printf_str("12\n");
					lv_obj_align(pubNumKey->numObj,pubNumKey->numUnitBck_obj,LV_ALIGN_IN_RIGHT_MID,-4,0);
				}
				else
				{
//					if(pubNumKey->align_style == 17)
//					{
//						extern void recvSetCTCSS_OnOFF(bool onoff);
//						recvSetCTCSS_OnOFF(true);
//					}
//					printf_str("32\n");
					lv_obj_align(pubNumKey->unitObj,pubNumKey->numUnitBck_obj,LV_ALIGN_IN_RIGHT_MID,-4,0);
					lv_obj_align(pubNumKey->numObj,pubNumKey->unitObj,LV_ALIGN_OUT_LEFT_MID,-4,0);
				}
			}
			else if(pubNumKey->unitObj == NULL && pubNumKey->numUnitBck_obj != NULL)
			{
//				printf_str("22\n");
				lv_obj_align(pubNumKey->numObj,pubNumKey->numUnitBck_obj,LV_ALIGN_IN_RIGHT_MID,-4,0);
			}
			lv_label_set_body_draw(pubNumKey->numObj,true);
		}
	}
	else if(pubNumKey->align_style == 8)
	{
		if(pubNumKey->enableNumUnitBck == false)
		{
			if(pubNumKey->topObjBck != NULL)
			lv_obj_align(pubNumKey->numObj,pubNumKey->topObjBck,LV_ALIGN_OUT_RIGHT_MID,9,0);
			if(pubNumKey->unitObj != NULL)
			lv_obj_align(pubNumKey->unitObj,pubNumKey->numObj,LV_ALIGN_OUT_RIGHT_MID,4,0);
			lv_label_set_body_draw(pubNumKey->numObj,true);
		}
	}
	else if((pubNumKey->align_style == 7) || (pubNumKey->align_style == 14))
	{
		if((pubNumKey->enableNumUnitBck == false) && (pubNumKey->align_style != 7))
		{
			if(pubNumKey->unitObj != NULL)
			lv_obj_align(pubNumKey->numObj,pubNumKey->unitObj,LV_ALIGN_OUT_LEFT_MID,-4,0);
			if(pubNumKey->topObjBck != NULL)
			lv_obj_align(pubNumKey->topObjBck,pubNumKey->numObj,LV_ALIGN_OUT_LEFT_MID,-10,0);
			lv_label_set_body_draw(pubNumKey->numObj,true);
		}
		else
		{
			if(pubNumKey->align_style == 7)
			{
				lv_label_set_body_draw(pubNumKey->numObj,true);
				if(pubNumKey->numUnitBck_obj != NULL  && pubNumKey->unitObj != NULL)
				{
					lv_obj_align(pubNumKey->unitObj,pubNumKey->numUnitBck_obj,LV_ALIGN_IN_RIGHT_MID,-4,1);
					lv_obj_align(pubNumKey->numObj,pubNumKey->unitObj,LV_ALIGN_OUT_LEFT_MID,-4,0);
					lv_obj_align(pubNumKey->topObjBck,pubNumKey->numObj,LV_ALIGN_OUT_LEFT_MID,-10,0);
				}
			}
		}
	}
	else if(pubNumKey->align_style == 15)
	{
		if(pubNumKey->enableNumUnitBck == false)
		{
		if(pubNumKey->topObjBck != NULL)
			lv_obj_align(pubNumKey->numObj,pubNumKey->topObjBck,LV_ALIGN_OUT_RIGHT_MID,10,0);
		}
	}
	else if((pubNumKey->align_style == 20) || (pubNumKey->align_style == 21)
			|| (pubNumKey->align_style == 23) ||(pubNumKey->align_style == 22) || (pubNumKey->align_style == 30)
			|| (pubNumKey->align_style == 31) ||(pubNumKey->align_style == 40))
	{
		if(pubNumKey->enableNumUnitBck == true)
		{
			if(pubNumKey->numUnitBck_obj != NULL)
			{
				if(pubNumKey->align_style == 30)
				{
					lv_obj_align(pubNumKey->numObj,pubNumKey->numUnitBck_obj,LV_ALIGN_IN_RIGHT_MID,-2,2);
				}
				else if(pubNumKey->align_style == 31)
				{
					lv_obj_align(pubNumKey->numObj,pubNumKey->numUnitBck_obj,LV_ALIGN_IN_RIGHT_MID,0,0);
					return; /* Comparator compensation has no unit inside its box. */
				}
				if(pubNumKey->align_style == 40)
				{
					lv_obj_align(pubNumKey->numObj,pubNumKey->numUnitBck_obj,LV_ALIGN_IN_LEFT_MID,4,0);
				}
				else
				{
					lv_obj_align(pubNumKey->numObj,pubNumKey->numUnitBck_obj,LV_ALIGN_IN_RIGHT_MID,-8,0);
				}
			}
		}
	}
}

static int dgt_0(void * param)
{
	pubGetStr('0');
//	printf_str("0--");
	return 0;
}

static int dgt_1(void * param)
{
	pubGetStr('1');
	return 0;
}
static int dgt_2(void * param)
{
	pubGetStr('2');
	return 0;
}
static int dgt_3(void * param)
{
	pubGetStr('3');
	return 0;
}
static int dgt_4(void * param)
{
	pubGetStr('4');
	return 0;
}
static int dgt_5(void * param)
{
	pubGetStr('5');
	return 0;
}
static int dgt_6(void * param)
{
	pubGetStr('6');
	return 0;
}
static int dgt_7(void * param)
{
	pubGetStr('7');
	return 0;
}
static int dgt_8(void * param)
{
	pubGetStr('8');
	return 0;
}
static int dgt_9(void * param)
{
	pubGetStr('9');
	return 0;
}
static int dgt_dot(void * param)
{
	pubGetStr('.');
	return 0;
}
static int find_dot_pos(double str_data)
{
	int pos = 0;
//	printf_str("--->>%f\n",str_data);
	uint64_t data = (uint64_t)(str_data * 1e10+0.5);
//	printf_str("-->data = %ld\n",data);
	while(data%10 == 0)
	{
		data = data / 10;
		pos++;
		if(pos > 10)
		{
			break;
		}
	};
	if(pos > 10)
	{
		pos = 0;
	}
	else
	{
		pos = 10 - pos;
	}
//	printf_str("-->pos = %d\n",pos);
	return pos;
}
static void setObjPosNum(lv_style_t *style,char * str)
{
//	printf_str("enter setObjPosNum\r\n");
	if((pubNumKey->data_redefine_uint == false) || (pubNumKey->align_style == 20)||(pubNumKey->align_style == 22)
			|| (pubNumKey->align_style == 30)
			|| (pubNumKey->align_style == 31) || (pubNumKey->align_style == 40))
	{
		lv_label_set_text(pubNumKey->numObj,str);
		if(pubNumKey->unitObj != NULL)
		{
			if(strcmp(pubNumKey->unit,"dBm") == 0)
			{
				lv_label_set_text(pubNumKey->unitObj,"dBm");
			}
		}
	}
	else
	{
		char buf[100];
		char buf_t[100];
//		printf_str("--->>%s\n",str);
		double str_data = atof(str);
//		printf_str("--->>%lf\n",str_data);
		int pos = 0;
		if(str_data >= 1000)
		{
			str_data = str_data / 1000.0;
//			printf_str("--->>%f\n",str_data);
			pos = find_dot_pos(str_data);
			if(pos < 0)pos = 0;
			snprintf(buf_t,100,"%%.%df",pos);
			snprintf(buf,100,buf_t,str_data);
			if(pubNumKey->unitObj != NULL)
			lv_label_set_text(pubNumKey->unitObj,"GHz");
			if(pubNumKey->align_style != 15)
				lv_label_set_text(pubNumKey->numObj,buf);
			else
				lv_ta_set_text(pubNumKey->numObj,buf);
		}
		else if(str_data < 1 && str_data >= 0.001)
		{
			pos = find_dot_pos(str_data);
			str_data = str_data * 1000;
			if(pos >= 3)pos = pos - 3;
			else pos = 0;
			snprintf(buf_t,100,"%%.%df",pos);
			snprintf(buf,100,buf_t,str_data);
			if(pubNumKey->unitObj != NULL)
			lv_label_set_text(pubNumKey->unitObj,"kHz");
			if(pubNumKey->align_style != 15)
				lv_label_set_text(pubNumKey->numObj,buf);
			else
				lv_ta_set_text(pubNumKey->numObj,buf);
		}
		else if(str_data <= 0.001)
		{
			pos = find_dot_pos(str_data);
			str_data = str_data * 1000000;
			if(pos >= 6)pos = pos - 6;
			else pos = 0;
			snprintf(buf_t,100,"%%.%df",pos);
			snprintf(buf,100,buf_t,str_data);
			if(pubNumKey->unitObj != NULL)
			lv_label_set_text(pubNumKey->unitObj,"Hz");
			if(pubNumKey->align_style != 15)
				lv_label_set_text(pubNumKey->numObj,buf);
			else
				lv_ta_set_text(pubNumKey->numObj,buf);
		}
		else
		{
			pos = find_dot_pos(str_data);
			if(pos < 0)pos = 0;
			snprintf(buf_t,100,"%%.%df",pos);
			snprintf(buf,100,buf_t,str_data);
			if(pubNumKey->unitObj != NULL)
			lv_label_set_text(pubNumKey->unitObj,"MHz");
			if(pubNumKey->align_style != 15)
				lv_label_set_text(pubNumKey->numObj,buf);
			else
				lv_ta_set_text(pubNumKey->numObj,buf);
		}
//		printf_str("kHz->>> %f\n",str_data);
	}

	lv_obj_set_style(pubNumKey->numObj,style);
	if((pubNumKey->align_style == 20) || (pubNumKey->align_style == 21)
			|| (pubNumKey->align_style == 23) || (pubNumKey->align_style == 22) ||(pubNumKey->align_style == 30)
			|| (pubNumKey->align_style == 31) || (pubNumKey->align_style == 40))
	{
		if(pubNumKey->enableNumUnitBck == true)
		lv_obj_set_style(pubNumKey->numUnitBck_obj,style);
	}
	obj_style_align();

}

static void setObjPosStr(lv_style_t *style,char * str,bool is_step)
{
	bool hid_numObjForStep = false;
	if((is_step == true) && (pubNumKey->enableDisStr == true))
	{
		hid_numObjForStep = true;
	}

	if(hid_numObjForStep == false)
	{
		lv_obj_set_style(pubNumKey->numObj,style);
	}
	if((pubNumKey->align_style == 20) || (pubNumKey->align_style == 21)
			|| (pubNumKey->align_style == 23) || (pubNumKey->align_style == 22) ||(pubNumKey->align_style == 30)
			|| (pubNumKey->align_style == 31) || (pubNumKey->align_style == 40))
	{
		if(pubNumKey->enableNumUnitBck == true)
		lv_obj_set_style(pubNumKey->numUnitBck_obj,style);
	}

	if(hid_numObjForStep == false)
	{
		if(pubNumKey->align_style != 15)
		{
			lv_label_set_text(pubNumKey->numObj,str);
		}
		else
		{
			lv_ta_set_text(pubNumKey->numObj,str);
		}
	}


	if((pubNumKey->align_style == 4)||(pubNumKey->align_style == 9)||(pubNumKey->align_style == 10)||(pubNumKey->align_style == 11)||
			(pubNumKey->align_style == 12)||(pubNumKey->align_style == 13) || (pubNumKey->align_style == 14)||(pubNumKey->align_style == 16)||
			(pubNumKey->align_style == 17) ||(pubNumKey->align_style == 20)
			|| (pubNumKey->align_style == 21)
			|| (pubNumKey->align_style == 23) ||(pubNumKey->align_style == 22) ||
			(pubNumKey->align_style == 30)|| (pubNumKey->align_style == 31) || (pubNumKey->align_style == 40))
	{
		if(pubNumKey->unitObj != NULL)
		{
			if(strcmp(pubNumKey->unit,"dBm") == 0)
			{
				if(is_step == true)
				{
					if(hid_numObjForStep == false)
					{
						lv_label_set_text(pubNumKey->unitObj,"dB");
					}
					snprintf(dgtKey->bufStr_display,PUBBUFSIZE,"%s:%s %s",pub_lang_step[str_config.en_lan][APP_CONFIG_NAME],str,"dB");
//					printf_str("now_dB==-->>\n");
				}
				else
				{
					lv_label_set_text(pubNumKey->unitObj,pubNumKey->unit);
					snprintf(dgtKey->bufStr_display,PUBBUFSIZE,"%s:%s %s",pub_lang_input[str_config.en_lan][APP_CONFIG_NAME],str,pubNumKey->unit);
//					printf_str("now_dB==-->>1111\n");
				}
			}
			else
			{
				if(is_step == true)
				{
					lv_label_set_text(pubNumKey->unitObj,pubNumKey->unit);
					snprintf(dgtKey->bufStr_display,PUBBUFSIZE,"%s:%s %s",pub_lang_step[str_config.en_lan][APP_CONFIG_NAME],str,pubNumKey->unit);
	//				printf_str("now_dB==-->>2222\n");
				}
				else
				{
					lv_label_set_text(pubNumKey->unitObj,pubNumKey->unit);
					snprintf(dgtKey->bufStr_display,PUBBUFSIZE,"%s:%s %s",pub_lang_input[str_config.en_lan][APP_CONFIG_NAME],str,pubNumKey->unit);
	//				printf_str("now_dB==-->>2222\n");
				}
			}
		}
		else
		{
			if(is_step == true)
			{
				snprintf(dgtKey->bufStr_display,PUBBUFSIZE,"%s:%s %s",pub_lang_step[str_config.en_lan][APP_CONFIG_NAME],str,pubNumKey->unit);
			}
			else
			{
				snprintf(dgtKey->bufStr_display,PUBBUFSIZE,"%s:%s %s",pub_lang_input[str_config.en_lan][APP_CONFIG_NAME],str,pubNumKey->unit);
			}
//			printf_str("now_dB==-->>333\n");
		}
	}
	else
	{
		if(pubNumKey->unitObj != NULL)
		{
			if(hid_numObjForStep == false)
			{
				lv_label_set_text(pubNumKey->unitObj,"MHz");
			}
		}
		if(is_step == true)
		{
			snprintf(dgtKey->bufStr_display,PUBBUFSIZE,"%s:%s %s",pub_lang_step[str_config.en_lan][APP_CONFIG_NAME],str,"MHz");
		}
		else
		{
			snprintf(dgtKey->bufStr_display,PUBBUFSIZE,"%s:%s %s",pub_lang_input[str_config.en_lan][APP_CONFIG_NAME],str,"MHz");
		}

	}
	if(pubNumKey->enableDisStr == true)
	{
		if(display_str_obj == NULL)
		{
			display_str_obj = lv_label_create(lv_scr_act(),NULL);
			lv_obj_set_style(display_str_obj,&display_str_style);
			lv_label_set_body_draw(display_str_obj,true);
		}
		lv_label_set_text(display_str_obj,dgtKey->bufStr_display);
		lv_obj_set_pos(display_str_obj,40,375);
	}
	obj_style_align();
}
static void ButtonColor(void)
{
	pubNumKey->pubMainMenu->button1->background_color_index = 0;
	pubNumKey->pubMainMenu->button2->background_color_index = 0;
	pubNumKey->pubMainMenu->button3->background_color_index = 0;
	pubNumKey->pubMainMenu->button4->background_color_index = 0;
	pubNumKey->pubMainMenu->button5->background_color_index = 0;
}
static void buttonRefresh(void)
{
	change_point(&pubNumKey->pubdgtbtn->Digital0.func,dgt_0);
	change_point(&pubNumKey->pubdgtbtn->Digital1.func,dgt_1);
	change_point(&pubNumKey->pubdgtbtn->Digital2.func,dgt_2);
	change_point(&pubNumKey->pubdgtbtn->Digital3.func,dgt_3);
	change_point(&pubNumKey->pubdgtbtn->Digital4.func,dgt_4);
	change_point(&pubNumKey->pubdgtbtn->Digital5.func,dgt_5);
	change_point(&pubNumKey->pubdgtbtn->Digital6.func,dgt_6);
	change_point(&pubNumKey->pubdgtbtn->Digital7.func,dgt_7);
	change_point(&pubNumKey->pubdgtbtn->Digital8.func,dgt_8);
	change_point(&pubNumKey->pubdgtbtn->Digital9.func,dgt_9);
	change_point(&pubNumKey->pubdgtbtn->DigitalDot.func,dgt_dot);
//	change_point(&pubNumKey->pubdgtbtn->Enter.func,(int(*)(void*param))pubNumKey_enter);
	config_menustrinit_any(pubNumKey->pubdgtbtn,&pubNumKey->pubdgtbtn->Enter,
			KEY_NOR_ENTER_DOWN,(int(*)(void*param))pubNumKey_enter);

}

void pubfastFindMenuExit(void)
{
	if(dgtKey != NULL)
	{
//		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%%d.%df",pubNumKey->data_accuracy.interger_long,pubNumKey->data_accuracy.decimal_long);
		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
		snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,pubNumKey->set_value);
		setObjPosNum(&numStyleN,dgtKey->bufstrtemp);
	}
}
static bool dgtKey_flag = false;
void pubexitNumKey(void)//退出数字键盘
{
	if(pubNumKey->now_num_style != NULL)
	{
		lv_obj_set_style(pubNumKey->numObj,pubNumKey->now_num_style);
		if((pubNumKey->align_style == 20) || (pubNumKey->align_style == 21)
				|| (pubNumKey->align_style == 23) || (pubNumKey->align_style == 22) ||
				(pubNumKey->align_style == 30) || (pubNumKey->align_style == 31) || (pubNumKey->align_style == 40))
		{
			if(pubNumKey->enableNumUnitBck == true)
			lv_obj_set_style(pubNumKey->numUnitBck_obj,pubNumKey->now_num_style);
		}
	}
	if(dgtKey != NULL)
	{
		if((pubNumKey->align_style != 16) || (dgtKey->exit_flag == true))
		{
			pubNumKey->exit_refresh_button();
			if(dgtKey->exit_flag == true)
			{
				dgtKey->exit_flag = false;
			}
		}

		free(dgtKey);
//		printf_str("free dgtKey**************************\n");
		dgtKey = NULL;
		dgtKey_flag = false;
		if(pubNumKey->align_style != 15)
			lv_label_set_body_draw(pubNumKey->numObj,false);
	}
	if(pubNumKey->enableDisStr == true)
	{
		if(display_str_obj != NULL)
		{
			lv_obj_del(display_str_obj);
			display_str_obj = NULL;
		}
	}
	if(pubNumKey->fullSpan != NULL)
	{
		pubNumKey->fullSpan = NULL;
	}
	pubNumKey->enableNumUnitBck = false;
}
void pubFreedgtKey(void)
{
	if(dgtKey_flag ==true)
	{
		free(dgtKey);
//		printf_str("free dgtKey**************************\n");
		dgtKey = NULL;
		dgtKey_flag = false;
	}
	if(pubNumKey != NULL)
	{
		free(pubNumKey);
		pubNumKey = NULL;
	}
}
//

static double CheckStepIsLegitimateForModuFreq(double setValue,double setStep,bool is_add,bool *step_chgd_flag)
{
	bool flag = true;
	uint8_t index_t = 0;
	if(pubNumKey->align_style == 23)
	{
		uint64_t U_setValue = (uint64_t)(setValue * 1e9 + 0.5);
		uint64_t U_setStep = (uint64_t)(setStep * 1e9 + 0.5);

//		printf_str("U_setValue = %ulld\n",U_setValue);
//		printf_str("U_setStep = %ulld\n",U_setStep);

		if(U_setValue > 1e8)
		{
			if(U_setStep < 1e8){
				flag = false;
				setStep = 0.1;
			}
			index_t = 1;
		}
		else if(U_setValue > 1e7)
		{
			if(U_setStep < 1e6 || (U_setStep == 1e8 && autoStep_flag == true)){
				flag = false;
				setStep = 0.001;
			}
			index_t = 2;
		}
		else if(U_setValue > 1e6)
		{
			if(U_setStep < 1e4 || (U_setStep == 1e6 && autoStep_flag == true))
			{
				flag = false;
				setStep = 0.00001;
			}index_t = 3;
		}
//		else if(U_setValue >= 1e5)
		else
		{
			if(U_setStep < 100 || (U_setStep == 1e4 && autoStep_flag == true))
			{
				flag = false;
				setStep = 0.0000001;
			}
			index_t = 4;
		}
//		else
//		{
//			if(U_setStep < 1 || (U_setStep == 100 && autoStep_flag == true))
//			{
//				flag = false;
//				setStep = 0.000000001;
//			}
//			index_t = 5;
//		}
	}
	printf_str("flag = %d;index = %d\n",flag,index_t);
	if(flag == false)
	{
		warning(pub_lang_step_changed[str_config.en_lan][APP_CONFIG_NAME]);
		*step_chgd_flag = true;
		autoStep_flag = true;
	}
	return setStep;
}
//为调制频率定制的取整函数
static double RoundForModuFreq(double setValue)
{
	if(pubNumKey->align_style == 23)
	{
		double setStep = 0;
		if(setValue > 0.1)
		{
			setStep = 0.1;
		}
		else if(setValue > 0.01)
		{
			setStep = 0.001;
		}
		else if(setValue > 0.001)
		{
			setStep = 0.00001;
		}
		else //if(setValue > 0.0001)
		{
			setStep = 0.0000001;
		}
//		else
//		{
//			setStep = 0.000000001;
//		}
//		printf_str("setStep = %lf\n",setStep);

		int64_t decStep = (int64_t)(setStep * pow(10,9)+0.5);

//		printf_str("decStep = lld\n",decStep);
		int stepi = 0;
		for(stepi = 0;stepi < 11;stepi++)
		{
			if(decStep % 10 > 0)break;
			decStep /= 10;
		}
		stepi = 6 - stepi;

		int64_t value_temp = 0;

		if(setValue >= 0)
			value_temp = (int64_t)(setValue * pow(10,stepi+3)+0.5);
		else
			value_temp = (int64_t)(setValue * pow(10,stepi+3)-0.5);
//		printf_str("setValue = %lf\n",setValue);
		setValue = (double)value_temp/(pow(10,stepi+3));
//		printf_str("setValue = %lf\n",setValue);
	}
	return setValue;
}
static void enterHzFun(double symbol)//设定数字键盘的单位,并确定该值
{
	isEnter_flag = 12;
	double setValue = atof(dgtKey->bufstrtemp) * symbol;
//	printf_str("set_min_value =  %lf;setValue = %lf\n",pubNumKey->set_min_value,setValue);
	if(setValue > pubNumKey->set_max_value)
	{
//		warning();
		setValue = pubNumKey->set_max_value;
	}
	else if(setValue < pubNumKey->set_min_value)
	{
//		printf_str("set_min_value =  %lf;setValue = %lf\n",pubNumKey->set_min_value,setValue);
//		warning();
		setValue = pubNumKey->set_min_value;
	}

	setValue = RoundForModuFreq(setValue);

	if(dgtKey->nowStrNum > 0)
	{
		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
		snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,setValue);
		setObjPosNum(&numStyleN,dgtKey->bufstrtemp);
		pubNumKey->set_value = setValue;
	}

	pubNumKey->set_value_fun(1);
	pubexitNumKey();
	pubNumKey->set_value_fun(0);
	printf_str("3pubNumKey->set_value = %f,pubNumKey->set_step = %f\n",pubNumKey->set_value,setValue);
}

static void enterHzStepFun(double symbol)
{
	double setValue = atof(dgtKey->bufstrtemp) * symbol;
//	printf_str("buf = %s;step = %f\n",dgtKey->bufstrtemp,setValue);
	double min_step = 0.0;
//	printf_str("pubNumKey->unit = %s\n",pubNumKey->unit);
//	char buf_unit[20];
//	snprintf(buf_unit,20,"kHz");
//	if(strcmp(buf_unit,pubNumKey->unit) == 0)
//	{
//		min_step = 1.0/powf(10,pubNumKey->data_accuracy.decimal_long - 3);
////		printf_str("min_step 0= %f\n",min_step);
//	}
//	else
//	{
		min_step = 1.0/powf(10,pubNumKey->data_accuracy.decimal_long);
//		printf_str("min_step 1= %f\n",min_step);
//	}

	double max_step = powf(10,pubNumKey->data_accuracy.interger_long);

	if(setValue > max_step)
	{
		warning("step error");
//		printf_str("max_range= %s max_step = %f\n",dgtKey->bufstrtemp,max_step);
		setValue = max_step;
	}
	else if((uint64_t)(setValue * 1e6 + 0.5) < (uint64_t)(min_step * 1e6 + 0.5))
	{
		warning("step error");
//		printf_str("min_range\n");
		setValue = min_step;
	}
//	snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%%d.%df",pubNumKey->data_accuracy.interger_long,pubNumKey->data_accuracy.decimal_long);
	snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
	snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,pubNumKey->set_value);
	setObjPosNum(&numStyle,dgtKey->bufstrtemp);
	memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
	memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
	if(pubNumKey->data_accuracy.decimal_long == 0)
	pubNumKey->set_step = (double)((int)(setValue>=0?setValue+0.5:setValue-0.5));
	else
	pubNumKey->set_step = setValue;

	pubNumKey->set_value_fun(1);

	dgtKey->step_flag = false;
	refreashButton();
	dgtKey->enter_flag = true;
	if(pubNumKey->enableDisStr == true)
	{
		if(display_str_obj != NULL)
		{
			lv_obj_del(display_str_obj);
			display_str_obj = NULL;
		}
	}
}
static int enterGHz(void * param)
{
	if(dgtKey->step_flag == true)
	{
		enterHzStepFun(1000.0);
	}
	else
	{
		enterHzFun(1000.0);
	}
	return 0;
}

static int enterMHz(void * param)
{
	if(dgtKey->step_flag == true)
	{
		enterHzStepFun(1.0);
	}
	else
	{
		enterHzFun(1.0);
	}
	return 0;
}

static int enterKHz(void * param)
{
	if(dgtKey->step_flag == true)
	{
		enterHzStepFun(0.001);
	}
	else
	{
		enterHzFun(0.001);
	}
	return 0;
}

static int enterHz(void * param)
{
	if(dgtKey->step_flag == true)
	{
		enterHzStepFun(0.000001);
	}
	else
	{
		enterHzFun(0.000001);
	}
	return 0;
}
static void buttonNumStep(void);
static int numAdd(void * param)
{
	isEnter_flag = 1;
	if(dgtKey->enter_flag == false && dgtKey->step_flag == false)
	{
		return 0;
	}
	ReturnButtonColor();
//	printf_str("pubNumKey->select_style = %d\n",pubNumKey->select_style);
	if((pubNumKey->align_style == 10)  || (pubNumKey->align_style == 9))
	{
		if(pubNumKey->select_style != 1)
		pubNumKey->pubMainMenu->button1->background_color_index = 4;
	}
//	if(pubNumKey->data_redefine_uint == true)
	dgtKey->step_flag = false;
	buttonNumStep();
	dgtKey->nowStrNum = 0;
//	printf_str("pubNumKey->set_value = %f,pubNumKey->set_step = %f",pubNumKey->set_value,pubNumKey->set_step);
	if((int64_t)((pubNumKey->set_value + pubNumKey->set_step) * 1e7f + 0.5f) <= (int64_t)(pubNumKey->set_max_value * 1e7f + 0.5f))
	{
		pubNumKey->set_value = pubNumKey->set_value + pubNumKey->set_step;
	}
	else
	{
//		warning("step error");
	}
	bool chged_flag = false;
	double old_step = pubNumKey->set_step;
	pubNumKey->set_step = CheckStepIsLegitimateForModuFreq(pubNumKey->set_value,pubNumKey->set_step,true,&chged_flag);
	if(chged_flag == true)
	{
		pubNumKey->set_value = pubNumKey->set_value - old_step + pubNumKey->set_step;
	}
	pubNumKey->set_value = RoundForModuFreq(pubNumKey->set_value);

	if(pubNumKey->set_value > pubNumKey->set_max_value)
	{
		pubNumKey->set_value = pubNumKey->set_max_value;
	}
	else
	{
//		warning("step error");
	}




//	snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%%d.%df",pubNumKey->data_accuracy.interger_long,pubNumKey->data_accuracy.decimal_long);
	snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
	snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,pubNumKey->set_value);
	setObjPosNum(&numStyle,dgtKey->bufstrtemp);
	memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
	memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
	pubNumKey->set_value_fun(2);
	if(pubNumKey->enableDisStr == true)
	{
		if(display_str_obj != NULL)
		{
			lv_obj_del(display_str_obj);
			display_str_obj = NULL;
		}
	}
	dgtKey->enter_flag = true;



	return 0;
}

static int numSub(void * param)
{
	isEnter_flag = 2;
	if(dgtKey->enter_flag == false && dgtKey->step_flag == false)
	{
		return 0;
	}
	ReturnButtonColor();
//	printf_str("pubNumKey->select_style = %d\n",pubNumKey->select_style);
	if((pubNumKey->align_style == 10)  || (pubNumKey->align_style == 9))
	{
		if(pubNumKey->select_style != 1)
		pubNumKey->pubMainMenu->button1->background_color_index = 4;
	}
//	if(pubNumKey->data_redefine_uint == true)
	dgtKey->step_flag = false;
	buttonNumStep();
	dgtKey->nowStrNum = 0;
	if((int64_t)((pubNumKey->set_value - pubNumKey->set_step) * 1e7f + 0.5f) >= (int64_t)(pubNumKey->set_min_value * 1e7f + 0.5f))
//	if(pubNumKey->set_value - pubNumKey->set_step >= pubNumKey->set_min_value)
	{
		pubNumKey->set_value = pubNumKey->set_value - pubNumKey->set_step;
	}
	bool chged_flag = false;
	pubNumKey->set_step = CheckStepIsLegitimateForModuFreq(pubNumKey->set_value,pubNumKey->set_step,false,&chged_flag);
	pubNumKey->set_value = RoundForModuFreq(pubNumKey->set_value);

	if(pubNumKey->set_value < pubNumKey->set_min_value)
	{
		pubNumKey->set_value = pubNumKey->set_min_value;
	}



//	snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%%d.%df",pubNumKey->data_accuracy.interger_long,pubNumKey->data_accuracy.decimal_long);
	snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
	snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,pubNumKey->set_value);
	setObjPosNum(&numStyle,dgtKey->bufstrtemp);
	memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
	memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
	pubNumKey->set_value_fun(2);
	if(pubNumKey->enableDisStr == true)
	{
		if(display_str_obj != NULL)
		{
			lv_obj_del(display_str_obj);
			display_str_obj = NULL;
		}
	}
	dgtKey->enter_flag = true;
	return 0;
}

static int numAdd_encode(void * param)
{
	isEnter_flag = 3;
	if(dgtKey->enter_flag == false && dgtKey->step_flag == false)
	{
		return 0;
	}
	uint8_t encode_index = common_encoder_up_value();
	ReturnButtonColor();
	if((pubNumKey->align_style == 10)  || (pubNumKey->align_style == 9))
	{
		if(pubNumKey->select_style != 1)
		pubNumKey->pubMainMenu->button1->background_color_index = 4;
	}
//	if(pubNumKey->data_redefine_uint == true)
	dgtKey->step_flag = false;
	buttonNumStep();
	dgtKey->nowStrNum = 0;
//	printf_str("pubNumKey->set_value = %f,pubNumKey->set_step = %f",pubNumKey->set_value,pubNumKey->set_step);
	if((int64_t)((pubNumKey->set_value + pubNumKey->set_step * encode_index) * 1e7f + 0.5f) <= (int64_t)(pubNumKey->set_max_value * 1e7f + 0.5f))
//	if(pubNumKey->set_value + pubNumKey->set_step * encode_index <= pubNumKey->set_max_value)
	{
		pubNumKey->set_value = pubNumKey->set_value + pubNumKey->set_step * encode_index;
	}

	bool chged_flag = false;
	double old_step = pubNumKey->set_step;
	pubNumKey->set_step = CheckStepIsLegitimateForModuFreq(pubNumKey->set_value,pubNumKey->set_step,true,&chged_flag);

	if(chged_flag == true)
	{
		pubNumKey->set_value = pubNumKey->set_value - old_step * encode_index + pubNumKey->set_step *encode_index;
	}

	pubNumKey->set_value = RoundForModuFreq(pubNumKey->set_value);

	if(pubNumKey->set_value > pubNumKey->set_max_value)
	{
		pubNumKey->set_value = pubNumKey->set_max_value;
	}



//	snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%%d.%df",pubNumKey->data_accuracy.interger_long,pubNumKey->data_accuracy.decimal_long);
	snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
	snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,pubNumKey->set_value);
	setObjPosNum(&numStyle,dgtKey->bufstrtemp);
	memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
	memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
	pubNumKey->set_value_fun(2);
	if(pubNumKey->enableDisStr == true)
	{
		if(display_str_obj != NULL)
		{
			lv_obj_del(display_str_obj);
			display_str_obj = NULL;
		}
	}
	dgtKey->enter_flag = true;
	return 0;
}

static int numSub_encode(void * param)
{
	isEnter_flag = 4;
	if(dgtKey->enter_flag == false && dgtKey->step_flag == false)
	{
		return 0;
	}
	uint8_t encode_index = common_encoder_up_value();
	ReturnButtonColor();
	if((pubNumKey->align_style == 10) || (pubNumKey->align_style == 9))
	{
		if(pubNumKey->select_style != 1)
		pubNumKey->pubMainMenu->button1->background_color_index = 4;
	}
//	if(pubNumKey->data_redefine_uint == true)
	dgtKey->step_flag = false;
	buttonNumStep();
	dgtKey->nowStrNum = 0;
	if((int64_t)((pubNumKey->set_value - pubNumKey->set_step * encode_index) * 1e7f + 0.5f) >= (int64_t)(pubNumKey->set_min_value * 1e7f + 0.5f))
//	if(pubNumKey->set_value - pubNumKey->set_step * encode_index >= pubNumKey->set_min_value)
	{
		pubNumKey->set_value = pubNumKey->set_value - pubNumKey->set_step * encode_index;
	}
	bool chged_flag = false;
	pubNumKey->set_step = CheckStepIsLegitimateForModuFreq(pubNumKey->set_value,pubNumKey->set_step,false,&chged_flag);
	pubNumKey->set_value = RoundForModuFreq(pubNumKey->set_value);


	if(pubNumKey->set_value < pubNumKey->set_min_value)
	{
		pubNumKey->set_value = pubNumKey->set_min_value;
	}



//	snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%%d.%df",pubNumKey->data_accuracy.interger_long,pubNumKey->data_accuracy.decimal_long);
	snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
	snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,pubNumKey->set_value);
	setObjPosNum(&numStyle,dgtKey->bufstrtemp);
	memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
	memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
	pubNumKey->set_value_fun(2);
	if(pubNumKey->enableDisStr == true)
	{
		if(display_str_obj != NULL)
		{
			lv_obj_del(display_str_obj);
			display_str_obj = NULL;
		}
	}
	dgtKey->enter_flag = true;
	return 0;
}
/*
 * 该函数唯一的作用是用于接收机通过加减按键切换频段时，数字按键的恢复
 */
void numKey_addSubMenuButtonReturnOnly(void)
{
	ReturnButtonColor();
	if(pubNumKey->data_redefine_uint == true)
	buttonNumStep();
	dgtKey->nowStrNum = 0;
	snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
	snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,pubNumKey->set_value);
	setObjPosNum(&numStyle,dgtKey->bufstrtemp);
	memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
	memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
	dgtKey->enter_flag = true;
	refreshAddSubButton();
}
static int numSymbol(void * param)
{
	if((pubNumKey->data_redefine_uint == false)  && (pubNumKey->data_symbol = true) && (dgtKey->step_flag == false))
	{
		if(dgtKey->bufstrtemp[0] !='-')
		{
			snprintf(dgtKey->bufstr,PUBBUFSIZE,"-%s",dgtKey->bufstrtemp);
		}
		else
		{
			snprintf(dgtKey->bufstr,PUBBUFSIZE,"%s",dgtKey->bufstrtemp+1);
		}
		snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,"%s",dgtKey->bufstr);
		setObjPosStr(&strStyle,dgtKey->bufstr,false);
	}
	return 0;
}

static int numStep(void * param)
{
	if(dgtKey->step_flag  == false)
	{
		dgtKey->step_flag  = true;
		dgtKey->str_flag  = false;
		dgtKey->nowStrNum = 0;
		memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
		memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
		setObjPosStr(&stepStyle,dgtKey->bufstr,true);
		buttonNumStep();
	}
	return 0;
}
static int numStepMult10(void * param)
{
	dgtKey->step_flag  = true;
	dgtKey->str_flag  = false;
	dgtKey->enter_flag = false;
	double step_temp = pubNumKey->set_step;
	pubNumKey->set_step = pubNumKey->set_step * 10;
	if(pubNumKey->set_step > pubNumKey->set_max_value)
	{
		pubNumKey->set_step = step_temp;
	}
	double temp = pubNumKey->set_step;
	if((pubNumKey->align_style == 12) || (pubNumKey->align_style == 23)|| (pubNumKey->align_style == 21))
	{
		temp = temp * 1e3;
//		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%%d.%df",pubNumKey->data_accuracy.interger_long,pubNumKey->data_accuracy.decimal_long - 3);
		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long - 3);
	}
	else
	{
//		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%%d.%df",pubNumKey->data_accuracy.interger_long,pubNumKey->data_accuracy.decimal_long);
		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
	}
	snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,temp);
	setObjPosStr(&stepStyle,dgtKey->bufstrtemp,true);

	memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));

	if(pubNumKey->dgt_refresh_step != NULL)
	{
		pubNumKey->dgt_refresh_step();
	}

	if(pubNumKey->align_style == 23)
	{
		autoStep_flag = false;
	}
//	memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
	return 0;
}
//专门为校准晶振设计的步进
static int VcoNumStepCustom1(void * param)
{
	pubNumKey->set_step = 1;
	return 0;
}
static int VcoNumStepCustom5(void * param)
{
	pubNumKey->set_step = 5;
	return 0;
}
static int VcoNumStepCustom10(void * param)
{
	pubNumKey->set_step = 10;
	return 0;
}

static int numStepDivi10(void * param)
{
	dgtKey->step_flag  = true;
	dgtKey->str_flag  = false;
	dgtKey->enter_flag = false;

	pubNumKey->set_step = pubNumKey->set_step / 10;

	double min_step = 1.0/powf(10,pubNumKey->data_accuracy.decimal_long);
//	float max_step = powf(10,pubNumKey->data_accuracy.interger_long);
//	printf_str("min_step = %f\n",min_step);
//	if(setValue > max_step)
//	{
//		warning("step error");
////		printf_str("max_range= %s max_step = %f\n",dgtKey->bufstrtemp,max_step);
//		setValue = max_step;
//	}
//	else
	if((uint64_t)(pubNumKey->set_step * 1e6 + 0.5) < (uint64_t)(min_step * 1e6 + 0.5))
	{
		warning("step error");
//		printf_str("min_range\n");
		pubNumKey->set_step = min_step;
	}


//	if(pubNumKey->data_accuracy.decimal_long == 0)
//	{
//		if(pubNumKey->set_step <= 1)
//		{
//			pubNumKey->set_step = 1;
//		}
//	}
//	else
//	{
//		uint8_t po = pubNumKey->data_accuracy.decimal_long;
//		double te = 1.0 * pow(10,po*-1);
//		if(pubNumKey->set_step <= te)
//		{
//			pubNumKey->set_step = te;
//		}
//	}


//	if(pubNumKey->align_style != 12)
//	{

//	}
//	else
//	{
//		if(pubNumKey->set_step <= 0.001)
//		{
//			pubNumKey->set_step = 0.001;
//		}
//	}
//	if(pubNumKey->set_step < pubNumKey->set_min_value)
//	{
//		pubNumKey->set_step = temp;
//	}
	double temp = pubNumKey->set_step;
	if((pubNumKey->align_style == 12) || (pubNumKey->align_style == 21)|| (pubNumKey->align_style == 23))
	{
		temp = temp * 1e3;
//		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%%d.%df",pubNumKey->data_accuracy.interger_long,pubNumKey->data_accuracy.decimal_long - 3);
		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long - 3);
	}
	else
	{
//		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%%d.%df",pubNumKey->data_accuracy.interger_long,pubNumKey->data_accuracy.decimal_long);
		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
	}

	snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,temp);
	setObjPosStr(&stepStyle,dgtKey->bufstrtemp,true);

	memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
//	memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
	if(pubNumKey->dgt_refresh_step != NULL)
	{
		pubNumKey->dgt_refresh_step();
	}

	if(pubNumKey->align_style == 23)
	{
		autoStep_flag = false;
	}
	return 0;
}
static void pubModifybutton(configmenunode* node,char* chart,\
		int (*shortdownfun)(void* param))
{
	node->text = chart;
	node->shortdownfun = shortdownfun;
	node->longdownfun = NULL;
}
static void buttonSymbol(void)
{
	if(pubNumKey->align_style == 17)
	{
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key1,"--",NULL);
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key2,"--",NULL);
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key3,"--",NULL);
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key4,"Hz",enterHz);
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key5,pub_lang_delete[str_config.en_lan][APP_CONFIG_NAME],strDelete);
	}
	else
	{
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key1,"GHz",enterGHz);
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key2,"MHz",enterMHz);
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key3,"kHz",enterKHz);
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key4,"Hz",enterHz);
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key5,pub_lang_delete[str_config.en_lan][APP_CONFIG_NAME],strDelete);
	}

}
static int numKeyBack(void * param)
{
	dgtKey->enter_flag = true;
	dgtKey->str_flag = false;
	if(pubNumKey->align_style == 16)
	{
		dgtKey->exit_flag = true;
	}
	pubNumKey_enter();
	return 0;
}
static int numKeyStepBack(void * param)
{
	numKeyBack(param);

	if(pubNumKey->align_style == 16)
	{
		if(pubNumKey->dgt_stepBack_otherSet != NULL)
		{
			pubNumKey->dgt_stepBack_otherSet();
		}
	}
	pubNumKey_enter();
	return 0;
}
static int NumRoundToSetValue(void * param)
{
	isEnter_flag = 11;
	dgtKey->nowStrNum = 0;
//	printf_str("pubNumKey->set_value = %f\n",pubNumKey->set_value);
	double setValue = pubNumKey->set_value;
	double setStep = pubNumKey->set_step;
//	setStep = ((int64_t)(setStep * pow(10,6)+0.5))/pow(10,6);
//	printf_str("pubNumKey->set_step = %lf,setStep = %lf\n",pubNumKey->set_step,setStep);

//	int64_t decStep = (int64_t)((setStep - (int32_t)setStep)*pow(10,6)+0.5);
//	printf_str("decStep = %d\n",decStep);
//	int stepi = 0;
//	for(stepi = 0;stepi < 7;stepi++)
//	{
//		if(decStep < 1)
//		{
//			break;
//		}
//		else
//		{
//			decStep = decStep / 10;
//		}
//	}
//	if(stepi != 0)
//	stepi = 8 - stepi;

	int64_t decStep = (int64_t)(setStep * pow(10,6)+0.5);
	int stepi = 0;
	for(stepi = 0;stepi < 11;stepi++)
	{
		if(decStep % 10 > 0)break;
		decStep /= 10;
	}
	stepi = 6 - stepi;
	int64_t value_temp = 0;
	if(setValue >= 0)
		value_temp = (int64_t)(setValue * pow(10,stepi)+0.5);
	else
		value_temp = (int64_t)(setValue * pow(10,stepi)-0.5);
	pubNumKey->set_value = (double)value_temp/(pow(10,stepi));

	snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
	snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,pubNumKey->set_value);
	setObjPosNum(&numStyle,dgtKey->bufstrtemp);
	memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
	memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
	pubNumKey->set_value_fun(2);
	if(pubNumKey->enableDisStr == true)
	{
		if(display_str_obj != NULL)
		{
			lv_obj_del(display_str_obj);
			display_str_obj = NULL;
		}
	}
	dgtKey->enter_flag = true;
	ReturnButtonColor();

	printf_str("stepi = %d\n",stepi);
	printf_str("pubNumKey->set_value = %f\n",pubNumKey->set_value);
	return 0;
}
static void buttonNumStep(void)
{
	if(pubNumKey->data_symbol == true)
	{
//		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key1,"×10",numStepMult10);
//		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key2,"÷10",numStepDivi10);
		if(dgtKey->step_flag == true)
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key1,"--",NULL);
		else
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key1,"+/-",numSymbol);
		if(dgtKey->step_flag == true)
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key2,"--",NULL);
		else
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key2,pub_lang_step[str_config.en_lan][APP_CONFIG_NAME],numStep);
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key3,pub_lang_delete[str_config.en_lan][APP_CONFIG_NAME],strDelete);
		if(dgtKey->step_flag == true)
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key4,"--",NULL);
		else
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key4,pub_lang_round[str_config.en_lan][APP_CONFIG_NAME],NumRoundToSetValue);
	}
	else
	{
		if((pubNumKey->align_style == 13) || (pubNumKey->align_style == 9))
		{
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key1,"--",NULL);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key2,"--",NULL);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key3,"--",NULL);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key4,pub_lang_delete[str_config.en_lan][APP_CONFIG_NAME],strDelete);
		}
		else if((pubNumKey->align_style == 14) || (pubNumKey->align_style == 16)
				|| (pubNumKey->align_style == 40))
		{
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key1,"--",NULL);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key2,pub_lang_round[str_config.en_lan][APP_CONFIG_NAME],NumRoundToSetValue);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key3,pub_lang_step[str_config.en_lan][APP_CONFIG_NAME],numStep);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key4,pub_lang_delete[str_config.en_lan][APP_CONFIG_NAME],strDelete);
		}
		else if(pubNumKey->align_style == 17)
		{
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key1,"--",NULL);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key2,"--",NULL);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key3,pub_lang_step[str_config.en_lan][APP_CONFIG_NAME],numStep);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key4,pub_lang_delete[str_config.en_lan][APP_CONFIG_NAME],strDelete);
		}
		else if((pubNumKey->align_style == 5) || (pubNumKey->align_style == 7) )
		{
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key1,"×10",numStepMult10);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key2,"÷10",numStepDivi10);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key3,pub_lang_step[str_config.en_lan][APP_CONFIG_NAME],numStep);
			if(pubNumKey->fullSpan != NULL)
			{
				pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key4,pub_lang_fullSpan[str_config.en_lan][APP_CONFIG_NAME],pubNumKey->fullSpan);
			}
			else
			{
				pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key4,pub_lang_round[str_config.en_lan][APP_CONFIG_NAME],NumRoundToSetValue);
			}
		}
		else if(pubNumKey->align_style == 22)
		{
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key1,"步进=1",VcoNumStepCustom1);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key2,"步进=5",VcoNumStepCustom5);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key3,"步进=10",VcoNumStepCustom10);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key4,"步进",numStep);
		}
		else
		{
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key1,"×10",numStepMult10);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key2,"÷10",numStepDivi10);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key3,pub_lang_step[str_config.en_lan][APP_CONFIG_NAME],numStep);
			pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key4,pub_lang_round[str_config.en_lan][APP_CONFIG_NAME],NumRoundToSetValue);
		}
	}
	if(dgtKey->step_flag == true)
	{
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key5,pub_lang_back[str_config.en_lan][APP_CONFIG_NAME],numKeyStepBack);
	}
	else
	{
		pubModifybutton(&pubNumKey->Str_pubMainMenuVFO->key5,pub_lang_back[str_config.en_lan][APP_CONFIG_NAME],numKeyBack);
	}
}
static void pubGetStr(char str)
{
	if(dgtKey == NULL)
	{
		pub_numkey_init();
	}
	if(pubNumKey->align_style == 15)
	{
		pubNumKey->dgt_other_set();
	}
	if(pubNumKey->align_style != 15)
	{
//		refreshAddSubButton();
	}
//	change_point(&pubNumKey->pubdgtbtn->Enter.func,(int(*)(void*param))pubNumKey_enter);
	config_menustrinit_any(pubNumKey->pubdgtbtn,&pubNumKey->pubdgtbtn->Enter,KEY_NOR_ENTER_DOWN,(int(*)(void*param))pubNumKey_enter);
//	printf_str("step 1\n");
	if(dgtKey->step_flag == true)
	{
//		printf_str("step 2");
		if(dgtKey->nowStrNum <=pubNumKey->data_accuracy.bufsize_long)
		{
			dgtKey->enter_flag = false;
			dgtKey->nowStrNum = dgtKey->nowStrNum + 1;
			ButtonColor();
			if(pubNumKey->data_redefine_uint == true)
			{
				buttonSymbol();
			}
			else
			{
				buttonNumStep();
			}
			snprintf(dgtKey->bufstr,PUBBUFSIZE,"%s%c",dgtKey->bufstrtemp,str);
			snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,"%s",dgtKey->bufstr);
			setObjPosStr(&stepStyle,dgtKey->bufstr,true);
		}
	}
	else
	{
		if(dgtKey->nowStrNum <=pubNumKey->data_accuracy.bufsize_long)
		{
			dgtKey->enter_flag = true;
			dgtKey->str_flag = true;
			dgtKey->nowStrNum = dgtKey->nowStrNum + 1;
			ButtonColor();
			if(pubNumKey->data_redefine_uint == true)
			{
				buttonSymbol();
			}
			else
			{
				buttonNumStep();
			}
			snprintf(dgtKey->bufstr,PUBBUFSIZE,"%s%c",dgtKey->bufstrtemp,str);
			snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,"%s",dgtKey->bufstr);
			setObjPosStr(&strStyle,dgtKey->bufstr,false);
		}
	}
}
static int strDelete(void * param)
{
	if(dgtKey->str_flag == true)
	{
		if(dgtKey->nowStrNum > 0)
		dgtKey->nowStrNum = dgtKey->nowStrNum - 1;
		int strlennum= strlen(dgtKey->bufstrtemp);
		if(strlennum > 0)dgtKey->bufstrtemp[strlennum-1] = '\0';
		setObjPosStr(&strStyle,dgtKey->bufstrtemp,false);
	}

	if(dgtKey->step_flag == true)
	{
		if(dgtKey->nowStrNum > 0)
		dgtKey->nowStrNum = dgtKey->nowStrNum - 1;
		int strlennum= strlen(dgtKey->bufstrtemp);
		if(strlennum > 0)dgtKey->bufstrtemp[strlennum-1] = '\0';
		setObjPosStr(&stepStyle,dgtKey->bufstrtemp,true);
	}
	return 0;
}
static void refreshAddSubButton(void)
{

	change_point(&pubNumKey->pubdgtbtn->Add.cfun,numAdd);
	change_point(&pubNumKey->pubdgtbtn->Add.func,numAdd);
	change_point(&pubNumKey->pubdgtbtn->Add.longfunc,numAdd);
//	printf_str("numkey add addr=%x\n",&pubNumKey->pubdgtbtn->Add.cfun);
	change_point(&pubNumKey->pubdgtbtn->Sub.cfun,numSub);
	change_point(&pubNumKey->pubdgtbtn->Sub.func,numSub);
	change_point(&pubNumKey->pubdgtbtn->Sub.longfunc,numSub);

//	change_point(&pubNumKey->pubdgtbtn->Add_up.cfun,numAdd);
//	change_point(&pubNumKey->pubdgtbtn->Sub_up.cfun,numSub);

	config_menustrinit_any(pubNumKey->pubdgtbtn,&pubNumKey->pubdgtbtn->Add_up,KEY_ENCODER_UP_FORWARD,numSub_encode);
	config_menustrinit_any(pubNumKey->pubdgtbtn,&pubNumKey->pubdgtbtn->Sub_up,KEY_ENCODER_UP_BACKWARD,  numAdd_encode);

	config_menustrinit_any(pubNumKey->pubdgtbtn,&pubNumKey->pubdgtbtn->Add_front,KEY_ENCODER_USER_FORWARD,numSub_encode);
	config_menustrinit_any(pubNumKey->pubdgtbtn,&pubNumKey->pubdgtbtn->Sub_front,KEY_ENCODER_USER_BACKWARD,numAdd_encode);
}
static void refreashButton(void)
{
	if(pubNumKey->align_style != 15)
	{
		refreshAddSubButton();
		buttonNumStep();
	}
}
extern lv_font_t kcfont30_genp;
static void pub_init_style(void)
{
	lv_style_copy(&display_str_style, &lv_style_plain);//字符串输入时的风格
	display_str_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	display_str_style.body.grad_color = LV_COLOR_MAKE(0x00, 0x86, 0x8B);
	display_str_style.body.main_color = LV_COLOR_MAKE(0x00, 0x86, 0x8B);
	display_str_style.text.font = &kcfont30_genp;

	if(pubNumKey->now_num_style == NULL)
	{
		lv_style_copy(&strStyle, &lv_style_plain);//字符串输入时的风格
		strStyle.text.color = LV_COLOR_MAKE(0xFF, 0x00, 0x00);
		strStyle.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
		strStyle.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
		strStyle.text.letter_space = 2;
		strStyle.text.line_space = 1;
		strStyle.line.width = 1;
		strStyle.body.empty = false;
		strStyle.body.border.opa = LV_OPA_100;
		strStyle.body.border.width = 0;
		strStyle.body.padding.hor = 3;
		strStyle.body.padding.ver = 3;
		strStyle.body.radius = 6;
		strStyle.text.font = pubNumKey->font;

		lv_style_copy(&numStyle, &lv_style_plain);//数字输入时的风格

		numStyle.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
		numStyle.body.grad_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
		numStyle.body.main_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
		numStyle.text.letter_space = 2;
		numStyle.text.line_space = 1;
		numStyle.line.width = 1;
		numStyle.body.empty = false;
		numStyle.body.border.opa = LV_OPA_100;
		numStyle.body.border.width = 0;
		numStyle.body.padding.hor = 3;
		numStyle.body.padding.ver = 3;
		numStyle.body.radius = 6;
		numStyle.text.font = pubNumKey->font;

		lv_style_copy(&numStyleN, &lv_style_plain);//数字输入时的风格取反
		numStyleN.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
		numStyleN.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
		numStyleN.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
		numStyleN.text.letter_space = 2;
		numStyleN.text.line_space = 1;
		numStyleN.line.width = 1;
		numStyleN.body.empty = false;
		numStyleN.body.border.opa = LV_OPA_100;
		numStyleN.body.border.width = 0;
		numStyleN.body.padding.hor = 3;
		numStyleN.body.padding.ver = 3;
		numStyleN.body.radius = 6;
		numStyleN.text.font = pubNumKey->font;

		lv_style_copy(&stepStyle, &lv_style_plain);//步进输入时的风格
		stepStyle.text.color = LV_COLOR_MAKE(0xFF, 0x00, 0x00);
		stepStyle.body.grad_color = LV_COLOR_MAKE(0x00, 0x68, 0x8B);
		stepStyle.body.main_color = LV_COLOR_MAKE(0x00, 0x68, 0x8B);
		stepStyle.text.letter_space = 2;
		stepStyle.text.line_space = 1;
		stepStyle.line.width = 1;
		stepStyle.body.empty = false;
		stepStyle.body.border.opa = LV_OPA_100;
		stepStyle.body.border.width = 0;
		stepStyle.body.padding.hor = 3;
		stepStyle.body.padding.ver = 3;
		stepStyle.body.radius = 6;
		stepStyle.text.font = pubNumKey->font;
	}
	else
	{
		if(pubNumKey->align_style == 15)
		{
			lv_style_copy(&strStyle, pubNumKey->now_num_style);//字符串输入时的风格
			lv_style_copy(&numStyle, pubNumKey->now_num_style);//数字输入时的风格
			lv_style_copy(&numStyleN, pubNumKey->now_num_style);//数字输入时的风格取反
			lv_style_copy(&stepStyle, pubNumKey->now_num_style);//步进输入时的风格
			return;
		}
		lv_style_copy(&strStyle, pubNumKey->now_num_style);//字符串输入时的风格
		strStyle.text.color = LV_COLOR_MAKE(0xFF, 0x00, 0x00);
		if((pubNumKey->align_style != 14) || (pubNumKey->align_style != 15))
		{
			strStyle.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
			strStyle.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
		}

		lv_style_copy(&numStyle, pubNumKey->now_num_style);//数字输入时的风格
		numStyle.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);

		if(pubNumKey->align_style != 14)
		{
			numStyle.body.grad_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
			numStyle.body.main_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
		}
		else
		{
			numStyle.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
		}

		lv_style_copy(&numStyleN, pubNumKey->now_num_style);//数字输入时的风格取反
		numStyleN.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
		if((pubNumKey->align_style != 14)  || (pubNumKey->align_style != 15))
		{
			numStyleN.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
			numStyleN.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
		}
		lv_style_copy(&stepStyle, pubNumKey->now_num_style);//步进输入时的风格
		stepStyle.text.color = LV_COLOR_MAKE(0xFF, 0x00, 0x00);
		stepStyle.body.grad_color = LV_COLOR_MAKE(0x00, 0x68, 0x8B);
		stepStyle.body.main_color = LV_COLOR_MAKE(0x00, 0x68, 0x8B);
	}
    /* Both signs and all five digits must fit during numeric and step entry. */
    if (pubNumKey->align_style == 31) {
        numStyle.text.letter_space = numStyleN.text.letter_space = 0;
        stepStyle.text.letter_space = strStyle.text.letter_space = 0;
    }
}
void pub_numkey_init(void)
{
	if(dgtKey == NULL)
	{
		dgtKey = (pubdgtKey_t*)malloc(sizeof(pubdgtKey_t));
		memset(dgtKey, 0, sizeof(pubdgtKey_t));
	}
	dgtKey_flag = true;
	dgtKey->enter_flag = false;
	dgtKey->symbol_flag = false;
	dgtKey->str_flag = false;
	dgtKey->step_flag = false;
	dgtKey->exit_flag = false;
	dgtKey->nowStrNum = 0;
	memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
	memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
	pub_init_style();
	buttonRefresh();
	pubNumKey_enter();
	pubNumKey->set_value_fun(1);
}
void other_pubnumkey_enterinit(void)
{
	if(dgtKey == NULL)
	{
		dgtKey = (pubdgtKey_t*)malloc(sizeof(pubdgtKey_t));
		memset(dgtKey, 0, sizeof(pubdgtKey_t));
//		printf_str("dgtKey== NULL*****************\r\n");
	}
	else
	{
//		printf_str("dgtKey!= NULL*****************\r\n");
	}

	dgtKey_flag = true;
	dgtKey->enter_flag = false;
	dgtKey->symbol_flag = false;
	dgtKey->str_flag = false;
	dgtKey->step_flag = false;
	dgtKey->exit_flag = false;
	dgtKey->nowStrNum = 0;
//	dgtKey->enter_flag = true;
	memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
	memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
	pub_init_style();
//	if(pubNumKey->align_style != 15)
//	refreshAddSubButton();
	buttonRefresh();
}
int pubNumKey_enter(void)
{
	if(dgtKey == NULL)
	{
		return 0;
	}
//	printf_str("1234->\n");


	ReturnButtonColor();
	printf_str("dgtKey->enter_flag == %d\n",dgtKey->enter_flag);
	if(dgtKey->enter_flag == false)
	{
//		printf_str("1235->\n");
		dgtKey->enter_flag = true;
		if((pubNumKey->align_style == 10)    || (pubNumKey->align_style == 9))
		{
			pubNumKey->select_style = 1;
		}
		refreashButton();
//printf_str("pubNumKey->align_style == %d\n",pubNumKey->align_style);
		if(dgtKey->step_flag == true)
		{
			if((pubNumKey->align_style == 12)|| (pubNumKey->align_style == 21)|| pubNumKey->align_style == 23)
			{
				enterHzStepFun(0.001);
				if(pubNumKey->align_style == 23)
				{
					autoStep_flag = false;
				}
			}
			else
			{
				enterHzStepFun(1.0);
			}
		}
//		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%%d.%df",pubNumKey->data_accuracy.interger_long,pubNumKey->data_accuracy.decimal_long);
		snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
		snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,pubNumKey->set_value);
		setObjPosNum(&numStyle,dgtKey->bufstrtemp);
		memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
		memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
	}
	else
	{
//		printf_str("1236->\n");
		dgtKey->enter_flag = false;
		if(isEnter_flag != 1 && isEnter_flag != 2 && isEnter_flag != 3 && isEnter_flag != 4)
		{
			isEnter_flag = 10;
		}
		if(dgtKey->str_flag == true)
		{
			if((pubNumKey->align_style == 12)|| (pubNumKey->align_style == 21)|| (pubNumKey->align_style == 23))
			{
				enterHzFun(0.001);
			}
			else if(pubNumKey->align_style == 17)
			{
				if(pubNumKey->data_redefine_uint == true)
					enterHzFun(0.000001);
				else
					enterHzFun(1.0);
			}
			else
			{
				enterHzFun(1.0);
			}
		}
		else
		{

			snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
			snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,pubNumKey->set_value);
			setObjPosNum(&numStyleN,dgtKey->bufstrtemp);
			snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%%d.%df",pubNumKey->data_accuracy.interger_long,pubNumKey->data_accuracy.decimal_long);

			memset(dgtKey->bufstr, 0, sizeof(dgtKey->bufstr));
			memset(dgtKey->bufstrtemp, 0, sizeof(dgtKey->bufstrtemp));
			pubexitNumKey();
			pubNumKey->set_value_fun(0);
		}
//		isEnter_flag_temp = isEnter_flag;
		isEnter_flag = 0;
	}
	if(dgtKey != NULL)
	dgtKey->nowStrNum = 0;
	return 0;
}

int pubNumKey_enter_exit(void)
{
//	printf_str("14->\n");
	if(dgtKey == NULL)
	{
		return 0;
	}
//	printf_str("1234->\n");
	if(dgtKey->enter_flag == true || dgtKey->step_flag == true)
	{
		    snprintf(dgtKey->bufstr,PUBBUFSIZE,"%%.%df",pubNumKey->data_accuracy.decimal_long);
			snprintf(dgtKey->bufstrtemp,PUBBUFSIZE,dgtKey->bufstr,pubNumKey->set_value);
			setObjPosNum(&numStyleN,dgtKey->bufstrtemp);
			pubexitNumKey();
	}
	pubNumKey->enableNumUnitBck = false;
	pubNumKey->numUnitBck_obj = NULL;
	pubNumKey->dgt_refresh_step = NULL;
	return 0;
}

uint8_t pubNumKey_isEnter_flag_get(void)
{
	return isEnter_flag;
}
