/*
 * app_interferometer.c
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */


#include "app_interferometer.h"
#include "../app_config/app_config.h"
#include <stdio.h>
#include "app_itfomt_basic.h"
#include "app_itfomt_common.h"
#include "app_itfomt_init_value.h"
#include "pthread.h"
#include "unistd.h"

//float itfomt_max_center = 6000.0;

extern str_delresapp delresappfun;
extern int runstopfun(void *parm);//
extern itfomt_basic_t * itfomt_basic;

bool itfomt_thread_runStop_flag = false;

interferometerStr str_interferometer;
/**
 * @brief app_config language
 */

itfomt_init_str_t *itfomt_init_str = NULL;
__configmenubar itfomtMainMenu;

__strdigitalbatton itfomtDgtBtn;

configmenugroupnode itfomtMainMenuVFO;
extern __modebasicparamset modebasicparamset;
extern itfomtSaveValue_t itfomtSaveValue;
extern itfomt_spec_basic_t * itfomt_spec_bsc;

static const char *cp_lan[LANGUAGE_COUNT][APP_INTERFEROMETER_LAN_COUNT] =
{
	/// English
	{"Correlator"},
	/// Chinese simplified
	{"比较仪"},
	/// Chinese traditional
	{"--"},

///// English
//	{"--"},
//	/// Chinese simplified
//	{"--"},
//	/// Chinese traditional
//	{"--"},
};
static const char *cp_lan_null[LANGUAGE_COUNT][APP_INTERFEROMETER_LAN_COUNT] =
{
/// English
	{"--"},
	/// Chinese simplified
	{"--"},
	/// Chinese traditional
	{"--"},
};

app_interferometerFuncStr strfunc_app_interferometer;
//float itfomt_fft_AbsdataTemp[ITFOMTFFTBUF_LEN];
//
//int  itfomt_exit_runstop_flag = 1;
//bool itfomt_run_stop_flag_all = true;

static menuStr str_modeMenu;
int interferometer_init(void * param);
static bool interferometer_exit(void * param);
static void itfomtBtnRamInit(__configmenubar* menu);
static void itfomtMenuBasicSet(void);
static void itfomtMenuBasicSet_spec(void);
void itfomtInitButton(void);
static int itfomtModuMenu(void * param);
static void refreshRef_port(void);
static void itfomtInitButton_list(void);
extern void SetShiftModefun(int (*fun)(void*));
static  int itfomtRefPortChg(void * param);
extern int itfomtRefPortChg_Spec(void * param);
//static bool enter_itfomt_refport_set = false;
static void app_interferometer_disInit(void)
{
	str_interferometer.en_theme = strfunc_app_config.getTheme();
	str_interferometer.en_lan = strfunc_app_config.getLanguage();
	userrunmode(cp_lan[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
}


void app_itfomt_check_is_use(void)
{
	if(get_ct_ver_rf_status() == RB_V_4G || get_ct_ver_rf_status() == RB_V_43G)
	{
		str_modeMenu.pi8_text = cp_lan_null[str_interferometer.en_lan][APP_INTERFEROMETER_NAME];
	}
	else
	{
		str_modeMenu.pi8_text = cp_lan[str_interferometer.en_lan][APP_INTERFEROMETER_NAME];
	}
}
static void app_interferometer_menuInit(void)
{
	str_modeMenu.func = interferometer_init;
	str_modeMenu.u16_keyBind = KEY_NOR_F4_DOWN;
	app_itfomt_check_is_use();
}
void app_itfomt_top_menu_lan_update(void)
{
	str_interferometer.en_theme = strfunc_app_config.getTheme();
	str_interferometer.en_lan = strfunc_app_config.getLanguage();
	app_itfomt_check_is_use();
}
static void app_itfomt_father_bck_crt(void)
{
	itfomt_init_str->app_itfomt_father_obj=lv_obj_create(lv_scr_act(), NULL);//创建背景
	lv_obj_set_size(itfomt_init_str->app_itfomt_father_obj, 800, 420);
	lv_obj_set_pos(itfomt_init_str->app_itfomt_father_obj,0,30);

	lv_style_copy(&itfomt_init_str->app_itfomt_father_obj_style, &lv_style_plain);
	itfomt_init_str->app_itfomt_father_obj_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	itfomt_init_str->app_itfomt_father_obj_style.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	itfomt_init_str->app_itfomt_father_obj_style.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	lv_obj_set_style(itfomt_init_str->app_itfomt_father_obj, &itfomt_init_str->app_itfomt_father_obj_style);
}
bool itfomtFindID(itfomtIDenum itfomtID)
{
	int flag = 0;
	for(int i = 0; i <  itfomt_other;i++)//查找对应的ID
		{
			if(itfomt_basic->itfomtlist_now_ptr->itfomtID == itfomtID)
			{
				flag = 1;
				break;
			}
			else
			{
				itfomt_basic->itfomtlist_now_ptr = itfomt_basic->itfomtlist_now_ptr->prev;
			}
		}
	if(flag == 1)
	{
		return true;
	}
	else
	{
		return false;
	}
}
void itfomtReturnButtonColor(void)
{
	itfomtMainMenu.button1->background_color_index = 0;
	itfomtMainMenu.button2->background_color_index = 0;
	itfomtMainMenu.button3->background_color_index = 0;
	itfomtMainMenu.button4->background_color_index = 0;
	itfomtMainMenu.button5->background_color_index = 0;
}
void itfomtFind(itfomtIDenum itfomtID,void * param)
{
	itfomtReturnButtonColor();
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopBck, &itfomt_basic->itfomtObjBckTopStyle);//清除之前对象的头的风格
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopLab, &itfomt_basic->itfomtObjBckTopStyle);
	bool flag = false;
	flag = itfomtFindID(itfomtID);
//	printf_str("itfomt_basic->itfomtlist_now_ptr->itfomtID = %d;ID = %d\n",itfomt_basic->itfomtlist_now_ptr->itfomtID,itfomtID);
	if(flag == true)
	{
		pubNumKey_enter_exit();
		itfomt_basic->itfomtlist_now_ptr->funInitNumKey(0);//初始化新的id对象
	}
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopBck, &itfomt_basic->itfomtNowObjBckTopStyle);//设定对应ID 对象的头的风格
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopLab, &itfomt_basic->itfomtNowObjBckTopStyle);
	itfomt_basic->enableManualEnterMenu = true;
}

static int itfomtFindFreq(void *param)
{
	itfomtFind(itfomt_frequency,param);
	return 0;
}


static int itfomtFindLevel(void *param)
{
	itfomtFind(itfomt_amp_shift,param);
	return 0;
}

static int itfomtFindPhase(void *param)
{
	itfomtFind(itfomt_phase_shift,param);
	return 0;
}

static int itfomtFindGain1(void *param)
{
	itfomtFind(itfomt_Gain1,param);
	return 0;
}

static int itfomtFindGain2(void *param)
{
	itfomtFind(itfomt_Gain2,param);
	return 0;
}

static int itfomtFindLevTrig(void *param)
{
	itfomtFind(itfomt_TriggerLev,param);
	return 0;
}

static int itfomtFindBW(void *param)
{
	itfomtFind(itfomt_BW,param);
	return 0;
}
static int itfomtFindAverTimes(void *param)
{
	itfomtFind(itfomt_AverTimes,param);
	return 0;
}

