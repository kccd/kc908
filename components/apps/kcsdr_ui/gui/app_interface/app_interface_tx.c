#include "app_interface_tx.h"
#define USE_ITF_TX_DEBUG
  /**
   * @brief: 设置使用方式（可以为在接收机调用，或者发射机调用）
   * @par: port : mode 0->默认值，在发射机使用，1->特殊情况：在接收机调用，然后是使用发射功能，但是不进入发射界面
   * @note:
   */
  void itf_tx_setUsedMode(uint8_t mode)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_setUsedMode : %d(0->发射机使用;1->接收机使用)\n",mode);
#endif
  }
  /**
   * @brief: 设置端口
   * @par: port : 端口 1为端口1,2为端口2
   * @note:
   */
  void itf_tx_setPort(uint8_t port)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_setPort : %d(1为端口1;2为端口2)\n",port);
#endif
  }

  /**
   * @brief: 设置停止运行
   * @par: port : 1->运行，0-> 停止
   * @note:
   */
  void itf_tx_runStop(uint8_t runStop)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_setPort : %d(1->运行;0->停止)\n",runStop);
#endif
  }

  /**
   * @brief: 设置频率
   * @par: freqvalue : 单位（Hz）
   * @note:
   */
  void  itf_tx_setFreq(int64_t freqvalue)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("Freq = %ldHz\n",freqvalue);
#endif
  }

  /**
   * @brief: 设置幅度
   * @par: amp : 单位（dBm）
   * @note:
   */
  void  itf_tx_setAmp(float amp)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("amp = %fdBm\n",amp);
#endif
  }

  /**
   * @brief: 设置中频（射频）的触发方式
   * @par: mode : 0->连续 1->PTT 2->KEY
   * @note:
   */
  void itf_tx_AmpTrig(uint8_t mode)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_AmpTrig : %d(0->连续 1->PTT 2->KEY)\n",mode);
#endif
  }

  /**
   * @brief: 设置中频（射频）的 KEY 触发方式中的模式
   * @par: mode : //0->手动  1->自动
   * @note:
   */
  void itf_tx_AmpTrigKeyMode(uint8_t mode)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_AmpTrigKeyMode : %d(0->手动  1->自动)\n",mode);
#endif
  }

  /**
   * @brief: 设置中频（射频）的 KEY 触发方式中的自动模式的电键编程，该编程是指Kc908的电键接口有两个，
   * 分为左右，现在指定为左边是长音还是右边为长音
   * @par: mode : //0->llrs  左边长音 右边短音 1->lsrl 左边短音，右边长音
   * @note:
   */
  void itf_tx_AmpTrigKeyModeAutoProg(uint8_t mode)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_AmpTrigKeyModeAutoProg : %d(0->llrs  左边长音 右边短音 1->lsrl 左边短音，右边长音)\n",mode);
#endif
  }

  /**
   * @brief: 设置中频（射频）的 KEY 触发方式中的自动模式的电键调速，目前支持范围5-99
   * @par:
   * @note:
   */
  void itf_tx_AmpTrigKeyModeAutoWpm(uint8_t speed)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_AmpTrigKeyModeAutoWpm : %d(电键调速，目前支持范围5-99)\n",speed);
#endif
  }

  /**
   * @brief: 设置发射是否打开调制
   * @par:ONOFF: 0->OFF  1->ON
   * @note:
   */
  void itf_tx_ModuONOFF(uint8_t ONOFF)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_ModuONOFF : %d(0->OFF  1->ON)\n",ONOFF);
#endif
  }


  /**
   * @brief: 设置调制信源的触发方式
   * @par: mode : 0->连续 1->PTT 2->KEY
   * @note:
   */
  void itf_tx_ModuTrig(uint8_t mode)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_ModuTrig : %d(0->连续 1->PTT 2->KEY)\n",mode);
#endif
  }

  /**
   * @brief: 设置调制信源的 KEY 触发方式中的模式
   * @par: mode : //0->手动  1->自动
   * @note:
   */
  void itf_tx_ModuTrigKeyMode(uint8_t mode)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_ModuTrigKeyMode : %d(0->手动  1->自动)\n",mode);
#endif
  }

  /**
   * @brief: 设置调制信源的 KEY 触发方式中的自动模式的电键编程，该编程是指Kc908的电键接口有两个，
   * 分为左右，现在指定为左边是长音还是右边为长音
   * @par: mode : //0->llrs  左边长音 右边短音 1->lsrl 左边短音，右边长音
   * @note:
   */
  void itf_tx_ModuTrigKeyModeAutoProg(uint8_t mode)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_ModuTrigKeyModeAutoProg : %d(0->llrs  左边长音 右边短音 1->lsrl 左边短音，右边长音)\n",mode);
