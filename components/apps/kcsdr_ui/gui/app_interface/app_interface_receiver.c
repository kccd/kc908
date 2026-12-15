#include "app_interface_receiver.h"
#include "../app_receiver/app_receiver.h"
#include "math.h"
#include <stdint.h>
#if __SIZEOF_POINTER__ == 4
static fe_sweep_user_t rx_sweep;
static real_gain_tb    rx_gain;
#endif
static gain_val_t gain_val;
static gain_tb_t ctl;
static recvRealFFT_data realFFT;
static current_gain_t gain;
static int i = 0;
static uint8_t demod_type = 0;
static bool lev_tone = false;
#define USE_WF_DATA 1
extern float * selftest();
#include <pthread.h>
#if __SIZEOF_POINTER__ == 8
static pthread_mutex_t getALL_lock = PTHREAD_MUTEX_INITIALIZER;
#endif

static void demod_attach_set(void)
{
    audio_attach attach = lev_tone ? ATTACH_FIELD :
                          demod_type != EN_NONE ? ATTACH_A_DEMODU : ATTACH_NONE;
    engine_lib.rx_demodu_audio(attach);
}

bool itfGetRecvFFTdata(float * fft_data)
{
	bool ret = true;
#if __SIZEOF_POINTER__ == 8
	uint16_t  data_len =2048;
static int num = 0;
	if(USE_WF_DATA == 1)
	{
		fft_data[i] = ptr[i] - 100;
//		fft_data[i] = - 50;
	}
	else
	{
//		fft_data[i] = ptr[i] - 50;
	}
#else
    if(engine_lib.shm_get((uint8_t *)fft_data, realFFT.recvFFT_len * 4, true) != 0)
    {
        //RECEIVER_INTERFACE_TRACE("can not get shm data!\n");
        ret = false;
    }
#endif

	return ret;
}

#define ATT_MAXIMUM_INDEX 	(4)


/*itfRecvSetFollow_REF_ALC
 *设置增益调整跟随
 * sel = 0 ->跟随 REF
 * sel = 1 ->跟随 ALC
 */
void itfRecvSetFollow_REF_ALC(uint8_t sel)
{
#if __SIZEOF_POINTER__ == 4
	rx_sweep.p1.is_auto_gain = sel;
	gain_control(&gain, &rx_sweep);
#endif
#ifdef USE_GAIN_DEBUG
	if(sel == 0)
		printf_str("itfRecvSetFollow_REF_ALC :Sel = REF\n");
	else
		printf_str("itfRecvSetFollow_REF_ALC :Sel = ALC\n");
#endif
}
/*itfRecvSetGetRef
 *设置ref ,暂时不用该接口
 */
void itfRecvSetGetRef(float *ref)
{
#ifdef USE_GAIN_DEBUG
	printf_str("itfRecvSetGetRef :Ref = %f\n",*ref);
#endif
#if __SIZEOF_POINTER__ == 4
	gain.ref = *ref;
	gain_control(&gain, &rx_sweep);
#endif
}
/*itfRecvSetGetATT
 *设置ATT
 *设置ATT 单位dB
 *设置ATT_Manual 是否为手动模式：true 是手动模式 false 是自动模式
 */
void itfRecvSetGetATT(float *ATT,bool ATT_Manual)
{
#if __SIZEOF_POINTER__ == 4
	gain.is_att_manual = ATT_Manual;
	if(ATT_Manual)
	{
		gain.att = *ATT;
		gain_control(&gain, &rx_sweep);
	}
	else if((rx_sweep.p1.is_auto_gain) || (gain.is_limit))
	{
		engine_lib.rx_gain_get(&rx_gain);

		gain.att = rx_gain.att;
	}
	*ATT = gain.att;
#else
	if(ATT_Manual == false)
	{
		*ATT = 10;
	}
#endif

#ifdef USE_GAIN_DEBUG
//	printf_str("itfRecvSetGetATT : ATT= %f;ATT_Manual = %d\n",*ATT,ATT_Manual);
#endif

}
static int8_t extamp_h2c(uint8_t amp)
{
	int8_t ret = 0;

	if(amp == 0)
	{
		ret = -1;
		if(rx_sweep.range.start > (6000000000))
		{
			ret = 1;
		}
	}
	else if(amp == 20)
	{
		ret = 0;
	}
	else
	{
		ret = 1;
	}

	return ret;
}
static uint8_t extamp_ch2(int8_t amp)
{
	uint8_t ret = 0;

	switch(amp)
	{
		case -1 : ret = 0;break;
		case 0 : ret = 20;break;
		case 1 : ret = 40;break;
		default: ret = 0;break;
	}

	return ret;
}
/*itfRecvSetGetAMP
 *设置AMP
 *设置AMP 单位dB
 *设置AMP_Manual 是否为手动模式：true 是手动模式 false 是自动模式
 */