static int itfomtMenuBar(void * param)
{
	menuStr* button;
	configmenunode* menunode;
	struct list_head *pstr_head = itfomtMainMenu.phead;
	struct list_head *pstr_menu = &itfomtMainMenuVFO.key1.str_node;

	 if(pstr_menu == NULL || pstr_head == NULL)
	 {
	 	return 0;
	 }
	for(uint8_t num=0 ;num<5; num++)
	{
		button = list_entry(pstr_head, typeof(*button), str_node);
		menunode = list_entry(pstr_menu,typeof(*menunode),str_node);
		button->func = menunode->shortdownfun;
		button->longfunc = menunode->longdownfun;
		button->pi8_text = menunode->text;
		pstr_head = pstr_head->next;
		pstr_menu = pstr_menu->next;
	}
	return 0;
}


/*
 * runstop
 * true ->run
 * false ->stop
 */
void appitfomt_bsc_thread_runStop(bool runstop)
{
	if(runstop == true)
	{
		if(itfomt_init_str->runstop == true)
		{
			return;
		}
		itfomt_init_str->runstop = true;

//		printf_str("creating thread..........\n");
		if(itfomt_init_str->is_running == false)
		{
			itfomt_init_str->is_running = true;
			if(itfomt_thread_runStop_flag == false)
			{
				pthread_create(&itfomt_init_str->getBscValue_ps,NULL,appitfomt_bsc_get_value,NULL);
//				pthread_detach(itfomt_init_str->getBscValue_ps);

			}
		}
		itfomt_init_str->thread_bsc_value_flag = true;
	}
	else
	{
//		itfomt_init_str->runstop = false;
		void *res;
		itfomt_init_str->runstop = false;
		if(itfomt_init_str->getBscValue_ps)
		{
			pthread_cancel(itfomt_init_str->getBscValue_ps);
			pthread_join(itfomt_init_str->getBscValue_ps,&res);
			itfomt_thread_runStop_flag = false;
			itfomt_init_str->thread_bsc_value_flag = false;
			itfomt_init_str->is_running = false;
		}
	}

}
void appitfomt_pthread_bsc_exit(void)
{
	appitfomt_bsc_thread_runStop(false);
	while(itfomt_init_str->thread_bsc_value_flag == true){usleep(10000);};
}
extern void itfomt_spec_data_refresh(void);
void *appitfomt_bsc_get_value(void *arg)
{
	itfomt_thread_runStop_flag = true;
	while(1)
	{
//		printf_str("itfomt_init_str = %p \n",itfomt_init_str);
		if(itfomt_init_str->runstop == false)
		{
			break;
		}
		if(itfomtSaveValue.itfomt_mode == 0)
		{
			break;
		}
		else if(itfomtSaveValue.itfomt_mode == 1)
		{
			if(itfomt_spec_bsc == NULL)
			{
				break;
			}
			else
			{
				itfomt_spec_data_refresh();
			}
		}

	}
	itfomt_init_str->thread_bsc_value_flag = false;
	itfomt_init_str->is_running = false;
	itfomt_thread_runStop_flag = false;
//	printf_str("exiting thread..........\n");
	return NULL;
}


bool itfomtTaskFlag = false;
bool itfomtTaskFlag_spec = false;
static void app_itfomt_main(void *parameter)
{
	itfomtMenuBar(NULL);
	RunFlag* flag = (RunFlag*)parameter;
	if(*flag == RUN)
	{
		if(itfomtSaveValue.itfomt_mode == 0)
		{
			run_stop_sig();
			if(itfomtTaskFlag == false)
			{
				itf_itfomt_runStop(1);
				run_stop_deal(1);
				appitfomt_bsc_thread_runStop(true);
			}

		}
		else if(itfomtSaveValue.itfomt_mode == 1)
		{
			run_stop_spec();
			if(itfomtTaskFlag_spec == false)
			{
				itf_itfomt_runStop(1);
				run_stop_deal_spec(1);
				appitfomt_bsc_thread_runStop(true);
			}
		}
	}
	else if(*flag == TIMEOUT)
	{
		if(itfomtSaveValue.itfomt_mode == 0)
		{
			if(itfomtTaskFlag == true)
			{
				itf_itfomt_runStop(0);
				run_stop_deal(0);
				appitfomt_bsc_thread_runStop(false);
			}

		}
		else if(itfomtSaveValue.itfomt_mode == 1)
		{
			if(itfomtTaskFlag_spec == true)
			{
				itf_itfomt_runStop(0);
				run_stop_deal_spec(0);
				appitfomt_bsc_thread_runStop(false);
			}
		}
	}
	else
	{
		appCfg_powerOff();
	}

}
static 	str_status_port itfomt_status_port1={
		{
			true,
			false
		},
		{
			true,
			false
		},
	};
static void init_itfomt_port_status(void)
{
	status_port = &itfomt_status_port1;
}


static void itfomt_mode_init(void);
bool nowItfomt_init = false;
extern void itfomtEnter_flagFalse_spec(void);
extern int encode_down_exit(void * param);
int interferometer_init(void * param)
{
	if(get_ct_ver_rf_status() == RB_V_4G  || get_ct_ver_rf_status() == RB_V_43G)
	{
		return 0;
	}
//	return 0;
	if(nowItfomt_init == true)
	{
		strfunc_menuBar.changeHead((struct list_head *)&itfomtMainMenu.phead,MENU_LEV3);
		itfomtBackMainBtn(param);
		if(itfomtSaveValue.itfomt_mode == 1)
		itfomtEnter_flagFalse_spec();
		itfomtReturnButtonColor();
		return 0;
	}

#ifdef USE_FAST_EXIT
	if(CUR_UI_STATUS == INTERFEROMETER)
	{
		strfunc_menuBar.changeHead((struct list_head *)&itfomtMainMenu.phead,MENU_LEV3);
	    return 0;
	}
#endif

#ifdef USE_FAST_EXIT
	if((delresappfun.delappfun != NULL) && (delresappfun.delappfun != interferometer_exit))
	{
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;
	}
#else
	if((delresappfun.delappfun != NULL))
	{
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;
	}
#endif
	app_interferometer_disInit();
	int enum_data=1;
	extern UI_STATUS CUR_UI_STATUS;
	init_itfomt_port_status();
	if(itfomt_init_str == NULL)
	{
		itfomt_init_str = (itfomt_init_str_t *)malloc(sizeof(itfomt_init_str_t));
		memset(itfomt_init_str,0,sizeof(itfomt_init_str_t));
	}
	app_itfomt_father_bck_crt();

	CUR_UI_STATUS = INTERFEROMETER;
	delresappfun.delappfun = interferometer_exit;
	delresappfun.restorefun = (void *)interferometer_init;
	itfomtTaskFlag = false;
	runstopfun(&enum_data);
	itfomtBtnRamInit(&itfomtMainMenu);
	itfomtInitButton_list();
	itfomt_mode_init();
	nowItfomt_init = true;
	encode_down_exit(NULL);
	if(itfomtSaveValue.itfomt_mode == 0)
	{
		itfomtInitButton();
		itfomtMenuBasicSet();
		itfomt_basic_init();
		itfomtItfInitSigMode();
		refreshRef_port();
		SetShiftModefun(itfomtRefPortChg);
	}
	else if(itfomtSaveValue.itfomt_mode == 1)
	{
		itfomtInitButton_spec();
		itfomtMenuBasicSet_spec();
		itfomt_basic_init_spec();
		SetShiftModefun(itfomtRefPortChg_Spec);
	}

//	printf_str("creating thread..........\n");
//	if(itfomt_init_str->is_running == false)
//	{
//		itfomt_init_str->is_running = true;
//		pthread_create(&itfomt_init_str->getBscValue_ps,NULL,appitfomt_bsc_get_value,NULL);
//		pthread_detach(itfomt_init_str->getBscValue_ps);
//	}
	strfunc_appBar.app_func_set((int(*)(void* par))app_itfomt_main);
	itf_itfomt_runStop(1);
	itf_itfomt_mode(itfomtSaveValue.itfomt_mode);
	itfomtReturnButtonColor();
	return 0;
}

