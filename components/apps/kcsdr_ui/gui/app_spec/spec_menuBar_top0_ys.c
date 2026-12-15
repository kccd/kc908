//#include "spec_menuBar_top0_ys.h"
//#include "spec_common_ys.h"
//__configmenubar specMainMenu;
//configmenugroupnode specMainMenuVFO;
//__strdigitalbatton specDgtBtn;
//
//static void specBtnRamInit(__configmenubar* menu)
//{
//	strfunc_list.head_init(&menu->head);
//	if(menu->button1 != NULL) return ;
//
//	if(menu->button1 == NULL) menu->button1 = (menuStr*)malloc(sizeof(menuStr));
//	memset(menu->button1,0,sizeof(menuStr));
//	menu->button1->u16_keyBind = KEY_NOR_F1_DOWN;
//	menu->button1->u16_longkeyBind = KEY_NOR_F1_LONG;
//	menu->button1->u16_shiftkeyBind = KEY_MUX_F1_DOWN;
//	strfunc_appBar.add(menu->button1,&menu->head);
//
//	if(menu->button2 == NULL) menu->button2 = (menuStr*)malloc(sizeof(menuStr));
//	memset(menu->button2,0,sizeof(menuStr));
//	menu->button2->u16_keyBind = KEY_NOR_F2_DOWN;
//	menu->button2->u16_longkeyBind = KEY_NOR_F2_LONG;
//	menu->button2->u16_shiftkeyBind = KEY_MUX_F2_DOWN;
//	strfunc_appBar.add(menu->button2,&menu->head);
//
//	if(menu->button3 == NULL) menu->button3 = (menuStr*)malloc(sizeof(menuStr));
//	memset(menu->button3,0,sizeof(menuStr));
//	menu->button3->u16_keyBind = KEY_NOR_F3_DOWN;
//	menu->button3->u16_longkeyBind = KEY_NOR_F3_LONG;
//	menu->button3->u16_shiftkeyBind = KEY_MUX_F3_DOWN;
//	strfunc_appBar.add(menu->button3,&menu->head);
//
//	if(menu->button4 == NULL) menu->button4 = (menuStr*)malloc(sizeof(menuStr));
//	memset(menu->button4,0,sizeof(menuStr));
//	menu->button4->u16_keyBind = KEY_NOR_F4_DOWN;
//	menu->button4->u16_longkeyBind = KEY_NOR_F4_LONG;
//	menu->button4->u16_shiftkeyBind = KEY_MUX_F4_DOWN;
//	strfunc_appBar.add(menu->button4,&menu->head);
//
//	if(menu->button5 == NULL) menu->button5 = (menuStr*)malloc(sizeof(menuStr));
//	memset(menu->button5,0,sizeof(menuStr));
//	menu->button5->u16_keyBind = KEY_NOR_F5_DOWN;
//	menu->button5->u16_longkeyBind = KEY_NOR_F5_LONG;
//	menu->button5->u16_shiftkeyBind = KEY_MUX_F5_DOWN;
//	strfunc_appBar.add(menu->button5,&menu->head);
//	menu->phead= menu->head.next;
//}
//
//static void specMenuStrInit(menuStr* menu,uint16_t button,int (*fun)(void* param))
//{
//	menu->func = fun;
//	menu->u16_keyBind = button;
//	strfunc_menuBar.add(menu,&specDgtBtn.head);
//}
//static menuStr* spec_menustrinit(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,
//		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param))
//{
//	menu->func = fun;
//	menu->longfunc = lfun;
//	menu->cfun = cfun;
//	menu->u16_continue = cbat;
//	menu->u16_keyBind = batton;
//	menu->u16_longkeyBind = longbat;
//	menu->shiftfunc = sfun;
//	strfunc_menuBar.add(menu,&specDgtBtn.head);
//	return menu;
//}
//
//void specModifybutton(configmenunode* node,char* chart,\
//		int (*shortdownfun)(void* param))
//{
//	node->text = chart;
//	node->shortdownfun = shortdownfun;
//	node->longdownfun = NULL;
//}
//void spec_menustrinitOnlyChgfun(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,
//		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param))
//{
//	menu->func = fun;
//	menu->longfunc = lfun;
//	menu->cfun = cfun;
//	menu->u16_continue = cbat;
//	menu->u16_keyBind = batton;
//	menu->u16_longkeyBind = longbat;
//	menu->u16_shiftkeyBind = shiftbat;
//	menu->shiftfunc = sfun;
//
//}
//void specMenStrInitOnlyChgFun(menuStr* menu,uint16_t button,int (*fun)(void* param))
//{
//	menu->func = fun;
//	menu->u16_keyBind = button;
//	if(button == KEY_NOR_ENTER_DOWN)
//	{
//		specDgtBtn.enter_up.func = fun;
//		specDgtBtn.enter_up.u16_keyBind = KEY_NOR_ENCODER_UP_DOWN;
//		specDgtBtn.enter_front.func = fun;
//		specDgtBtn.enter_front.u16_keyBind = KEY_NOR_ENCODER_USER_DOWN;
//	}
//
//	if(button == KEY_ENCODER_UP_FORWARD)
//	{
//		specDgtBtn.Add_front.func = fun;
//		specDgtBtn.Add_front.u16_keyBind = KEY_ENCODER_USER_FORWARD;
//	}
//
//	if(button == KEY_ENCODER_UP_BACKWARD)
//	{
//		specDgtBtn.Sub_front.func = fun;
//		specDgtBtn.Sub_front.u16_keyBind = KEY_ENCODER_USER_BACKWARD;
//	}
//}
//void specReturnButtonColor(void)
//{
//	specMainMenu.button1->background_color_index = 0;
//	specMainMenu.button1->background_color_index_mask = 0;
//	specMainMenu.button2->background_color_index = 0;
//	specMainMenu.button2->background_color_index_mask = 0;
//	specMainMenu.button3->background_color_index = 0;
//	specMainMenu.button3->background_color_index_mask = 0;
//	specMainMenu.button4->background_color_index = 0;
//	specMainMenu.button4->background_color_index_mask = 0;
//	specMainMenu.button5->background_color_index = 0;
//	specMainMenu.button5->background_color_index_mask = 0;
//}
//static void spec_shift_fun_init(void)
//{
//
//	specDgtBtn.Digital5.u16_shiftkeyBind = KEY_MUX_FIVE_DOWN;
//	specDgtBtn.Digital7.u16_shiftkeyBind = KEY_MUX_SEVEN_DOWN;
//	specDgtBtn.Digital8.u16_shiftkeyBind = KEY_MUX_EIGHT_DOWN;
//	specDgtBtn.Digital5.shiftfunc = NULL;//重定义shift 功能
//	specDgtBtn.Digital7.shiftfunc = NULL;//重定义shift 功能
//	specDgtBtn.Digital8.shiftfunc = NULL;
//	SetShiftModefun(NULL);
//}
//void specInitButton1(void)
//{
//	specReturnButtonColor();
//	/******************refresh  button****************/
//	specModifybutton(&specMainMenuVFO.key1,cp_spec_NULL[str_lan_theme.en_lan][APP_SPEC_NAME],NULL);
//	strfunc_list.head_init(&specMainMenuVFO.key1.str_node);
//	specModifybutton(&specMainMenuVFO.key2,cp_spec_NULL[str_lan_theme.en_lan][APP_SPEC_NAME],NULL);
//	strfunc_list.add_tail(&specMainMenuVFO.key2.str_node,&specMainMenuVFO.key1.str_node);
//	specModifybutton(&specMainMenuVFO.key3,cp_spec_NULL[str_lan_theme.en_lan][APP_SPEC_NAME],NULL);
//	strfunc_list.add_tail(&specMainMenuVFO.key3.str_node,&specMainMenuVFO.key1.str_node);
//	specModifybutton(&specMainMenuVFO.key4,cp_spec_NULL[str_lan_theme.en_lan][APP_SPEC_NAME],NULL);
//	strfunc_list.add_tail(&specMainMenuVFO.key4.str_node,&specMainMenuVFO.key1.str_node);
//	specModifybutton(&specMainMenuVFO.key5,cp_spec_NULL[str_lan_theme.en_lan][APP_SPEC_NAME],NULL);
//	strfunc_list.add_tail(&specMainMenuVFO.key5.str_node,&specMainMenuVFO.key1.str_node);
//
//	strfunc_list.head_init(&specDgtBtn.head);
//	specMenuStrInit(&specDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,NULL);
//	specMenuStrInit(&specDgtBtn.Digital1,KEY_NOR_ONE_DOWN,NULL);
//	specMenuStrInit(&specDgtBtn.Digital2,KEY_NOR_TWO_DOWN,NULL);
//	specMenuStrInit(&specDgtBtn.Digital3,KEY_NOR_THREE_DOWN,NULL);
//	specMenuStrInit(&specDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,NULL);
//	specMenuStrInit(&specDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,NULL);
//	specMenuStrInit(&specDgtBtn.Digital6,KEY_NOR_SIX_DOWN,NULL);
//	specMenuStrInit(&specDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
//	specMenuStrInit(&specDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
//	specMenuStrInit(&specDgtBtn.Digital9,KEY_NOR_NINE_DOWN,NULL);
//	specMenuStrInit(&specDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
//
//	spec_shift_fun_init();
//
//	spec_menustrinit(&specDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
//			NULL,NULL,NULL,NULL);
//
//	spec_menustrinit(&specDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
//			NULL,NULL,NULL,NULL);
//	specMenuStrInit(&specDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
//	specMenuStrInit(&specDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,NULL);
//	specMenuStrInit(&specDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  NULL);
//	specMenuStrInit(&specDgtBtn.Add_front,KEY_ENCODER_USER_FORWARD,NULL);
//	specMenuStrInit(&specDgtBtn.Sub_front,KEY_ENCODER_USER_BACKWARD,  NULL);
//	specMenuStrInit(&specDgtBtn.enter_up,KEY_NOR_ENCODER_UP_DOWN,NULL);
//	specMenuStrInit(&specDgtBtn.enter_front,KEY_NOR_ENCODER_USER_DOWN,NULL);
//
//	specDgtBtn.temphead = specDgtBtn.head.next;
//	digital_head = specDgtBtn.temphead;
//	strfunc_menuBar.changeHead((struct list_head *)&specMainMenu.phead,MENU_LEV3);
//}
//void specMenuBasicSet_NULL(void)
//{
//	modebasicparamset.AF.func = NULL;
//	modebasicparamset.AF.longfunc = NULL;
//	modebasicparamset.AF.shiftfunc = NULL;
//	modebasicparamset.RFCF.func = NULL;
//	modebasicparamset.RFCF.longfunc = NULL;
//	modebasicparamset.RFCF.shiftfunc = NULL;
//	modebasicparamset.Modu.func = NULL;
//	modebasicparamset.Modu.longfunc = NULL;
//	modebasicparamset.Modu.shiftfunc = NULL;
//	modebasicparamset.LEV.func = NULL;
//	modebasicparamset.LEV.longfunc = NULL;
//	modebasicparamset.LEV.shiftfunc = NULL;
//
//	modebasicparamset.Span.func = NULL;
//	modebasicparamset.Span.longfunc = NULL;
//	modebasicparamset.Span.shiftfunc = NULL;
//
//	modebasicparamset.Marker.func = NULL;
//	modebasicparamset.Marker.longfunc = NULL;
//	modebasicparamset.Marker.shiftfunc = NULL;
//
//	modebasicparamset.User1.func = NULL;
//	modebasicparamset.User1.cfun = NULL;
//	modebasicparamset.User1.shiftfunc = NULL;
//
//	modebasicparamset.User2.func = NULL;
//	modebasicparamset.User2.cfun = NULL;
//	modebasicparamset.User2.shiftfunc = NULL;
//
//	specDgtBtn.Digital2.shiftfunc = NULL;//重定义shift 功能
//	specDgtBtn.Digital3.shiftfunc = NULL;//重定义shift 功能
//	specDgtBtn.Digital5.shiftfunc = NULL;//重定义shift 功能
//	specDgtBtn.Digital7.shiftfunc = NULL;//重定义shift 功能
//	specDgtBtn.Digital8.shiftfunc = NULL;//重定义shift 功能
//	specDgtBtn.DigitalDot.shiftfunc = NULL;
//}
//void spec_menuBar_init_ys(void)
//{
//	specBtnRamInit(&specMainMenu);
//	specInitButton1();
//	specMenuBasicSet_NULL();
//	specInitButton();
//}
//void spec_menuBar_exit_ys(void)
//{
//	free(specMainMenu.button1);
//	free(specMainMenu.button2);
//	free(specMainMenu.button3);
//	free(specMainMenu.button4);
//	free(specMainMenu.button5);
//	specMainMenu.button1 = NULL;
//	specMainMenu.button2 = NULL;
//	specMainMenu.button3 = NULL;
//	specMainMenu.button4 = NULL;
//	specMainMenu.button5 = NULL;
//}
///*
// *
// *
// */
//void specAddSubEncodeFunSet(int (*add)(void* param),int (*sub)(void* param),int (*enter)(void* param))
//{
//	spec_menustrinitOnlyChgfun(&specDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
//			add,add,add,add);
//	spec_menustrinitOnlyChgfun(&specDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
//			sub,sub,sub,sub);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Enter,KEY_NOR_ENTER_DOWN,enter);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,sub);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,add );
//}
//void specInitButton_AddSub(void)
//{
//
//	specDgtBtn.Digital5.shiftfunc = NULL;//重定义shift 功能
//	specDgtBtn.Digital7.shiftfunc = NULL;//重定义shift 功能
//	specDgtBtn.Digital8.shiftfunc = NULL;
//
//
//	spec_menustrinitOnlyChgfun(&specDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
//			NULL,NULL,NULL,NULL);
//	spec_menustrinitOnlyChgfun(&specDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
//			NULL,NULL,NULL,NULL);
//
//	specMenStrInitOnlyChgFun(&specDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
//
//	specMenStrInitOnlyChgFun(&specDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,NULL);
//
//	specMenStrInitOnlyChgFun(&specDgtBtn.Add_front,KEY_ENCODER_USER_FORWARD,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Sub_front,KEY_ENCODER_USER_BACKWARD,  NULL);
//}
//void specButtonClearDgtAndColor(void)
//{
//	specReturnButtonColor();
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital1,KEY_NOR_ONE_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital2,KEY_NOR_TWO_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital3,KEY_NOR_THREE_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital6,KEY_NOR_SIX_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital9,KEY_NOR_NINE_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);//specCentMenu_spec
//}
//void specButtonClearDgt(void)
//{
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital1,KEY_NOR_ONE_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital2,KEY_NOR_TWO_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital3,KEY_NOR_THREE_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital6,KEY_NOR_SIX_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.Digital9,KEY_NOR_NINE_DOWN,NULL);
//	specMenStrInitOnlyChgFun(&specDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
//}
//
//void specInitButton(void)
//{
//	specReturnButtonColor();
//	/******************refresh  button****************/
//	specModifybutton(&specMainMenuVFO.key1,cp_spec_NULL[str_lan_theme.en_lan][APP_SPEC_NAME],NULL);
//	specModifybutton(&specMainMenuVFO.key2,cp_spec_NULL[str_lan_theme.en_lan][APP_SPEC_NAME],NULL);
//	specModifybutton(&specMainMenuVFO.key3,cp_spec_NULL[str_lan_theme.en_lan][APP_SPEC_NAME],NULL);
//	specModifybutton(&specMainMenuVFO.key4,cp_spec_NULL[str_lan_theme.en_lan][APP_SPEC_NAME],NULL);
//	specModifybutton(&specMainMenuVFO.key5,cp_spec_NULL[str_lan_theme.en_lan][APP_SPEC_NAME],NULL);
//
//
//	specButtonClearDgt();
//	specInitButton_AddSub();
////	specEncodeUpCommonInit();
////	specEcdNotDgtMenu_Exit();
////	spec_refresh_channal_butColor();
//}
//
//
