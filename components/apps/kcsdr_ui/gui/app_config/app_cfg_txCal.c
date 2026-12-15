#include "app_config.h"
#include "app_cfg_common.h"
#include "app_cfg_sysset_basic.h"
#include "../app_interface/app_interface_config.h"
typedef struct {
	/////////////////////basic////////////////////////////////
	lv_style_t bck_top_style;
	lv_obj_t * bck_top_obj;
	lv_obj_t * txt_top_obj;

	lv_style_t bck_style;
	lv_obj_t * bck_obj;
	lv_obj_t * Msg1_obj;
	lv_obj_t * RunMsg_obj;
	lv_obj_t * rateMsg_obj;
	lv_obj_t * progressBar_obj;

	lv_task_t *TxCal_task;
}TxCal_str;

static TxCal_str *TxCal = NULL;
//static bool TxCalExitFlag = false;
/*
typedef struct
{
	 uint8_t port;//(暂定端口1 或者端口2)
	 uint64_t freq;//(Hz)
	 uint8_t status;//如果数据为:0xff,退出校准,0为启动校准,1为正在校准,2为存储校准值;
}itf_rsp_syscal;
*/
static itf_rsp_syscal itfTxRspCal_str = {1,1e9,0xff};
static uint8_t case_status_top = 0;
static uint8_t case_status_run = 0;
static double MAX_PORT1_FREQ = 0;
static double MAX_PORT2_FREQ = 6e3;
static void TxCalAllBut(void);
static int TxCalStart(void * param);
static bool TxCalThread(double freq,uint8_t port, uint8_t status);

int app_cfg_TxCalExit(void * param)
{
//	TxCalExitFlag = true;
	TxCalThread(100.0,1,0xff);

	if(TxCal->TxCal_task != NULL)
	{
		lv_task_del(TxCal->TxCal_task);
		TxCal->TxCal_task = NULL;
	}

	cfg_flag.systxcal_flag  = false;
	lv_obj_del(TxCal->bck_top_obj);
	lv_obj_del(TxCal->bck_obj);
	congifMainMenuVFO();
	cfg_DigitalbuttonInit(&configdigitalbutton);
	free(TxCal);
	TxCal = NULL;
	return 0;
}

void app_cfg_TxCal(void)
{

	TxCal = (TxCal_str*)malloc(sizeof(TxCal_str));
	memset(TxCal, 0, sizeof(TxCal_str));

	lv_style_copy(&TxCal->bck_top_style, &lv_style_plain);//蓝色背景白色字体
	TxCal->bck_top_style.body.main_color=LV_COLOR_MAKE(0x3A, 0x5F, 0xCD);
	TxCal->bck_top_style.body.grad_color=LV_COLOR_MAKE(0x3A, 0x5F, 0xCD);
	TxCal->bck_top_style.text.color=LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);

	lv_style_copy(&TxCal->bck_style, &lv_style_plain);//黑色背景白色字体
	TxCal->bck_style.body.main_color=LV_COLOR_MAKE(0x00, 0x00, 0x00);
	TxCal->bck_style.body.grad_color=LV_COLOR_MAKE(0x00, 0x00, 0x00);
	TxCal->bck_style.text.color=LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);//黑色

	TxCal->bck_style.text.letter_space = 2;
	TxCal->bck_style.text.line_space = 1;
	TxCal->bck_style.line.width = 1;
	TxCal->bck_style.body.empty = false;
	TxCal->bck_style.body.border.opa = LV_OPA_100;
	TxCal->bck_style.body.border.width = 0;
	TxCal->bck_style.body.padding.hor = 4;
	TxCal->bck_style.body.padding.ver = -3;
	TxCal->bck_style.body.radius = 6;
	TxCal->bck_style.body.border.part = LV_BORDER_BOTTOM;


	TxCal->bck_top_obj = lv_obj_create(app_cfg_father_obj_lab,NULL);//创建头
	lv_obj_set_size(TxCal->bck_top_obj, 800, 30);
	lv_obj_set_pos(TxCal->bck_top_obj,0,0);
	lv_obj_set_style(TxCal->bck_top_obj, &TxCal->bck_top_style);
