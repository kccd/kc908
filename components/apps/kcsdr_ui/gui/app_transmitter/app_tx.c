#include "app_transmitter.h"
#include "app_tx.h"
#include "app_tx_basic.h"
#include "app_tx_EcdChg.h"
#include "app_tx_numkey.h"
__strdigitalbatton txDgtBtn;
__configmenubar txMainMenu;
configmenugroupnode Str_txMainMenuVFO;

tx_init_str_t *tx_init_str = NULL;
static bool txNewOBJ = false;
extern str_delresapp delresappfun;
extern __modebasicparamset modebasicparamset;/*******定义RF/CF AF MODU LEV 四个按钮**************/


static void tx_mode_init(void);
static bool tx_exit(void *param);//退出函数,清空内存
static void txinitbutton_t(void);
static void txbtnRamInit(__configmenubar* menu);
static void app_tx_More_Init(void)
{
	tx_init_str->ModuMore = 0;
}
static void app_tx_father_bck_crt(void)
{
	tx_init_str->father_obj=lv_obj_create(lv_scr_act(), NULL);//创建背景
	lv_obj_set_size(tx_init_str->father_obj, 800, 420);
	lv_obj_set_pos(tx_init_str->father_obj,0,30);

	lv_style_copy(&tx_init_str->father_obj_style, &lv_style_plain);
	tx_init_str->father_obj_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	tx_init_str->father_obj_style.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	tx_init_str->father_obj_style.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	lv_obj_set_style(tx_init_str->father_obj, &tx_init_str->father_obj_style);
	app_tx_More_Init();
}
static int txMenuBar(void * param)
{
	menuStr* button;
	configmenunode* menunode;
	struct list_head *pstr_head = txMainMenu.phead;
	struct list_head *pstr_menu = &Str_txMainMenuVFO.key1.str_node;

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

static void app_tx_main(void *parameter)
{
	txMenuBar(NULL);
	RunFlag* flag = (RunFlag*)parameter;
	if(*flag == RUN)
	{
//		if(txTaskFlag == false)
//		{
//			txTaskFlag = true;
//			itf_tx_runStop(1);
//			txInitItf();
//		}
	}
	else if(*flag == TIMEOUT)
	{
//		if(txTaskFlag == true)
//		{
//			txTaskFlag = false;
//			itf_tx_runStop(0);
//		}
	}
	else
	{
		appCfg_powerOff();
	}
}
int tx_init(void * param)
{
	return 0;
	if(txNewOBJ == true)
	{
		strfunc_menuBar.changeHead((struct list_head *)&txMainMenu.phead,MENU_LEV3);
		pubNumKey_enter_exit();
		txinitbutton_t();
		txMenuBasicSet();
		txEcdUpCommonClearStyle();
		txEncodeUpCommonInit();
		txReturnButtonColor();
		return 0;
	}


	if((delresappfun.delappfun != NULL))
	{
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;
	}

	txNewOBJ = true;
	app_tx_disInit();


	if(tx_init_str == NULL)
	{
		tx_init_str = (tx_init_str_t *)malloc(sizeof(tx_init_str_t));
		memset(tx_init_str, 0, sizeof(tx_init_str_t));
	}

	app_tx_father_bck_crt();
	init_tx_port_status();

	extern UI_STATUS CUR_UI_STATUS;
	CUR_UI_STATUS = TRANSMITTER;
	delresappfun.delappfun = tx_exit;
	delresappfun.restorefun = (void *)tx_init;



	txbtnRamInit(&txMainMenu);
	txinitbutton_t();
	txMenuBasicSet();

	txStopFun();

	tx_bsc_init();


	tx_mode_init();
	encode_down_exit(NULL);
//	extern int txSwitchPort(void * param);
//	extern void SetShiftModefun(int (*fun)(void*));
//	SetShiftModefun(txSwitchPort);
	strfunc_appBar.app_func_set((int(*)(void* par))app_tx_main);
	txReturnOldLeaveMode();
	return 0;
}


static void txbtnRamInit(__configmenubar* menu)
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
void txModifybutton(configmenunode* node,char* chart,\
		int (*shortdownfun)(void* param))
{
	node->text = chart;
	node->shortdownfun = shortdownfun;
	node->longdownfun = NULL;
}
void tx_BindMenuOnly(menuStr* menu,uint16_t button,int (*fun)(void* param))
{
	menu->func = fun;
	menu->pi8_text = NULL;
	menu->u16_keyBind = button;
	if(button == KEY_NOR_ENTER_DOWN)
	{
		txDgtBtn.enter_up.func = fun;
		txDgtBtn.enter_up.u16_keyBind = KEY_NOR_ENCODER_UP_DOWN;

		txDgtBtn.enter_front.func = fun;
		txDgtBtn.enter_front.u16_keyBind = KEY_NOR_ENCODER_USER_DOWN;
	}

	if(button == KEY_ENCODER_UP_FORWARD)
	{
		txDgtBtn.Add_front.func = fun;
		txDgtBtn.Add_front.u16_keyBind = KEY_ENCODER_USER_FORWARD;
	}

	if(button == KEY_ENCODER_UP_BACKWARD)
	{
		txDgtBtn.Sub_front.func = fun;
		txDgtBtn.Sub_front.u16_keyBind = KEY_ENCODER_USER_BACKWARD;
	}
}


void tx_BindMenuOnlyAddSub(menuStr* menu,uint16_t batton,int (*fun)(void* param))
{
	if(batton == KEY_NOR_ADD_DOWN)
	{
		menu->func = fun;menu->longfunc = fun;	menu->cfun = fun;	menu->shiftfunc = fun;
		menu->u16_keyBind = KEY_NOR_ADD_DOWN;	menu->u16_longkeyBind = KEY_NOR_ADD_LONG;
		menu->u16_continue = KEY_NOR_ADD_CONTINUE;	menu->u16_shiftkeyBind = KEY_MUX_ADD_DOWN;
	}
	else if(batton == KEY_NOR_SUB_DOWN)
	{
		menu->func = fun;menu->longfunc = fun;	menu->cfun = fun;	menu->shiftfunc = fun;
		menu->u16_keyBind = KEY_NOR_SUB_DOWN;	menu->u16_longkeyBind = KEY_NOR_SUB_LONG;
		menu->u16_continue = KEY_NOR_SUB_CONTINUE;	menu->u16_shiftkeyBind = KEY_MUX_SUB_DOWN;
	}
}

void txBsc_MainMenuButton(void)
{
	txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_IfTrig[str_tx.en_lan][APP_TX_NM],txAmpTrig_enter);
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_outPort[str_tx.en_lan][APP_TX_NM],txPort_enter);
	txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
}
void txBsc_DgtButton(void)
{
	tx_BindMenuOnly(&txDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,NULL);
	tx_BindMenuOnly(&txDgtBtn.Digital1,KEY_NOR_ONE_DOWN,NULL);
	tx_BindMenuOnly(&txDgtBtn.Digital2,KEY_NOR_TWO_DOWN,NULL);
	tx_BindMenuOnly(&txDgtBtn.Digital3,KEY_NOR_THREE_DOWN,NULL);
	tx_BindMenuOnly(&txDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,NULL);
	tx_BindMenuOnly(&txDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,NULL);
	tx_BindMenuOnly(&txDgtBtn.Digital6,KEY_NOR_SIX_DOWN,NULL);
	tx_BindMenuOnly(&txDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
	tx_BindMenuOnly(&txDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
	tx_BindMenuOnly(&txDgtBtn.Digital9,KEY_NOR_NINE_DOWN,NULL);
	tx_BindMenuOnly(&txDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
}
void txBsc_DgtAddSubBut(void)
{
	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,txEncodeUpAddCommon);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,txEncodeUpSubCommon);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,txEncodeUpSubCommon);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,txEncodeUpAddCommon);
}
static void txButListInit(void)
{
	strfunc_list.head_init(&Str_txMainMenuVFO.key1.str_node);
	strfunc_list.add_tail(&Str_txMainMenuVFO.key2.str_node,&Str_txMainMenuVFO.key1.str_node);
	strfunc_list.add_tail(&Str_txMainMenuVFO.key3.str_node,&Str_txMainMenuVFO.key1.str_node);
	strfunc_list.add_tail(&Str_txMainMenuVFO.key4.str_node,&Str_txMainMenuVFO.key1.str_node);
	strfunc_list.add_tail(&Str_txMainMenuVFO.key5.str_node,&Str_txMainMenuVFO.key1.str_node);

	strfunc_list.head_init(&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Digital0,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Digital1,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Digital2,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Digital3,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Digital4,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Digital5,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Digital6,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Digital7,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Digital8,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Digital9,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.DigitalDot,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Add,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Sub,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Enter,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Add_up,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Sub_up,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.enter_up,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Add_front,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.Sub_front,&txDgtBtn.head);
	strfunc_menuBar.add(&txDgtBtn.enter_front,&txDgtBtn.head);
	txDgtBtn.temphead = txDgtBtn.head.next;
	digital_head = txDgtBtn.temphead;
	strfunc_menuBar.changeHead((struct list_head *)&txMainMenu.phead,MENU_LEV3);
}
void txInitButton(void)
{
	txBsc_MainMenuButton();
	txBsc_DgtButton();
	txBsc_DgtAddSubBut();
}
//init button
static void txinitbutton_t(void)
{
	txInitButton();
	txButListInit();
}

