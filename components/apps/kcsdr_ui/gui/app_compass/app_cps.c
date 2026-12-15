#include "app_compass.h"
#include "app_cps.h"
#include "app_cps_basic.h"
__strdigitalbatton cpsDgtBtn;
__configmenubar cpsMainMenu;
configmenugroupnode Str_cpsMainMenuVFO;

cps_init_str_t *cps_init_str = NULL;
static bool cpsNewOBJ = false;
extern str_delresapp delresappfun;
extern __modebasicparamset modebasicparamset;/*******定义RF/CF AF MODU LEV 四个按钮**************/


static void cps_mode_init(void);
static bool cps_exit(void *param);//退出函数,清空内存
static void cpsinitbutton_t(void);
static void cpsbtnRamInit(__configmenubar* menu);

static void app_cps_father_bck_crt(void)
{
	cps_init_str->father_obj=lv_obj_create(lv_scr_act(), NULL);//创建背景
	lv_obj_set_size(cps_init_str->father_obj, 800, 420);
	lv_obj_set_pos(cps_init_str->father_obj,0,30);

	lv_style_copy(&cps_init_str->father_obj_style, &lv_style_plain);
	cps_init_str->father_obj_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	cps_init_str->father_obj_style.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	cps_init_str->father_obj_style.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	lv_obj_set_style(cps_init_str->father_obj, &cps_init_str->father_obj_style);
}
static int cpsMenuBar(void * param)
{
	menuStr* button;
	configmenunode* menunode;
	struct list_head *pstr_head = cpsMainMenu.phead;
	struct list_head *pstr_menu = &Str_cpsMainMenuVFO.key1.str_node;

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

static void app_cps_main(void *parameter)
{
	cpsMenuBar(NULL);
	RunFlag* flag = (RunFlag*)parameter;
	if(*flag == RUN)
	{
//		if(cpsTaskFlag == false)
//		{
//			cpsTaskFlag = true;
//			itf_cps_runStop(1);
//			cpsInitItf();
//		}
	}
	else if(*flag == TIMEOUT)
	{
//		if(cpsTaskFlag == true)
//		{
//			cpsTaskFlag = false;
//			itf_cps_runStop(0);
//		}
	}
	else
	{
		appCfg_powerOff();
	}
}
int compass_init(void * param)
{
	return 0;
	if(cpsNewOBJ == true)
	{
		strfunc_menuBar.changeHead((struct list_head *)&cpsMainMenu.phead,MENU_LEV3);
		pubNumKey_enter_exit();
		cpsinitbutton_t();
		cpsMenuBasicSet();
		cpsReturnButtonColor();
		return 0;
	}


	if((delresappfun.delappfun != NULL))
	{
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;
	}

	cpsNewOBJ = true;
	app_cps_disInit();


	if(cps_init_str == NULL)
	{
		cps_init_str = (cps_init_str_t *)malloc(sizeof(cps_init_str_t));
		memset(cps_init_str, 0, sizeof(cps_init_str_t));
	}

	app_cps_father_bck_crt();
//	init_cps_port_status();

	extern UI_STATUS CUR_UI_STATUS;
	CUR_UI_STATUS = COMPASS;
	delresappfun.delappfun = cps_exit;
	delresappfun.restorefun = (void *)compass_init;

//	cpsStopFun();

	cpsbtnRamInit(&cpsMainMenu);
	cpsinitbutton_t();
	cpsMenuBasicSet();

	cps_bsc_init();
//	cpsInitItf();

	cps_mode_init();
	encode_down_exit(NULL);
//	extern int cpsSwitchPort(void * param);
//	extern void SetShiftModefun(int (*fun)(void*));
//	SetShiftModefun(cpsSwitchPort);
	strfunc_appBar.app_func_set((int(*)(void* par))app_cps_main);

//	cpsReturnOldLeaveMode();
	return 0;
}


static void cpsbtnRamInit(__configmenubar* menu)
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
void cpsModifybutton(configmenunode* node,char* chart,\
		int (*shortdownfun)(void* param))
{
	node->text = chart;
	node->shortdownfun = shortdownfun;
	node->longdownfun = NULL;
}
void cps_BindMenuOnly(menuStr* menu,uint16_t button,int (*fun)(void* param))
{
	menu->func = fun;
	menu->pi8_text = NULL;
	menu->u16_keyBind = button;
	if(button == KEY_NOR_ENTER_DOWN)
	{
		cpsDgtBtn.enter_up.func = fun;
		cpsDgtBtn.enter_up.u16_keyBind = KEY_NOR_ENCODER_UP_DOWN;

		cpsDgtBtn.enter_front.func = fun;
		cpsDgtBtn.enter_front.u16_keyBind = KEY_NOR_ENCODER_USER_DOWN;
	}
}


void cps_BindMenuOnlyAddSub(menuStr* menu,uint16_t batton,int (*fun)(void* param))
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

void cpsBsc_MainMenuButton(void)
{
	cpsModifybutton(&Str_cpsMainMenuVFO.key1,cps_lg_NULL[str_cps.en_lan][APP_CPS_NM],NULL);
	cpsModifybutton(&Str_cpsMainMenuVFO.key2,cps_lg_NULL[str_cps.en_lan][APP_CPS_NM],NULL);
	cpsModifybutton(&Str_cpsMainMenuVFO.key3,cps_lg_NULL[str_cps.en_lan][APP_CPS_NM],NULL);
	cpsModifybutton(&Str_cpsMainMenuVFO.key4,cps_lg_NULL[str_cps.en_lan][APP_CPS_NM],NULL);
	cpsModifybutton(&Str_cpsMainMenuVFO.key5,"--",NULL);
}
void cpsBsc_DgtButton(void)
{
	cps_BindMenuOnly(&cpsDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Digital1,KEY_NOR_ONE_DOWN,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Digital2,KEY_NOR_TWO_DOWN,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Digital3,KEY_NOR_THREE_DOWN,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Digital6,KEY_NOR_SIX_DOWN,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Digital9,KEY_NOR_NINE_DOWN,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
}
void cpsBsc_DgtAddSubBut(void)
{
	cps_BindMenuOnlyAddSub(&cpsDgtBtn.Add,KEY_NOR_ADD_DOWN,NULL);
	cps_BindMenuOnlyAddSub(&cpsDgtBtn.Sub,KEY_NOR_SUB_DOWN,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,NULL);

	cps_BindMenuOnly(&cpsDgtBtn.Add_front,KEY_ENCODER_UP_FORWARD,NULL);
	cps_BindMenuOnly(&cpsDgtBtn.Sub_front,KEY_ENCODER_UP_BACKWARD,NULL);
}
static void cpsButListInit(void)
{
	strfunc_list.head_init(&Str_cpsMainMenuVFO.key1.str_node);
	strfunc_list.add_tail(&Str_cpsMainMenuVFO.key2.str_node,&Str_cpsMainMenuVFO.key1.str_node);
	strfunc_list.add_tail(&Str_cpsMainMenuVFO.key3.str_node,&Str_cpsMainMenuVFO.key1.str_node);
	strfunc_list.add_tail(&Str_cpsMainMenuVFO.key4.str_node,&Str_cpsMainMenuVFO.key1.str_node);
	strfunc_list.add_tail(&Str_cpsMainMenuVFO.key5.str_node,&Str_cpsMainMenuVFO.key1.str_node);

	strfunc_list.head_init(&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Digital0,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Digital1,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Digital2,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Digital3,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Digital4,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Digital5,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Digital6,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Digital7,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Digital8,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Digital9,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.DigitalDot,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Add,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Sub,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Enter,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Add_up,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Sub_up,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.enter_up,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Add_front,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.Sub_front,&cpsDgtBtn.head);
	strfunc_menuBar.add(&cpsDgtBtn.enter_front,&cpsDgtBtn.head);
	cpsDgtBtn.temphead = cpsDgtBtn.head.next;
	digital_head = cpsDgtBtn.temphead;
	strfunc_menuBar.changeHead((struct list_head *)&cpsMainMenu.phead,MENU_LEV3);
}
void cpsInitButton(void)
{
	cpsBsc_MainMenuButton();
	cpsBsc_DgtButton();
	cpsBsc_DgtAddSubBut();
}
//init button
static void cpsinitbutton_t(void)
{
	cpsInitButton();
	cpsButListInit();
}

void cpsMenuBasicSet(void)
{
	modebasicparamset.AF.func = NULL;
	modebasicparamset.AF.longfunc = NULL;
	modebasicparamset.RFCF.func = NULL;
	modebasicparamset.RFCF.longfunc = NULL;
	modebasicparamset.Modu.func = NULL;
	modebasicparamset.Modu.longfunc = NULL;
	modebasicparamset.LEV.func = NULL;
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
static void cps_mode_func_press_fisrt(struct list_head **par)
{
	*par = cpsMainMenu.phead->prev;
}
static void cpsMode_fun(void * param)
{
//	Exit_chan_mode_fun();
//	recvCenterMenu_fun(2);
//	recvExitCentSet(NULL);
}
static void cps_mode_init(void)
{
	mode_function.press_first = cps_mode_func_press_fisrt;
	mode_function.press_second = cpsMode_fun;
	mode_function.press_third = NULL;
}

static bool cps_exit(void *param)//退出函数,清空内存
{

//	cpsStopFun();
//	appcpsExitSaveLeaveStatus();
	compass_obj_Exit(param);
	pubNumKey_enter_exit();
	lv_obj_del(cps_init_str->father_obj);
	if(cpsMainMenu.button1 != NULL)
	{
		free(cpsMainMenu.button1);
		free(cpsMainMenu.button2);
		free(cpsMainMenu.button3);
		free(cpsMainMenu.button4);
		free(cpsMainMenu.button5);
		cpsMainMenu.button1 = NULL;
		cpsMainMenu.button2 = NULL;
		cpsMainMenu.button3 = NULL;
		cpsMainMenu.button4 = NULL;
		cpsMainMenu.button5 = NULL;
	}
	free(cps_init_str);
	cps_init_str = NULL;
//	exitBasic();
	cpsNewOBJ = false;
//	cpsModuExitFlag = 0;
	return true;
}

void cpsReturnButtonColor(void)
{
	cpsMainMenu.button1->background_color_index = 0;
	cpsMainMenu.button2->background_color_index = 0;
	cpsMainMenu.button3->background_color_index = 0;
	cpsMainMenu.button4->background_color_index = 0;
	cpsMainMenu.button5->background_color_index = 0;
}
