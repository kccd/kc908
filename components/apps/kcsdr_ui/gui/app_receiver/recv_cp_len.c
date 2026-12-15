//#include "recv_cp_len.h"
//
//extern uint8_t appRecv_win_mode_now_dis;
//extern apprecv_basic_t * apprecv_bsc;
//
//static void recvCP_LEN_initstyle(void)
//{
//	lv_style_copy(&apprecv_bsc->CP_LEN_bck_style, &lv_style_pretty);
//	apprecv_bsc->CP_LEN_bck_style.text.color = LV_COLOR_BLACK;
//	apprecv_bsc->CP_LEN_bck_style.body.main_color = LV_COLOR_MAKE(0xCC,0xCC,0xCC);
//	apprecv_bsc->CP_LEN_bck_style.body.grad_color = LV_COLOR_MAKE(0xCC,0xCC,0xCC);
//	apprecv_bsc->CP_LEN_bck_style.body.padding.hor = 0;
//	apprecv_bsc->CP_LEN_bck_style.body.padding.ver = 0;
//	apprecv_bsc->CP_LEN_bck_style.body.radius = 0;
//}
//void recvCP_LENInitDis(void)
//{
//	recvCP_LEN_initstyle();
//	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
//	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&apprecv_bsc->CP_LEN_bck_style);
//	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,200, 100);
//	lv_obj_set_pos(apprecv_bsc->newMsgWinObj,200,180);
//	appRecv_win_mode_now_dis = 7;
//
//	apprecv_bsc->CT_DT_top_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
//	lv_obj_set_style(apprecv_bsc->CT_DT_top_obj,&apprecv_bsc->menu_bck_style);
//	lv_label_set_body_draw(apprecv_bsc->CT_DT_top_obj,true);
//	lv_label_set_text(apprecv_bsc->CT_DT_top_obj,cp_recv_CTDTSQL_demod1[str_recv.en_lan][APP_RECEIVER_NAME]);
//
//
//	apprecv_bsc->CT_DT_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
//	lv_obj_set_style(apprecv_bsc->CT_DT_obj,&apprecv_bsc->CTDT_bck_style);
//
//	apprecv_bsc->CTDT_numtop_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
//	lv_obj_set_style(apprecv_bsc->CTDT_numtop_obj,&apprecv_bsc->menu_bck_style);
//	lv_label_set_body_draw(apprecv_bsc->CTDT_numtop_obj,true);
//
//	apprecv_bsc->CTDT_num_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
//	lv_obj_set_style(apprecv_bsc->CTDT_num_obj,&apprecv_bsc->CTDT_bck_style);
//
//
//	apprecv_bsc->CTDT_othtop_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
//	lv_obj_set_style(apprecv_bsc->CTDT_othtop_obj,&apprecv_bsc->menu_bck_style);
//	lv_label_set_body_draw(apprecv_bsc->CTDT_othtop_obj,true);
//
//	apprecv_bsc->CTDT_oth_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
//	lv_obj_set_style(apprecv_bsc->CTDT_oth_obj,&apprecv_bsc->CTDT_bck_style);
//
//	apprecv_bsc->CTDT_num_unit_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
//	lv_obj_set_style(apprecv_bsc->CTDT_num_unit_obj,&apprecv_bsc->CTDT_bck_style);
//
//	apprecv_bsc->CTDT_oth_unit_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
//	lv_obj_set_style(apprecv_bsc->CTDT_oth_unit_obj,&apprecv_bsc->CTDT_bck_style);
//	char buf[100];
//	if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 1)
//	{
//		lv_label_set_text(apprecv_bsc->CT_DT_obj,cp_recv_CTCSSSQL[str_recv.en_lan][APP_RECEIVER_NAME]);
//		lv_label_set_text(apprecv_bsc->CTDT_numtop_obj,cp_recv_CTfreq1[str_recv.en_lan][APP_RECEIVER_NAME]);
//		snprintf(buf,100,"%.1f",apprecvSaveValue[apprecv_base_chan].ctdtsql_ct);
//		lv_label_set_text(apprecv_bsc->CTDT_num_obj,buf);
//		lv_label_set_text(apprecv_bsc->CTDT_num_unit_obj,"Hz");
//		lv_label_set_text(apprecv_bsc->CTDT_othtop_obj,cp_recv_CTphase1[str_recv.en_lan][APP_RECEIVER_NAME]);
//		snprintf(buf,100,"%d",apprecvSaveValue[apprecv_base_chan].ctsql_phase);
//		lv_label_set_text(apprecv_bsc->CTDT_oth_obj,buf);
//		lv_label_set_text(apprecv_bsc->CTDT_oth_unit_obj,"°");
//	}
//	else if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 2)
//	{
//		lv_label_set_text(apprecv_bsc->CT_DT_obj,cp_recv_DTCSSSQL[str_recv.en_lan][APP_RECEIVER_NAME]);
//		lv_label_set_text(apprecv_bsc->CTDT_numtop_obj,cp_recv_DTCode1[str_recv.en_lan][APP_RECEIVER_NAME]);
//		snprintf(buf,100,"%d",apprecvSaveValue[apprecv_base_chan].ctdtsql_dt);
//		lv_label_set_text(apprecv_bsc->CTDT_num_obj,buf);
//		lv_label_set_text(apprecv_bsc->CTDT_othtop_obj,cp_recv_DTInv1[str_recv.en_lan][APP_RECEIVER_NAME]);
//		if(apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag == true)
//		{
//			lv_label_set_text(apprecv_bsc->CTDT_oth_obj,"ON");
//		}
//		else
//		{
//			lv_label_set_text(apprecv_bsc->CTDT_oth_obj,"OFF");
//		}
//		lv_obj_set_hidden(apprecv_bsc->CTDT_num_unit_obj,true);
//		lv_obj_set_hidden(apprecv_bsc->CTDT_oth_unit_obj,true);
//	}
//	lv_obj_set_pos(apprecv_bsc->CT_DT_top_obj, 20,10);
//	lv_obj_align(apprecv_bsc->CT_DT_obj,apprecv_bsc->CT_DT_top_obj,LV_ALIGN_OUT_RIGHT_MID,7,0);
//
//	lv_obj_set_pos(apprecv_bsc->CTDT_numtop_obj, 20,41);
//	lv_obj_align(apprecv_bsc->CTDT_num_obj,apprecv_bsc->CTDT_numtop_obj,LV_ALIGN_OUT_RIGHT_MID,7,0);
//
//	lv_obj_set_pos(apprecv_bsc->CTDT_othtop_obj, 20,72);
//	lv_obj_align(apprecv_bsc->CTDT_oth_obj,apprecv_bsc->CTDT_othtop_obj,LV_ALIGN_OUT_RIGHT_MID,7,0);
//
//	lv_obj_align(apprecv_bsc->CTDT_num_unit_obj,apprecv_bsc->CTDT_num_obj,LV_ALIGN_OUT_RIGHT_MID,4,0);
//	lv_obj_align(apprecv_bsc->CTDT_oth_unit_obj,apprecv_bsc->CTDT_oth_obj,LV_ALIGN_OUT_RIGHT_MID,4,0);
//}
//static void exitWin(void)
//{
//	if(apprecv_bsc->newMsgWinObj != NULL)
//	{
//		lv_obj_del(apprecv_bsc->newMsgWinObj);
//		apprecv_bsc->newMsgWinObj = NULL;
//		appRecv_win_mode_now_dis = 0;
//	}
//}
//void recv_CP_LEN_Exit_Win(void)
//{
//	exitWin();
//}
//int recvCP_LEN(void * param)
//{
//	exitWin();
//	recvCP_LENInitDis();
//	return 0;
//}
// int recvSqlCt(void* param)
//{
//	recvSqlCTDT(param);
//	recvCTFreqDgtKeyInit(1);
//	recvSqlCt_but(param);
//	refreshCTDTDis();
//	return 0;
//}
//static int recvSqlCtDt_exit(void * param)
//{
//	pubNumKey_enter_exit();
//	recvInitButton();
//	exitWin();
//	recvSqlCTDT_but(param);
//	return 0;
//}
//static void recvExitNumKeyCtFreq(void)
//{
//	void * param = NULL;
//	recvSqlCt_but(param);
//}
//static double ctfreq_step = 1.0;
//static void recvSetCtFreq(uint8_t style)
//{
//	apprecvSaveValue[apprecv_base_chan].ctdtsql_ct = (float)pubNumKey->set_value;
//	ctfreq_step = pubNumKey->set_step;
//	if(style == 1)return;
//	lv_obj_set_style(apprecv_bsc->CTDT_num_obj,&apprecv_bsc->CTDT_bck_style);
//	refreshCTDTDis();
//	recvCTFreqDgtKeyInit(1);
//}
//
//static void recvCTFreqDgtKeyInit(uint8_t style)
//{
//
//	pubNumKey->data_accuracy.interger_long = 3;
//	pubNumKey->data_accuracy.decimal_long = 1;
//	pubNumKey->data_accuracy.bufsize_long = 5;
//	pubNumKey->data_redefine_uint = false;
//	pubNumKey->data_symbol =false;
//	pubNumKey->set_max_value =300;
//	pubNumKey->set_min_value =0;
//	pubNumKey->set_step = ctfreq_step;
//	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].ctdtsql_ct;
//	pubNumKey->exit_refresh_button = recvExitNumKeyCtFreq;
//	pubNumKey->set_value_fun = recvSetCtFreq;
//	pubNumKey->topObjBck = apprecv_bsc->CTDT_numtop_obj;
//	pubNumKey->numObj = apprecv_bsc->CTDT_num_obj;
//	pubNumKey->unitObj = apprecv_bsc->CTDT_num_unit_obj;
//	pubNumKey->font = LV_FONT_DEFAULT;
//	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
//	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
//	pubNumKey->pubdgtbtn = &recvDgtBtn;
//	pubNumKey->pubMainMenu =&recvMainMenu;
//	pubNumKey->align_style =11;
//	pubNumKey->enableDisStr = false;
//	snprintf(pubNumKey->unit,20,"%s","Hz");
//	if(style == 0)
//	{
//		pub_numkey_init();
//	}
//	else
//	{
//		other_pubnumkey_enterinit();
//	}
//}
//static void recvExitNumKeyCtPhase(void)
//{
//	void * param = NULL;
//	recvSqlCt_but(param);
//}
//static int16_t ctphase_step = 1;
//static void recvSetCtPhase(uint8_t style)
//{
//	apprecvSaveValue[apprecv_base_chan].ctsql_phase = (int16_t)pubNumKey->set_value;
//	ctphase_step = (int16_t)pubNumKey->set_step;
//	if(style == 1)return;
//	lv_obj_set_style(apprecv_bsc->CTDT_oth_obj,&apprecv_bsc->CTDT_bck_style);
//	refreshCTDTDis();
//	recvCTPhaseDgtKeyInit(1);
//}
//static void recvCTPhaseDgtKeyInit(uint8_t style)
//{
//	pubNumKey->data_accuracy.interger_long = 3;
//	pubNumKey->data_accuracy.decimal_long = 0;
//	pubNumKey->data_accuracy.bufsize_long = 3;
//	pubNumKey->data_redefine_uint = false;
//	pubNumKey->data_symbol =true;
//	pubNumKey->set_max_value =180;
//	pubNumKey->set_min_value =-180;
//	pubNumKey->set_step = (double)ctphase_step;
//	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].ctsql_phase;
//	pubNumKey->exit_refresh_button = recvExitNumKeyCtPhase;
//	pubNumKey->set_value_fun = recvSetCtPhase;
//	pubNumKey->topObjBck = apprecv_bsc->CTDT_othtop_obj;
//	pubNumKey->numObj = apprecv_bsc->CTDT_oth_obj;
//	pubNumKey->unitObj = apprecv_bsc->CTDT_oth_unit_obj;
//	pubNumKey->font = LV_FONT_DEFAULT;
//	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
//	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
//	pubNumKey->pubdgtbtn = &recvDgtBtn;
//	pubNumKey->pubMainMenu =&recvMainMenu;
//	pubNumKey->align_style =11;
//	pubNumKey->enableDisStr = false;
//	snprintf(pubNumKey->unit,20,"%s","°");
//	if(style == 0)
//	{
//		pub_numkey_init();
//	}
//	else
//	{
//		other_pubnumkey_enterinit();
//	}
//}
//static int recvSqlCtFreq(void* param)
//{
//	pubNumKey_enter_exit();
//	lv_obj_set_style(apprecv_bsc->CTDT_num_obj,&apprecv_bsc->CTDT_bck_style);
//	lv_obj_set_style(apprecv_bsc->CTDT_oth_obj,&apprecv_bsc->CTDT_bck_style);
//	recvCTFreqDgtKeyInit(0);
//	return 0;
//}
//static int recvSqlCtPhase(void* param)
//{
//	pubNumKey_enter_exit();
//	lv_obj_set_style(apprecv_bsc->CTDT_num_obj,&apprecv_bsc->CTDT_bck_style);
//	lv_obj_set_style(apprecv_bsc->CTDT_oth_obj,&apprecv_bsc->CTDT_bck_style);
//	recvCTPhaseDgtKeyInit(0);
//	return 0;
//}
//static int recvSqlCt_but(void * param)
//{
//	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCtDt_exit);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_CTfreq[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCtFreq);
//	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_CTphase[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCtPhase);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	return 0;
//}
//static void recvExitNumKeyDTCode(void)
//{
//	void * param = NULL;
//	recvSqlDt_but(param);
//}
//static uint16_t dtcode_step = 1;
//static void recvSetDTCode(uint8_t style)
//{
//	apprecvSaveValue[apprecv_base_chan].ctdtsql_dt = (uint16_t)pubNumKey->set_value;
//	dtcode_step = (uint16_t)pubNumKey->set_step;
//	if(style == 1)return;
//	lv_obj_set_style(apprecv_bsc->CTDT_num_obj,&apprecv_bsc->CTDT_bck_style);
//	refreshCTDTDis();
//	recvDTCodeDgtKeyInit(1);
//}
//static void recvDTCodeDgtKeyInit(uint8_t style)
//{
//	pubNumKey->data_accuracy.interger_long = 3;
//	pubNumKey->data_accuracy.decimal_long = 0;
//	pubNumKey->data_accuracy.bufsize_long = 3;
//	pubNumKey->data_redefine_uint = false;
//	pubNumKey->data_symbol =false;
//	pubNumKey->set_max_value =777;
//	pubNumKey->set_min_value =0;
//	pubNumKey->set_step = dtcode_step;
//	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].ctdtsql_dt;
//	pubNumKey->exit_refresh_button = recvExitNumKeyDTCode;
//	pubNumKey->set_value_fun = recvSetDTCode;
//	pubNumKey->topObjBck = apprecv_bsc->CTDT_numtop_obj;
//	pubNumKey->numObj = apprecv_bsc->CTDT_num_obj;
//	pubNumKey->unitObj = apprecv_bsc->CTDT_num_unit_obj;
//	pubNumKey->font = LV_FONT_DEFAULT;
//	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
//	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
//	pubNumKey->pubdgtbtn = &recvDgtBtn;
//	pubNumKey->pubMainMenu =&recvMainMenu;
//	pubNumKey->align_style =11;
//	pubNumKey->enableDisStr = false;
//	snprintf(pubNumKey->unit,20,"%s"," ");
//	if(style == 0)
//	{
//		pub_numkey_init();
//	}
//	else
//	{
//		other_pubnumkey_enterinit();
//	}
//}
//static int recvSqlDtCode(void* param)
//{
//	pubNumKey_enter_exit();
//	lv_obj_set_style(apprecv_bsc->CTDT_num_obj,&apprecv_bsc->CTDT_bck_style);
//	lv_obj_set_style(apprecv_bsc->CTDT_oth_obj,&apprecv_bsc->CTDT_bck_style);
//	recvDTCodeDgtKeyInit(0);
//	return 0;
//}
//static int recvSqlDtInv(void * param)
//{
//	if(apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag == false)
//	{
//		apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag = true;
//		lv_label_set_text(apprecv_bsc->CTDT_oth_obj,"ON");
//	}
//	else
//	{
//		apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag = false;
//		lv_label_set_text(apprecv_bsc->CTDT_oth_obj,"OFF");
//	}
//	itf_recvDTCT();
//	return 0;
//}
//static int recvSqlDt_but(void * param)
//{
//	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCtDt_exit);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_DTCode[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlDtCode);
//	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_DTInv[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlDtInv);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	return 0;
//}

//static int recvSqlCTDtOFF(void* param)
//{
//	apprecvSaveValue[apprecv_base_chan].ctdtsql_mode = 0;
//	refreshCTDTDis();
//	return 0;
//}
//static int recvSqlCTDT_but(void *param)
//{
//	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuSql);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_CTCSSSQL[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCt);
//	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_DTCSSSQL[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlDt);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_off[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCTDtOFF);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	return 0;
//}
///******************/
//static int recvMenuSqlExit(void * param)
//{
//	recvAFmenu(param);
//	return 0;
//}
//static int recvMenuSql(void * param)
//{
//	pubNumKey_enter_exit();
//	recvInitButton();
//	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuSqlExit);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_levSQL_demod[str_recv.en_lan][APP_RECEIVER_NAME],intrecvMenuLevSql);
//	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_soundSQL_demod[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuSoundSql);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_CTDTSQL_demod[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCTDT_but);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	return 0;
//}