//
	TxCal->txt_top_obj =  lv_label_create(TxCal->bck_top_obj, NULL);
	lv_label_set_text(TxCal->txt_top_obj, config_cp_lan_sys_TxCal[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(TxCal->txt_top_obj, &TxCal->bck_top_style);
	lv_obj_set_pos(TxCal->txt_top_obj, 10 , 4);
//
	TxCal->bck_obj = lv_obj_create(app_cfg_father_obj_lab,NULL);//创建头
	lv_obj_set_size(TxCal->bck_obj, 800, 390);
	lv_obj_set_pos(TxCal->bck_obj,0,30);
	lv_obj_set_style(TxCal->bck_obj, &TxCal->bck_style);
//
	TxCal->Msg1_obj = lv_label_create(TxCal->bck_obj,NULL);//创建提示信息
	lv_label_set_text(TxCal->Msg1_obj, config_cp_lan_sys_TxCal_Msg1[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(TxCal->Msg1_obj, &TxCal->bck_top_style);
	lv_obj_set_pos(TxCal->Msg1_obj, 30 , 40);
	TxCalAllBut();
}

static void TxCalMsgBut(void)
{
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],TxCalStart,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],app_cfg_TxCalExit,NULL);
}
static void TxCalAllBut(void)
{
	TxCalMsgBut();
	config_menustrinit(&configdigitalbutton.Digital0,KEY_NOR_ZERO_DOWN,NULL);
	config_menustrinit(&configdigitalbutton.Digital1,KEY_NOR_ONE_DOWN,NULL);
	config_menustrinit(&configdigitalbutton.Digital2,KEY_NOR_TWO_DOWN,NULL);
	config_menustrinit(&configdigitalbutton.Digital3,KEY_NOR_THREE_DOWN,NULL);
	config_menustrinit(&configdigitalbutton.Digital4,KEY_NOR_FOUR_DOWN,NULL);
	config_menustrinit(&configdigitalbutton.Digital5,KEY_NOR_FIVE_DOWN,NULL);
	config_menustrinit(&configdigitalbutton.Digital6,KEY_NOR_SIX_DOWN,NULL);
	config_menustrinit(&configdigitalbutton.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
	config_menustrinit(&configdigitalbutton.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
	config_menustrinit(&configdigitalbutton.Digital9,KEY_NOR_NINE_DOWN,NULL);
	config_menustrinit(&configdigitalbutton.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
	configdigitalbutton.Digital8.shiftfunc = NULL;//重定义shift 功能
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			NULL,NULL,NULL,NULL);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			NULL,NULL,NULL,NULL);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,NULL);
}
static void TxCalStartObjCreate(void)
{
	TxCal->RunMsg_obj = lv_label_create(TxCal->bck_obj,NULL);//创建提示信息
	lv_label_set_text(TxCal->RunMsg_obj, config_cp_lan_sys_TxCal_RunMsg1[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(TxCal->RunMsg_obj, &TxCal->bck_top_style);
	lv_obj_set_pos(TxCal->RunMsg_obj, 30 , 40);
	lv_label_set_recolor(TxCal->RunMsg_obj, true);
	char buf[120];
	TxCal->rateMsg_obj = lv_label_create(TxCal->bck_obj, NULL);
	snprintf(buf,120,"%s: " "0" "%%",config_cp_lan_sys_updataRate[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(TxCal->rateMsg_obj,buf);
	lv_obj_set_pos(TxCal->rateMsg_obj, 40 , 170);

	TxCal->progressBar_obj = lv_bar_create(TxCal->bck_obj, NULL);
	lv_obj_set_size(TxCal->progressBar_obj, 700, 30);
	lv_bar_set_value(TxCal->progressBar_obj, 0);
	lv_obj_set_pos(TxCal->progressBar_obj, 40 , 200);
}

//#define STEP_1 100.0   //(100MHZ-1000MHz(含),单位（MHz）)
//#define STEP_2 100.0   //(1000MHZ-2000MHz(含))
//#define STEP_3 100.0   //(2000MHZ-3000MHz(含))
//#define STEP_4 100.0   //(3000MHZ-4000MHz(含))
//#define STEP_5 100.0   //(4000MHZ-5000MHz(含))
//#define STEP_6 100.0   //(5000MHZ-6000MHz(含))
//#define STEP_7 100.0   //(6000MHZ-7000MHz(含))
//#define STEP_8 100.0   //(7000MHZ-8000MHz(含))
//#define STEP_9 100.0   //(8000MHZ-9000MHz(含))
//#define STEP_10 100.0   //(9000MHZ-10000MHz(含))
//#define STEP_10_EXT 100.0   //(10000MHZ-10800MHz(含))
//#define STEP_11 100.0   //(10000MHZ-11000MHz(含))
//#define STEP_12 100.0   //(11000MHZ-12000MHz(含))
//#define STEP_13 100.0   //(12000MHZ-13000MHz(含))
//#define STEP_14 100.0   //(13000MHZ-14000MHz(含))
//#define STEP_15 100.0   //(14000MHZ-15000MHz(含))
//#define STEP_16 100.0   //(15000MHZ-16000MHz(含))
//#define STEP_17 100.0   //(16000MHZ-17000MHz(含))
//#define STEP_18 100.0   //(17000MHZ-18000MHz(含))
//#define STEP_18_EXT 100.0   //(18000MHZ-18600MHz(含))

const float CAL_STEP[24] = {100,100,100,100,100,100,
		 	 	 	 	 	 100,100,100,100,100,100,
							 100,100,100,100,100,100,
							 100,100,100,100,100,100};

////status :如果数据为:0xff,退出校准,0为启动校准,1为正在校准,2为存储校准值;
static bool TxCalThread(double freq,uint8_t port, uint8_t status)
{
	//char *  itf_set_syscal_txrsp(itf_rsp_syscal cal_cmd)
	itfTxRspCal_str.freq = (uint64_t)(freq*1e6 + 0.5);
	itfTxRspCal_str.port = port;
	itfTxRspCal_str.status = status;
	printf_str("freq = %ld,port = %d",itfTxRspCal_str.freq,itfTxRspCal_str.port);
	char * str = itf_set_syscal_txrsp(itfTxRspCal_str);
	if(str != NULL)
	{
		char buf[120];
		snprintf(buf,120,"#FF0000 %s:%s#",config_cp_lan_sys_Error[str_config.en_lan][APP_CONFIG_NAME],str);
		lv_label_set_text(TxCal->RunMsg_obj,buf);
		return false;
	}
	else
	{
		return true;
	}
}
static void TxCalBarRefresh(double freq,uint8_t port)
{
	uint8_t rate = 0;
	if((get_ct_ver_rf_status() == RB_V_4G) || (get_ct_ver_rf_status() == RB_V_4G_V) || get_ct_ver_rf_status() == RB_V_43G)
	{
		rate = (uint8_t)(freq/MAX_PORT1_FREQ*100+0.5);
	}
	else
	{
		if(port == 2)
		{
			rate = (uint8_t)(freq/MAX_PORT2_FREQ * 100 + 0.5)/2;
			rate += 50;
		}
		else
		{
			rate = (uint8_t)(freq/MAX_PORT1_FREQ*100+0.5)/2;
		}
	}

//	printf_str("rate = %d",rate);
	lv_bar_set_value(TxCal->progressBar_obj, rate);
	char buf[120];
	snprintf(buf,120,"%s: " "%d" "%%",config_cp_lan_sys_updataRate[str_config.en_lan][APP_CONFIG_NAME],rate);
	lv_label_set_text(TxCal->rateMsg_obj,buf);
}

static double freq = 0.0;
static uint8_t TxCal_taskRun(void)
{
	bool flag = true;
	switch(case_status_run)
	{
		case 0:{
				if(freq < MAX_PORT1_FREQ) //校准的是发射端口
				{
					if(freq < 10)
					{
						freq += 1;
						flag = TxCalThread(freq,1,1);
						case_status_run = 0;
					}
					else if(freq < 100)
					{
						freq += 10;
						flag = TxCalThread(freq,1,1);
						case_status_run = 0;
					}
					else
					{
						int m = freq/1000;
						freq += CAL_STEP[m];
						flag = TxCalThread(freq,1,1);
						case_status_run = 0;
					}
				}
				else
				{
					if((get_ct_ver_rf_status() == RB_V_4G) || (get_ct_ver_rf_status() == RB_V_4G_V) || get_ct_ver_rf_status() == RB_V_43G)//4G版本或者6G 版本
					{
						flag = TxCalThread(freq,1,2);
						case_status_run = 2;
					}
					else
					{
						freq = 70.0;
						flag = TxCalThread(freq,1,2);
						flag = TxCalThread(freq,2,0);
						case_status_run = 1;
					}
				}
				break;
			}
		case 1 :{
			if(freq < MAX_PORT2_FREQ)
			{
				if(freq < 100)
				{
					freq += 10;
					flag = TxCalThread(freq,2,1);
					case_status_run = 1;
				}
				else
				{
					int m = freq/1000;
					freq += CAL_STEP[m];
					flag = TxCalThread(freq,2,1);
					case_status_run = 1;
				}

			}
			else
			{
//				freq = 0.0;
				flag = TxCalThread(freq,2,2);
				case_status_run = 2;
			}
			break;
		}
		case 2:{
			freq = 0.0;
			return 1;
		}
	}
	if(flag == false)
	{
		return 2;
	}
	if(case_status_run < 1)
		TxCalBarRefresh(freq,1);
	else
		TxCalBarRefresh(freq,2);
	return 0;
}

static void TxCal_task(void *paramter)
{
//	while(TxCalExitFlag == false)
//	{
		switch(case_status_top)
			{
				case 0:{//wait
					case_status_top = 3;//go run
					break;
				}
				case 1:{//success
					char buf[120];
					snprintf(buf,120,"#00FF00 %s!!#",config_cp_lan_sys_success[str_config.en_lan][APP_CONFIG_NAME]);
					lv_label_set_text(TxCal->RunMsg_obj,buf);
//					TxCalExitFlag = true;
						break;
				}
				case 2:{//error
//					TxCalExitFlag = true;
					break;
				}
				case 3:{//run
					uint8_t status = TxCal_taskRun();
					if(status == 2)
					{
						case_status_top = 2;
					}
					else if(status == 1)
					{
						case_status_top = 1;
					}
					else
					{
						case_status_top = 3;
					}
					break;
				}
			}
}
static void TxCalRunMenuBut(void)
{
	config_Modifybutton(&Str_configMainMenuVFO.key1,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],app_cfg_TxCalExit,NULL);
}
static void GetMaxPort_Freq(void)
{

	if(get_ct_ver_rf_status() == RB_V_Close_Beta1)
	{
		MAX_PORT1_FREQ = 6e3;
	}
	else if(get_ct_ver_rf_status() == RB_V_Close_Beta2)
	{
		MAX_PORT1_FREQ = 6e3;
	}
	else if(get_ct_ver_rf_status() == RB_V_10_8G)
	{
		MAX_PORT1_FREQ = 12.4e3;
		if(KC908FreqRange.TX_PORT1_MAXFREQ <= 6050)
			MAX_PORT1_FREQ = 6e3;
	}
	else if(get_ct_ver_rf_status() == RB_V_18_6G_TYPE1)
	{
		MAX_PORT1_FREQ = 18.6e3;
	}
	else if(get_ct_ver_rf_status() == RB_V_18_6G_TYPE2)
	{
		MAX_PORT1_FREQ = 18.6e3;
	}
	else if(get_ct_ver_rf_status() == RB_V_4G)
	{
		MAX_PORT1_FREQ = 4.3e3;
		MAX_PORT2_FREQ = 4.3e3;
	}
	else if(get_ct_ver_rf_status() == RB_V_43G)
	{
		MAX_PORT1_FREQ = 6e3;
		MAX_PORT2_FREQ = 43e3;
	}
	else
	{
		MAX_PORT1_FREQ = 6e3;
	}

	if(get_ct_ver_rf_status_real() == RB_V_4G_V)
	{
		MAX_PORT1_FREQ = 6e3;
		MAX_PORT2_FREQ = 6e3;
	}
}
static int TxCalStart(void * param)
{
	int enum_data=0;
	runstopfun(&enum_data);

	lv_obj_del(TxCal->Msg1_obj);
	TxCalStartObjCreate();
	TxCalRunMenuBut();
	GetMaxPort_Freq();
	case_status_top = 0;
	case_status_run = 0;
//	TxCalExitFlag = false;
	freq = 0.0;
	TxCalThread(freq,1,0);
//	TxCal_task(NULL);
	TxCal->TxCal_task=lv_task_create(TxCal_task, 2, LV_TASK_PRIO_HIGH, NULL);
	return 0;
}
