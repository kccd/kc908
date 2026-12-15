#include "app_interface_source.h"
#if __SIZEOF_POINTER__ == 4
#include "../../engineLib/engineLib.h"
#endif

#if __SIZEOF_POINTER__ == 4
static uint8_t tx_port;
static float tx_amp;
static double tx_freq;
static fe_sweep_user_t tx_sweep;
static rf_source_val   source;
#endif

#if __SIZEOF_POINTER__ == 4
static void tx_freq_set(uint8_t port, float amp, double freq)
{

	tx_port = port;
	tx_amp = amp;
	tx_freq = freq;

	tx_sweep.mode = port == PORT1 ? P2_ONLY : P1_ONLY;

	tx_sweep.p1.is_auto_gain = true;
	tx_sweep.p1.gain = tx_amp;

	tx_sweep.p2 = tx_sweep.p1;
	tx_sweep.p2.gain = tx_amp;

	tx_sweep.bw = 10000000;
	tx_sweep.range.start = (tx_freq * 1000000);
	tx_sweep.range.stop = 0;
	tx_sweep.range.delay = 0;

	engine_lib.tx_sweep_ctl(&tx_sweep);
}
#endif

  /*itf_set_src_enter
   *信号源模式 的状态,表示信号源的进入和退出
   * status -> true -> 进入信号源
   * false -> 退出信号源
   */