static bool interferometer_exit(void * param)
{
//	printf_str("%s\n", __func__);
	appitfomt_pthread_bsc_exit();
	itf_itfomt_runStop(0);
	pubNumKey_enter_exit();
	lv_obj_del(itfomt_init_str->app_itfomt_father_obj);
	free(itfomtMainMenu.button1);
	free(itfomtMainMenu.button2);
	free(itfomtMainMenu.button3);
	free(itfomtMainMenu.button4);
	free(itfomtMainMenu.button5);
	itfomtMainMenu.button1 = NULL;
	itfomtMainMenu.button2 = NULL;
	itfomtMainMenu.button3 = NULL;
	itfomtMainMenu.button4 = NULL;
	itfomtMainMenu.button5 = NULL;
	free(itfomt_init_str);
	itfomt_init_str = NULL;
	if(itfomtSaveValue.itfomt_mode == 0)
	{
		itfomtexitBasic();
	}
	else if(itfomtSaveValue.itfomt_mode == 1)
	{
		itfomtexitBasic_spec();
	}
	SetShiftModefun(NULL);
	nowItfomt_init = false;
	return true;
}
static void itfomt_exit_mode0(void)
{
	lv_obj_del(itfomt_init_str->app_itfomt_father_obj);
	itfomtexitBasic();
	app_itfomt_father_bck_crt();
}

static void itfomt_exit_mode1(void)
{
	lv_obj_del(itfomt_init_str->app_itfomt_father_obj);
	itfomtexitBasic_spec();
	app_itfomt_father_bck_crt();
}


static void itfomtBtnRamInit(__configmenubar* menu)
{
	strfunc_list.head_init(&menu->head);
	if(menu->button1 != NULL) return ;

	if(menu->button1 == NULL) menu->button1 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button1,0,sizeof(menuStr));
	menu->button1->u16_keyBind = KEY_NOR_F1_DOWN;
	menu->button1->u16_longkeyBind = KEY_NOR_F1_LONG;
	menu->button1->u16_shiftkeyBind = KEY_MUX_F1_DOWN;
	strfunc_appBar.add(menu->button1,&menu->head);

	if(menu->button2 == NULL) menu->button2 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button2,0,sizeof(menuStr));
	menu->button2->u16_keyBind = KEY_NOR_F2_DOWN;
	menu->button2->u16_longkeyBind = KEY_NOR_F2_LONG;
	menu->button2->u16_shiftkeyBind = KEY_MUX_F2_DOWN;
	strfunc_appBar.add(menu->button2,&menu->head);

	if(menu->button3 == NULL) menu->button3 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button3,0,sizeof(menuStr));
	menu->button3->u16_keyBind = KEY_NOR_F3_DOWN;
	menu->button3->u16_longkeyBind = KEY_NOR_F3_LONG;
	menu->button3->u16_shiftkeyBind = KEY_MUX_F3_DOWN;
	strfunc_appBar.add(menu->button3,&menu->head);

	if(menu->button4 == NULL) menu->button4 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button4,0,sizeof(menuStr));
	menu->button4->u16_keyBind = KEY_NOR_F4_DOWN;
	menu->button4->u16_longkeyBind = KEY_NOR_F4_LONG;
	menu->button4->u16_shiftkeyBind = KEY_MUX_F4_DOWN;
	strfunc_appBar.add(menu->button4,&menu->head);

	if(menu->button5 == NULL) menu->button5 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button5,0,sizeof(menuStr));
	menu->button5->u16_keyBind = KEY_NOR_F5_DOWN;
	menu->button5->u16_longkeyBind = KEY_NOR_F5_LONG;
	menu->button5->u16_shiftkeyBind = KEY_MUX_F5_DOWN;
	strfunc_appBar.add(menu->button5,&menu->head);
	menu->phead= menu->head.next;

}
void itfomtModifybutton(configmenunode* node,char* chart,\
		int (*shortdownfun)(void* param))
{
	node->text = chart;
	node->shortdownfun = shortdownfun;
	node->longdownfun = NULL;
}
void itfomtMenStrInitOnlyChgFun(menuStr* menu,uint16_t button,int (*fun)(void* param))
{
	menu->func = fun;
	menu->u16_keyBind = button;
	if(button == KEY_NOR_ENTER_DOWN){
		itfomtDgtBtn.enter_up.func = fun;
		itfomtDgtBtn.enter_front.func = fun;
	}
}
void itfomtMenuStrInit(menuStr* menu,uint16_t button,int (*fun)(void* param))
{
	menu->func = fun;
	menu->pi8_text = NULL;
	menu->u16_keyBind = button;
	strfunc_menuBar.add(menu,&itfomtDgtBtn.head);
}
menuStr* itfomt_menustrinit(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,
		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param))
{
	menu->func = fun;
	menu->longfunc = lfun;
	menu->cfun = cfun;
	menu->u16_continue = cbat;
	menu->shiftfunc = sfun;
	menu->pi8_text = NULL;
	menu->u16_keyBind = batton;
	menu->u16_longkeyBind = longbat;
	menu->u16_shiftkeyBind = shiftbat;
	strfunc_menuBar.add(menu,&itfomtDgtBtn.head);
	return menu;
}
void itfomt_menustrinitOnlyChgfun(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,
		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param))
{
	menu->func = fun;
	menu->longfunc = lfun;
	menu->cfun = cfun;
	menu->shiftfunc = sfun;
//	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,itfomtMarkerSubEncode_spec);//sub
//	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,itfomtMarkerAddEncode_spec);//add
	if(batton ==KEY_NOR_SUB_DOWN)
	{
		if(fun == itfomtMarkerSub_spec)
		{
			itfomtDgtBtn.Add_up.func = itfomtMarkerSubEncode_spec;
			itfomtDgtBtn.Add_front.func = itfomtMarkerSubEncode_spec;
		}
		else
		{
			itfomtDgtBtn.Add_up.func = fun;
			itfomtDgtBtn.Add_front.func = fun;
		}
	}
	if(batton == KEY_NOR_ADD_DOWN)
	{
		if(fun == itfomtMarkerAdd_spec )
		{
			itfomtDgtBtn.Sub_up.func = itfomtMarkerAddEncode_spec ;
			itfomtDgtBtn.Sub_front.func = itfomtMarkerAddEncode_spec ;
		}
		else
		{
			itfomtDgtBtn.Sub_up.func = fun;
			itfomtDgtBtn.Sub_front.func = fun;
		}
	}
}

