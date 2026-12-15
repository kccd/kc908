#include "app_interface_itfomt.h"
#include "app_interface_receiver.h"
#include "app_interface_spec.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>
#if __SIZEOF_POINTER__ == 4
#include "../../engineLib/engineLib.h"

static fe_sweep_user_t rx_sweep;
#define DEFAULT_BW  (10000000)
static uint8_t mode;
#endif

#define FFT_FRAME_SIZE (2048)
#define FFT_BUF_SIZE	(FFT_FRAME_SIZE * 2)
static float 	  fft_buf[FFT_BUF_SIZE];

/*itf_src_runStop
*信号源的运行和停止（两个界面都掉用该接口）
* menu:1:->run
*      0:->stop
*      2:->shutdown
* return :返回需要显示的信息
*/
void  itf_itfomt_runStop(int menu)
{
#if __SIZEOF_POINTER__ == 4
  engine_lib.interferometer_trigger(menu);
#endif
}

/*itf_itfomt_RefPort
*设置干涉仪的基准端口（两个界面都掉用该接口）
* menu:1:->端口1
*      2:->端口2
* return :
*/
void  itf_itfomt_RefPort(int menu)
{
#if __SIZEOF_POINTER__ == 4
  engine_lib.interferometer_ref_set(menu == 1 ? false : true);
#endif
}
/*itf_set_itfomt_freq
*设置干涉仪的频率设置,也就是本振设置(包含二级本振)
* freq:  频率(单位Hz)
* return :
*/
void itf_set_itfomt_freq(int64_t freq)
{
#if __SIZEOF_POINTER__ == 4
	rx_sweep.range.start = freq;
	rx_sweep.range.stop = freq;
	rx_sweep.range.delay = 0;
	rx_sweep.mode = PORT_ALL;
	rx_sweep.bw = DEFAULT_BW;

	engine_lib.rx_sweep_ctl(&rx_sweep);
#endif
}
/*itf_itfomt_mode 当前干涉仪处于的模式
 * menu = 0; 则是单频点模式
 * menu = 1；则是频谱模式
 */
void itf_itfomt_mode(uint8_t menu)
{
#if __SIZEOF_POINTER__ == 4
	mode = menu;
	engine_lib.interferometer_mode_set(menu == 1 ? false : true);
#endif
}

/*itf_set_itfomt_LevTrigger
  *设置干涉仪的单频点模式的触发电平
  * trigLev:  触发电平(dBm)
  * swi:触发开关
  * mode:触发模式(1:电平触发)
  * return :
  */
void itf_set_itfomt_LevTrigger(float trigLev,bool swi,uint8_t mode)
{
	if(swi == false)
	{
		trigLev = -200;
	}
#if __SIZEOF_POINTER__ == 4
	engine_lib.interferometer_trigger_lev(trigLev);
#endif
}

/*itf_set_itfomt_AverTimes
  *设置干涉仪的单频点模式的平均次数
	averTimes:平均次数
  * return :
  */
void itf_set_itfomt_AverTimes(float averTimes)
{
#if __SIZEOF_POINTER__ == 4
	engine_lib.interferometer_avg_cnt(averTimes);
#endif
}

/*itf_set_itfomt_Ref
  *设置干涉仪的单频点模式的两个端口的增益(衰减)
  * level1:通道1的参考电平
  * level2:通道2的参考电平
  * return :
  */
void itf_set_itfomt_Ref(float level1,float level2)
{
#if __SIZEOF_POINTER__ == 4
	gain_ctl_ref2att_dp(level2, level1, &rx_sweep);
#else
	gain_ctl_ref2att_dp(level2, level1);
#endif
}
/*itf_itfomt_set_bw,干涉仪界面的BW的设置，
 * 参数：bw，上层发送给底层的bw,单位HZ
 */
void  itf_itfomt_set_bw(uint64_t bw)
{
#if __SIZEOF_POINTER__ == 4
	demode_bw d_bw =
	{
        .val = bw,
		.have_fir = false,
	};
	engine_lib.rx_demodu_bw(d_bw);
#endif
}

void  itf_get_realtime_value(itfmotRealTimeRefresh *realtime)
{
#if __SIZEOF_POINTER__ == 4
	ret_data_t data;

    if(engine_lib.interferometer_ref_data(&data) == true)
    {
    	realtime->itfomtAbsLevelA = data.p1_lev;
    	realtime->itfomtAbsLevelB = data.p2_lev;
    	realtime->itfomtRelaLevel = data.lev_rel;
    	realtime->itfomtRelaPhase = data.phase_rel;
    }
#endif
}
/**********************************************************************************************
 *
 *spec itfomt
 *
 * *******************************************************************************************/