void itfRecvSetGetAMP(uint8_t *AMP,bool AMP_Manual)
{
#if __SIZEOF_POINTER__ == 4
	gain.is_preamp_manual = AMP_Manual;
	if(AMP_Manual)
	{
		gain.preamp = extamp_h2c(*AMP);
	}
	else if((rx_sweep.p1.is_auto_gain) || (gain.is_limit))
	{
		engine_lib.rx_gain_get(&rx_gain);

		gain.preamp = rx_gain.lna;
	}
	*AMP = extamp_ch2(gain.preamp);
	
	gain_control(&gain, &rx_sweep);
#else
	if(AMP_Manual == false)
	{
		*AMP = 10;
	}
#endif

#ifdef USE_GAIN_DEBUG
	printf_str("itfRecvSetGetAMP : AMP= %d;AMP_Manual = %d\n",*AMP,AMP_Manual);
#endif
}
/*itfRecvSetGetIFGain
 *设置IFGain
 *设置IFGain 单位dB
 *设置IFGain_Manual 是否为手动模式：true 是手动模式 false 是自动模式
 */
void itfRecvSetGetIFGAIN(uint8_t *IFGain,bool IFGain_Manual)
{	
#if __SIZEOF_POINTER__ == 4
	gain.is_ifgain_manual = IFGain_Manual;
	if(IFGain_Manual)
	{
		gain.if_gain = *IFGain;
		gain_control(&gain, &rx_sweep);
	}
	else if((rx_sweep.p1.is_auto_gain) || (gain.is_limit))
	{
		engine_lib.rx_gain_get(&rx_gain);

		gain.if_gain = rx_gain.adc_gain;
	}
	*IFGain = gain.if_gain;
#else
	if(IFGain_Manual == false)
	{
		*IFGain = 15;
	}
#endif
#ifdef USE_GAIN_DEBUG
//	printf_str("itfRecvSetGetIFGAIN : IFGain= %d;IFGain_Manual = %d\n",*IFGain,IFGain_Manual);
#endif
}

/*itfRecvSetGetGAINHyteresis
 *设置Hyteresis 自动增益（ALC）中的滞回带，范围是Hyteresis，可设置的内容为10 20 30 40
 *设置Hyteresis 单位dB
 */
void itfRecvSetGetGAINHyteresis(uint8_t *Hyteresis)
{
//	*Hyteresis = 15;
#ifdef USE_GAIN_DEBUG
	printf_str("itfRecvSetGetGAINHyteresis : Hyteresis= %d;\n",*Hyteresis);
#endif
#if __SIZEOF_POINTER__ == 4
	engine_lib.rx_gain_range(*Hyteresis);
#endif
}

/*itfRecvSetGetGAINLimitOnOff
 *设置增益限制的开关
 *0->关闭增益限制
 *1->打开增益限制
 */
void itfRecvSetGetGAINLimitOnOff(uint8_t onoff)
{
#ifdef USE_GAIN_DEBUG
	printf_str("itfRecvSetGetGAINLimitOnOff : onoff= %d;\n",onoff);
#endif
	gain.is_limit = onoff;
#if __SIZEOF_POINTER__ == 4
	gain_control(&gain, &rx_sweep);
#endif
}

/*itfRecvSetGetGAINLimitAtt
 *设置增益限制的中的衰减大小 Att ->（0 10 20 30）
 */
void itfRecvSetGetGAINLimitAtt(uint8_t Att)
{
#ifdef USE_GAIN_DEBUG
	printf_str("itfRecvSetGetGAINLimitAtt : Att= %d;\n",Att);
#endif
	gain.att_limit = Att;
	#if __SIZEOF_POINTER__ == 4
	gain_control(&gain, &rx_sweep);
	#endif
}