void return_port_color(void)
{
//	itfomtMainMenu.button1->background_color_index = 0;
//	itfomtMainMenu.button2->background_color_index = 0;
	itfomtReturnButtonColor();
}

static int itfomt_base_add(void * param)
{
//	comfastFindMenuExit();//清空正在设置的内容哦
//	comexitNumKey();//退出之前设定的iD对象的所有值
//	printf_str("add");
//	comexit_notfree();
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopBck, &itfomt_basic->itfomtObjBckTopStyle);
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopLab, &itfomt_basic->itfomtObjBckTopStyle);
	itfomt_basic->itfomtlist_now_ptr = itfomt_basic->itfomtlist_now_ptr->next;
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopBck, &itfomt_basic->itfomtNowObjBckTopStyle);
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopLab, &itfomt_basic->itfomtNowObjBckTopStyle);
	itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);
	return 0;
}

static int itfomt_base_sub(void * param)
{
//	comfastFindMenuExit();//清空正在设置的内容哦
//	comexitNumKey();//退出之前设定的iD对象的所有值
//	comexit_notfree();
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopBck, &itfomt_basic->itfomtObjBckTopStyle);
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopLab, &itfomt_basic->itfomtObjBckTopStyle);
	itfomt_basic->itfomtlist_now_ptr = itfomt_basic->itfomtlist_now_ptr->prev;
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopBck, &itfomt_basic->itfomtNowObjBckTopStyle);
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopLab, &itfomt_basic->itfomtNowObjBckTopStyle);
	itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);
	return 0;
}

int itfomtAutoCal_level(void * param)
{
	itfomtSaveValue.SwitchLevelShift_flag = true;
	itf_get_realtime_value(&itfomt_basic->itfomt_realRefresh);
	itfomtSaveValue.level_shift =  - itfomt_basic->itfomt_realRefresh.itfomtRelaLevel;
	snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.level_shift);
	lv_label_set_text(itfomt_basic->itfomtAmpCpstObjnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtAmpCpstObjnum,itfomt_basic->itfomtAmpCpstObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);
	return 0;
}

int itfomtAutoCal_phase(void * param)
{
	itfomtSaveValue.SwitchPhaseShift_flag = true;
	itf_get_realtime_value(&itfomt_basic->itfomt_realRefresh);
	itfomtSaveValue.phase_shift = - itfomt_basic->itfomt_realRefresh.itfomtRelaPhase;
	snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.phase_shift);
	lv_label_set_text(itfomt_basic->itfomtPhaseCpstObjnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtPhaseCpstObjnum,itfomt_basic->itfomtPhaseCpstObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);
	return 0;
}
static int itfomtAutoCalLevPhase(void * param)
{
	itfomtAutoCal_level(param);
	itfomtAutoCal_phase(param);
	return 0;
}

int itfomtswitchLevelShift(void * param)
{
	if(itfomtSaveValue.SwitchLevelShift_flag == false)
	{
		itfomtSaveValue.SwitchLevelShift_flag = true;
		snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.level_shift);
		lv_label_set_text(itfomt_basic->itfomtAmpCpstObjnum,itfomt_basic->basic_buf);
	}
	else
	{
		itfomtSaveValue.SwitchLevelShift_flag = false;
		lv_label_set_text(itfomt_basic->itfomtAmpCpstObjnum,"OFF");
	}
	lv_obj_align(itfomt_basic->itfomtAmpCpstObjnum,itfomt_basic->itfomtAmpCpstObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);
	return 0;
}

int itfomtswitchPhaseShift_init()
{
	if(itfomtSaveValue.SwitchPhaseShift_flag == true)
	{
		snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.phase_shift);
		lv_label_set_text(itfomt_basic->itfomtPhaseCpstObjnum,itfomt_basic->basic_buf);
	}
	else
	{
		lv_label_set_text(itfomt_basic->itfomtPhaseCpstObjnum,"OFF");
	}

	if(itfomtSaveValue.SwitchLevelShift_flag == true)
	{
		snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.level_shift);
		lv_label_set_text(itfomt_basic->itfomtAmpCpstObjnum,itfomt_basic->basic_buf);
	}
	else
	{
		lv_label_set_text(itfomt_basic->itfomtAmpCpstObjnum,"OFF");
	}
	lv_obj_align(itfomt_basic->itfomtPhaseCpstObjnum,itfomt_basic->itfomtPhaseCpstObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);
	lv_obj_align(itfomt_basic->itfomtAmpCpstObjnum,itfomt_basic->itfomtAmpCpstObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);
	return 0;
}