void itf_set_src_enter(bool status)
{
	printf_str("itf_set_src_enter = %d\n",status);
#if __SIZEOF_POINTER__ == 4
  engine_lib.tx_init(status);
#endif
}
  /*itf_set_src_freq
   *信号源模式设置频率
   * param:freqvalue:单位(MHz)
   */
  void  itf_set_src_freq(double freqvalue)
  {
    tx_freq = freqvalue;
#if __SIZEOF_POINTER__ == 4
	  // tx_freq_set(tx_port, tx_amp, freqvalue);
#endif
  }

  /*itf_set_src_amp
   *信号源模式设置频率
   * Ampvalue:单位(dBm)

   */
  void  itf_set_src_amp(float Ampvalue)
  {
#if __SIZEOF_POINTER__ == 4
	  tx_freq_set(tx_port, Ampvalue, tx_freq);
#endif
  }

  /*itf_src_runStop
   *信号源的运行和停止
   * menu:1:->run
   *      0:->stop
   *      2:->shutdown
   * return :返回需要显示的信息
   */
  void  itf_src_runStop(int menu)
  {
#if __SIZEOF_POINTER__ == 4
	  engine_lib.tx_control(menu);
#endif
	  printf_str("itf_src_runStop:->%d\n",menu);
  }

  /*itf_src_SwitchPort
    *设置发射机信号的输出端口
	* menu:1:->端口1 P1(UI上的端口左)
    *      2:->端口2 P2(UI上的端口右)
    * return :
    */
  void  itf_src_SwitchPort(uint8_t menu)
  {
    tx_port = menu;
#if __SIZEOF_POINTER__ == 4
	  // tx_freq_set(menu, tx_amp, tx_freq);
#endif
  }

  /*itf_src_SetModulation
    *设置发射机信号的调制方式
	* modu:0:OFF
    *      1:AM
    *      2:FM
    *      3:PM
    *      4:IQ
    *return :
    */
  void  itf_src_SetModulation(uint8_t modu)
  {
#if __SIZEOF_POINTER__ == 4
		source.type = modu;
		engine_lib.rf_source(&source);
#endif
	  printf_str("Modulation:->%d\n",modu);
  }

  /*itf_src_SetAmFreq
    *设置发射机信号Am的调制频率
	*AmFreq 单位kHz
    *return :
    */
  void  itf_src_SetAmFreq(float AmFreq)
  {
  #if __SIZEOF_POINTER__ == 4
  		source.freq = AmFreq * 10000 + 0.5f;
  		engine_lib.rf_source(&source);
  #endif
	  printf_str("AmFreq:->%fkHz\n",AmFreq);
  }

  /*itf_src_SetAmDepth
    *设置发射机信号Am的调制深度
	*AmDepth 单位%
    *return :
    */
  void  itf_src_SetAmDepth(uint8_t AmDepth)
  {
  #if __SIZEOF_POINTER__ == 4
  		source.deviation = AmDepth;
  		engine_lib.rf_source(&source);
  #endif
	  printf_str("AmDepth:->%d%%\n",AmDepth);
  }


  /*itf_src_SetFmFreq
    *设置发射机信号Fm的调制频率
	*FmFreq 单位kHz
	*return MaxFmDeviation //返回fm调制的最大频偏 ->单位kHz
    *return :
    */
  float  itf_src_SetFmFreq(float FmFreq)
  {
	  float MaxFmDeviation = 10.0;
  #if __SIZEOF_POINTER__ == 4
  		source.freq = FmFreq * 10000 + 0.5f;
  		MaxFmDeviation = engine_lib.rf_source(&source);
		MaxFmDeviation /= 1e3f;
  #endif

	  return MaxFmDeviation;//KHz
  }

  /*itf_src_SetFmDeviation
    *设置发射机信号Fm的调制深度
	*FmDeviation 单位kHz
    *return :
    */
  void  itf_src_SetFmDeviation(float FmDeviation)
  {
  #if __SIZEOF_POINTER__ == 4
  		source.deviation = FmDeviation * 1000;
  		engine_lib.rf_source(&source);
  #endif
	  printf_str("FmDeviation:->%fkHz\n",FmDeviation);
  }


  /*itf_src_SetPmFreq
    *设置发射机信号Pm的调制频率
	*PmFreq 单位kHz
	*return MaxPmDeviation //返回Pm调制的最大相偏 ->单位度
    *return :
    */
  uint32_t  itf_src_SetPmFreq(float PmFreq)
  {
	  uint32_t MaxPmDeviation = 36000;
#if __SIZEOF_POINTER__ == 4
		source.freq = PmFreq * 10000 + 0.5f;
		MaxPmDeviation = engine_lib.rf_source(&source);
#endif
	  return MaxPmDeviation;

  }

  /*itf_src_SetPmDeviation
    *设置发射机信号Pm的调制深度
	*PmDepth 单位°
    *return :
    */
  void  itf_src_SetPmDeviation(uint32_t PmDeviation)
  {
#if __SIZEOF_POINTER__ == 4
		source.deviation = PmDeviation;
		engine_lib.rf_source(&source);
#endif
	  printf_str("PmDeviation:->%d%%\n",PmDeviation);
  }
  /*itf_src_setSigFrom
   * 设置调制信源的的来源
   * 0-> 默认正弦信号
   * 1-> 本机MIC
   * 2-> 手咪MIC
   */
  void itf_src_setModSigFrom(uint8_t mode)
  {
	  printf_str("itf_src_setModSigFrom = %d\n",mode);
  }

  /**
   * @brief: 根据频率和端口获取最大幅度和线性幅度
   * @par: port : 端口 1为端口1,2为端口2
   * @par: freq : 对应的频率
   * @par: max : 最大可以输出幅度
   * @par: linear: 最大的线性区幅度，超过该幅度后提示“未校准”
   * @note: 对于内测版而言，该函数仅在 6GHz 及以下频率调用，高于 6GHz 的幅度都应提示“未校准”
   * return true 已经校准 false 未校准
   */
  bool itf_get_current_lev(uint8_t port ,uint64_t freq, int8_t *max, int8_t *linear)
  {
#if __SIZEOF_POINTER__ == 4
	  tx_cal cal;
	  tx_lev lev =
	  {
		.port = port,
		.freq1 = freq / 1000000,
		.freq2 = freq % 1000000,
	  };
	  engine_lib.tx_cal_get(&cal, &lev);
	  if(cal.have_cal)
	  {
		  *max = cal.maximum;
		  *linear = cal.linear;
	  }

	  return cal.have_cal;
#else
	  *max = 20;
	  *linear = 20;
	  return true;
#endif
  }

  /*
   * @brief:开始载入IQ 文件的入口函数
   * *par :path 载入文件的路径及文件名 exp :root/a.wav
   * *par : start_time 截断的起始时间
   * *par : stop_time 截断的结束时间
	 *return 返回状态,
	 *return 0-> 开始载入\
	 *return 1->载入失败 原因:文件过大
	 *return 2->载入失败 原因:IQ速率不匹配
	 *return 3->载入失败 原因:不是有效的wav文件
	 *return 4->载入失败 原因:只有单通道数据
	 *return 5-> 载入失败 原因未知
	 *return ....待添加
   */
  uint8_t itf_iq_rd_load_strat(char * path,float start_time,float stop_time)
  {
	  printf_str("load path = %s\n",path);
#if __SIZEOF_POINTER__ == 4
    file_load load_par;

    strncpy(load_par.path, path, sizeof(load_par.path));

    load_par.start = start_time;
    load_par.stop = stop_time;
    return engine_lib.tx_file_open(&load_par);
#else    
	  return 0;
#endif    
  }
  /*
   * @brief:载入IQ 的进度
	 *return 返回状态,
	 *return 0-100 载入进度
	 *return -1->载入失败 原因:sd卡意外丢失
	 *return -2->载入失败 原因:sd卡无相应
	 *return -3->载入失败 原因:其他
	 *return ....待添加

   */
  int8_t itf_Get_iq_rd_load_progress(void)
  {
#if __SIZEOF_POINTER__ == 4    
    return engine_lib.tx_load_process();
#else    
	  static int i = 0;
	  if(i < 100)i++;
	  else i = 0;
	  printf_str("itf_Get_iq_rd_load_progress = %d\n",i);
	  return i;
#endif    
  }
  /* (暂时未用该函数)
   * @brief:载入IQ 的进度   (暂时未用该函数)
	 *return 返回状态,
	 *return 0-100 载入进度
	 *return -1->载入失败 原因:sd卡意外丢失
	 *return -2->载入失败 原因:sd卡无相应
	 *return -3->载入失败 原因:其他
	 *return ....待添加

   */
  int8_t itf_iq_rd_load_progress_rate(void)
  {
	  static uint8_t i = 0;
	  if(i < 100)
	  {
		  i++;
	  }
	  else
	  {
		  i = 100;
	  }
	  return i;
  }

  /*
   * @brief:获取发射进度 当运行时,返回IQ发射的进度
	 *return 返回状态,
	 *return 0-100 载入进度
	 *
   */
  int8_t itf_iq_rd_send_progress(void)
  {
#if __SIZEOF_POINTER__ == 4     
    return engine_lib.tx_send_process();
#else    
	  static uint8_t i = 0;
	  if(i < 100)
	  {
		  i++;
	  }
	  else
	  {
		  i = 0;
	  }
	  printf_str("itf_Get_iq_rd_load_progress = %d\n",i);
	  return i;
#endif    
  }
  /*
   * @brief :获取载入的状态,(在UI上层也有一次判断.当载入进度到100%,UI层flag会设置为真.,但是为保险,还是向底层获取一次,确认可以发射)
   * @par :true ->已经准备好可以发射
   * @par:false ->未准备好
   */
  bool itf_get_load_flag(void)
  {
#if __SIZEOF_POINTER__ == 4    
    return engine_lib.tx_load_finished();
#else    
	  printf_str("itf_get_load_flag = 1\n");
	  return true;
#endif    
  }
/*itf_iq_rd_mode 设置iq发射的模式.,
 * mode -> 0 repeat 重复
 * mode-> 1 single 单次
 */

  void itf_iq_rd_mode(uint8_t mode)
  {
	  printf_str("itf_iq_rd_mode:->%d\n",mode);
  }

  /*itf_iq_rd_mode_iqOrInverted 设置iq发射的IQ 是否反向.,
   * mode -> 0 default  默认不反相
   * mode-> 1 inverted IQ交换(IQ反相)
   */

    void itf_iq_rd_mode_iqOrInverted(uint8_t mode)
    {
  	  printf_str("itf_iq_rd_mode_iqOrInverted:->%d\n",mode);
#if __SIZEOF_POINTER__ == 4      
      engine_lib.tx_file_data_reverse(mode);
#endif      
    }

