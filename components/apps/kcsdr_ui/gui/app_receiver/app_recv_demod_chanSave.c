#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"
#include "app_recv_shiftFun.h"
#include "app_recv_vfo.h"
//#define DEMOD_CHANSAVE_DEBUG


#define DEMOD_RANG1_MIN 0*1e6
#define DEMOD_RANG1_MAX 1.8*1e6

#define DEMOD_RANG2_MIN 1.8*1e6
#define DEMOD_RANG2_MAX 28*1e6

#define DEMOD_RANG3_MIN 28*1e6
#define DEMOD_RANG3_MAX 30*1e6

#define DEMOD_RANG4_MIN 30*1e6
#define DEMOD_RANG4_MAX 76*1e6

#define DEMOD_RANG5_MIN 76*1e6
#define DEMOD_RANG5_MAX 108*1e6

#define DEMOD_RANG6_MIN 108*1e6
#define DEMOD_RANG6_MAX 136*1e6

#define DEMOD_RANG7_MIN 136*1e6
#define DEMOD_RANG7_MAX 174*1e6

#define DEMOD_RANG8_MIN 174*1e6
#define DEMOD_RANG8_MAX 320*1e6

#define DEMOD_RANG9_MIN 320*1e6
#define DEMOD_RANG9_MAX 470*1e6

#define DEMOD_RANG10_MIN 470*1e6
#define DEMOD_RANG10_MAX 520*1e6

#define DEMOD_RANG11_MIN 520*1e6
#define DEMOD_RANG11_MAX 840*1e6

#define DEMOD_RANG12_MIN 840*1e6
#define DEMOD_RANG12_MAX 860*1e6

#define DEMOD_RANG13_MIN 860*1e6
#define DEMOD_RANG13_MAX 868*1e6

#define DEMOD_RANG14_MIN 868*1e6
#define DEMOD_RANG14_MAX 1200*1e6

#define DEMOD_RANG15_MIN 1200*1e6
#define DEMOD_RANG15_MAX 1300*1e6

#define DEMOD_RANG16_MIN 1300*1e6
#define DEMOD_RANG16_MAX 1427*1e6

#define DEMOD_RANG17_MIN 1427*1e6
#define DEMOD_RANG17_MAX 1500*1e6

#define DEMOD_RANG18_MIN 1500*1e6
#define DEMOD_RANG18_MAX 2400*1e6

#define DEMOD_RANG19_MIN 2400*1e6
#define DEMOD_RANG19_MAX 2500*1e6



extern bool VfoChangeEnable;
extern bool recv_chg_ch_flag;
extern void recv_main(void);

extern const apprecvSaveValue_t recvStrDefaultPara;

static int64_t old_center = 0;
static uint8_t old_apprecv_base_chan = 0;
static uint8_t old_chan[3] = {0,0,0};

apprecvSaveValue_t apprecvSaveValueA[DEMOD_CHANNUM];
apprecvSaveValue_t apprecvSaveValueB[DEMOD_CHANNUM];
apprecvSaveValue_t apprecvSaveValueD[DEMOD_CHANNUM];

/*
 * 结构体初始化，开机启动ui的第一件事就是初始化该结构体
 */
extern void recvInitABChanParam(apprecvSaveValue_t *A,apprecvSaveValue_t *B,apprecvSaveValue_t *D);
void apprecvDemodChanInitFirst(void)
{
//printf_str("init_______\n");
	int i = 0;
	for(i = 0;i < 4;i++)
	{
		apprecvSaveValue[i] = recvStrDefaultPara;
	}

	snprintf(apprecvSaveValue[0].data_name,20,"%s","VFOA");
	snprintf(apprecvSaveValue[1].data_name,20,"%s","VFOB");
	snprintf(apprecvSaveValue[2].data_name,20,"%s","CH");
	snprintf(apprecvSaveValue[3].data_name,20,"%s","VFOD");

	for(i = 0;i < DEMOD_CHANNUM;i++)
	{
		apprecvSaveValueA[i] = recvStrDefaultPara;
		snprintf(apprecvSaveValueA[i].data_name,20,"%s","VFOA");
		apprecvSaveValueB[i] = recvStrDefaultPara;
		snprintf(apprecvSaveValueB[i].data_name,20,"%s","VFOB");
		apprecvSaveValueD[i] = recvStrDefaultPara;
		snprintf(apprecvSaveValueD[i].data_name,20,"%s","VFOD");
	}
	recvInitABChanParam(apprecvSaveValueA,apprecvSaveValueB,apprecvSaveValueD);
}


/* 0 ->在所有通道范围之外,以后考虑可能需要由用户自行设置频段
 * 1 ->范围1
 * 2 ->范围2
 * 3 ->范围3
 */