int itfomtswitchPhaseShift(void * param)
{
	if(itfomtSaveValue.SwitchPhaseShift_flag == false)
	{
		itfomtSaveValue.SwitchPhaseShift_flag = true;
		snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.phase_shift);
		lv_label_set_text(itfomt_basic->itfomtPhaseCpstObjnum,itfomt_basic->basic_buf);
	}
	else
	{
		itfomtSaveValue.SwitchPhaseShift_flag = false;
		lv_label_set_text(itfomt_basic->itfomtPhaseCpstObjnum,"OFF");
	}
	lv_obj_align(itfomt_basic->itfomtPhaseCpstObjnum,itfomt_basic->itfomtPhaseCpstObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);
	return 0;
}
static void refreshRef_port(void)
{
	if(itfomtSaveValue.base_port == PORT1)
	{
		lv_label_set_text(itfomt_basic->itfomtPortObjnum,"P1");
//		lv_label_set_text(itfomt_basic->itfomtPortObjBcklab,itfomt_lang_refport[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	}
	else
	{
		lv_label_set_text(itfomt_basic->itfomtPortObjnum,"P2");
//		lv_label_set_text(itfomt_basic->itfomtPortObjBcklab,itfomt_lang_refport2[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	}
	lv_obj_align(itfomt_basic->itfomtPortObjnum,itfomt_basic->itfomtPortObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);
	itf_itfomt_RefPort(itfomtSaveValue.base_port);
}
void refresh_port_color(void)
{
	if(itfomtSaveValue.base_port == PORT1)
	{
		itfomtMainMenu.button1->background_color_index = 2;
		itfomtMainMenu.button2->background_color_index = 0;
	}
	else
	{
		itfomtMainMenu.button1->background_color_index = 0;
		itfomtMainMenu.button2->background_color_index = 2;
	}
}

//static int itfomtRefPort1(void * param)
//{
//
//	itfomtSaveValue.base_port = PORT1;
//	refresh_port_color();
//	itf_itfomt_RefPort(itfomtSaveValue.base_port);
//	lv_label_set_text(itfomt_basic->itfomtPortObjnum,"A");
////	lv_label_set_text(itfomt_basic->itfomtPortObjBcklab,itfomt_lang_refport[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
//	return 0;
//}
//static int itfomtRefPort2(void * param)
//{
//	itfomtSaveValue.base_port = PORT2;
//	refresh_port_color();
//	itf_itfomt_RefPort(itfomtSaveValue.base_port);
//	lv_label_set_text(itfomt_basic->itfomtPortObjnum,"B");
////	lv_label_set_text(itfomt_basic->itfomtPortObjBcklab,itfomt_lang_refport2[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
//	return 0;
//}
static int itfomtRefPortChg(void * param)
{
	if(itfomtSaveValue.base_port == PORT1)
	{
		itfomtSaveValue.base_port = PORT2;
		itf_itfomt_RefPort(itfomtSaveValue.base_port);
		lv_label_set_text(itfomt_basic->itfomtPortObjnum,"P2");
	}
	else if(itfomtSaveValue.base_port == PORT2)
	{
		itfomtSaveValue.base_port = PORT1;
		itf_itfomt_RefPort(itfomtSaveValue.base_port);
		lv_label_set_text(itfomt_basic->itfomtPortObjnum,"P1");
	}
	lv_obj_align(itfomt_basic->itfomtPortObjnum,itfomt_basic->itfomtPortObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);
	return 0;
}
static int itfomtTriggerSwitch(void * param)
{
	if(itfomtSaveValue.triSwi_flag == false)
	{
		itfomtSaveValue.triSwi_flag = true;
		itf_set_itfomt_LevTrigger(itfomtSaveValue.triggerLev,itfomtSaveValue.triSwi_flag,1);
		snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.triggerLev);
		lv_label_set_text(itfomt_basic->itfomtTriggerObjnum,itfomt_basic->basic_buf);
	}
	else
	{
		itfomtSaveValue.triSwi_flag = false;
		itf_set_itfomt_LevTrigger(itfomtSaveValue.triggerLev,itfomtSaveValue.triSwi_flag,1);
		lv_label_set_text(itfomt_basic->itfomtTriggerObjnum,"OFF");
	}
	lv_obj_align(itfomt_basic->itfomtTriggerObjnum,itfomt_basic->itfomtTriggerObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);
	return 0;
}

int itfomtTriggerinit()
{
	if(itfomtSaveValue.triSwi_flag == true)
	{
		itf_set_itfomt_LevTrigger(itfomtSaveValue.triggerLev,itfomtSaveValue.triSwi_flag,1);
		snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.triggerLev);
		lv_label_set_text(itfomt_basic->itfomtTriggerObjnum,itfomt_basic->basic_buf);
	}
	else
	{
		itf_set_itfomt_LevTrigger(itfomtSaveValue.triggerLev,itfomtSaveValue.triSwi_flag,1);
		lv_label_set_text(itfomt_basic->itfomtTriggerObjnum,"OFF");
	}
	lv_obj_align(itfomt_basic->itfomtTriggerObjnum,itfomt_basic->itfomtTriggerObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);
	return 0;
}
static int itfomt_mode1_spec(void * param)
{
	if(itfomtSaveValue.itfomt_mode != 1)
	{
		appitfomt_pthread_bsc_exit();
		itfomt_exit_mode0();
		itfomtSaveValue.itfomt_mode = 1;
		itf_itfomt_mode(itfomtSaveValue.itfomt_mode);
		itfomtBackMainBtn(param);
		itfomt_basic_init_spec();
		appitfomt_bsc_thread_runStop(true);
		SetShiftModefun(itfomtRefPortChg_Spec);
		itfomtReturnButtonColor();
	}

	return 0;
}
static int itfomt_mode0_sig(void * param)
{
	if(itfomtSaveValue.itfomt_mode != 0)
	{
		appitfomt_pthread_bsc_exit();
		itfomt_exit_mode1();
		itfomtSaveValue.itfomt_mode = 0;
		itf_itfomt_mode(itfomtSaveValue.itfomt_mode);
		itfomtBackMainBtn(param);
		itfomt_basic_init();
		itfomtItfInitSigMode();
		refreshRef_port();
		appitfomt_bsc_thread_runStop(true);
		SetShiftModefun(itfomtRefPortChg);
		itfomtReturnButtonColor();
	}
	return 0;
}

static void itfomtModeMenuButColorRefresh(void)
{
	if(itfomtSaveValue.itfomt_mode == 0)
	{
		itfomtMainMenu.button1->background_color_index = 4;
		itfomtMainMenu.button2->background_color_index = 0;
	}
	else
	{
		itfomtMainMenu.button1->background_color_index = 0;
		itfomtMainMenu.button2->background_color_index = 4;
	}

}
static int itfomtModeMenu1(void * param)
{
	itfomtModeMenuButColorRefresh();
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_mode0signal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_mode0_sig);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_mode1signal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_mode1_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtBackMainBtn);
	return 0;
}
static int itfomtCalMenu2(void *param);
static int itfomtPhaseMenu2(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCalMenu2);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_menuAutoCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtAutoCal_phase);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_menuManualCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtFindPhase);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_menuCalSwitch[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtswitchPhaseShift);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
static int itfomtLevelShift(void * param);

static int itfomtCalMenu2(void *param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtBackMainBtn);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_ampCpst[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevelShift);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_phaseCpst[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtPhaseMenu2);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_menuAutoCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtAutoCalLevPhase);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
static int itfomtLevelShift(void * param);
static int itfomtGainMenu4(void * param);
static int itfomtLevelMenu2(void * param);
static int itfomtDbDiv(void * param);

