#include "app_recv_basic.h"
static uint8_t recvGetDemodBWMode(double demodBw)
{
	uint8_t mode = 16;
	uint64_t Unit_demodBw = (uint64_t)(demodBw * 1e3 + 0.5);
	switch(Unit_demodBw)
	{
		case 150: mode = 0;break;
		case 300: mode = 1;break;
		case 600: mode = 2;break;
		case 1500: mode = 3;break;
		case 2400: mode = 4;break;
		case 3000: mode = 5;break;
		case 6000: mode = 6;break;
		case 9000: mode = 7;break;
		case 12000: mode = 8;break;
		case 15000: mode = 9;break;
		case 30000: mode = 10;break;
		case 50000: mode = 11;break;
		case 120000: mode = 12;break;
		case 150000: mode = 13;break;
		case 200000: mode = 14;break;
		case 300000: mode = 15;break;
		default:mode = 16;break;
	}

	return mode;
}
static void recvABparaSetup(apprecvSaveValue_t *str,double center_step,double span,
		uint8_t demod_mode,double demodBw,
		double mrk_demod_round_start,
		double mrk_demod_round_space)
{
	str->center_step = center_step;
	str->center_custom = center_step;
	str->demod_mode = demod_mode;
	str->span = span;
	str->demodbw = demodBw;
	str->demodbw_custom = demodBw;
	str->demodbw_old = demodBw;
	str->demodbw_mode = recvGetDemodBWMode(demodBw);
	str->mrk_demod_round_start = mrk_demod_round_start; //MHz
	str->mrk_demod_round_space = mrk_demod_round_space; //MHz
//	printf_str("str->demodbw_mode = %d\n",str->demodbw_mode);
}//0->OFF 1->AM 2->FM 3->USB 4->LSB 5 ->CW 6->IQ
static void recvABparaSetupCommon(apprecvSaveValue_t *A,apprecvSaveValue_t *B,apprecvSaveValue_t *D,uint8_t i,
		double center_step,double span,
		uint8_t demod_mode,double demodBw,
		double mrk_demod_round_start,
		double mrk_demod_round_space)
{
//	printf_str("i = %d\n",i);
	recvABparaSetup(A+i,center_step,span,demod_mode,demodBw,mrk_demod_round_start,mrk_demod_round_space);
	recvABparaSetup(B+i,center_step,span,demod_mode,demodBw,mrk_demod_round_start,mrk_demod_round_space);
	recvABparaSetup(D+i,center_step,span,demod_mode,demodBw,mrk_demod_round_start,mrk_demod_round_space);i++;
//	printf_str("i = %d\n",i);
	recvABparaSetup(A+i,center_step,span,demod_mode,demodBw,mrk_demod_round_start,mrk_demod_round_space);
	recvABparaSetup(B+i,center_step,span,demod_mode,demodBw,mrk_demod_round_start,mrk_demod_round_space);
	recvABparaSetup(D+i,center_step,span,demod_mode,demodBw,mrk_demod_round_start,mrk_demod_round_space);
}
void recvInitABChanParam(apprecvSaveValue_t *A,apprecvSaveValue_t *B,apprecvSaveValue_t *D)
{
	uint8_t i = 1;
	//#define DEMOD_RANG1_MIN 0*1e6
	//#define DEMOD_RANG1_MAX 1.8*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.001,0.1,
			DEMOD_AM,6,
			0.513,0.009);
	i=i+2;
	//#define DEMOD_RANG2_MIN 1.8*1e6
	//#define DEMOD_RANG2_MAX 28*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.001,0.1,
			DEMOD_AM,3,
			1,0.001);
	i=i+2;
	//#define DEMOD_RANG3_MIN 28*1e6
	//#define DEMOD_RANG3_MAX 30*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.005,0.1,
			DEMOD_FM,10,
			1,0.001);
	i=i+2;
	//#define DEMOD_RANG4_MIN 30*1e6
	//#define DEMOD_RANG4_MAX 76*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.025,1,
			DEMOD_FM,15,
			1,0.025);
	i=i+2;
	//#define DEMOD_RANG5_MIN 76*1e6
	//#define DEMOD_RANG5_MAX 108*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.1,10,
			DEMOD_FM,200,
			1,0.1);
	i=i+2;
	//#define DEMOD_RANG6_MIN 108*1e6
	//#define DEMOD_RANG6_MAX 136*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.025,1,
			DEMOD_AM,9,
			1,0.025);
	i=i+2;
	//#define DEMOD_RANG7_MIN 136*1e6
	//#define DEMOD_RANG7_MAX 174*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.025,1,
			DEMOD_FM,16,
			1,0.0125);
	i=i+4;

	//#define DEMOD_RANG9_MIN 320*1e6
	//#define DEMOD_RANG9_MAX 470*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.0125,1,
			DEMOD_FM,16,
			1,0.0125);
	i=i+2;
	//#define DEMOD_RANG10_MIN 470*1e6
	//#define DEMOD_RANG10_MAX 520*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.025,1,
			DEMOD_FM,100,
			1,0.05);
	i=i+4;
	//#define DEMOD_RANG12_MIN 840*1e6
	//#define DEMOD_RANG12_MAX 860*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.025,1,
			DEMOD_FM,16,
			1,0.0125);
	i=i+2;

	//#define DEMOD_RANG13_MIN 860*1e6
	//#define DEMOD_RANG13_MAX 868*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.025,1,
			DEMOD_FM,25,
			1,0.0125);
	i=i+2;

	//#define DEMOD_RANG14_MIN 868*1e6
	//#define DEMOD_RANG14_MAX 1200*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.025,15,
			DEMOD_AM,120,
			1,0.0125);
	i=i+2;
	//#define DEMOD_RANG15_MIN 1200*1e6
	//#define DEMOD_RANG15_MAX 1300*1e6
	recvABparaSetupCommon(A,B,D,i,
			0.025,1,
			DEMOD_FM,16,
			1,0.025);
	i=i+4;


	//#define DEMOD_RANG17_MIN 1427*1e6
	//#define DEMOD_RANG17_MAX 1500*1e6

	recvABparaSetupCommon(A,B,D,i,
			0.025,1,
			DEMOD_FM,16,
			1,0.025);
	i=i+4;
	//#define DEMOD_RANG19_MIN 2400*1e6
	//#define DEMOD_RANG19_MAX 2500*1e6
	recvABparaSetupCommon(A,B,D,i,
		1,15,
		DEMOD_OFF,100,
		1,0.1);
}