static uint8_t appRecvJudgeChanShould_new(int64_t freq_center)
{

	uint8_t now_chan = 0;
	if(freq_center == DEMOD_RANG1_MIN)
	{
		now_chan = 1;
	}
	else if(freq_center > DEMOD_RANG1_MIN && freq_center < DEMOD_RANG1_MAX)
	{
		now_chan = 2;
	}
	else if(freq_center == DEMOD_RANG2_MIN)
	{
		now_chan = 3;
	}
	else if(freq_center > DEMOD_RANG2_MIN && freq_center < DEMOD_RANG2_MAX)
	{
		now_chan = 4;
	}
	else if(freq_center == DEMOD_RANG3_MIN)
	{
		now_chan = 5;
	}
	else if(freq_center > DEMOD_RANG3_MIN && freq_center < DEMOD_RANG3_MAX)
	{
		now_chan = 6;
	}
	else if(freq_center == DEMOD_RANG4_MIN)
	{
		now_chan = 7;
	}
	else if(freq_center > DEMOD_RANG4_MIN && freq_center < DEMOD_RANG4_MAX)
	{
		now_chan = 8;
	}
	else if(freq_center == DEMOD_RANG5_MIN)
	{
		now_chan = 9;
	}
	else if(freq_center > DEMOD_RANG5_MIN && freq_center < DEMOD_RANG5_MAX)
	{
		now_chan = 10;
	}
	else if(freq_center == DEMOD_RANG6_MIN)
	{
		now_chan = 11;
	}
	else if(freq_center > DEMOD_RANG6_MIN && freq_center < DEMOD_RANG6_MAX)
	{
		now_chan = 12;
	}
	else if(freq_center == DEMOD_RANG7_MIN)
	{
		now_chan = 13;
	}
	else if(freq_center > DEMOD_RANG7_MIN && freq_center < DEMOD_RANG7_MAX)
	{
		now_chan = 14;
	}
	else if(freq_center == DEMOD_RANG8_MIN)
	{
		now_chan = 15;
	}
	else if(freq_center > DEMOD_RANG8_MIN && freq_center < DEMOD_RANG8_MAX)
	{
		now_chan = 16;
	}
	else if(freq_center == DEMOD_RANG9_MIN)
	{
		now_chan = 17;
	}
	else if(freq_center > DEMOD_RANG9_MIN && freq_center < DEMOD_RANG9_MAX)
	{
		now_chan = 18;
	}
	else if(freq_center == DEMOD_RANG10_MIN)
	{
		now_chan = 19;
	}
	else if(freq_center > DEMOD_RANG10_MIN && freq_center < DEMOD_RANG10_MAX)
	{
		now_chan = 20;
	}
	else if(freq_center == DEMOD_RANG11_MIN)
	{
		now_chan = 21;
	}
	else if(freq_center > DEMOD_RANG11_MIN && freq_center < DEMOD_RANG11_MAX)
	{
		now_chan = 22;
	}
	else if(freq_center == DEMOD_RANG12_MIN)
	{
		now_chan = 23;
	}
	else if(freq_center > DEMOD_RANG12_MIN && freq_center < DEMOD_RANG12_MAX)
	{
		now_chan = 24;
	}
	else if(freq_center == DEMOD_RANG13_MIN)
	{
		now_chan = 25;
	}
	else if(freq_center > DEMOD_RANG13_MIN && freq_center < DEMOD_RANG13_MAX)
	{
		now_chan = 26;
	}
	else if(freq_center == DEMOD_RANG14_MIN)
	{
		now_chan = 27;
	}
	else if(freq_center > DEMOD_RANG14_MIN && freq_center < DEMOD_RANG14_MAX)
	{
		now_chan = 28;
	}
	else if(freq_center == DEMOD_RANG15_MIN)
	{
		now_chan = 29;
	}
	else if(freq_center > DEMOD_RANG15_MIN && freq_center < DEMOD_RANG15_MAX)
	{
		now_chan = 30;
	}
	else if(freq_center == DEMOD_RANG16_MIN)
	{
		now_chan = 31;
	}
	else if(freq_center > DEMOD_RANG16_MIN && freq_center < DEMOD_RANG16_MAX)
	{
		now_chan = 32;
	}
	else if(freq_center == DEMOD_RANG17_MIN)
	{
		now_chan = 33;
	}
	else if(freq_center > DEMOD_RANG17_MIN && freq_center < DEMOD_RANG17_MAX)
	{
		now_chan = 34;
	}
	else if(freq_center == DEMOD_RANG18_MIN)
	{
		now_chan = 35;
	}
	else if(freq_center > DEMOD_RANG18_MIN && freq_center < DEMOD_RANG18_MAX)
	{
		now_chan = 36;
	}
	else if(freq_center == DEMOD_RANG19_MIN)
	{
		now_chan = 37;
	}
	else if(freq_center > DEMOD_RANG19_MIN && freq_center < DEMOD_RANG19_MAX)
	{
		now_chan = 38;
	}
	else if(freq_center == DEMOD_RANG19_MAX)
	{
		now_chan = 39;
	}
	else if(freq_center > DEMOD_RANG19_MAX)
	{
		now_chan = 40;
	}
	else
	{
		now_chan = 0;
	}
//	printf_str("---->>>freq_center = %ld,now_chan = %d<<<----\n",freq_center,now_chan);
	return now_chan;
}
apprecvSaveValue_t * apprecv_fromCenterGetChanStr(int64_t freq)
{
	uint8_t now_chan = appRecvJudgeChanShould_new(freq);
	return &apprecvSaveValueA[now_chan];
}

