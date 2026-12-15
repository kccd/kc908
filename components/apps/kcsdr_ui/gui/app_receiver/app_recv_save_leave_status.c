#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"
#include "app_recv_shiftFun.h"
#include "app_recv_vfo.h"
#define USE_LEAVE_DEBUG
apprecv_leaveStatus_t apprecv_leaveStr={
	0,//uint8_t win_status;
	4,//uint8_t cursor_marker;
	0,//uint8_t is_demod_af;
	0,//uint8_t vfo_status;
};

extern uint8_t recvEcdGetSelID(void);
extern uint8_t apprecv_getVFOchanEnterMode(void);
void apprecvSyncAutoMarkerFlag(void)
{
	for(uint8_t i = 0;i < 4;i++)
	{
		apprecvSaveValue[apprecv_base_chan].mrkAutoOnOff_SAVE[i] = recv_dis->mrkAutoOnOff[i];
		printf_str("init_recv_dis = %d;apprecv_base_chan = %d\n",apprecvSaveValue[apprecv_base_chan].mrkAutoOnOff_SAVE[i],apprecv_base_chan);
	}

}


void apprecvExitSaveLeaveStatus(void)
{
	if(CUR_UI_STATUS != RECEIVER)return;
	apprecv_leaveStr.win_status = appRecv_win_mode_now_dis;
	apprecv_leaveStr.cursor_marker = recvEcdGetSelID();
	if(apprecv_bsc->EnterAF_flag == true)
	{
		apprecv_leaveStr.is_demod_af = 1;
	}
	else if(apprecv_bsc->EnterModu_flag == true)
	{
		apprecv_leaveStr.is_demod_af = 2;
	}
	else
	{
		apprecv_leaveStr.is_demod_af = 0;
	}
	apprecv_leaveStr.vfo_status = apprecv_getVFOchanEnterMode();

	apprecvSyncAutoMarkerFlag();
#ifdef USE_LEAVE_DEBUG
	printf_str("apprecv_leaveStr.win_status = %d\n",apprecv_leaveStr.win_status);
	printf_str("apprecv_leaveStr.cursor_marker = %d\n",apprecv_leaveStr.cursor_marker);
	printf_str("apprecv_leaveStr.is_demod_af = %d\n",apprecv_leaveStr.is_demod_af);
	printf_str("apprecv_leaveStr.vfo_status = %d\n",apprecv_leaveStr.vfo_status);
#endif
}
extern void recvLeaveReturnAF(void);
extern void recvLeaveReturnAFMore(void);
extern void recvLeaveReturnAFMoreAFBW(void);
extern void recvLeaveReturnWF(void);
extern void recvLeaveReturnWFToning(void);
extern void recvLeaveReturnDPX(void);
extern void recvLeaveReturnDPXMore(void);
extern void recvLeaveReturnAntGain(void);
extern void recvLeaveReturnLevel(void);
extern void recvLeaveReturnLevelOffset(void);
extern void recvLeaveReturnDPXMoreSelColor(void);
//判断退出前是否打开过窗口 ，如果打开过，则恢复该打开的窗口
//返回值 0 ->没有打开 1->打开AF 2->打开DEMOD 3->执行过操作，但是非12情况
static uint8_t recvReturnWin(uint8_t winStatus)
{   //,1->解调窗口
	if(winStatus == 1)
	{
		recv_shift_demod(NULL);
		return 2;
	}//，2->解调带宽的窗口
	else if(winStatus == 2)
	{
		recv_shift_IF_BW_chg(NULL);
		return 2;
	}//，3->AFbw
	else if(winStatus == 3)
	{
		recvLeaveReturnAF();
		recvLeaveReturnAFMore();
		recvLeaveReturnAFMoreAFBW();
		return 1;
	}//4->瀑布图
	else if(winStatus == 4)
	{
		recvInitButtonMore(NULL);
		recvLeaveReturnWF();
		recvLeaveReturnWFToning();
		return 3;
	}//8-dpx (maxmin color add sub)
	else if(winStatus == 8)
	{
		recvInitButtonMore(NULL);
		recvLeaveReturnDPX();
		recvLeaveReturnDPXMore();
		return 3;
	}//9-antGain
	else if(winStatus == 9)
	{
		recvInitButtonMore(NULL);
		recvInitButtonMore(NULL);
		recvLeaveReturnAntGain();
		return 3;
	}// 10 - lev Offset
	else if(winStatus == 10)
	{
		recvLeaveReturnLevel();
		recvLeaveReturnLevelOffset();
		return 3;
	}//11 - dpx (color select)
	else if(winStatus == 11)
	{
		recvInitButtonMore(NULL);
		recvLeaveReturnDPX();
		recvLeaveReturnDPXMore();
		recvLeaveReturnDPXMoreSelColor();
		return 3;
	}
	//12-dpx ( add sub)
	else if(winStatus == 12)
	{
		recvInitButtonMore(NULL);
		recvLeaveReturnDPX();
		recvLeaveReturnDPXMore();
		recvLeaveReturnDPXMore();
		return 3;
	}//
//	else if(winStatus == 13)
//	{
//
//	}

	return 0;
}
extern void recvLeaveReturnVFOSave(void);
extern void recvLeaveReturnVFOReadList(void);
extern void recvLeaveReturnVFOReadPeakList(void);
extern void recvLeaveReturnVFOlist(void);
extern void recvLeaveReturnVFOlistCHSaveAs(void);
extern void recvLeaveReturnPeaklistSaveAs(void);
extern int  recvCHNum;
extern void apprecv_VFO_GotoTheIndex(void);
extern int appRecvPeakList(void * param);
static uint8_t recvReturnVFO(uint8_t VFOStatus)
{  //0 default  1 vfo ->save
	if(VFOStatus == 1)
	{
		int Index = recvCHNum;
		appRecvChannelSave(NULL);
		recvLeaveReturnVFOSave();
		recvCHNum = Index;
		apprecv_VFO_GotoTheIndex();
		return 4;
	}//2 vfo ->read
	else if(VFOStatus == 2)
	{
		appRecvChannelSave(NULL);
		recvLeaveReturnVFOReadList();
		return 4;
	}
	//3 chan ->list
	else if(VFOStatus == 3)
	{
		appRecvChannel(NULL);
		recvLeaveReturnVFOlist();
		return 4;
	}
	//4chan->save as
	else if(VFOStatus == 4)
	{
		int Index = recvCHNum;
		appRecvChannel(NULL);
		recvLeaveReturnVFOlistCHSaveAs();
		recvCHNum = Index;
		apprecv_VFO_GotoTheIndex();
		return 4;
	}
	//5 vfo ->peak list
	else if(VFOStatus == 5)
	{
//		appRecvChannelSave(NULL);
		appRecvPeakList(NULL);
		recvLeaveReturnVFOReadPeakList();
		return 4;
	}
	else if(VFOStatus == 6)
	{
		int Index = recvCHNum;
		appRecvPeakList(NULL);
		recvLeaveReturnPeaklistSaveAs();
		recvCHNum = Index;
		apprecv_VFO_GotoTheIndex();
		return 4;
	}
	return 0;
}
extern void recvLeaveReturnSetSelID(uint8_t setID);
void recvReturnOldLeaveMode(void)
{
//	printf_str("empty is_first!!!!!!!!!!!!\n");
	uint8_t Status = 0;
	Status = recvReturnWin(apprecv_leaveStr.win_status);//0->没有打开 1->打开AF 2->打开DEMOD 3->执行了其他操作
#ifdef USE_LEAVE_DEBUG
	printf_str("win_status = %d\n",Status);
#endif
	if(Status != 0)return;
	Status = recvReturnVFO(apprecv_leaveStr.vfo_status);//0->没有打开 4-》打开vfo
#ifdef USE_LEAVE_DEBUG
	printf_str("vfo_status = %d\n",Status);
#endif
	if(Status != 0)return;

	if(apprecv_leaveStr.is_demod_af == 1)
	{
		recvLeaveReturnAF();
		recvLeaveReturnSetSelID(apprecv_leaveStr.cursor_marker);
	}
	else if(apprecv_leaveStr.is_demod_af == 2)
	{
		recvModuMenu_Enter(NULL);
		recvLeaveReturnSetSelID(apprecv_leaveStr.cursor_marker);
	}
	else
	{
		recvLeaveReturnSetSelID(apprecv_leaveStr.cursor_marker);
	}
#ifdef USE_LEAVE_DEBUG
	printf_str("apprecv_leaveStr.win_status = %d\n",apprecv_leaveStr.win_status);
	printf_str("apprecv_leaveStr.cursor_marker = %d\n",apprecv_leaveStr.cursor_marker);
	printf_str("apprecv_leaveStr.is_demod_af = %d\n",apprecv_leaveStr.is_demod_af);
	printf_str("apprecv_leaveStr.vfo_status = %d\n",apprecv_leaveStr.vfo_status);
#endif

}