#endif
  }

  /**
   * @brief: 设置调制信源的 KEY 触发方式中的自动模式的电键调速，目前支持范围5-99
   * @par:
   * @note:
   */
  void itf_tx_ModuTrigKeyModeAutoWpm(uint8_t speed)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_ModuTrigKeyModeAutoWpm : %d(电键调速，目前支持范围5-99)\n",speed);
#endif
  }

  /**
   * @brief: 设置调制方式
   * @par: mode : //0->AM 1->FM 2->PM 3->DSB 4->USB 5->LSB 6->IQ
   * 目前仅仅支持前三种
   * @note:
   */
  void itf_tx_ModuMode(uint8_t mode)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_ModuMode : %d(0->AM 1->FM 2->PM 3->DSB 4->USB 5->LSB 6->IQ)\n",mode);
#endif
  }

  /**
   * @brief: 设置调制的信号来源
   * @par: mode : //0->local 1->mic 2->存储文件
   * 目前仅仅支持前两种
   * @note:
   */
  void itf_tx_ModuSigSrc(uint8_t mode)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_ModuSigSrc : %d(0->local 1->mic 2->存储文件)\n",mode);
#endif
  }

  /**
   * @brief: 设置调制的信号来源的类型
   * @par: mode : 0->本机Mic 1->手咪Mic  2->local_单音 3->local_方波 4->local_三角波
   * 这里分模式，信源来自mic的时候是前两种，信源来自本地的时候是分为后面几种（考虑以后可以能增加），存储类型目前没有添加
   * @note:
   */
  void itf_tx_ModuSigSrcType(uint8_t mode)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_ModuSigSrcType : %d(0->本机Mic 1->手咪Mic  2->local_单音 3->local_方波 4->local_三角波)\n",mode);
#endif
  }

  /**
   * @brief: 设置AM调制频率
   * @par: freqvalue : 单位（Hz）
   * @note:
   */
  void  itf_tx_setAmFreq(int64_t freqvalue)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_setAmFreq = %ldHz\n",freqvalue);
#endif
  }

  /**
   * @brief: 设置AM调制的调制深度
   * @par: depth ->0-100
   * @note:
   */
  void itf_tx_setAmDepth(uint8_t depth)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_setAmDepth : %d(0-100)\n",depth);
#endif
  }

  /**
   * @brief: 设置AM调制的占空比
   * 该设置，仅仅在type里面设置为三角波才会生效
   * @par: depth ->0-100
   * @note:
   */
  void itf_tx_setAmDuty(uint8_t Duty)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_setAmDuty : %d(0-100)\n",Duty);
#endif
  }

  /**
   * @brief: 设置FM调制频率
   * @par: freqvalue : 单位（Hz）
   * @note:
   */
  void  itf_tx_setFmFreq(int64_t freqvalue)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_setFmFreq = %ldHz\n",freqvalue);
#endif
  }

  /**
   * @brief: 设置FM调制的调制频偏
   * @par: dev
   * @note:
   */
  void itf_tx_setFmDev(int64_t devValue)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_setFmDev : %d()\n",devValue);
#endif
  }

  /**
   * @brief: 设置FM调制的占空比
   * 该设置，仅仅在type里面设置为三角波才会生效
   * @par: depth ->0-100
   * @note:
   */
  void itf_tx_setFmDuty(uint8_t Duty)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_setFmDuty : %d(0-100)\n",Duty);
#endif
  }

  /**
   * @brief: 设置PM调制频率
   * @par: freqvalue : 单位（Hz）
   * @note:
   */
  void  itf_tx_setPmFreq(int64_t freqvalue)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_setPmFreq = %ldHz\n",freqvalue);
#endif
  }

  /**
   * @brief: 设置PM调制的调制相偏
   * @par: dev
   * @note:
   */
  void itf_tx_setPmDev(int64_t devValue)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_setPmDev : %d()\n",devValue);
#endif
  }

  /**
   * @brief: 设置PM调制的占空比
   * 该设置，仅仅在type里面设置为三角波才会生效
   * @par: depth ->0-100
   * @note:
   */
  void itf_tx_setPmDuty(uint8_t Duty)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_setPmDuty : %d(0-100)\n",Duty);
#endif
  }

  /**
   * @brief: 打开wav文件，或者理解为载入wav文件，需要读取wav文件的采样率，并重采样至我们需求的速率，并存储在内存之中。
   *该接口用于文件发射
   * @par: path->读取sd卡中文件的相对路径，包含文件的名称
   * @par:status ->返回读取失败时的日志，比如：未读取到正确的采样率，解析文件失败 等等
   * @par:status_en->返回日志的语言，0->英文，1->中文
   * @return:解析文件是否成功，如果成功，则返回true,失败返回false.
   * @note:
   */
  bool itf_tx_load_wav_file(char * path,char * status,uint8_t status_en)
  {
#ifdef USE_ITF_TX_DEBUG
	  printf_str("itf_tx_load_wav_file : %s\n",path);
#endif
	  bool read_flag = false;
	  return false;
  }