void appRecvVFOABOldStatusInit(void)
{
	if(apprecv_base_chan == 2)
	{
		old_apprecv_base_chan = 0;
		return;
	}
	else
	{
		old_apprecv_base_chan = apprecv_base_chan;
	}
	old_center = (int64_t)(apprecvSaveValue[old_apprecv_base_chan].center * 1e6);
	old_chan[0] = appRecvJudgeChanShould_new((int64_t)(apprecvSaveValue[0].center * 1e6));
	old_chan[1] = appRecvJudgeChanShould_new((int64_t)(apprecvSaveValue[1].center * 1e6));
	old_chan[2] = appRecvJudgeChanShould_new((int64_t)(apprecvSaveValue[3].center * 1e6));

#ifdef DEMOD_CHANSAVE_DEBUG
	printf_str("old_apprecv_base_chan = %d\n",old_apprecv_base_chan);
	printf_str("old_center = %ld\n",old_center);
	printf_str("old_chan[0] = %d\n",old_chan[0]);
	printf_str("old_chan[1] = %d\n",old_chan[1]);
#endif
}
void appRecvVFOABListSyncRefresh(uint8_t old_chan)
{
#ifdef DEMOD_CHANSAVE_DEBUG
	printf_str("refresh VFOAB List old_chan = %d;...\n",old_chan);
#endif
	if(apprecv_base_chan == 0)
	{
		apprecvSaveValueA[old_chan] = apprecvSaveValue[apprecv_base_chan];
	}
	else if(apprecv_base_chan == 1)
	{
		apprecvSaveValueB[old_chan] = apprecvSaveValue[apprecv_base_chan];
	}
	else if(apprecv_base_chan == 3)
	{
		apprecvSaveValueD[old_chan] = apprecvSaveValue[apprecv_base_chan];
	}
}
//static void apprecvCantSetCenterForPoint(uint8_t change_chan)
//{
////	double center = 0;
//	if(apprecv_base_chan == 0)//chanA
//	{
////		center = apprecvSaveValueA[change_chan].center;
//		apprecvSaveValueA[change_chan] = apprecvSaveValue[apprecv_base_chan];
//
////		apprecvSaveValueA[change_chan].center = center;
//	}
//	else if(apprecv_base_chan == 1)
//	{
//		apprecvSaveValueB[change_chan] = apprecvSaveValue[apprecv_base_chan];
//	}
//	else if(apprecv_base_chan == 3)
//	{
//		apprecvSaveValueD[change_chan] = apprecvSaveValue[apprecv_base_chan];
//	}
////	printf_str("Freq_center = %f;now_chan = %d\n",apprecvSaveValueA[now_chan - 1].center,now_chan);
//}
//static void appRecv_chgPointValue(uint8_t now_chan,bool is_point)
//{
//#ifdef DEMOD_CHANSAVE_DEBUG
//	printf_str("appRecv_chgPointValue now_chan = %d,is_point = %d",now_chan,is_point);
//#endif
//	if(now_chan == 0)return;
//	if(is_point == true)
//	{
//		apprecvCantSetCenterForPoint(now_chan+1);
//	}
//	else
//	{
//		apprecvCantSetCenterForPoint(now_chan-1);
//	}
//	printf_str("appRecv_chgPointValue det_typeNow = %d;det_typeA = %d",apprecvSaveValue[apprecv_base_chan].det_mode,apprecvSaveValueA[now_chan].det_mode);
//}

static void apprecvFollowCenterResetRecv(void)
{
	recvNewOBJ = false;
	VfoChangeEnable = false;
	recv_chg_ch_flag = true;
	delresappfun.delappfun(NULL);
	delresappfun.delappfun = NULL;
	recvVFOApply = true;
	recv_main();
	VfoChangeEnable = false;
}
/*
 * 保存切换center的频段时候不需要切换的数据
 * 以下列表都是不需要切换的数据。
 */