/*itfRecvSetGetGAINLimitAmp
 *设置增益限制的中的前端增益大小 Amp ->（0 20 40）
 */
void itfRecvSetGetGAINLimitAmp(uint8_t Amp)
{
#ifdef USE_GAIN_DEBUG
	printf_str("itfRecvSetGetGAINLimitAmp : Amp= %d;\n",Amp);
#endif
	gain.gain_ext_limit = extamp_h2c(Amp);
	#if __SIZEOF_POINTER__ == 4
	gain_control(&gain, &rx_sweep);
	#endif
}

/*itfRecvSetGetGAINLimitIFGain
 *设置增益限制的中的前端增益大小 IFGain ->（0  10 20 30）
 */
void itfRecvSetGetGAINLimitIFGain(uint8_t IFGain)
{
#ifdef USE_GAIN_DEBUG
	printf_str("itfRecvSetGetGAINLimitIFGain : IFGain= %d;\n",IFGain);
#endif
	gain.gain_in_limit = IFGain;
	#if __SIZEOF_POINTER__ == 4
	gain_control(&gain, &rx_sweep);
	#endif
}

/**
 * 函数名： itf_recv_set_basicSpec
 * 描述  ： 设置 基本参数
 * 参数  ： centerFreq 起始频率 hz
 * 参数  ： SpanFreq 终止频率 hz
 * port1:freq range	    sweep point
         0 ~ 4000MHz :  0~105
		 4000 ~ 6000MHz: 0~103
   port2:
 	 	 0 ~ 4000MHz:   0~94
		 4000~6000MHz:   0~92
 * 返回值： 写入成功返回真，否则返回假
 * recvRealSpan 单位MHz
 */
recvRealFFT_data* itf_recv_set_basicSpec(int64_t  centerFreq, int64_t SpanFreq)
{

	bool flag = false;
	printf_str("itf_centerFreq = %lld\n",centerFreq);
	printf_str("itf_SpanFreq = %lld\n",SpanFreq);
#if __SIZEOF_POINTER__ == 4
	fft_buf_t fft_set;
	rx_sweep.bw = SpanFreq;
	rx_sweep.range.start = centerFreq;
	rx_sweep.range.stop = centerFreq;
	rx_sweep.range.delay = 0;

	fft_set = engine_lib.rx_sweep_ctl(&rx_sweep);
	realFFT.recvFFT_len = fft_set.point;
	realFFT.recvRealSpan = (float)fft_set.span / 1e6f;
#endif
	return &realFFT;
}
/*itf_recv_set_rbw,频谱界面的RBW的设置，
 * 参数：rbw，上层发送给底层的rbw,单位HZ
 * manual:设置是否为手动模式，true = 手动，false 是自动计算rbw
 * return:经过计算后返回的真实RBW
 */
uint64_t itf_recv_set_rbw(uint64_t rbw, bool is_manual)
{
	uint32_t u_rbw = rbw;
	printf_str("itf_rbw = %u\n",u_rbw);
#if __SIZEOF_POINTER__ == 4
	engine_lib.rx_rbw_manual(is_manual);
	fft_rbw_t set =
	{
	  .is_set = is_manual,
	  .val = rbw,
	};
	engine_lib.rx_rbw_val(&set);

	rbw = set.val;
#endif
	return rbw;
}
/*itf_recv_get_level,频谱界面的lev 数据源获取
	返回数据源（dbm）
 */
float itf_recv_get_level(void)
{
	float lev = 0;
#if __SIZEOF_POINTER__ == 4
	engine_lib.rx_field(&lev);
#endif
	return lev;
}
/**
 * 函数名：  itf_rec_detector_set
 * 描述  ： 更新 检波方式参数
 * 参数  ： dete 设定的检波方式
 * 返回值： 设定成功返回真，否则返回假
 */
bool itf_rec_det_set(detector_type dete)
{
	bool flag = false;
#if __SIZEOF_POINTER__ == 4
    engine_detector_type type = dete;
    engine_lib.rx_ui_det_type(type);
#endif
	return flag;
}

