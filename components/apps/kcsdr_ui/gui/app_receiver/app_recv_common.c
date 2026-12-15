#include "app_recv_common.h"
#include "app_receiver.h"

    char *cp_recv_NULL[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"--"},
	{"--"},
	{"--"},
};
    char *cp_recv_config[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Config"},
	{"配置"},
	{""},
};
    char *cp_recv_chan[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Channel"},
	{"频道"},
	{"频道"},
};
    char *cp_recv_freqchan[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"VFO"},
	{"VFO"},
	{""},
};
    char *cp_recv_marker[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Marker"},
	{"标记"},
	{"标记"},
};
    char *cp_recv_SaveAs[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Save As"},
	{"另存为"},
	{"另存为"},
};
/********* trace下按键 ***************/
	char *cp_recv_waterfall[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Waterfall"},
	{"瀑布图"},
	{"瀑布圖"},
};
    char *cp_recv_dpx[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"DPX"},
	{"数字荧光"},
	{""},
};
    char *cp_recv_trace[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Trace"},
	{"轨迹"},
	{"轨迹"},
};
    char *cp_recv_NEXT[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Next"},
	{"下一页"},
	{"下一页"},
};

    char *cp_recv_PREV[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Prev"},
	{"上一页"},
	{"上一页"},
};
    char *cp_recv_REF_top[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"REF"},
	{"REF"},
	{""},
};
    char *cp_recv_REF[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"REF"},
	{"参考电平"},
	{""},
};
    char *cp_recv_AMP_auto[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Auto AMP"},
	{"自动前放"},
	{""},
};
    char *cp_recv_AMP_manual[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Manual AMP"},
	{"手动前放"},
	{""},
};
    char *cp_recv_AMP[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"AMP"},
	{"前置放大"},
	{""},
};


    char *cp_recv_RBW[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"RBW"},
	{"RBW"},
	{"RBW"},
};
    char *cp_recv_RBW_en[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"RBW"},
	{"分辨率带宽"},
	{""},
};
    char *cp_recv_RBW_auto[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Auto RBW"},
	{"自动RBW"},
	{""},
};
    char *cp_recv_RBW_manual[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Manual RBW"},
	{"手动RBW"},
	{""},
};

	char *cp_recv_Center[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"F"},
	{"F"},
	{""},
};
	char *cp_recv_Center_1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Center"},
	{"中心"},
	{"中心"},
};

	char *cp_recv_Span[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Span"},
	{"扫宽"},
	{"扫宽"},
};
	char *cp_recv_MarkerSpan[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Zoom in"},
	{"放大光标"},
	{"放大光标"},
};
char *cp_recv_FullSpan[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"Full Span"},
	/// Chinese simplified
	{"满扫宽"},
	/// Chinese traditional
	{""},
};
  char* cp_recv_peak1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Lev"},
	{"电平"},
	{"电平"},
};
  char* cp_recv_OK[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"OK"},
	/// Chinese simplified
	{"确定"},
	/// Chinese traditional
	{""},
};
  char* cp_recv_back[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"Back"},
	/// Chinese simplified
	{"返回"},
	/// Chinese traditional
	{""},
};
  char* cp_recv_marker1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"Marker1"},
	/// Chinese simplified
	{"光标1"},
	/// Chinese traditional
	{""},
};
  char* cp_recv_marker2[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"Marker2"},
	/// Chinese simplified
	{"光标2"},
	/// Chinese traditional
	{""},
};
  char* cp_recv_marker3[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"Marker3"},
	/// Chinese simplified
	{"光标3"},
	/// Chinese traditional
	{""},
};
  char* cp_recv_marker4[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"Marker4"},
	/// Chinese simplified
	{"光标4"},
	/// Chinese traditional
	{""},
};
  char* cp_recv_markermore[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"MoreMarker"},
	/// Chinese simplified
	{"更多光标"},
	/// Chinese traditional
	{""},
};
  char* cp_recv_markercloseAll[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"All OFF"},
	/// Chinese simplified
	{"关掉所有"},
	/// Chinese traditional
	{""},
};
  char* cp_recv_markerdelta[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"Delta"},
	/// Chinese simplified
	{"光标相对值"},
	/// Chinese traditional
	{""},
};
  char* cp_recv_markerMax[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"To Peak"},
	/// Chinese simplified
	{"光标->最大"},
	/// Chinese traditional
	{""},
};

  char* cp_recv_markerDemod[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"Demodu"},
	/// Chinese simplified
	{"解调"},
	/// Chinese traditional
	{""},
};

  char* cp_recv_markerNextMax[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"NextPeak"},
	/// Chinese simplified
	{"下一峰值"},
	/// Chinese traditional
	{""},
};
  char* cp_recv_markerToSpec[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"To Spec"},
	/// Chinese simplified
	{"转到频谱仪"},
	/// Chinese traditional
	{""},
};
  char* cp_recv_markerOther[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"More"},
	/// Chinese simplified
	{"更多"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_markerOff[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"OFF"},
	/// Chinese simplified
	{"关掉光标"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_markerOffM1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"OFF"},
	/// Chinese simplified
	{"关掉光标"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_markerOffM2[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"OFF"},
	/// Chinese simplified
	{"关掉光标"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_markerOffM3[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"OFF"},
	/// Chinese simplified
	{"关掉光标"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_markerOffM4[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"OFF"},
	/// Chinese simplified
	{"关掉光标"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_markerEqualCenter[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"Cent=Mark"},
	/// Chinese simplified
	{"中心=光标"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_markerCenter[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"To Cent"},
	/// Chinese simplified
	{"光标->中心"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_warn_now_is_on_mask[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"Masked"},
	/// Chinese simplified
	{"已经屏蔽"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_warn_no_clear_mask[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"Unmasked area"},
	/// Chinese simplified
	{"非屏蔽区"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_autoPeak[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"Auto Peak"},
	/// Chinese simplified
	{"自动寻峰"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_offAutoPeak[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"ON/OFF"},
	/// Chinese simplified
	{"开启/关闭"},
	/// Chinese traditional
	{""},
 };

  char* cp_recv_maskNowAutoPeak[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"Mask Now"},
	/// Chinese simplified
	{"屏蔽当前"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_clearNowAutoPeak[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"Clear Now"},
	/// Chinese simplified
	{"取消当前"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_Edit[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"Edit"},
	/// Chinese simplified
	{"编辑"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_maskRangeAddAutoPeak[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"Range Add"},
	/// Chinese simplified
	{"增加范围"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_maskRangeSubAutoPeak[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"Range Sub"},
	/// Chinese simplified
	{"减少范围"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_maskClearAutoPeak[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"Clear All"},
	/// Chinese simplified
	{"清空所有"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_markerJumpTrace[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
 {
	/// English
	{"Jump Trace"},
	/// Chinese simplified
	{"到其他迹线"},
	/// Chinese traditional
	{""},
 };
  char* cp_recv_dbDiv[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"dB/Div"},
	{"分贝/格"},
	{""},
};
  char *cp_recv_menuMore12[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"More 1/2"},
	{"更多 1/2"},
	{""},
};
      char *cp_recv_menuMore22[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"More 2/2"},
  	{"更多 2/2"},
  	{""},
  };
      char *cp_recv_menuMore13[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"More 1/3"},
  	{"更多 1/3"},
  	{""},
  };
      char *cp_recv_menuMore23[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"More 2/3"},
  	{"更多 2/3"},
  	{""},
  };
      char *cp_recv_menuMore33[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"More 3/3"},
  	{"更多 3/3"},
  	{""},
  };
      char *cp_recv_WINDOS[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Windows"},
  	{"窗函数"},
  	{"窗函数"},
  };
      char *cp_recv_dpx_colorLine[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Color Line"},
  	{"颜色线"},
  	{""},
  };

      char *cp_recv_dpx_peakLine[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Peak Line"},
  	{"峰值线"},
  	{""},
  };

      char* cp_recv_detector[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Detector"},
      {"检波方式"},
      {"检波方式"},
  };
      char* cp_recv_detectorTrace[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Spec Det."},
      {"频谱检波"},
      {"频谱检波"},
  };
      char* cp_recv_detectorPower[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Field Det."},
      {"场强检波"},
      {"场强检波"},
  };

      char *cp_recv_Port[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Port"},
  	{"端口"},
  	{"端口"},
  };
      char *cp_recv_graphMode[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Graph ratio"},
  	{"图像比例"},
  	{"图像比例"},
  };
      char *cp_recv_Demod[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Demod"},
  	{"解调"},
  	{"解调"},
  };
      char *cp_recv_Demod_forbut[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Mode"},
  	{"解调模式"},
  	{"解调模式"},
  };
  char *cp_recv_AnalogDemod[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Alg Demod"},
  	{"模拟解调"},
  	{"模拟解调"},
  };
      char *cp_recv_Demod1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Demod:"},
  	{"解调:"},
  	{"解调:"},
  };
      char *cp_recv_SQL[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"SQL"},
  	{"静噪"},
  	{""},
  };
      char *cp_recv_BW[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Demod BW"},
  	{"解调带宽"},
  	{"解调带宽"},
  };

      char *cp_recv_BW1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"BW:"},
  	{"带宽:"},
  	{"带宽:"},
  };
      char *cp_recv_BW2[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"BW"},
  	{"带宽"},
  	{"带宽"},
  };
      char *cp_recv_AGC[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"AGC"},
  	{"自动增益"},
  	{"自动增益"},
  };
      char *cp_recv_AGC1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"AGC"},
  	{"自动增益"},
  	{"自动增益"},
  };

      char *cp_recv_ALC[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"ALC"},
  	{"自动增益"},
  	{"自动增益"},
  };
      char *cp_recv_ALC1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"ALC"},
  	{"自动增益"},
  	{"自动增益"},
  };

      char *cp_recv_VAD[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"NC"},
  	{"语音降噪"},
  	{"语音降噪"},
  };
      char *cp_recv_VAD1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"NC"},
  	{"语音降噪"},
  	{"语音降噪"},
  };

      char *cp_recv_AFHPF[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"HPF"},
  	{"高通滤波"},
  	{""},
  };
      char *cp_recv_AFHPF1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"300Hz HPF"},
  	{"300Hz 高通"},
  	{""},
  };
      char *cp_recv_Mute[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Mute"},
  	{"静音"},
  	{"静音"},
  };
      char* cp_recv_peak[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Max Peak"},
      {"峰值 "},
      {""},
  };
      char* cp_recv_npeak[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Min Peak"},
  	{"负峰值 "},
  	{""},
  };

      char* cp_recv_average[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Average"},
  	{"平均值"},
  	{""},
  };

      char* cp_recv_rms[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"RMS"},
  	{"均方根"},
  	{"均方根"},
  };
      char* cp_recv_AutoPEAK[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Auto PEAK"},
  	{"自动峰值"},
  	{""},
  };

      char* cp_recv_SampleDet[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Sample"},
  	{"采样峰值"},
  	{""},
  };

      char* cp_recv_none[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"NONE"},
  	{"无"},
  	{"无"},
  };
      char* cp_recv_MaxHold[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Max Hold"},
  	{"最大保持"},
  	{"无"},
  };
      char* cp_recv_MinHold[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Min Hold"},
  	{"最小保持"},
  	{"无"},
  };
      char* cp_recv_Hold[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Hold"},
  	{"保持"},
  	{"无"},
  };
      char* cp_recv_demodulatorAM[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"AM"},
  	{"调幅"},
  	{"调幅"},
  };

      char* cp_recv_demodulatorFM[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"FM"},
  	{"调频"},
  	{"调频"},
  };

      char* cp_recv_demodulatorUsb[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"USB"},
  	{"上边带"},
  	{""},
  };
      char* cp_recv_demodulatorLsb[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"LSB"},
  	{"下边带"},
  	{""},
  };
      char* cp_recv_demodulatorCW[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"CW"},
  	{"电报"},
  	{""},
  };
      char* cp_recv_Unit[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Unit"},
  	{"单位"},
  	{"单位"},
  };

      char* cp_recv_UnitTrace[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Spec Unit"},
  	{"频谱单位"},
  	{"频谱单位"},
  };
    char* cp_recv_UnitPower[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Filed Unit"},
  	{"场强单位"},
  	{"场强单位"},
  };
      char* cp_recv_AntGain[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Ant Gain"},
  	{"天线增益"},
  	{"天线增益"},
  };

      char* cp_recv_demodulator[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Demodulator"},
      {"解调"},
      {"解调"},
  };
      char* cp_recv_afc[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"AFC"},
      {"载波同步"},
      {"载波同步"},
  };
      char* cp_recv_afc1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"AFC："},
      {"载波同步："},
      {"载波同步："},
  };
      char* cp_recv_levSQL_demod[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"LevSQL"},
      {"电平静噪"},
      {"电平静噪"},
  };
      char* cp_recv_levSQL_demod1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"LevSQL"},
      {"电平静噪"},
      {"电平静噪"},
  };
      char* cp_recv_soundSQL_demod[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"SoundSQL"},
      {"话音静噪"},
      {"话音静噪"},
  };
      char* cp_recv_soundSQL_demod1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"SoundSQL"},
      {"话音静噪"},
      {"话音静噪"},
  };
      char* cp_recv_CTDTSQL_demod[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"CTS/DCS"},
      {"亚音"},
      {"亚音"},
  };
      char* cp_recv_CTDTSQL_demod1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
	  {"CTS/DCS"},
	  {"亚音"},
	  {"亚音"},
  };
      char* cp_recv_CTCSSSQL[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"CTS"},
      {"模拟亚音"},
      {""},
  };

      char* cp_recv_DTCSSSQL[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"DCS"},
      {"数字亚音"},
      {""},
  };
      char* cp_recv_Analysis[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Analysis"},
      {"亚音分析"},
      {""},
  };
      char* cp_recv_CTfreq[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Frequency"},
      {"频率"},
      {""},
  };
      char* cp_recv_CTfreq1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Frequency"},
      {"频率"},
      {""},
  };
      char* cp_recv_AntGain1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"AntGain"},
      {"天线增益"},
      {""},
  };
      char* cp_recv_IFGain1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"IFGain"},
      {"中频增益"},
      {""},
  };
      char* cp_recv_LevOffset1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Offset"},
      {"偏移"},
      {""},
  };
      char* cp_recv_CTphase[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Phase"},
      {"相位"},
      {""},
  };
      char* cp_recv_CTphase1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Phase"},
      {"相位"},
      {""},
  };

      char* cp_recv_DTCode[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Code"},
      {"格雷码"},
      {""},
  };
      char* cp_recv_DTCode1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Code"},
      {"格雷码"},
      {""},
  };
      char* cp_recv_DTInv[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Inversion"},
      {"极性"},
      {""},
  };
      char* cp_recv_DTInv1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Inversion"},
      {"极性"},
      {""},
  };

      char* cp_recv_DTInv_NORMAL[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Normal"},
      {"正向"},
      {""},
  };


      char* cp_recv_DTInv_INVERT[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Invert"},
      {"反向"},
      {""},
  };

      char* cp_recv_DTInv_BOTH[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Both"},
      {"正向+反向"},
      {""},
  };


      char* cp_recv_Tone[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Level Tone"},
  	{"电平音"},
  	{"电平音"},
  };
      char* cp_recv_Tone1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Level Tone"},
  	{"电平音"},
  	{"电平音"},
  };

      char* cp_recv_cwTone[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"CW Tone"},
  	{"CW 音调"},
  	{""},
  };
      char* cp_recv_cwTone1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"CW Tone"},
  	{"CW 音调"},
  	{""},
  };

      char* cp_recv_Custom[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Custom"},
  	{"定制"},
  	{"定制"},
  };
      char* cp_recv_disBwOnOff[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
      {"Direct"},
  	{"显示 开/关"},
  	{"显示 开/关"},
  };
      char* cp_recv_OnOff[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"ON/OFF"},
  	{"开/关"},
  	{"开/关"},
  };

      char* cp_recv_dpxOnOff[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"DPX ON/OFF"},
  	{"DPX 开/关"},
  	{""},
  };

      char* cp_recv_Select[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"Select"},
  	{"选中"},
  	{""},
  };

      char* cp_recv_wfScale[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"Scale"},
  	{"刻度"},
  	{"刻度"},
  };
      char* cp_recv_Toning[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"Toning"},
  	{"调色"},
  	{"调色"},
  };
      char* cp_recv_05sec[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"0.5sec"},
  	{"0.5秒"},
  	{""},
  };
      char* cp_recv_1sec[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"1sec"},
  	{"1秒"},
  	{""},
  };
      char* cp_recv_2sec[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"2sec"},
  	{"2秒"},
  	{""},
  };
      char* cp_recv_4sec[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"4sec"},
  	{"4秒"},
  	{""},
  };
      char* cp_recv_5sec[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"5sec"},
  	{"5秒"},
  	{""},
  };
      char* cp_recv_10sec[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"10sec"},
  	{"10秒"},
  	{""},
  };
      char* cp_recv_15sec[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"15sec"},
  	{"15秒"},
  	{""},
  };
      char* cp_recv_20sec[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"20sec"},
  	{"20秒"},
  	{""},
  };
      char* cp_recv_default[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"colours"},
  	{"彩色"},
  	{""},
  };
      char* cp_recv_default_w[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"colours_w"},
  	{"彩色 白"},
  	{""},
  };
      char* cp_recv_white_hot[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"White Hot"},
  	{"主 白"},
  	{""},
  };
      char* cp_recv_black_hot[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"Black Hot"},
  	{"主 黑"},
  	{""},
  };
      char* cp_recv_monochrome[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"Monoch."},
  	{"单色"},
  	{""},
  };
      char* cp_recv_Cool[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
    {"Cool"},
  	{"青紫色"},
  	{""},
  };
	  char *cp_recv_chanList[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
	{"CH List"},
	{"频道列表"},
	{""},
  };
	  char *cp_recv_adsbToMr[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
	{"+/-ToMr"},
	{"+/-ToMr"},
	{""},
  };
	  char *cp_recv_adsbToCh[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
	{"+/-ToCH"},
	{"+/-ToCH"},
	{""},
  };
      /********* VFO 下按键 ***************/
	  char *cp_recv_vfoa[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
	{"VFOA"},
	{"VFOA"},
	{""},
  };

	  char *cp_recv_vfob[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
	{"VFOB"},
	{"VFOB"},
	{""},
  };
	char *cp_recv_save[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Save"},
	{"保存"},
	{"保存"},
};
	char *cp_recv_savemsg[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Data Saved"},
	{"数据已保存"},
	{""},
};
	char *cp_recv_Invalid[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Invalid"},
	{"无效"},
	{""},
};
	char *cp_recv_read[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Read"},
	{"读取"},
	{"读取"},
};
	char *cp_recv_ChList[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"CH List"},
	{"频道列表"},
	{""},
};
	char *cp_recv_PeakList[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Peak List"},
	{"峰值列表"},
	{""},
};
	char *cp_recv_maxColor[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Max Color"},
	{"最大色"},
	{""},
};
	char *cp_recv_minColor[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Min Color"},
	{"最小色"},
	{""},
};
	char *cp_recv_attColor[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Add Num"},
	{"增加数量"},
	{""},
};
	char *cp_recv_attNumber[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Sub Num"},
	{"衰减数量"},
	{""},
};
	char *cp_recv_Clear[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Clear"},
	{"清屏"},
	{""},
};
    char *cp_recv_ATTAMP[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"GAIN"},
	{"增益"},
	{""},
};
    char *cp_recv_ATT[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"ATT"},
	{"前置衰减"},
	{"前置衰减"},
};
    char *cp_recv_AutoATT[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Auto ATT"},
	{"自动衰减"},
	{"自动衰减"},
};

    char *cp_recv_ManualATT[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Manual ATT"},
	{"手动衰减"},
	{""},
};
    char *cp_recv_memory_setup[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Memory Setup"},
	{"存储设置"},
	{"存储设置"},
};
    char *cp_recv_memory_des1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Name"},
	{"名称"},
	{""},
};
    char *cp_recv_memory_des2[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Frequency"},
	{"频率"},
	{""},
};
    char *cp_recv_memory_des3[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Demodulation"},
	{"解调方式"},
	{""},
};
    char *cp_recv_memory_des4[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Bandwidth"},
	{"解调带宽"},
	{""},
};
    char *cp_recv_memory_des5[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Attenuation"},
	{"衰减"},
	{""},
};
    char *cp_recv_memory_des6[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"AMP"},
	{"前置放大"},
	{""},
};

    char *cp_recv_memory_des7[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"RefLev"},
	{"参考电平"},
	{""},
};
    char *cp_recv_memory_des8[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"RBW"},
	{"分辨率带宽"},
	{""},
};
    char *cp_recv_memory_des9[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"AGC"},
	{"自动增益"},
	{""},
};

    char *cp_recv_slow[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Slow"},
	{"慢速"},
	{""},
};

    char *cp_recv_middle[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Middle"},
	{"中速"},
	{""},
};

    char *cp_recv_fast[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Fast"},
	{"快速"},
	{""},
};

    char *cp_recv_memory_des10[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Input Port"},
	{"输入端口"},
	{""},
};
    char *cp_recv_memory_page_top[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Index |   Center[MHz]  |  Description "},
//	{"Index |   Center[MHz]  |  DESC[MHz] "},
	{"频道 |  中心频率[MHz]  |     说明  "},
	{""},
};
    char *cp_recv_memory_page_top_peakList[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Index |    Center[MHz]   | Port |  Level[dBm]  |            Description        |"},
	{"频道 |  中心频率[MHz]  | 端口 |   幅度[dBm]  |             说明               "},
	{""},
};
    char *cp_recv_memory_page_top_peakList_load[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Index |                       Name                       |          Time         |"},
	{"序号 |                       名称                         |         时间          |"},
	{""},
};
    char *cp_recv_peakList_descrp_str[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Please synced your chosen \nfrequency and port with \nreceiver, other \nspecifications can be set \nin receiver's user interface."},
	{"选中后将把对应的频率和端口\n同步到接收机，其余参数请在接\n收机界面设置。"},
	{""},
};
    char *cp_recv_findchan[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Find CH"},
	{"寻找频道"},
	{""},
};
    char *cp_recv_findPeakList[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Find D"},
	{"寻找 D"},
	{""},
};
    char *cp_recv_delete[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Delete"},
	{"删除"},
	{"删除"},
};
    char *cp_recv_msg[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Massage"},
	{"提示"},
	{""},
};
    char *cp_recv_save_saveAsMsg[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"The channel has been saved,please choose one of following steps to\ncontinue:\n* \"#6495ED BackCh#\", Go back to the previous channel.\n* \"#6495ED ToCh#\", Transfer to the channel you just saved.\n* \"#6495ED OK#\" or \"#6495ED Back#\", Go to the channel list."},
	{"该频道已经被保存，请选择以下操作：\n* \"#6495ED 返回频道#\"：回到之前的频道\n* \"#6495ED 调至频道#\"：将刚刚保存好的频道调至频道中\n* \"#6495ED 确定#\"或\"#6495ED 退出#\"：继续浏览列表"},
	{""},
};
    char *cp_recv_msgBackCH[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"BackCh"},
	{"返回频道"},
	{""},
};
    char *cp_recv_msgToCH[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"ToCh"},
	{"调至频道"},
	{""},
};
    char *cp_recv_save_msg[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"This channel already exists. \nAre you sure overwrite this channel?"},
	{"这个频道已经存在,你确定要覆盖该频道吗?"},
	{""},
};
    char *cp_recv_del_msg[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Are you sure to delete this channel?"},
	{"你确定要删除该频道吗?"},
	{""},
};
    char* cp_recv_ON[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  		/// English
  		{"ON"},
  		/// Chinese simplified
  		{"开"},
  		/// Chinese traditional
  		{""},
  };
    char* cp_recv_OFF[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  		/// English
  		{"OFF"},
  		/// Chinese simplified
  		{"关"},
  		/// Chinese traditional
  		{""},
  };
    char* cp_recv_ctdtOFF[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  		/// English
  		{"OFF"},
  		/// Chinese simplified
  		{"关闭亚音"},
  		/// Chinese traditional
  		{""},
  };

    char* cp_recv_rename[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  		/// English
  		{"Rename"},
  		/// Chinese simplified
  		{"重命名"},
  		/// Chinese traditional
  		{""},
  };
    /********* Memory 下按键 ***************/

        char *cp_recv_MRTOVFOA[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
    {
    	{"ToVFOA"},
    	{"调至VFOA"},
    	{"调至VFOA"},
    };

        char *cp_recv_MRTOVFOB[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
    {
    	{"ToVFOB"},
    	{"调至VFOB"},
    	{"调至VFOB"},
    };
        char *cp_recv_MRTOCH[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
    {
    	{"Apply"},
    	{"调至频道"},
    	{"调至频道"},
    };
        char *cp_recv_MRTOPeakList[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
    {
    	{"Apply"},
    	{"调出"},
    	{""},
    };
        char *cp_recv_PeakListLoad[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
    {
    	{"Load"},
    	{"载入"},
    	{""},
    };

        /********* Memory 下按键 ***************/
            char *cp_recv_CHTOVFOA[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
        {
        	{"ToVFOA"},
        	{"调至VFOA"},
        	{"调至VFOA"},
        };

            char *cp_recv_CHTOVFOB[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
        {
        	{"ToVFOB"},
        	{"调至VFOB"},
        	{"调至VFOB"},
        };

            char* cp_recv_AF[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
        {
        	{"AF"},
        	{"音频"},
        	{"音频"},
        };
            /******** AF 下按键 ***********/
		char* cp_recv_VOL[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
		{
			{"Volume"},
			{"音量"},
			{"音量"},
		};

    		char* cp_recv_VOL1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
    	{
    		{"Volume"},
    		{"音量"},
    		{"音量"},
    	};
			char* cp_recv_AFBW[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
		{
			{"LPF"},
			{"低通滤波"},
			{""},
		};
    	    char* cp_recv_AFBW1[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
    	{
			{"LPF"},
			{"低通滤波"},
    		{""},
    	};


    	    char *cp_recv_chart_lineType[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
    	{
    		{"Line Type"},
    		{"曲线类型"},
    		{""},
    	};
    	    char *cp_recv_cp_len[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
    	{
    		{"CP LEN"},
    		{"重叠帧"},
    		{""},
    	};
    	    char *cp_recv_trace_mode[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
    	{
    		{"Trace Type"},
    		{"曲线类型"},
    		{""},
    	};
//    	    char *cp_recv_encode_volume[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
//    	{
//    		{"Volume"},
//    		{"音量"},
//    		{""},
//    	};
//    	    char *cp_recv_encode_volume[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
//    	{
//    		{"Volume"},
//    		{"音量"},
//    		{""},
//    	};


    	    char* cp_recv_chan_demodPar[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
    	  {
    	  		/// English
    	  		{"Demod Param"},
    	  		/// Chinese simplified
    	  		{"解调参数"},
    	  		/// Chinese traditional
    	  		{""},
    	  };

    	    char* cp_recv_chan_demodFreq[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
    	  {
    	  		/// English
    	  		{"Freq"},
    	  		/// Chinese simplified
    	  		{"解调频率"},
    	  		/// Chinese traditional
    	  		{""},
    	  };
    	    char* cp_recv_chan_demodDepth[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
		  {
				/// English
				{"Mod Depth"},
				/// Chinese simplified
				{"调制深度"},
				/// Chinese traditional
				{""},
		  };

    	    char* cp_recv_IQrecording[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
			  {
					/// English
					{"IQ Recording..."},
					/// Chinese simplified
					{"IQ正在录制..."},
					/// Chinese traditional
					{""},
			  };

    	    char* cp_recv_IQrecording_len_limite[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
			  {
					/// English
					{"Short-term recording"},
					/// Chinese simplified
					{"短期录制"},
					/// Chinese traditional
					{""},
			  };

    	    char* cp_recv_AFrecording[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
			  {
					/// English
					{"AF Recording..."},
					/// Chinese simplified
					{"AF正在录制..."},
					/// Chinese traditional
					{""},
			  };
    	    char* cp_recv_recordingSave[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
			  {
					/// English
					{"Saving..."},
					/// Chinese simplified
					{"正在保存..."},
					/// Chinese traditional
					{""},
			  };
    	    char* cp_recv_recordfinish[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
		  {
				/// English
				{"Record Succeed"},
				/// Chinese simplified
				{"录制已完成"},
				/// Chinese traditional
				{""},
		  };

    	    char* cp_recv_recordSDFull[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
		  {
				/// English
				{"SD card is full"},
				/// Chinese simplified
				{"内存卡已写满"},
				/// Chinese traditional
				{""},
		  };
    	    char* cp_recv_recordfailed[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
		  {
				/// English
				{"Record Failed"},
				/// Chinese simplified
				{"录制失败"},
				/// Chinese traditional
				{""},
		  };
    	    char* cp_recv_recordfailednoDemod[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
		  {
				/// English
				{"Demodulator is off"},
				/// Chinese simplified
				{"解调器已关闭"},
				/// Chinese traditional
				{""},
		  };
	char* cp_recv_centerChanged[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
		/// English
		{"freq changed"},
		/// Chinese simplified
		{"频率被改变"},
		/// Chinese traditional
		{""},
  };

    char *cp_recv_ALC_follow[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"ALC"},
	{"跟随信号"},
	{""},
};

    char *cp_recv_ALC_hysteresis[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Hysteresis"},
	{"滞回区间"},
	{""},
};

    char *cp_recv_ALC_MaxAmp[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Maximum AMP"},
	{"最大增益"},
	{""},
};

    char *cp_recv_ALC_MinATT[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Minimum ATT"},
	{"最小衰减"},
	{""},
};


    char *cp_recv_REF_follow[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"By REF"},
	{"跟随参考"},
	{""},
};

    char *cp_recv_REF_Limit[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Limit"},
	{"增益限制"},
	{""},
};


    char *cp_recv_IFGain[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"IFGain"},
	{"中频增益"},
	{""},
};
    char *cp_recv_IFGain_auto[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Auto IFGain"},
	{"自动中放"},
	{""},
};
    char *cp_recv_IFGain_manual[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Man IFGain"},
	{"手动中放"},
	{""},
};


    char *cp_recv_GainMode[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Gain Mode"},
	{"增益模式"},
	{""},
};

    char *cp_recv_GainLimitAtt[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Set the minimum value of RF attenuation"},
	{"设置射频衰减的最小值"},
	{""},
};

    char *cp_recv_GainLimitAmp[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Set the maximum value of RF gain"},
	{"设置射频增益的最大值"},
	{""},
};

    char *cp_recv_GainLimitIFGain[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Set the maximum value of IF gain"},
	{"设置中频增益的最大值"},
	{""},
};

/********* Read peakList ***************/
	char *cp_recv_ReadPeakList[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Read List"},
	{"读取列表"},
	{""},
};

//	char* cp_recv_[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
//  {
//		/// English
//		{"freq changed"},
//		/// Chinese simplified
//		{"频率被改变"},
//		/// Chinese traditional
//		{""},
//  };
/****************/
  char* cp_recv_chan_nowA[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
		/// English
		{"Channel#F7FA39 A#B"},
		/// Chinese simplified
		{"通道#F7FA39 A#B"},
		/// Chinese traditional
		{""},
};
  char* cp_recv_chan_nowB[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
		/// English
		{"ChannelA#F7FA39 B#"},
		/// Chinese simplified
		{"通道A#F7FA39 B#"},
		/// Chinese traditional
		{""},
};
  char *cp_recv_failed_to_open_the_file[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Failed to open the file!"},
  	{"打开文件失败!"},
  	{"打开文件失败!"},
  };

  char *cp_recv_not_support_it[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Not supported!"},
  	{"不支持该设置!"},
  	{""},
  };

  /*
   * marker step
   *
   */
  char *cp_recv_mrk_step_mode[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Mode"},
  	{"步进模式"},
  	{""},
  };

  char *cp_recv_mrk_step_freq[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Step Freq"},
  	{"步进频率"},
  	{""},
  };

  char *cp_recv_mrk_step_pixel[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Pixel"},
  	{"像素"},
  	{""},
  };

  char *cp_recv_mrk_step_byNormal[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Normal"},
  	{"标准"},
  	{""},
  };

  char *cp_recv_mrk_step_real[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Real"},
  	{"实际"},
  	{""},
  };

  char *cp_recv_mrk_step[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"MrkStep"},
  	{"标记步进"},
  	{""},
  };

  char *cp_recv_mrk_demod_freqRound[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"FreqRound"},
  	{"频率取整"},
  	{""},
  };

  char *cp_recv_mrk_demod_startFreq[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"StartFreq"},
  	{"开始频率"},
  	{""},
  };

  char *cp_recv_mrk_demod_roundSpace[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"RoundSpace"},
  	{"取整间隔"},
  	{""},
  };

  char *cp_recv_mrk_demod_onoff[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"RoundOnOff"},
  	{"取整开/关"},
  	{""},
  };
  char *cp_recv_advanced[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Advanced"},
  	{"高级"},
  	{""},
  };

  char *cp_recv_autoSet[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"AutoSet"},
  	{"自动设置"},
  	{""},
  };

  char *cp_recv_demodSwitchNotOpen[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
  {
  	{"Demod is OFF"},
  	{"解调开关未打开"},
  	{""},
  };