static void appRecvDemodSetVFOAB_ExceptValue(apprecvSaveValue_t * oldSaveValueStr,apprecvSaveValue_t * newSaveValueStr)
{//old apprecvSaveValue  new  apprecvSaveValueA  apprecvSaveValueB
	newSaveValueStr->input_port = oldSaveValueStr->input_port;
//	newSaveValueStr->style = oldSaveValueStr->style;
	newSaveValueStr->Ref_scale = oldSaveValueStr->Ref_scale;
	newSaveValueStr->Ref_scale_step = oldSaveValueStr->Ref_scale_step;
	newSaveValueStr->LevOffset = oldSaveValueStr->LevOffset;
	newSaveValueStr->LevOffset_step = oldSaveValueStr->LevOffset_step;
	newSaveValueStr->dpx_default_color = oldSaveValueStr->dpx_default_color;
	newSaveValueStr->default_color = oldSaveValueStr->default_color;
	newSaveValueStr->wf_div = oldSaveValueStr->wf_div;
	newSaveValueStr->antGain = oldSaveValueStr->antGain;
	newSaveValueStr->antGain_step = oldSaveValueStr->antGain_step;
	newSaveValueStr->use_ref_or_alc = oldSaveValueStr->use_ref_or_alc;

	newSaveValueStr->mrk_OnOff_flag[0] = oldSaveValueStr->mrk_OnOff_flag[0];
	newSaveValueStr->mrk_OnOff_flag[1] = oldSaveValueStr->mrk_OnOff_flag[1];
	newSaveValueStr->mrk_OnOff_flag[2] = oldSaveValueStr->mrk_OnOff_flag[2];
	newSaveValueStr->mrk_OnOff_flag[3] = oldSaveValueStr->mrk_OnOff_flag[3];

	newSaveValueStr->mrkAutoOnOff_SAVE[0] = oldSaveValueStr->mrkAutoOnOff_SAVE[0];
	newSaveValueStr->mrkAutoOnOff_SAVE[1] = oldSaveValueStr->mrkAutoOnOff_SAVE[1];
	newSaveValueStr->mrkAutoOnOff_SAVE[2] = oldSaveValueStr->mrkAutoOnOff_SAVE[2];
	newSaveValueStr->mrkAutoOnOff_SAVE[3] = oldSaveValueStr->mrkAutoOnOff_SAVE[3];

	newSaveValueStr->mrk_x[0] = oldSaveValueStr->mrk_x[0];
	newSaveValueStr->mrk_x[1] = oldSaveValueStr->mrk_x[1];
	newSaveValueStr->mrk_x[2] = oldSaveValueStr->mrk_x[2];
	newSaveValueStr->mrk_x[3] = oldSaveValueStr->mrk_x[3];

	newSaveValueStr->mrk_trace_type[0] = oldSaveValueStr->mrk_trace_type[0];
	newSaveValueStr->mrk_trace_type[1] = oldSaveValueStr->mrk_trace_type[1];
	newSaveValueStr->mrk_trace_type[2] = oldSaveValueStr->mrk_trace_type[2];
	newSaveValueStr->mrk_trace_type[3] = oldSaveValueStr->mrk_trace_type[3];

	newSaveValueStr->trace_onoff[0] = oldSaveValueStr->trace_onoff[0];
	newSaveValueStr->trace_onoff[1] = oldSaveValueStr->trace_onoff[1];
	newSaveValueStr->trace_onoff[2] = oldSaveValueStr->trace_onoff[2];

	newSaveValueStr->trace_type = oldSaveValueStr->trace_type;
	newSaveValueStr->dpx_onoff = oldSaveValueStr->dpx_onoff;
	newSaveValueStr->dpx_colorline_onoff = oldSaveValueStr->dpx_colorline_onoff;
	newSaveValueStr->dpx_peakline_onoff = oldSaveValueStr->dpx_peakline_onoff;
	newSaveValueStr->dpx_color_index = oldSaveValueStr->dpx_color_index;
	newSaveValueStr->dpx_color_width = oldSaveValueStr->dpx_color_width;

	newSaveValueStr->dpx_diff = oldSaveValueStr->dpx_diff;
	newSaveValueStr->Vol_num = oldSaveValueStr->Vol_num;
	newSaveValueStr->cwTone = oldSaveValueStr->cwTone;
	newSaveValueStr->cwTone_step = oldSaveValueStr->cwTone_step;
	newSaveValueStr->mute_flag = oldSaveValueStr->mute_flag;
//	newSaveValueStr->ctcss_display = oldSaveValueStr->ctcss_display;
}
/*
 * 切换频段。从存储空间读取结构，但是不改变中心
 */
static void apprecvDemodSetCenter(int64_t center,uint8_t now_chan)
{
	double freq_center = (double)center/1e6;
#ifdef DEMOD_CHANSAVE_DEBUG
	printf_str("now_chan=%d;Freq_center = %fMHz....\n",now_chan,freq_center);
#endif
	if(apprecv_base_chan == 0)//chanA
	{
		apprecvSaveValueA[now_chan].center = freq_center;
		appRecvDemodSetVFOAB_ExceptValue(&apprecvSaveValue[0],&apprecvSaveValueA[now_chan]);
		apprecvSaveValue[0] = apprecvSaveValueA[now_chan];
	}
	else if(apprecv_base_chan == 1)
	{
		apprecvSaveValueB[now_chan].center = freq_center;
		appRecvDemodSetVFOAB_ExceptValue(&apprecvSaveValue[1],&apprecvSaveValueB[now_chan]);
		apprecvSaveValue[1] = apprecvSaveValueB[now_chan];
	}
	else if(apprecv_base_chan == 3)
	{
		apprecvSaveValueD[now_chan].center = freq_center;
		appRecvDemodSetVFOAB_ExceptValue(&apprecvSaveValue[3],&apprecvSaveValueD[now_chan]);
		apprecvSaveValue[3] = apprecvSaveValueD[now_chan];
	}
//	printf_str("Freq_center = %f;now_chan = %d\n",apprecvSaveValueA[now_chan - 1].center,now_chan);
}
/*
 * 判断传输进来的频段点是否属于单频点段，如果是单频点段。则返回真
 */