static void itfomtDBDivColor_refresh(uint8_t mode,uint8_t scale)
{
	itfomtReturnButtonColor();
	if(mode == 3)
	{
		if(itfomtSaveValue.dbDivA != itfomtSaveValue.dbDivB)
		{
			return;
		}
	}
	if(scale == 10)
	{
		itfomtMainMenu.button1->background_color_index = 4;
	}
	else if(scale == 5)
	{
		itfomtMainMenu.button2->background_color_index = 4;
	}
	else if(scale == 2)
	{
		itfomtMainMenu.button3->background_color_index = 4;
	}
	else if(scale == 1)
	{
		itfomtMainMenu.button4->background_color_index = 4;
	}
}
static void itfomtdBDivButColorRefresh(uint8_t mode)
{
	if(mode == 1)
	{
		itfomtDBDivColor_refresh(mode,itfomtSaveValue.dbDivA);
	}
	else if(mode == 2)
	{
		itfomtDBDivColor_refresh(mode,itfomtSaveValue.dbDivB);
	}
	else if(mode == 3)
	{
//		if(itfomtSaveValue.RefA_scale_spec == itfomtSaveValue.RefB_scale_spec)
		itfomtDBDivColor_refresh(mode,itfomtSaveValue.dbDivA);
	}
}
static int itfomtRefDBDivA10(void * param)
{
	itfomtSaveValue.dbDivA =10;
	itfomtDBDivColor_refresh(1,10);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	return 0;
}
static int itfomtRefDBDivA05(void * param)
{
	itfomtSaveValue.dbDivA =5;
	itfomtDBDivColor_refresh(1,5);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	return 0;
}
static int itfomtRefDBDivA02(void * param)
{
	itfomtSaveValue.dbDivA =2;
	itfomtDBDivColor_refresh(1,2);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	return 0;
}
static int itfomtRefDBDivA01(void * param)
{
	itfomtSaveValue.dbDivA =1;
	itfomtDBDivColor_refresh(1,1);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	return 0;
}
static int itfomtDbDivA(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtDbDiv);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,"10",itfomtRefDBDivA10);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,"5",itfomtRefDBDivA05);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"2",itfomtRefDBDivA02);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"1",itfomtRefDBDivA01);
	itfomtdBDivButColorRefresh(1);
	return 0;
}
static int itfomtRefDBDivB10(void * param)
{
	itfomtSaveValue.dbDivB =10;
	itfomtDBDivColor_refresh(2,10);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	return 0;
}
static int itfomtRefDBDivB05(void * param)
{
	itfomtSaveValue.dbDivB =5;
	itfomtDBDivColor_refresh(2,5);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	return 0;
}
static int itfomtRefDBDivB02(void * param)
{
	itfomtSaveValue.dbDivB =2;
	itfomtDBDivColor_refresh(2,2);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	return 0;
}
static int itfomtRefDBDivB01(void * param)
{
	itfomtSaveValue.dbDivB =1;
	itfomtDBDivColor_refresh(2,1);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	return 0;
}
static int itfomtDbDivB(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtDbDiv);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,"10",itfomtRefDBDivB10);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,"5",itfomtRefDBDivB05);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"2",itfomtRefDBDivB02);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"1",itfomtRefDBDivB01);
	itfomtdBDivButColorRefresh(2);
	return 0;
}
static int itfomtRefDBDivAB10(void * param)
{
	itfomtSaveValue.dbDivA =10;
	itfomtSaveValue.dbDivB =10;
	itfomtDBDivColor_refresh(3,10);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	return 0;
}
static int itfomtRefDBDivAB05(void * param)
{
	itfomtSaveValue.dbDivA =5;
	itfomtSaveValue.dbDivB =5;
	itfomtDBDivColor_refresh(3,5);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	return 0;
}
static int itfomtRefDBDivAB02(void * param)
{
	itfomtSaveValue.dbDivA =2;
	itfomtSaveValue.dbDivB =2;
	itfomtDBDivColor_refresh(3,2);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	return 0;
}
static int itfomtRefDBDivAB01(void * param)
{
	itfomtSaveValue.dbDivA =1;
	itfomtSaveValue.dbDivB =1;
	itfomtDBDivColor_refresh(3,1);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	return 0;
}
static int itfomtDbDivAB(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtDbDiv);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,"10",itfomtRefDBDivAB10);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,"5",itfomtRefDBDivAB05);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"2",itfomtRefDBDivAB02);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"1",itfomtRefDBDivAB01);
	itfomtdBDivButColorRefresh(3);
	return 0;
}
static int itfomtDbDiv(void * param)
{
	itfomtReturnButtonColor();
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevelMenu2);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_scaleAB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtDbDivAB);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_scaleA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtDbDivA);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_scaleB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtDbDivB);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
static int itfomtLevelMenu2(void * param)
{
	itfomtReturnButtonColor();
//	itfomtMainMenu.button1->background_color_index = 0;
//	itfomtMainMenu.button2->background_color_index = 0;
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtBackMainBtn);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_refLev[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtGainMenu4);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_db_div[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtDbDiv);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_ampCpst[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevelShift);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
static int itfomtLevelShift(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCalMenu2);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_menuAutoCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtAutoCal_level);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_menuManualCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtFindLevel);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_menuCalSwitch[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtswitchLevelShift);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}

static int itfomtTriggerMenu3(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtBackMainBtn);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_trigger_switch[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtTriggerSwitch);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_leveltrigger[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtFindLevTrig);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
static int itfomtGainMenu4(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevelMenu2);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_RefA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtFindGain1);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_RefB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtFindGain2);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
static int itfomtModuMenu_graphic(void * param);
static int itfomtTraceMenu4(void * param)
{
	itfomtReturnButtonColor();
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtBackMainBtn);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_Average[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtFindAverTimes);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_Graphic[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtModuMenu_graphic);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,NULL_LAN[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],NULL);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
int itfomtRefPortMenu5(void * param)
{
	itfomtRefPortChg(param);
//	enter_itfomt_refport_set = true;
//	refresh_port_color();
//	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtBackMainBtn);
//	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_gain_port1[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtRefPort1);
//	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_gain_port2[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtRefPort2);
//	itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
//	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
extern void itfomtGraphicBuColorRefresh(void);
static int itfomtModuMenu_graphic(void * param)
{
	itfomtGraphicBuColorRefresh();
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtTraceMenu4);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_menuPhase[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],menuPhase_init);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_dir[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],menudir_init);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}

static int itfomtModuMenu(void * param)
{
	itfomtReturnButtonColor();
//	itfomtMainMenu.button1->background_color_index = 0;
//	itfomtMainMenu.button2->background_color_index = 0;
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtBackMainBtn);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_BW[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtFindBW);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,NULL_LAN[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],NULL);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,NULL_LAN[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],NULL);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}

void itfomtEnter_flagFalse(void)
{
	itfomt_basic->EnterCent_flag = false;
	itfomt_basic->EnterAF_flag = false;
	itfomt_basic->EnterModu_flag = false;
	itfomt_basic->EnterLev_flag = false;
}
//static int itfomtCenterMenu_Enter(void * param)
//{
//	if(itfomt_basic->EnterCent_flag == false)
//	{
//		itfomtEnter_flagFalse();
//		itfomt_basic->EnterCent_flag = true;
//		itfomtFindFreq(param);
//	}
//	else
//	{
//		itfomtExitNumKeyBasic();
//		itfomtEnter_flagFalse();
//	}
//	return 0;
//}
//static int itfomtModuMenu_Enter(void * param)
//{
//	if(itfomt_basic->EnterModu_flag == false)
//	{
//		itfomtEnter_flagFalse();
//		itfomt_basic->EnterModu_flag = true;
//		itfomtModuMenu(param);
//	}
//	else
//	{
//		itfomtBackMainBtn(param);
//	}
//	return 0;
//}
void itfomtMenuBasicSet_NULL(void)
{
	modebasicparamset.AF.func = NULL;
	modebasicparamset.AF.longfunc = NULL;
	modebasicparamset.AF.shiftfunc = NULL;
	modebasicparamset.RFCF.func = NULL;
	modebasicparamset.RFCF.longfunc = NULL;
	modebasicparamset.RFCF.shiftfunc = NULL;
	modebasicparamset.Modu.func = NULL;
	modebasicparamset.Modu.longfunc = NULL;
	modebasicparamset.Modu.shiftfunc = NULL;
	modebasicparamset.LEV.func = NULL;
	modebasicparamset.LEV.longfunc = NULL;
	modebasicparamset.LEV.shiftfunc = NULL;
	modebasicparamset.Span.func = NULL;
	modebasicparamset.Span.longfunc = NULL;
	modebasicparamset.Span.shiftfunc = NULL;

	modebasicparamset.Marker.func = NULL;
	modebasicparamset.Marker.longfunc = NULL;
	modebasicparamset.Marker.shiftfunc = NULL;

	modebasicparamset.User1.func = NULL;
	modebasicparamset.User1.cfun = NULL;
	modebasicparamset.User1.shiftfunc = NULL;

	modebasicparamset.User2.func = NULL;
	modebasicparamset.User2.cfun = NULL;
	modebasicparamset.User2.shiftfunc = NULL;
	itfomtDgtBtn.Digital2.shiftfunc = NULL;//重定义shift 功能
	itfomtDgtBtn.Digital7.shiftfunc = NULL;//重定义shift 功能
	itfomtDgtBtn.Digital8.shiftfunc = NULL;//重定义shift 功能
}
static void itfomtMenuBasicSet(void)
{
	itfomtMenuBasicSet_NULL();
	modebasicparamset.AF.func = NULL;
	modebasicparamset.AF.longfunc = NULL;
	modebasicparamset.RFCF.func = itfomtFindFreq;
	modebasicparamset.RFCF.longfunc = NULL;
	modebasicparamset.Modu.func = itfomtModuMenu;
	modebasicparamset.Modu.longfunc = NULL;
	modebasicparamset.LEV.func = itfomtLevelMenu2;
	modebasicparamset.LEV.longfunc = NULL;
	modebasicparamset.Span.func = NULL;
	modebasicparamset.Span.longfunc = NULL;
	modebasicparamset.Span.shiftfunc = NULL;

	modebasicparamset.Marker.func = NULL;
	modebasicparamset.Marker.longfunc = NULL;
	modebasicparamset.Marker.shiftfunc = NULL;

	modebasicparamset.User1.func = NULL;
	modebasicparamset.User1.cfun = NULL;
	modebasicparamset.User1.shiftfunc = NULL;

	modebasicparamset.User2.func = NULL;
	modebasicparamset.User2.cfun = NULL;
	modebasicparamset.User2.shiftfunc = NULL;
}
extern itfomt_spec_basic_t * itfomt_spec_bsc;
void itfomtEnter_flagFalse_spec(void)
{
	itfomt_spec_bsc->EnterCent_flag = false;
	itfomt_spec_bsc->EnterAF_flag = false;
	itfomt_spec_bsc->EnterModu_flag = false;
	itfomt_spec_bsc->EnterLev_flag = false;
	itfomt_spec_bsc->itfomtMarkerMenu_step = 0;

	itfomt_spec_bsc->chanAdBDivMore = 0;
	itfomt_spec_bsc->chanBdBDivMore = 0;
	itfomt_spec_bsc->chanABdBDivMore = 0;
}
int itfomtCenterMenu_Enter_spec(void * param)
{
//	if(itfomt_spec_bsc->EnterCent_flag == false)
//	{
		itfomtEnter_flagFalse_spec();
		itfomt_spec_bsc->EnterCent_flag = true;
		itfomtCentMenu_spec(param);
//	}
//	else
//	{
//		itfomtBackMainBtn(param);
//		itfomtEnter_flagFalse_spec();
//		itfomtMainMenu.button1->background_color_index = 0;
//		itfomtMainMenu.button2->background_color_index = 0;
//	}
	return 0;
}
static int itfomtModuMenu_Enter_spec(void * param)
{
	return 0;
//	if(itfomt_spec_bsc->EnterModu_flag == false)
//	{
		itfomtEnter_flagFalse_spec();
		itfomt_spec_bsc->EnterModu_flag = true;
		itfomtModuMenu_spec(param);
//	}
//	else
//	{
//		itfomtBackMainBtn(param);
//		itfomtEnter_flagFalse_spec();
//		itfomtReturnButtonColor();
////		itfomtMainMenu.button1->background_color_index = 0;
////		itfomtMainMenu.button2->background_color_index = 0;
//	}
	return 0;
}

