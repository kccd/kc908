#include "app_recv_basic.h"


//ID 用于区分当前光标处于什么状态
//0  光标处于置空状态   //1   ATT   //2   REF   //3   AMP  //4  center  //5 span
//6   rbw  //7   fft_det //8  detLev
//20  demod   //21 demod_bw
//30  af_vol  //31 af_bw
static uint8_t recvEncodeSelID = 4;
//#define RECV_ECD_MAX_NUM_BASE 5
void recvEncodeUpCommonInit(void);
void recvEcdUpCommonClearStyle(void);

static void recvEncodeChangeStyle(uint8_t ID,bool isOld)
{
	switch(ID)
	{
		case(1):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->st_obj[0].obj_txt,&apprecv_bsc->menu_bck_style_cannotseld);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->st_obj[0].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(2):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->st_obj[1].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->st_obj[1].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(3):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->st_obj[2].obj_txt,&apprecv_bsc->menu_bck_style_cannotseld);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->st_obj[2].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(4):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->freq_obj.obj_txt,&apprecv_bsc->menu_style_ob_txt);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->freq_obj.obj_txt,&apprecv_bsc->menu_style_ob_txt_ecdsel);
			}
			break;
		}
		case(5):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->span_obj.obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->span_obj.obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(6):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->rbw_obj.obj_txt,&apprecv_bsc->menu_bck_style_cannotseld);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->rbw_obj.obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(7):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->det_top_obj,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->det_top_obj,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(8):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->lev_det_top_obj,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->lev_det_top_obj,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(20):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->ms_obj[0].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->ms_obj[0].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(21):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->ms_obj[1].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->ms_obj[1].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(30):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[0].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[0].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(31):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[1].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[1].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(32):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[2].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[2].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(33):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[3].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[3].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(34):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[4].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[4].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(35):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[5].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[5].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(36):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[6].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[6].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(37):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[7].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[7].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(38):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[8].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[8].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		case(39):{
			if(isOld == true)
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[9].obj_txt,&apprecv_bsc->menu_bck_style);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->AFms_obj[9].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
			}
			break;
		}
		default:
		{
			lv_obj_set_style(apprecv_bsc->st_obj[0].obj_txt,&apprecv_bsc->menu_bck_style_cannotseld);
			lv_obj_set_style(apprecv_bsc->st_obj[1].obj_txt,&apprecv_bsc->menu_bck_style);
			uint8_t temp = 0;
			if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
			{
				if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == true)
				{
					temp = apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual;
				}
				else
				{
					temp = apprecvSaveValue[apprecv_base_chan].Amp_byRef;
				}
			}
			else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
			{
				if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == true)
				{
					temp = apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual;
				}
				else
				{
					temp = apprecvSaveValue[apprecv_base_chan].Amp_byAlc;
				}
			}

			if(temp == 40)
			{
				lv_obj_set_style(apprecv_bsc->st_obj[2].obj_txt,&apprecv_bsc->menu_bck_style_cannotseld_forAmp);
			}
			else
			{
				lv_obj_set_style(apprecv_bsc->st_obj[2].obj_txt,&apprecv_bsc->menu_bck_style_cannotseld);
			}


			lv_obj_set_style(apprecv_bsc->freq_obj.obj_txt,&apprecv_bsc->menu_style_ob_txt);
			lv_obj_set_style(apprecv_bsc->span_obj.obj_txt,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->rbw_obj.obj_txt,&apprecv_bsc->menu_bck_style_cannotseld);
			lv_obj_set_style(apprecv_bsc->det_top_obj,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->lev_det_top_obj,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->ms_obj[0].obj_txt,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->ms_obj[1].obj_txt,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->AFms_obj[0].obj_txt,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->AFms_obj[1].obj_txt,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->AFms_obj[2].obj_txt,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->AFms_obj[3].obj_txt,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->AFms_obj[4].obj_txt,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->AFms_obj[5].obj_txt,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->AFms_obj[6].obj_txt,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->AFms_obj[7].obj_txt,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->AFms_obj[8].obj_txt,&apprecv_bsc->menu_bck_style);
			lv_obj_set_style(apprecv_bsc->AFms_obj[9].obj_txt,&apprecv_bsc->menu_bck_style);
			break;
		}
	}

}
extern int recvEcdATTSel(void * param);
extern int recvEcdREFSel(void * param);
extern int recvEcdAMPSel(void * param);
extern int recvEcdCENTERSel(void * param);
extern int recvEcdSPANSel(void * param);
extern int recvEcdRBWSel(void * param);
extern int recvEcdDETSel(void * param);
extern int recvEcdLevDETSel(void * param);
extern int recvEcdDemodSel(void * param);
extern int recvEcdDemodBwSel(void * param);
extern int recvEcdAFBwSel(void * param);
extern int recvEcdAFVolSel(void * param);
extern int recvEcdAFToneSel(void * param);
extern int recvEcdAFLevSqlSel(void * param);
//extern int recvEcdAFCTCSSSel(void * param);
extern int recvEcdAFCTDTSel(void * param);
extern int recvEcdAFSoundSqlSel(void * param);
extern int recvEcdAFCWToneSel(void * param);
extern int recvEcdAFAGCSel(void * param);
extern int recvEcdAFVADSel(void * param);
extern int recvEcdAFHPFSel(void * param);
static void recvEncodeChangeFun(uint8_t ID)
{
//	printf_str("ID = %d\n",ID);
	switch(ID)
	{
		case(1):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdATTSel);
			break;
		}
		case(2):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdREFSel);
			break;
		}
		case(3):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAMPSel);
			break;
		}
		case(4):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdCENTERSel);
			break;
		}
		case(5):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdSPANSel);
			break;
		}
		case(6):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdRBWSel);
			break;
		}
		case(7):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdDETSel);
			break;
		}
		case(8):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdLevDETSel);
			break;
		}
		case(20):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdDemodSel);
			break;
		}
		case(21):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdDemodBwSel);
			break;
		}
		case(30):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFBwSel);
			break;
		}
		case(31):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFVolSel);
			break;
		}
		case(32):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFToneSel);
			break;
		}
		case(33):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFLevSqlSel);
			break;
		}
		case(34):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFSoundSqlSel);
			break;
		}
		case(35):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFCTDTSel);
			break;
		}
		case(36):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFCWToneSel);
			break;
		}
		case(37):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFAGCSel);
			break;
		}
		case(38):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFVADSel);
			break;
		}
		case(39):{
				recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFHPFSel);
			break;
		}
		default:
		{
			break;
		}
	}
}
void recvAttEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 1;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}
void recvAmpEcdEnterInitBack(void)//用于区分是在amp还是att
{
	recvEcdUpCommonClearStyle();
	if(recvEncodeSelID != 3)
	recvEncodeSelID = 1;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}
void recvRefEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 2;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}
void recvAmpEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 3;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}
void recvCenterEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 4;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}

void recvSpanEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 5;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}

void recvRBWEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 6;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}

void recvDETEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 7;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}
void recvLEVDETEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 8;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}
/////////////////////////////
/*
 *
 *
 */
void recvDEMODEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 20;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}

void recvDEMODBWEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 21;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}

/////////////////////////////
/*
 *
 *
 */
void recvAFBWEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 30;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}

void recvAFVOLEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 31;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}

void recvAFTONEEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 32;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}

void recvAFLEVSQLEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 33;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}

void recvAFSOUNDSQLEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 34;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}
void recvAFCTCDEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 35;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}
void recvAFCWToneEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 36;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}

void recvAFAGCEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 37;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}

void recvAFVADEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 38;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}

void recvAFHPFEcdEnterInit(void)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = 39;
	recvEncodeChangeStyle(recvEncodeSelID,false);
}



static void recvEncodeUpAddSubIDChange(bool is_add)
{
	switch(recvEncodeSelID)
	{
		case(1):{//att
			if(is_add == true)recvEncodeSelID = 2;
						else  recvEncodeSelID = 8;
		}break;
		case(2):{//ref
			if(is_add == true)recvEncodeSelID = 4;
			            else  recvEncodeSelID = 8;
		}break;
		case(3):{//amp
			if(is_add == true)recvEncodeSelID = 4;
						else  recvEncodeSelID = 2;
		}break;
		case(4):{//center
			if(is_add == true)recvEncodeSelID = 5;
						else  recvEncodeSelID = 2;
		}break;
		case(5):{//span
			if(is_add == true)recvEncodeSelID = 7;
						else  recvEncodeSelID = 4;
		}break;
		case(6):{//rbw
			if(is_add == true)recvEncodeSelID = 7;
						else  recvEncodeSelID = 5;
		}break;
		case(7):{//det
			if(apprecv_bsc->EnterModu_flag == true)
			{
				if(is_add == true)recvEncodeSelID = 2;
				            else  recvEncodeSelID = 5;
			}
			else
			{
				if(is_add == true)recvEncodeSelID = 8;
				            else  recvEncodeSelID = 5;
			}
		}break;
		case(8):{//lev_det
			if(apprecv_bsc->EnterModu_flag == true)
			{
				recvEncodeSelID = is_add ? 20 : 21;
			}
			else
			{
				if(is_add == true)recvEncodeSelID = 2;
							else  recvEncodeSelID = 7;
			}
		}break;
		/*****************/
		case(20):{//demod
			if(is_add == true)recvEncodeSelID = 21;
					else  recvEncodeSelID = 8;
		}break;
		case(21):{//demod bw
			recvEncodeSelID = is_add ? 8 : 20;
		}break;
		/**************/
		case(30):{//AF Bw
			if(is_add == true)recvEncodeSelID = 31;
						else  recvEncodeSelID = 39;
		}break;//AF Vol
		case(31):{
			if(is_add == true)recvEncodeSelID = 32;
						else  recvEncodeSelID = 30;
		}break;//AF TONE
		case(32):{
			if(is_add == true)recvEncodeSelID = 33;
						else  recvEncodeSelID = 31;
		}break;//AF LevSql
		case(33):{
			if(is_add == true)recvEncodeSelID = 34;
						else  recvEncodeSelID = 32;
		}break;
		case(34):{//AF SoundSql
			if(is_add == true)recvEncodeSelID = 35;
						else  recvEncodeSelID = 33;
		}break;
		case(35):{//CTDT
			if(is_add == true)recvEncodeSelID = 36;
						else  recvEncodeSelID = 34;
		}break;
		case(36):{//cwTone
			if(is_add == true)recvEncodeSelID = 37;
						else  recvEncodeSelID = 35;
		}break;
		case(37):{//agc
			if(is_add == true)recvEncodeSelID = 38;
						else  recvEncodeSelID = 36;
		}break;
		case(38):{//vad
			if(is_add == true)recvEncodeSelID = 39;
						else  recvEncodeSelID = 37;
		}break;
		case(39):{//HPF
			if(is_add == true)recvEncodeSelID = 30;
						else  recvEncodeSelID = 38;
		}break;
	}
}
extern void recvEcdSetInitChange(uint8_t ID,bool isOld);
int recvEncodeUpAddCommon(void * param)
{
//	pubNumKey_enter_exit();
	recvButtonClearDgt();
	recvEncodeChangeStyle(recvEncodeSelID,true);
//	printf_str("recvEncodeSelID = %d\n",recvEncodeSelID);

	recvEncodeUpAddSubIDChange(true);
//	if(recvEncodeSelID < RECV_ECD_MAX_NUM_BASE)
//		recvEncodeSelID++;
//	else
//		recvEncodeSelID = 1;
	recvEncodeChangeStyle(recvEncodeSelID,false);
	recvEncodeChangeFun(recvEncodeSelID);
	pubNumKey_enter_exit();
	recvEcdSetInitChange(recvEncodeSelID,false);
//	printf_str("recvEncodeSelID = %d\n",recvEncodeSelID);
	return 0;
}
void recvEncodeSetChgRefresh(void)
{
	pubNumKey_enter_exit();
	recvEcdSetInitChange(recvEncodeSelID,false);
}
int recvEncodeUpSubCommon(void * param)
{
//	pubNumKey_enter_exit();
	recvButtonClearDgt();
	recvEncodeChangeStyle(recvEncodeSelID,true);
	recvEncodeUpAddSubIDChange(false);
//	if(recvEncodeSelID <= 1)
//		recvEncodeSelID = RECV_ECD_MAX_NUM_BASE;
//	else
//		recvEncodeSelID--;
	recvEncodeChangeStyle(recvEncodeSelID,false);
	recvEncodeChangeFun(recvEncodeSelID);
	pubNumKey_enter_exit();
	recvEcdSetInitChange(recvEncodeSelID,false);
//	printf_str("recvEncodeSelID = %d\n",recvEncodeSelID);
	return 0;
}
void recvEncodeUpCommonInit(void)
{
	recvEncodeChangeStyle(recvEncodeSelID,false);
	recvEncodeChangeFun(recvEncodeSelID);
}
void recvEcodeUpCommonInit_first(void)
{
	if(recvEncodeSelID > 10)recvEncodeSelID = 4;
	recvEncodeChangeStyle(recvEncodeSelID,false);
	recvEncodeChangeFun(recvEncodeSelID);
	pubNumKey_enter_exit();
	recvEcdSetInitChange(recvEncodeSelID,false);
}
void recvEcdUpCommonClearStyle(void)
{
//	printf_str("recvEncodeSelID = %d\n",recvEncodeSelID);
	recvEncodeChangeStyle(0,true);
}

uint8_t recvEcdGetSelID(void)
{
	return recvEncodeSelID;
}

void recvLeaveReturnSetSelID(uint8_t setID)
{
	recvEcdUpCommonClearStyle();
	recvEncodeSelID = setID;
	recvEncodeUpCommonInit();
}