static bool check_oldChanIsPoint(uint8_t old_chan)
{
	bool flag = false;
	switch(old_chan)
	{
		case(1):{flag = true;break;}
		case(3):{flag = true;break;}
		case(5):{flag = true;break;}
		case(7):{flag = true;break;}
		case(9):{flag = true;break;}
		case(11):{flag = true;break;}
		case(13):{flag = true;break;}
		case(15):{flag = true;break;}
		case(17):{flag = true;break;}
		case(19):{flag = true;break;}
		case(21):{flag = true;break;}
		case(23):{flag = true;break;}
		case(25):{flag = true;break;}
		case(27):{flag = true;break;}
		case(29):{flag = true;break;}
		case(31):{flag = true;break;}
		case(33):{flag = true;break;}
		case(35):{flag = true;break;}
		case(37):{flag = true;break;}
		case(39):{flag = true;break;}
		default:{flag = false;break;}
	}
	return flag;
}
/*
 *获取存储空间中，传输进来的频段的中心步进，并返回
 */
static double apprecv_get_chan_center_step(uint8_t now_chan)
{
	if(apprecv_base_chan == 0)//chanA
	{
		return apprecvSaveValueA[now_chan].center_step;
	}
	else if(apprecv_base_chan == 1)
	{
		return apprecvSaveValueB[now_chan].center_step;
	}
	else if(apprecv_base_chan == 3)
	{
		return apprecvSaveValueD[now_chan].center_step;
	}
	else
	{
		return 0;
	}
}
///*
// * 设置中心到对应频段的存储空间
// */
//static void apprecv_set_chan_center_step(double now_center_step,uint8_t now_chan)
//{
//	if(apprecv_base_chan == 0)//chanA
//	{
//		 apprecvSaveValueA[now_chan].center_step = now_center_step;
//	}
//	else if(apprecv_base_chan == 1)
//	{
//		 apprecvSaveValueB[now_chan].center_step = now_center_step;
//	}
//	else if(apprecv_base_chan == 3)
//	{
//		 apprecvSaveValueD[now_chan].center_step = now_center_step;
//	}
//
//}
/*
 *当处于加减调整中心的时候，通过输入的中心，判断是否进行跨段处理。并分析跨段的步长，根据之前的步进计算新频段的中心，
 */
