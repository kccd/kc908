
#include "app_tx_basic.h"
txSaveValue_str txSaveVal = {
	1,//uint8_t OutPort; //1 -> P1  2->P2
	//
	1e9,//double freq_value;//单位Hz
	1e6,//double freq_step;//单位Hz
	//
	0.0,//float amp_value;//单位dBm
	1.0,//float amp_step;//单位dB

	0,//uint8_t ampTrig_mode;//0->连续  1->PTT 2 ->KEY
	0,//uint8_t ampTrig_KeyMode;//0->手动  1->自动
	0,//uint8_t ampTrig_KeyAutoProgMode;//0->llrs  左边长音 右边短音 1->lsrl 左边短音，右边长音
	99,//uint8_t ampTrig_AutoWpm;//5-99
	1,//uint8_t ampTrig_AutoWpm_step;//1-99

	1,//uint8_t moduONOFF_value;//0->OFF  1->ON
	0,//uint8_t moduTrig_mode;//0->连续  1->PTT 2 ->KEY
	0,//uint8_t moduTrig_KeyMode;//0->手动  1->自动
	0,//uint8_t moduTrig_KeyAutoProgMode;//0->llrs  左边长音 右边短音 1->lsrl 左边短音，右边长音
	99,//uint8_t moduTrig_AutoWpm;//5-99
	1,//uint8_t moduTrig_AutoWpm_step;//1-99

	1,//uint8_t moduMode;//0->AM 1->FM 2->PM 3->DSB 4->USB 5->LSB 6->IQ
	0,//uint8_t moduSigSrcMode;//0->local 1->mic 2->存储文件
	0,//uint8_t moduSigSrcType;//0->本机Mic 1->手咪Mic  2->local_单音 3->local_方波 4->local_三角波
	//
	1e3,//int64_t AmFreq;//Hz
	50,//uint8_t AmDepth;//0-100
	50,//uint8_t AmDuty;//0-100

	1e3,//int64_t FmFreq;//Hz
	0,//int64_t FmDeviation;
	50,//uint8_t FmDuty;//0-100

	1e3,//int64_t PmFreq;//Hz
	0,//int16_t PmDeviation;
	50,//uint8_t PmDuty;//0-100

	1e3,//int64_t AmFreqStep;//Hz
	1,//uint8_t AmDepthStep;//0-100
	1,//uint8_t AmDutyStep;//0-100
	1e3,//int64_t FmFreqStep;//Hz
	1e3,//int64_t FmDeviationStep;//Hz
	1,//uint8_t FmDutyStep;//0-100
	1e3,//int64_t PmFreqStep;//Hz
	1,//int16_t PmDeviationStep;//0-36000
	1,//uint8_t PmDutyStep;//0-100
};



str_status_port tx_status_port1 ={
		{
			false,
			true
		},
		{
			false,
			false
		},
	};
void init_tx_port_status(void)
{
	if(txSaveVal.OutPort == PORT1)
	{
		tx_status_port1.P1.RX = false;
		tx_status_port1.P1.TX = true;
		tx_status_port1.P2.RX = false;
		tx_status_port1.P2.TX = false;
	}
	else
	{
		tx_status_port1.P1.RX = false;
		tx_status_port1.P1.TX = false;
		tx_status_port1.P2.RX = false;
		tx_status_port1.P2.TX = true;
	}
	status_port = &tx_status_port1;
	itf_tx_setPort(txSaveVal.OutPort);
}