/**
 * 函数名：  itf_rec_levdet_set
 * 描述  ： 更新 检波方式参数(检波幅度（arm端实现的检波器）)
 * 参数  ： dete 设定的检波方式
 * 返回值： 设定成功返回真，否则返回假
 */
bool itf_rec_levdet_set(detector_type dete)
{
	bool flag = false;
#if __SIZEOF_POINTER__ == 4
    engine_detector_type type = dete;
    engine_lib.rx_field_det_type(type);
#endif
	return flag;
}
/****************************
 *
*
 * demod
 */
/*
 * ift_recv_demod_mode  更新解调方式
 * type-> 0 关闭解调
 *  ->1 FM
 * 	->2 AM
 * 	->3 USB
 * 	->4 LSB
 * 	->5 CW
 * 	->6 IQ
 */
void ift_recv_demod_mode(uint8_t type)
{
#if __SIZEOF_POINTER__ == 4
    demod_type = type <= EN_IQ ? type : EN_NONE;
    demod_attach_set();
    engine_lib.rx_demodu_type(demod_type);
#endif
}
/*itf_recv_demod_bw  设置解调带宽
 *
 *bw  单位HZ
 */

void itf_recv_demod_bw(int64_t bw)
{
	printf_str("itf_demod bw = %ld\n",bw);
#if __SIZEOF_POINTER__ == 4
	demode_bw d_bw =
	{
        .val = bw,
		.have_fir = true,
	};
	engine_lib.rx_demodu_bw(d_bw);
#endif
}
/*itf_recv_demodLevSql
 * lev是设置电平静噪的电平值（单位dbm）
 *onoff 是否打开电平静噪，true 打开，off关闭
 */
void itf_recv_afLevSql(float lev,bool onoff)
{
printf_str("itf_lev sql = %f\n",lev);
printf_str("itf_lev onoff = %d\n",onoff);

#if __SIZEOF_POINTER__ == 4
	squelch sql =
	{
		.lev = 	lev,
		.is_on = onoff,
	};
	engine_lib.rx_squelch(&sql);
#endif
}

/*itf_recv_port
 *
 *menu 设置接收的端口
 */
void itf_recv_port(PORT menu)
{
	printf_str("port = %d\n",menu);
#if __SIZEOF_POINTER__ == 4
	rx_sweep.mode = menu == PORT1 ? P2_ONLY : P1_ONLY;
	engine_lib.rx_sweep_ctl(&rx_sweep);
#endif
}
/*
 *设置解调agc的开关，
 *onoff_step  0->off    1->slow 2->mid 3 ->fast
 */
void itf_recv_agc(uint8_t onoff_step)
{
	printf_str("agc = %d\n",onoff_step);
#if __SIZEOF_POINTER__ == 4
	engine_lib.rx_demodu_agc(onoff_step);
#endif
}

/*
 *设置解调vad的开关，(话音降噪)
 *onoff = true  代表打开
 *onoff = false 代表关闭
 */
void itf_recv_vad(bool onoff)
{
	printf_str("vad = %d\n",onoff);
#if __SIZEOF_POINTER__ == 4
	engine_lib.rx_demodu_nc(onoff);
#endif
}

/*
 *设置音频高通滤波器的开关，(话音降噪)
 *onoff = true  代表打开
 *onoff = false 代表关闭
 */
void itf_recv_AFHPF(bool onoff)
{
	printf_str("AFHPF = %d",onoff);
#if __SIZEOF_POINTER__ == 4	
	engine_lib.rx_demodu_audio_hpf(onoff);
#endif	
}
/*
 *
 * 获取瀑布图的数据源
 *
 */