static int itfomtLevMenu_Enter_spec(void * param)
{
//	if(itfomt_spec_bsc->EnterLev_flag == false)
//	{
		itfomtEnter_flagFalse_spec();
		itfomt_spec_bsc->EnterLev_flag = true;
		itfomtLevMenu_spec(param);
//	}
//	else
//	{
//		itfomtBackMainBtn(param);
//		itfomtEnter_flagFalse_spec();
//		itfomtMainMenu.button1->background_color_index = 0;
//		itfomtMainMenu.button2->background_color_index = 0;
//	}
	return 0;
}
extern int itfomt_shift_Marker(void * param);
static int itfomt_span_fun(void * param)
{
	itfomtCenterMenu_Enter_spec(param);
	extern void itfomt_get_span_fun(void);
	itfomt_get_span_fun();
	return 0;
}
static void itfomtMenuBasicSet_spec(void)
{
	itfomtMenuBasicSet_NULL();
	modebasicparamset.AF.func = NULL;
	modebasicparamset.AF.longfunc = NULL;
	modebasicparamset.RFCF.func = itfomtCenterMenu_Enter_spec;
	modebasicparamset.RFCF.longfunc = NULL;
	modebasicparamset.Modu.func = itfomtModuMenu_Enter_spec;
	modebasicparamset.Modu.longfunc = NULL;
	modebasicparamset.LEV.func = itfomtLevMenu_Enter_spec;
	modebasicparamset.LEV.longfunc = NULL;
	modebasicparamset.LEV.shiftfunc = itfomt_shift_Marker;


	modebasicparamset.Span.func = itfomt_span_fun;
	modebasicparamset.Span.longfunc = NULL;
	modebasicparamset.Span.shiftfunc = NULL;

	modebasicparamset.Marker.func = itfomt_shift_Marker;
	modebasicparamset.Marker.longfunc = NULL;
	modebasicparamset.Marker.shiftfunc = NULL;

	modebasicparamset.User1.func = NULL;
	modebasicparamset.User1.cfun = NULL;
	modebasicparamset.User1.shiftfunc = NULL;

	modebasicparamset.User2.func = NULL;
	modebasicparamset.User2.cfun = NULL;
	modebasicparamset.User2.shiftfunc = NULL;
}