void txMenuBasicSet(void)
{
	modebasicparamset.AF.func = NULL;
	modebasicparamset.AF.longfunc = NULL;
	modebasicparamset.RFCF.func = txEcdFreqSel;
	modebasicparamset.RFCF.longfunc = NULL;
	modebasicparamset.Modu.func = tx_ModuMenu;
	modebasicparamset.Modu.longfunc = NULL;
	modebasicparamset.LEV.func = txEcdAmpSel;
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
static void tx_mode_func_press_fisrt(struct list_head **par)
{
	*par = txMainMenu.phead->prev;
}
static void txMode_fun(void * param)
{
//	Exit_chan_mode_fun();
//	recvCenterMenu_fun(2);
//	recvExitCentSet(NULL);
}
static void tx_mode_init(void)
{
	mode_function.press_first = tx_mode_func_press_fisrt;
	mode_function.press_second = txMode_fun;
	mode_function.press_third = NULL;
}
static bool tx_exit(void *param)//退出函数,清空内存
{
	extern void appTxExitSaveLeaveStatus(void);
	appTxExitSaveLeaveStatus();
	tx_bsc_exit();
	pubNumKey_enter_exit();
	lv_obj_del(tx_init_str->father_obj);
	if(txMainMenu.button1 != NULL)
	{
		free(txMainMenu.button1);
		free(txMainMenu.button2);
		free(txMainMenu.button3);
		free(txMainMenu.button4);
		free(txMainMenu.button5);
		txMainMenu.button1 = NULL;
		txMainMenu.button2 = NULL;
		txMainMenu.button3 = NULL;
		txMainMenu.button4 = NULL;
		txMainMenu.button5 = NULL;
	}
	free(tx_init_str);
	tx_init_str = NULL;
//	exitBasic();
	txNewOBJ = false;
//	txModuExitFlag = 0;
	return true;
}

void txReturnButtonColor(void)
{
	txMainMenu.button1->background_color_index = 0;
	txMainMenu.button2->background_color_index = 0;
	txMainMenu.button3->background_color_index = 0;
	txMainMenu.button4->background_color_index = 0;
	txMainMenu.button5->background_color_index = 0;
}