int ii = 0;
int jj = 0;
#include "unistd.h"
int  delay_time = 100000;
bool itfGetRecvFFTdata_wf(float * fft_data)
{
	bool ret = true;
#if __SIZEOF_POINTER__ == 8
	uint16_t  data_len = 2048;
	if(USE_WF_DATA == 1)
	{
		if(ii < 13) ii++;
		else
			ii = 0;
		for (jj = 0;jj<data_len;jj++)
		{
		//fft_data[i] =(float)((cos(2*3.1415*i/20))*90 -100);
//			fft_data[jj] =*(PointSpecData[ii]+jj);
		}
	}
	else
	{
		if(ii >700)
		{
			ii =0;
		}
	    //triangularWin(data_len,a);
		for (;ii<data_len;ii++)
		{
		//fft_data[i] =(float)((cos(2*3.1415*i/20))*90 -100);
//		fft_data[ii] =test_data1[jj++];
		jj++;
				if(jj == 2048)
					jj = 0;
		}
	}

//	if(ii >700)
//	{
//		if(ii < 13) ii++;
//		else
//			ii = 0;
//		for (jj = 0;jj<data_len;jj++)
//		{
//		//fft_data[i] =(float)((cos(2*3.1415*i/20))*90 -100);
//			fft_data[jj] =*(PointSpecData[ii]+jj);
//		}
//	}
//	else
//	{
//		if(ii >700)
//		{
//			ii =0;
//		}
//	    //triangularWin(data_len,a);
//		for (;ii<data_len;ii++)
//		{
//		//fft_data[i] =(float)((cos(2*3.1415*i/20))*90 -100);
//		fft_data[ii] =test_data1[jj++];
//		jj++;
//				if(jj == 2048)
//					jj = 0;
//		}
//	}

	float * ptr = selftest();
	for(i = 0;i < 4096;i++)
	{
		fft_data[i] = ptr[i] - 100;
	}
	pthread_mutex_unlock(&getALL_lock);
	usleep(delay_time);
#else
    if(engine_lib.shm_get_fast((uint8_t *)fft_data, realFFT.recvFFT_len * 4, true) != 0)
    {
        //RECEIVER_INTERFACE_TRACE("can not get shm data!\n");
        ret = false;
    }
#endif
	return ret;
}
/*ui_data_speed_set
 *
 *speed 设置产生一帧的大概时间
 *speed 单位（ms）秒
 *
 */
void itf_wf_speed_set(float speed)
{
	delay_time = speed * 1e3;
	printf_str("speed = %f\n", speed);
#if __SIZEOF_POINTER__ == 4
  engine_lib.rx_ui_speed(speed);
#endif
}

/*itf_recv_runStop
 *的运行和停止
 * menu:1:->run
 *      0:->stop
 *      2:->shutdown
 * return :返回需要显示的信息
 */
void  itf_recv_runStop(int menu)
{
#if __SIZEOF_POINTER__ == 4
	fft_trigger trigger =
	{
		.is_start = menu,
		.is_double_chan = true,
	};

	engine_lib.rx_demodu_trigger(menu);
    engine_lib.rx_ui_fft_trigger(&trigger);
#endif
}


/*itf_recv_AF_bw  设置解调带宽
 *
 *bw  单位HZ
 */

void itf_recv_AF_bw(int64_t bw)
{
	printf_str("itf_AF bw = %ld\n",bw);
#if __SIZEOF_POINTER__ == 4
	engine_lib.audio_bw(bw);
#endif
}
/**
 * 函数名： itf_rec_AFvol_set
 * 描述  ： 设置音量
 * 参数  ： vol 音量值
 * 返回值： 返回真
 */
void itf_RecvAFvol_set(uint8_t vol)
{
	printf_str("vol:->%d\n",vol);
#if __SIZEOF_POINTER__ == 4
	engine_lib.audio_volume(vol);
#endif
}
/**
 * 函数名： itf_rec_AFTone_set
 * 描述  ： tone  电平音设置
 * 参数  ： tone-> 电平值（dbm）
 * onoff ->是否打开电平音
 * 返回值： 返回真
 */
void itf_rec_AFTone_set(float tone,bool OnOff)
{
	printf_str("tone:->%f\n",tone);
	printf_str("toneonoff:->%d\n",OnOff);
#if __SIZEOF_POINTER__ == 4
	lev_tone = OnOff;
	demod_attach_set();
	engine_lib.rx_level_tone(tone);
#endif
}

/**
 * 函数名： itf_rec_AFCWTone_set
 * 描述  ： cwtone  cw解调的音调设置。
 * 参数  ： cwtone-> 0-100(范围，默认50->对应1k的频率)
 * onoff ->是否打开电平音
 * 返回值： 返回真
 */
void itf_rec_AFCWTone_set(uint16_t tone)
{
	printf_str("cwtone:->%d\n",tone);
#if __SIZEOF_POINTER__ == 4
	engine_lib.rx_demodu_cw_freq(tone);
#endif
}
/**
 * 函数名： itf_rec_AFsoundSql_set
 * 描述  ： 话音静噪设置
 * 参数  ： menu 打开和关闭  true ->打开
 * 返回值： 返回真
 */
