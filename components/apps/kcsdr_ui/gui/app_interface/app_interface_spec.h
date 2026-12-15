

#ifndef	APP_INTERFACE_SPEC_H
#define APP_INTERFACE_SPEC_H
#if __SIZEOF_POINTER__ == 4
#include "../../engineLib/engineLib.h"
#endif
#include "../app_spec/spec_display.h"
#include <stdint.h>

typedef struct
{
	int16_t ref;
	uint8_t att;
    bool    is_att_manual;
	int8_t	preamp;
    bool    is_preamp_manual;
	uint8_t if_gain;
	bool    is_ifgain_manual;
	bool 		is_limit;
	int8_t      att_limit;
	int8_t      gain_ext_limit;
	int8_t      gain_in_limit;
}current_gain_t;
typedef struct
{
	int16_t ref;
	uint8_t att;
    int8_t    preamp;
	uint8_t if_gain;
}gain_tb_t;

typedef struct
{
	  uint16_t seg_data_len;
	  int64_t real_seg_BW;
}_get_real_spec_span;

extern _get_real_spec_span *  get_real_spec_span;

#define GAIN_TAB_SIZE   (11)

extern gain_tb_t tb_port1[GAIN_TAB_SIZE];
extern gain_tb_t tb_port2[GAIN_TAB_SIZE];

#if __SIZEOF_POINTER__ == 4
extern void gain_ctl_ref2att_dp(int16_t p1ref, int16_t p2ref, fe_sweep_user_t *sweep);
#else
extern void gain_ctl_ref2att_dp(int16_t p1ref, int16_t p2ref);
#endif

bool itf_spec_get_fft_data(float * fft_data, uint16_t data_len);
_get_real_spec_span *  itf_set_spec_param(int64_t start, int64_t stop, PORT portx, float reflev, float *ret_reflev);
bool itf_set_spec_displaybuffer_onoff(bool onoff);
void ui_data_speed_set(bool is_set, float set_sweeptime, float *ret_sweeptime);
void itf_set_spec_detect_method(SPEC_DETECT dtc_mtd);
void rbw_value(int32_t *rbw, bool is_set);
void rbw_mode_set(bool is_manual);
void read_or_set_preatt_value(int32_t *retatt, bool is_set,float *ret_reflev);
void set_preamp_auto_or_off(bool is_auto, uint8_t amp_gain);
void into_or_exit_spec_zero_span(bool is_into);
extern void set_spec_trigger(SPEC_TRIG_MODE trigger_mode,float trigger_lev);
_get_real_spec_span * itf_get_real_spec_param(int64_t  center, int64_t span);

#if __SIZEOF_POINTER__ == 4
extern fft_buf_t gain_control(current_gain_t *val, fe_sweep_user_t *sweep);
#else
extern void gain_control(current_gain_t *val, uint8_t port);
#endif
void itf_spec_sweep_single_action(void);
uint8_t get_spec_preamp_xxdB(void);




#endif