static int64_t apprecv_check_center_is_chg_start_end(int64_t center_bsc,uint8_t now_chan,uint8_t old_chan_temp)
{
	if(now_chan == 0 && old_chan_temp == 0)return center_bsc;
#ifdef DEMOD_CHANSAVE_DEBUG
	printf_str("chg old now_chan = %d;old_chan = %d\n",now_chan,old_chan_temp);
#endif
	if((now_chan > 1 + old_chan_temp) && (old_chan_temp != 0)) //判断是否上加多个段
	{
		if(now_chan != 0)
		now_chan = 1 + old_chan_temp; //只能跨一个段
	}
	else if((old_chan_temp > 1 + now_chan) && (old_chan_temp != 0))//判断是否下减多个段
	{
		if(now_chan != 0)
		now_chan = old_chan_temp - 1; //只能跨一个段
	}
/*
 * 此处是为了存储当前频段的频道号
 */
	if(apprecv_base_chan == 0)
	{
		old_chan[0] = now_chan;
	}
	else if(apprecv_base_chan == 1)
	{
		old_chan[1] = now_chan;
	}
	else if(apprecv_base_chan == 3)
	{
		old_chan[2] = now_chan;
	}
#ifdef DEMOD_CHANSAVE_DEBUG
	printf_str("second now_chan = %d;old_chan[0] = %d;old_chan[1] = %d;\n",now_chan,old_chan[0],old_chan[1]);
	printf_str("chg new now_chan = %d;old_chan = %d\n",now_chan,old_chan_temp);
	printf_str("apprecvSaveValueA[now_chan].center_step = %f\n",apprecv_get_chan_center_step(now_chan));
#endif
	int64_t center = 0;

	if(now_chan > old_chan_temp)//增加至下一频段，取start
	{
		if(check_oldChanIsPoint(old_chan_temp) == true)//判断是否从单频段跨段而来。
		{//如果是单频段跨段而来，则先获取之前单频段，并写入新的频段中
//			apprecv_set_chan_center_step(apprecv_get_chan_center_step(old_chan_temp),now_chan);
			if(apprecv_base_chan == 0)//chanA
			{
				apprecvSaveValueA[now_chan] = apprecvSaveValueA[old_chan_temp];
			}
			else if(apprecv_base_chan == 1)
			{
				apprecvSaveValueB[now_chan] = apprecvSaveValueB[old_chan_temp];
			}
			else if(apprecv_base_chan == 3)
			{
				apprecvSaveValueD[now_chan] = apprecvSaveValueD[old_chan_temp];
			}
		}
		switch(now_chan)
		{
			case(1):{center = DEMOD_RANG1_MIN;break;}
			case(2):{center = DEMOD_RANG1_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG1_MAX)center = DEMOD_RANG1_MAX;break;}
			case(3):{center = DEMOD_RANG2_MIN;break;}
			case(4):{center = DEMOD_RANG2_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG2_MAX)center = DEMOD_RANG2_MAX;break;}
			case(5):{center = DEMOD_RANG3_MIN;break;}
			case(6):{center = DEMOD_RANG3_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG3_MAX)center = DEMOD_RANG3_MAX;break;}
			case(7):{center = DEMOD_RANG4_MIN;break;}
			case(8):{center = DEMOD_RANG4_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG4_MAX)center = DEMOD_RANG4_MAX;break;}
			case(9):{center = DEMOD_RANG5_MIN;break;}
			case(10):{center = DEMOD_RANG5_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG5_MAX)center = DEMOD_RANG5_MAX;break;}
			case(11):{center = DEMOD_RANG6_MIN;break;}
			case(12):{center = DEMOD_RANG6_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG6_MAX)center = DEMOD_RANG6_MAX;break;}
			case(13):{center = DEMOD_RANG7_MIN;break;}
			case(14):{center = DEMOD_RANG7_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG7_MAX)center = DEMOD_RANG7_MAX;break;}
			case(15):{center = DEMOD_RANG8_MIN;break;}
			case(16):{center = DEMOD_RANG8_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG8_MAX)center = DEMOD_RANG8_MAX;break;}
			case(17):{center = DEMOD_RANG9_MIN;break;}
			case(18):{center = DEMOD_RANG9_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG9_MAX)center = DEMOD_RANG9_MAX;break;}
			case(19):{center = DEMOD_RANG10_MIN;break;}
			case(20):{center = DEMOD_RANG10_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG10_MAX)center = DEMOD_RANG10_MAX;break;}
			case(21):{center = DEMOD_RANG11_MIN;break;}
			case(22):{center = DEMOD_RANG11_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG11_MAX)center = DEMOD_RANG11_MAX;break;}
			case(23):{center = DEMOD_RANG12_MIN;break;}
			case(24):{center = DEMOD_RANG12_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG12_MAX)center = DEMOD_RANG12_MAX;break;}
			case(25):{center = DEMOD_RANG13_MIN;break;}
			case(26):{center = DEMOD_RANG13_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG13_MAX)center = DEMOD_RANG13_MAX;break;}
			case(27):{center = DEMOD_RANG14_MIN;break;}
			case(28):{center = DEMOD_RANG14_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG14_MAX)center = DEMOD_RANG14_MAX;break;}
			case(29):{center = DEMOD_RANG15_MIN;break;}
			case(30):{center = DEMOD_RANG15_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG15_MAX)center = DEMOD_RANG15_MAX;break;}
			case(31):{center = DEMOD_RANG16_MIN;break;}
			case(32):{center = DEMOD_RANG16_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG16_MAX)center = DEMOD_RANG16_MAX;break;}
			case(33):{center = DEMOD_RANG17_MIN;break;}
			case(34):{center = DEMOD_RANG17_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG17_MAX)center = DEMOD_RANG17_MAX;break;}
			case(35):{center = DEMOD_RANG18_MIN;break;}
			case(36):{center = DEMOD_RANG18_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG18_MAX)center = DEMOD_RANG18_MAX;break;}
			case(37):{center = DEMOD_RANG19_MIN;break;}
			case(38):{center = DEMOD_RANG19_MIN + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center > DEMOD_RANG19_MAX)center = DEMOD_RANG19_MAX;break;}
			case(39):{center = DEMOD_RANG19_MAX;break;}
			case(40):{center = DEMOD_RANG19_MAX + (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);break;}
		}
	}
	else//降低至上一频段,取 end
	{
		switch(now_chan)
		{
			case(1):{center = DEMOD_RANG1_MIN;break;}
			case(2):{center = DEMOD_RANG1_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG1_MIN)center = DEMOD_RANG1_MIN;break;}
			case(3):{center = DEMOD_RANG2_MIN;break;}
			case(4):{center = DEMOD_RANG2_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG2_MIN)center = DEMOD_RANG2_MIN;break;}
			case(5):{center = DEMOD_RANG3_MIN;break;}
			case(6):{center = DEMOD_RANG3_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG3_MIN)center = DEMOD_RANG3_MIN;break;}
			case(7):{center = DEMOD_RANG4_MIN;break;}
			case(8):{center = DEMOD_RANG4_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG4_MIN)center = DEMOD_RANG4_MIN;break;}
			case(9):{center = DEMOD_RANG5_MIN;break;}
			case(10):{center = DEMOD_RANG5_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG5_MIN)center = DEMOD_RANG5_MIN;break;}
			case(11):{center = DEMOD_RANG6_MIN;break;}
			case(12):{center = DEMOD_RANG6_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG6_MIN)center = DEMOD_RANG6_MIN;break;}
			case(13):{center = DEMOD_RANG7_MIN;break;}
			case(14):{center = DEMOD_RANG7_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG7_MIN)center = DEMOD_RANG7_MIN;break;}
			case(15):{center = DEMOD_RANG8_MIN;break;}
			case(16):{center = DEMOD_RANG8_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG8_MIN)center = DEMOD_RANG8_MIN;break;}
			case(17):{center = DEMOD_RANG9_MIN;break;}
			case(18):{center = DEMOD_RANG9_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG9_MIN)center = DEMOD_RANG9_MIN;break;}
			case(19):{center = DEMOD_RANG10_MIN;break;}
			case(20):{center = DEMOD_RANG10_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG10_MIN)center = DEMOD_RANG10_MIN;break;}
			case(21):{center = DEMOD_RANG11_MIN;break;}
			case(22):{center = DEMOD_RANG11_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG11_MIN)center = DEMOD_RANG11_MIN;break;}
			case(23):{center = DEMOD_RANG12_MIN;break;}
			case(24):{center = DEMOD_RANG12_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG12_MIN)center = DEMOD_RANG12_MIN;break;}
			case(25):{center = DEMOD_RANG13_MIN;break;}
			case(26):{center = DEMOD_RANG13_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG13_MIN)center = DEMOD_RANG13_MIN;break;}
			case(27):{center = DEMOD_RANG14_MIN;break;}
			case(28):{center = DEMOD_RANG14_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG14_MIN)center = DEMOD_RANG14_MIN;break;}
			case(29):{center = DEMOD_RANG15_MIN;break;}
			case(30):{center = DEMOD_RANG15_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG15_MIN)center = DEMOD_RANG15_MIN;break;}
			case(31):{center = DEMOD_RANG16_MIN;break;}
			case(32):{center = DEMOD_RANG16_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG16_MIN)center = DEMOD_RANG16_MIN;break;}
			case(33):{center = DEMOD_RANG17_MIN;break;}
			case(34):{center = DEMOD_RANG17_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG17_MIN)center = DEMOD_RANG17_MIN;break;}
			case(35):{center = DEMOD_RANG18_MIN;break;}
			case(36):{center = DEMOD_RANG18_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG18_MIN)center = DEMOD_RANG18_MIN;break;}
			case(37):{center = DEMOD_RANG19_MIN;break;}
			case(38):{center = DEMOD_RANG19_MAX - (int64_t)(apprecv_get_chan_center_step(now_chan) * 1e6+0.5);if(center < DEMOD_RANG19_MIN)center = DEMOD_RANG19_MIN;break;}
			case(39):{center = DEMOD_RANG19_MAX;break;}
			case(40):{center = DEMOD_RANG19_MAX;break;}
		}