//void itf_rec_AFsoundSql_set(uint8_t menu)
//{
//	printf_str("soundSql:->%d\n",menu);
//}
void itf_recv_afSoundSql(uint8_t menu,bool onoff)
{
	printf_str("soundSql:->%d, onoff = %d\n",menu, onoff);
#if __SIZEOF_POINTER__ == 4
	engine_lib.rx_demodu_sound_sql(onoff);
#endif
}
/*itf_recv_Mute  接收机模式下设置静音
 *
 * Mute_flag true -->>打开静音。
 * Mute_flag false -->>关闭静音
 *
 * 请加判断是否修改。此接口可能存在重复调用。
 */
void itf_recv_Mute(bool Mute_flag)
{
	printf_str("itf_recv_Mute = %d\n",Mute_flag);
#if __SIZEOF_POINTER__ == 4
	engine_lib.sound_mute(Mute_flag);
#endif
}
/*
 * 录制iq 或者af开始的命令
 * mode 0-> Iq   1->af
 * name 保存的名称
 * name 的长度为100字节
 */
void itf_recv_Record_start(uint8_t mode,char * name)
{
	printf_str("start recording iq\r\n");
#if __SIZEOF_POINTER__ == 4
	file_record_t record;

	record.type = mode;
	record.is_start = true;
	strcpy(record.name, name);
	engine_lib.file_record_ctl(&record);
#endif
}
/*
-1   录制失败
0    正在录制
1    录制完成正在保存
2    录制完成且保存成功
3    大于 200k 带宽的超时，录制完成且保存成功
4    sd卡空间写满，录制完成且保存成功
*/
int8_t itf_recvRecord_message(void)
{
#if __SIZEOF_POINTER__ == 4
	return engine_lib.file_record_status();
#else
	static int cnt = 0;
	if(cnt < 20)
	{
		cnt++;
		return 0;
	}
	else if(cnt < 40)
	{
		cnt++;

		return 1;
	}
	else
	{
		cnt = 0;
		return 2;
	}
#endif
}
/*
 * 录制iq 或者af 结束的调用接口
 * mode 0-> Iq   1->af
 */
void itf_recv_Record_end(uint8_t mode)
{
	printf_str("end recording iq\r\n");
#if __SIZEOF_POINTER__ == 4
	file_record_t record;

	record.type = mode;
	record.is_start = false;
	engine_lib.file_record_ctl(&record);
#endif
}

/*
 * DPX的开关，用于告诉底层返回频谱接口的数据速率的切换
 * mode 0-> OFF   1->ON
 */
void itf_recv_DPX_ONOFF(uint8_t ONOFF)
{
	if(ONOFF == 1)
		printf_str("DPX ON\r\n");
	else
		printf_str("DPX OFF\r\n");
#if __SIZEOF_POINTER__ == 4
	engine_lib.waterfall_sw(ONOFF);
#endif
}

/**
 * 函数名： itf_rec_AFCTDTSql_set
 * 描述  ： 亚音静噪设置
  ctdtsql_mode 0->关闭ct dt  1->ct 2 ->dt
 *
 * ctdtsql_ct ->模拟亚音的频率 范围是0-300
 * ctsql_phase -》模拟亚音的相位 范围是-180 ——> 180
 *
 *ctdtsql_dt->数字亚音的格雷码 范围0-777
 * dtsqlinv_flag 数字亚音的码是否反转 -》1是反转  -》0 不反转  ->2 反转+不反转
 * 返回值： 返回真
 */
void itf_rec_AFCTDTSql_set(uint8_t ctdtsql_mode,float ctdtsql_ct,int16_t ctsql_phase,uint16_t ctdtsql_dt,uint8_t dtsqlinv_flag)
{
#if __SIZEOF_POINTER__ == 4
	cs_control_t ctl = 
	{
		.type = ctdtsql_mode,
		.freq = ctdtsql_mode == CS_CTC ? ctdtsql_ct : ctdtsql_dt,
		.polar = dtsqlinv_flag,
	};
	ctl.freq *= 10;

	engine_lib.ctcss_type(&ctl);
#endif	
	printf_str("ctdtsql_mode = %d;ctdtsql_ct=%.1f;ctsql_phase=%d\nctdtsql_dt = %d;dtsqlinv_flag= %d\n",
			ctdtsql_mode,ctdtsql_ct,ctsql_phase,ctdtsql_dt,dtsqlinv_flag);
}


