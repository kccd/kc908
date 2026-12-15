#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "../app_config/app_config.h"
#include "app_interface_spec.h"
extern int *fft_data;
bool itf_rec_get_fft_data(int *recv_fft_data,int recv_fft_data_len);
bool itf_rec_set_fft_point(int set_recv_oint);

bool itf_rec_set_port_freq(int set_recv_port,int set_recv_gain,
		long int set_recv_strFreq,long int set_recv_stopFreq,
		int set_recv_sweep_point, int set_recv_delay);





typedef enum
{
    WINDOW_RECTANGULAR,
    WINDOW_HAMMING,
    WINDOW_HANNING,
    WINDOW_BLACKMAN,
    WINDOW_TRIANGULAR,
    WINDOW_KAISER,
    WINDOW_FLATTOP,
}window_type;

typedef enum
{
	PEAK = 1,
    NPEAK,
    AVERAGE,
    RMS,
	THROUGH,
	APEAK,
	SAMPLE,
	NONE,
}detector_type;

typedef struct
{
	  uint16_t recvFFT_len;
	  double recvRealSpan;
}recvRealFFT_data;


extern bool itf_rec_detector_set(detector_type dete);

/**************************
 *
 *
 *
 *
 ******************************/
typedef struct
{
    bool is_manual_att;
    int16_t ref;
    uint8_t att;
    bool    preamp;
}gain_val_t;

#if __SIZEOF_POINTER__ == 4
#include "../../engineLib/engineLib.h"
#endif

extern bool itfGetRecvFFTdata(float * fft_data);
//extern void itfRecvSetAttRef(float * ref,float *att,bool att_manual,uint8_t *amp_gain,bool amp_manual,uint8_t changed);

extern void itfRecvSetFollow_REF_ALC(uint8_t sel);
extern void itfRecvSetGetRef(float *ref);
extern void itfRecvSetGetATT(float *ATT,bool ATT_Manual);
extern void itfRecvSetGetAMP(uint8_t *AMP,bool AMP_Manual);
extern void itfRecvSetGetIFGAIN(uint8_t *IFGain,bool IFGain_Manual);
extern void itfRecvSetGetGAINHyteresis(uint8_t *Hyteresis);
extern void itfRecvSetGetGAINLimitOnOff(uint8_t onoff);
extern void itfRecvSetGetGAINLimitAtt(uint8_t Att);
extern void itfRecvSetGetGAINLimitAmp(uint8_t Amp);
extern void itfRecvSetGetGAINLimitIFGain(uint8_t IFGain);

extern recvRealFFT_data* itf_recv_set_basicSpec(int64_t  centerFreq, int64_t SpanFreq);
extern uint64_t itf_recv_set_rbw(uint64_t rbw, bool is_manual);
extern float itf_recv_get_level(void);
extern bool itf_rec_det_set(detector_type dete);
extern bool itf_rec_levdet_set(detector_type dete);
extern void ift_recv_demod_mode(uint8_t type);
extern void itf_recv_demod_bw(int64_t bw);
extern void itf_recv_afLevSql(float lev,bool onoff);
extern void itf_recv_port(PORT menu);
extern void itf_recv_agc(uint8_t onoff_step);
extern void itf_recv_vad(bool onoff);
extern void itf_recv_AFHPF(bool onoff);
extern bool itfGetRecvFFTdata_wf(float * fft_data);
extern void itf_wf_speed_set(float speed);
extern void  itf_recv_runStop(int menu);
extern void itf_RecvAFvol_set(uint8_t vol);
extern void itf_rec_AFTone_set(float tone,bool OnOff);
extern void itf_rec_AFCWTone_set(uint16_t tone);
//extern void itf_rec_AFsoundSql_set(uint8_t menu);
void itf_recv_afSoundSql(uint8_t menu,bool onoff);
extern void itf_rec_AFCTDTSql_set(uint8_t ctdtsql_mode,float ctdtsql_ct,int16_t ctsql_phase,uint16_t ctdtsql_dt,uint8_t dtsqlinv_flag);
extern void itf_recv_AFCTCSS_analysis_onOff(uint8_t OnOff);
extern void itf_recv_AFCDCSS_analysis_onOff(uint8_t OnOff);
extern void itf_recv_AF_bw(int64_t bw);
extern void itf_recv_Mute(bool Mute_flag);
extern void itf_recv_Record_start(uint8_t mode,char * name);
extern int8_t itf_recvRecord_message(void);
extern void itf_recv_Record_end(uint8_t mode);
extern void itf_recv_DPX_ONOFF(uint8_t ONOFF);
extern void itf_recv_set_marker_demod_freq(int64_t freq,bool flag);
extern void itf_recv_get_ctcss_freq_list(float * freq);
extern void itf_recv_get_cdcss_freq_list(int16_t * DCS);
extern bool itf_recv_get_speaker_icon_display_flag(void);