//		if(check_oldChanIsPoint(old_chan_temp) == false)//判断是否从单频段跨段而来。
//		{//如果是单频段跨段而来，则先获取之前单频段的步进，并吧该步进值写入新的频段中
//			apprecv_set_chan_center_step(apprecv_get_chan_center_step(old_chan_temp),now_chan);
////			apprecvSaveValueA[now_chan].center_step = apprecvSaveValueA[old_chan_temp].center_step;
//		}
	}
	return center;
}
/*
 * 切换频段。从存储空间读取结构，但是不改变中心
 */
static void apprecvchgPointChan_save(uint8_t now_chan)
{
	double freq_center = apprecvSaveValue[apprecv_base_chan].center;
	apprecvSaveValue[apprecv_base_chan] = apprecvSaveValueA[now_chan+1];

	if(apprecv_base_chan == 0)//chanA
	{
		apprecvSaveValue[apprecv_base_chan] = apprecvSaveValueA[now_chan+1];
	}
	else if(apprecv_base_chan == 1)
	{
		apprecvSaveValue[apprecv_base_chan] = apprecvSaveValueB[now_chan+1];
	}
	else if(apprecv_base_chan == 3)
	{
		apprecvSaveValue[apprecv_base_chan] = apprecvSaveValueD[now_chan+1];
	}
	apprecvSaveValue[apprecv_base_chan].center = freq_center;
}
uint8_t apprecvSetCenterChanCHG(int64_t center,uint8_t style,uint8_t is_enter)
{
#ifdef DEMOD_CHANSAVE_DEBUG
	printf_str("×××××××deal enter××××××××××××××××××××××\n");
#endif

	if(apprecv_base_chan == 2)return 0;//避免在频道模式设置
//	if(apprecv_base_chan == 3)return 0;//避免在峰值列表设置
#ifdef DEMOD_CHANSAVE_DEBUG
	printf_str("apprecv_base_chan=%d;old_apprecv_base_chan =%d\n",apprecv_base_chan,old_apprecv_base_chan);
#endif


	if(center == old_center)return 0;//避免重复设置，当中心相等的时候，退出
#ifdef DEMOD_CHANSAVE_DEBUG
	printf_str("deal demod old_center = %ld ;now_center =%ld;\n",old_center,center);
#endif
	old_center = center;


	if(old_apprecv_base_chan != apprecv_base_chan)//避免在vfo之间切换的时候设置。
	{
		old_apprecv_base_chan = apprecv_base_chan;
		return 0;
	}

	uint8_t now_chan = appRecvJudgeChanShould_new(center);//获取当VFO道号

//	if(is_enter == 1 || is_enter == 2 || is_enter == 3 || is_enter == 4)
//	{
//		appRecv_chgPointValue(now_chan,check_oldChanIsPoint(now_chan));
//	}
#ifdef DEMOD_CHANSAVE_DEBUG
	printf_str("now_chan = %d;old_chan[0] = %d;old_chan[1] = %d\n",now_chan,old_chan[0],old_chan[1]);
#endif
	uint8_t old_chan_temp = 0;
	if(apprecv_base_chan == 0)
	{
		if(now_chan == old_chan[0])return 0;
		old_chan_temp = old_chan[0];
		appRecvVFOABListSyncRefresh(old_chan[0]);
		old_chan[0] = now_chan;
	}
	else if(apprecv_base_chan == 1)
	{
		if(now_chan == old_chan[1])return 0;
		old_chan_temp = old_chan[1];
		appRecvVFOABListSyncRefresh(old_chan[1]);
		old_chan[1] = now_chan;
	}
	else if(apprecv_base_chan == 3)
	{
		if(now_chan == old_chan[2])return 0;
		old_chan_temp = old_chan[2];
		appRecvVFOABListSyncRefresh(old_chan[2]);
		old_chan[2] = now_chan;
	}
	else
	{
		return 0;
	}
#ifdef DEMOD_CHANSAVE_DEBUG
	printf_str("second now_chan = %d;old_chan[0] = %d;old_chan[1] = %d;\n",now_chan,old_chan[0],old_chan[1]);
#endif

	if(is_enter == 1 || is_enter == 2 || is_enter == 3 || is_enter == 4)//通过加减实现频率改变
	{
		int64_t now_new_center = apprecv_check_center_is_chg_start_end(center,now_chan,old_chan_temp);//判断跨段后center应该属于多少

		apprecvDemodSetCenter(now_new_center,now_chan);//设置跨款后结构体内容

		uint8_t now_new_chan = appRecvJudgeChanShould_new(now_new_center);//获取当VFO道号

		if(check_oldChanIsPoint(now_new_chan) == true)//判断是否从单频段跨段而来。
		{
			if(old_chan_temp > now_new_chan)//如果是单频点而来，且是减法
			{
				apprecvchgPointChan_save(now_new_chan);//则将之前频段的内容除开中心，其余全部复制一份为新频段。
			}
		}
	}
	else
	{
		apprecvDemodSetCenter(center,now_chan);//设置跨款后结构体内容
	}
	extern double recvRealSpan;
	recvRealSpan = apprecvSaveValue[apprecv_base_chan].span;
	appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);

	apprecvFollowCenterResetRecv();
	extern void appRecvVFOABchanCHG_setCenterMenuReturn(void);
	extern void numKey_addSubMenuButtonReturnOnly(void);
#ifdef DEMOD_CHANSAVE_DEBUG
	printf_str("appRecvVFOABchanCHG_setCenter_style == %d\n",style);
#endif
	if(style == 0)
	{
		appRecvVFOABchanCHG_setCenterMenuReturn();
	}
	else if(style == 2)
	{
		appRecvVFOABchanCHG_setCenterMenuReturn();
		numKey_addSubMenuButtonReturnOnly();
	}
	return 1;
}
void appRecvSetFreqBandD(double freq_center)
{
	if(apprecv_base_chan == 3)
	{
		uint8_t now_chan = appRecvJudgeChanShould_new((int64_t)(freq_center * 1e6));
		if(now_chan == old_chan[2])return;
		appRecvVFOABListSyncRefresh(old_chan[2]);
		old_chan[2] = now_chan;
		apprecvDemodSetCenter((int64_t)(freq_center * 1e6),now_chan);
	}
}
void appRecvOldChan2_init(double freq_center)
{
	old_chan[2] = appRecvJudgeChanShould_new((int64_t)(freq_center * 1e6));
}