bool itfGetItfomtFFTdata(float * fft_dataA, float * fft_dataB,uint16_t data_len)
{
	int ret = true;
#if __SIZEOF_POINTER__ == 4
    if(engine_lib.shm_get((uint8_t *)fft_buf , sizeof(fft_buf), true) != 0)
    {
      ret = false;
    }
#endif
    if(ret)
    {
        memcpy(fft_dataA, fft_buf, sizeof(float) * data_len);
        memcpy(fft_dataB, fft_buf + data_len, sizeof(float) * data_len);
    }
    return ret;
}
/**
 * 函数名： itf_itfomt_set_basicSpec
 * 描述  ： 设置 基本参数
 * 参数  ： 参考电平1 reflev1-->chanA
 * 参数  ： 参考电平2 reflev2-->chanB
 * 参数  ： centerFreq 起始频率 hz
 * 参数  ： SpanFreq 终止频率 hz
 * port1:freq range	    sweep point
         0 ~ 4000MHz :  0~105
		 4000 ~ 6000MHz: 0~103
   port2:
 	 	 0 ~ 4000MHz:   0~94
		 4000~6000MHz:   0~92
 * 返回值： 写入成功返回真，否则返回假
 */


itfomtRealFFT_data * itf_itfomt_set_basicSpec(float reflev1,float reflev2,	int64_t  centerFreq, int64_t SpanFreq)
{
	static itfomtRealFFT_data realFFT;

#if __SIZEOF_POINTER__ == 4
	rx_sweep.bw = DEFAULT_BW;
	rx_sweep.range.start = centerFreq;
	rx_sweep.range.stop = centerFreq;
	rx_sweep.range.delay = 0;
	rx_sweep.mode = PORT_ALL;
	rx_sweep.bw = DEFAULT_BW;
	gain_ctl_ref2att_dp(reflev2, reflev1, &rx_sweep);

	demode_bw d_bw =
	{
        .val = SpanFreq,
		.have_fir = false,
	};
	engine_lib.rx_demodu_bw(d_bw);

	fft_buf_t  fft_set = engine_lib.interferometer_fft_set();

	realFFT.itfomtFFT_len = fft_set.point;
	realFFT.itfomtRealSpan = (double)fft_set.span/1e6;
#else
	gain_ctl_ref2att_dp(reflev1, reflev2);
#endif

	printf_str("itfomtFFT_len = %ld\n",realFFT.itfomtFFT_len);
	printf_str("itfomtRealSpan = %ld\n",realFFT.itfomtRealSpan);

	return &realFFT;
}
/* 函数名： ift_itfomt_getDifPhaseLev
 *  now_SrcPoint:当前传送缓存中对应的第几个点，0开始
 *  param.itfomtRelaLevel 当前点对应的幅度差，
 *  param.itfomtRelaPhase 当前点对应的相位差，（注意参考端口）
 *  param.other -->其他值在当前函数中未使用
 */
void ift_itfomt_getDifPhaseLev(int now_SrcPoint,itfmotRealTimeRefresh *param)
{
	//	printf_str("now_SrcPoint = %d\n",now_SrcPoint);
#if __SIZEOF_POINTER__ == 4
	ret_data_t data;
	if(engine_lib.interferometer_fft_grep(now_SrcPoint, &data) == true)
	{
		param->itfomtAbsLevelA = data.p2_lev;
		param->itfomtAbsLevelB = data.p1_lev;
		param->itfomtRelaLevel = data.lev_rel;
		param->itfomtRelaPhase = data.phase_rel;
	}
#endif
}
/*itf_itfomt_set_rbw,干涉仪频谱界面的RBW的设置，
 * 参数：rbw，上层发送给底层的rbw,单位 HZ
 * manual:设置是否为手动模式，true = 手动，false 是自动计算rbw
 *return:经过计算后返回的真实RBW
 */
uint64_t itf_itfomt_set_rbw(uint64_t rbw, bool is_manual)
{
	uint32_t real_rbw = 0;

#if __SIZEOF_POINTER__ == 4
	engine_lib.interferometer_rbw_mode(is_manual);
	real_rbw = engine_lib.interferometer_rbw_value(rbw);
#endif

	return real_rbw;
}

/*itf_itfomt_set_Trigger,
 * trigger_LevA 触发通道A的电平值
 * trigger_LevB 触发通道B的电平值
 * triggerA 通道A  true = 打开  false = 关闭,打开后则以该端口作为触发端口
 * triggerB 通道B  true = 打开  false = 关闭
 * mode (1->电平触发)
	假如都处于打开状态，则以A 通道作为触发通道
 */
void itf_itfomt_set_Trigger(float trigger_LevA,float trigger_LevB, bool triggerA,bool triggerB,uint8_t mode)
{
#if __SIZEOF_POINTER__ == 4
	int_trigger_t trigger;

	if(triggerA == true)
	{
		trigger.port = 1;
		trigger.lev = trigger_LevA;
	}
	else if(triggerB == true)
	{
		trigger.port = 2;
		trigger.lev = trigger_LevB;
	}
	else
	{
		trigger.port = -1;
	}
	engine_lib.interferometer_sweep_trigger(&trigger);
#endif
}