/*
 * 用于设置marker 解调的，解调频率。当marker解调没有打开的时候，该频率一直为中心频率。
 * 故该接口可能存在重复设置，
 * (int64_t freq) 解调的频率，单位Hz
 * flag 是否解调
 */
void itf_recv_set_marker_demod_freq(int64_t freq,bool flag)
{
	printf_str("itf_recv_set_marker_demod_freq = %lld\n",freq);
#if __SIZEOF_POINTER__ == 4
	if(!flag){
		freq = INT32_MAX;
	}	
	engine_lib.demo_dds_offset(freq);
#endif	
	printf_str("itf_recv_set_marker_demod_freq = %ld\n",freq);
	printf_str("demod_flag = %d\n",flag);
}

/*
 * 模拟亚音分析的开关，与模拟亚音为独立的功能。
 * OnOff 0->OFF 1->ON
 */
void itf_recv_AFCTCSS_analysis_onOff(uint8_t OnOff)
{
	printf_str("itf_recv_AFCTCSS_analysis_onOff = %d\n",OnOff);
#if __SIZEOF_POINTER__ == 4
	cs_analyze_t analyze = 
	{
		.type = CS_CTC,
		.is_enable = OnOff,
	};

	engine_lib.ctcss_analyze(&analyze);
#endif	
}
/*
 * 获取模拟亚音检测的结果。一共四个。如果该亚音不存在。则赋值为0;
 */
#define LIST_RECV_SIZE (4)
void itf_recv_get_ctcss_freq_list(float * freq)
{
//	printf_str("itf_recv_get_ctcss_freq_list\n");
#if __SIZEOF_POINTER__ == 4
	ctcss_list_t list;

	engine_lib.ctcss_list(&list);

	uint8_t save_cnt = list.cnt > LIST_RECV_SIZE ?
	LIST_RECV_SIZE : list.cnt;
	for(int i = 0; i < save_cnt; i++)
	{
		freq[i] = (float)list.freq_list[i] / 10;
	}
	for(int i = save_cnt; i < LIST_RECV_SIZE; i++)
	{
		freq[i] = 0;
	}
#endif	
}

/*
 * 数字亚音分析的开关，与数字亚音为独立的功能。
 * OnOff 0->OFF 1->ON
 */
void itf_recv_AFCDCSS_analysis_onOff(uint8_t OnOff)
{
	printf_str("itf_recv_AFCDCSS_analysis_onOff = %d\n",OnOff);
#if __SIZEOF_POINTER__ == 4
	cs_analyze_t analyze = 
	{
		.type = CS_CDC,
		.is_enable = OnOff,
	};

	engine_lib.ctcss_analyze(&analyze);
#endif	
}

/*
 * 获取数字亚音检测的结果。一共八个。如果该亚音不存在。则赋值为0;
 */
#define DCS_RECV_SIZE 	(8)
void itf_recv_get_cdcss_freq_list(int16_t * DCS)
{
//	printf_str("itf_recv_get_cdcss_freq_list\n");
#if __SIZEOF_POINTER__ == 4
	ctcss_list_t list;
	engine_lib.ctcss_dcs_ret(&list);

	uint8_t save_cnt = list.cnt > DCS_RECV_SIZE ?
	DCS_RECV_SIZE : list.cnt;
	for(int i = 0; i < save_cnt; i++)
	{
		DCS[i] = list.freq_list[i] / 10;
	}
	for(int i = save_cnt; i < DCS_RECV_SIZE; i++)
	{
		DCS[i] = 0;
	}
#endif
}
/*
 * 设置状态栏喇叭图标的显示或者隐藏。返回值为true 为显示。false 为隐藏
 *
 */
bool itf_recv_get_speaker_icon_display_flag(void)
{
#if __SIZEOF_POINTER__ == 4
	return engine_lib.demodu_speaker_stat();
#else	
	bool flag = true;
	return flag;
#endif	
}