static void itfomtInitButton_list(void)
{
	/******************refresh  button****************/
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_menumode[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtModeMenu1);
	strfunc_list.head_init(&itfomtMainMenuVFO.key1.str_node);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_Cpst[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCalMenu2);
	strfunc_list.add_tail(&itfomtMainMenuVFO.key2.str_node,&itfomtMainMenuVFO.key1.str_node);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_trigger[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtTriggerMenu3);
	strfunc_list.add_tail(&itfomtMainMenuVFO.key3.str_node,&itfomtMainMenuVFO.key1.str_node);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_trace[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtTraceMenu4);
	strfunc_list.add_tail(&itfomtMainMenuVFO.key4.str_node,&itfomtMainMenuVFO.key1.str_node);
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuRefPort[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtRefPortMenu5);
	strfunc_list.add_tail(&itfomtMainMenuVFO.key5.str_node,&itfomtMainMenuVFO.key1.str_node);

	strfunc_list.head_init(&itfomtDgtBtn.head);
	itfomtMenuStrInit(&itfomtDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,NULL);
	itfomtMenuStrInit(&itfomtDgtBtn.Digital1,KEY_NOR_ONE_DOWN,NULL);
	itfomtMenuStrInit(&itfomtDgtBtn.Digital2,KEY_NOR_TWO_DOWN,NULL);
	itfomtMenuStrInit(&itfomtDgtBtn.Digital3,KEY_NOR_THREE_DOWN,NULL);
	itfomtMenuStrInit(&itfomtDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,NULL);
	itfomtMenuStrInit(&itfomtDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,NULL);
	itfomtMenuStrInit(&itfomtDgtBtn.Digital6,KEY_NOR_SIX_DOWN,NULL);
	itfomtMenuStrInit(&itfomtDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
	itfomtMenuStrInit(&itfomtDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
	itfomtMenuStrInit(&itfomtDgtBtn.Digital9,KEY_NOR_NINE_DOWN,NULL);
	itfomtMenuStrInit(&itfomtDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
	itfomt_menustrinit(&itfomtDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			itfomt_base_add,itfomt_base_add,itfomt_base_add,itfomt_base_add);
	itfomt_menustrinit(&itfomtDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			itfomt_base_sub,itfomt_base_sub,itfomt_base_sub,itfomt_base_sub);
	itfomtMenuStrInit(&itfomtDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);

	itfomtMenuStrInit(&itfomtDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD ,itfomt_base_sub);
	itfomtMenuStrInit(&itfomtDgtBtn.Sub_up, KEY_ENCODER_UP_BACKWARD,itfomt_base_add );
	itfomtMenuStrInit(&itfomtDgtBtn.enter_up,KEY_NOR_ENCODER_UP_DOWN,NULL);

	itfomtMenuStrInit(&itfomtDgtBtn.Add_front,KEY_ENCODER_USER_FORWARD ,itfomt_base_sub);
	itfomtMenuStrInit(&itfomtDgtBtn.Sub_front, KEY_ENCODER_USER_BACKWARD,itfomt_base_add );
	itfomtMenuStrInit(&itfomtDgtBtn.enter_front,KEY_NOR_ENCODER_USER_DOWN,NULL);

	itfomtDgtBtn.Digital2.u16_shiftkeyBind = KEY_MUX_TWO_DOWN;
	itfomtDgtBtn.Digital3.u16_shiftkeyBind = KEY_MUX_THREE_DOWN;

	itfomtDgtBtn.Digital6.u16_shiftkeyBind = KEY_MUX_SIX_DOWN;
	itfomtDgtBtn.Digital7.u16_shiftkeyBind = KEY_MUX_SEVEN_DOWN;
	itfomtDgtBtn.Digital8.u16_shiftkeyBind = KEY_MUX_EIGHT_DOWN;

	itfomtDgtBtn.Digital2.shiftfunc = NULL;//重定义shift 功能
	itfomtDgtBtn.Digital3.shiftfunc = NULL;//重定义shift 功能

	itfomtDgtBtn.Digital6.shiftfunc = NULL;//重定义shift 功能
	itfomtDgtBtn.Digital7.shiftfunc = NULL;//重定义shift 功能
	itfomtDgtBtn.Digital8.shiftfunc = NULL;

	itfomtDgtBtn.temphead = itfomtDgtBtn.head.next;
	digital_head = itfomtDgtBtn.temphead;
	strfunc_menuBar.changeHead((struct list_head *)&itfomtMainMenu.phead,MENU_LEV3);
}
void itfomtButtonRefClear_port(void)
{
	/******************refresh  button****************/
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital1,KEY_NOR_ONE_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital2,KEY_NOR_TWO_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital3,KEY_NOR_THREE_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital6,KEY_NOR_SIX_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital9,KEY_NOR_NINE_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
	itfomt_menustrinitOnlyChgfun(&itfomtDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			itfomt_base_add,itfomt_base_add,itfomt_base_add,itfomt_base_add);
	itfomt_menustrinitOnlyChgfun(&itfomtDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			itfomt_base_sub,itfomt_base_sub,itfomt_base_sub,itfomt_base_sub);
}

void itfomtInitButton(void)
{
	/******************refresh  button****************/
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_menumode[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtModeMenu1);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_Cpst[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCalMenu2);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_trigger[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtTriggerMenu3);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_trace[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtTraceMenu4);
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuRefPort[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtRefPortMenu5);
	itfomtButtonRefClear_port();
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
}

extern int itfomt_mrkFastChange(void * param);

void itfomtInitButton_AddSub(void)
{
	itfomt_menustrinitOnlyChgfun(&itfomtDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			itfomtMarkerAdd_spec,itfomtMarkerAdd_spec_lang,itfomtMarkerAdd_spec_ctu,itfomtMarkerAdd_spec);
	itfomt_menustrinitOnlyChgfun(&itfomtDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			itfomtMarkerSub_spec,itfomtMarkerSub_spec_lang,itfomtMarkerSub_spec_ctu,itfomtMarkerSub_spec);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Enter,KEY_NOR_ENTER_DOWN,itfomt_mrkFastChange);

}
void itfomt_ClearDgtBut(void)
{
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital1,KEY_NOR_ONE_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital2,KEY_NOR_TWO_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital3,KEY_NOR_THREE_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital6,KEY_NOR_SIX_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Digital9,KEY_NOR_NINE_DOWN,NULL);
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
}
void itfomtInitButton_spec(void)
{
	/******************refresh  button****************/
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_menumode[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtModeMenu1);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_Cpst[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCalMenu2_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_marker[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtMarkerMenu3_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_trigger[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtTriggerMenu4_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuRefPort[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtRefPortMenu5_spec);
	itfomt_ClearDgtBut();

	itfomtInitButton_AddSub();

}
int itfomtBackMainBtn(void * param)
{
	itfomtReturnButtonColor();
//	itfomtMainMenu.button1->background_color_index = 0;
//	itfomtMainMenu.button2->background_color_index = 0;
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	if(itfomtSaveValue.itfomt_mode == 0)
	{
		itfomtMenuBasicSet();
		itfomtInitButton();
	}
	else if(itfomtSaveValue.itfomt_mode == 1)
	{
		itfomtMenuBasicSet_spec();
		itfomtInitButton_spec();
	}
	return 0;
}


static bool app_interferometer_init(void)
{
	app_interferometer_disInit();
	app_interferometer_menuInit();
	bool b_return = true;
	itfomtBootReadParam();
	return b_return;
}
static menuStr * app_interferometer_getModeMenu(void)
{
	return &str_modeMenu;
}

void app_interferometer_strInit(void)
{
	strfunc_app_interferometer.init = app_interferometer_init;
	strfunc_app_interferometer.getModeMenu = app_interferometer_getModeMenu;
}
void itfomtFindNowButton(itfomtIDenum itfomtID,bool enable)
{
//	printf_str("enable = %d",enable);
	if(enable == false)return;
	void * param = NULL;
	itfomt_basic->enableManualEnterMenu = false;
	switch(itfomtID)
		{
			case itfomt_frequency:	; break;
			case itfomt_amp_shift:itfomtLevelShift(param); break;
			case itfomt_phase_shift:itfomtPhaseMenu2(param); break;
			case itfomt_PORT:; break;
			case itfomt_BW:	; break;
			case itfomt_Gain1:itfomtGainMenu4(param); break;
			case itfomt_Gain2:itfomtGainMenu4(param); break;
			case itfomt_TriggerLev:itfomtTriggerMenu3(param); break;
			case itfomt_AverTimes:itfomtTraceMenu4(param); break;
			case itfomt_ablen:itfomtModuMenu_graphic(param); break;
			default:break;	//marker1 color
		}
}
extern void itfomtExitNumKeyBasic(void);
extern int itfomtMenuExitBtn(void *param);
static void itfomtMode_fun(void * param)
{
	if(itfomtSaveValue.itfomt_mode == 0)
	{
		itfomtFindFreq(param);
		itfomtExitNumKeyBasic();
	}
	else if(itfomtSaveValue.itfomt_mode == 1)
	{
		itfomtCenterMenu_Enter_spec(param);
		itfomtMenuExitBtn(param);
	}
}

static void itfmot_mode_func_press_fisrt(struct list_head **par)
{
//	centerspan_setting_fault_handler();
	*par = itfomtMainMenu.phead->prev;
}
static void itfomt_mode_init(void)
{
	mode_function.press_first = itfmot_mode_func_press_fisrt;
	mode_function.press_second = itfomtMode_fun;
	mode_function.press_third = NULL;
}
