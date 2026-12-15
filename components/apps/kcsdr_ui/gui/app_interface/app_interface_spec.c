#include "../app_spec/spec_display.h"
#include "app_interface_spec.h"
#include "app_interface_receiver.h"
#include "math.h"


#define MAXIMUM_SPAN	(15000000UL)

#define KHZ     (1000ULL)
#define MHZ     (KHZ * 1000UL)
#define GHZ     (MHZ * 1000UL)

#define P1_CHANNEL1_FREQ        (30UL * MHZ)
#define P1_CHANNEL2_FREQ        (130UL * MHZ)
#define P1_CHANNEL3_FREQ        (310UL * MHZ)
#define P1_CHANNEL4_FREQ        (500UL * MHZ)
#define P1_CHANNEL4_FREQ_1      (750UL * MHZ)
#define P1_CHANNEL4_FREQ_3      (1000UL * MHZ)
#define P1_CHANNEL5_FREQ        (2000UL * MHZ)
#define P1_CHANNEL6_FREQ        (6UL * GHZ)

#define P1_MIX_DIV_FREQ1        (10800UL * MHZ)
#define P1_MIX_DIV_FREQ2        (12400UL * MHZ)

#define P2_CHANNEL1_FREQ        (500UL * MHZ)

#define DATA_DEBUG	(0)

#define RB_VER_BATE1    0
#define RB_VER_BATE2    1    
#define RB_VER_10P8G    2
#define RB_VER_18P6G1   3
#define RB_VER_18P6G2   4
#define RB_VER_4G       5

#if DATA_DEBUG
#include <stdio.h>
static int8_t data_cnt = 0;
#define FFT_FILE            "/home/root/fft_data"
static FILE                 *fp_fft;
#endif

#if __SIZEOF_POINTER__ == 8
#include "../app_spec/spec_stitch.h"
int64_t curseg_f = 955000000;
extern float * selftest();
extern uint16_t end_seg_dot;
bool disbuff_onoff;
#else
static fe_sweep_user_t rx_sweep =
{
    .bw = 10000000,
};
#endif
static current_gain_t  gain;
gain_tb_t tb_port1[GAIN_TAB_SIZE] =
{
	//ref  att   preamp  if_gain
	{ 20,   30   ,  0,   0},    //-30
	{ 10,   30   ,  0,   0},    //-20
	{  0,   20   ,  0,   0},    //-10
	{-10,   10   ,  0,   0},   //0
	{-20,    0   ,  0,   10},   //10
	{-30,    0   ,  0,   20},   //20
	{-40,    0   ,  1,   30},   //30
	{-50,    0   ,  1,   40},   //40
	{-60,    0   ,  1,   50},   //50
    {-70,    0   ,  1,   50},   //60
    {-80,    0   ,  1,   50},   //70
};
gain_tb_t tb_port2[GAIN_TAB_SIZE] =
{
	//ref  att    preamp   if_gain
	{ 20,   20   ,  0,   0},    //-20
	{ 10,   20   ,  0,   0},   //-10
	{  0,    0   ,  0,   0},    //0
	{-10,    0   ,  0,   10},   //10
	{-20,    0   ,  1,   20},    //20
	{-30,    0   ,  1,   30},   //30
	{-40,    0   ,  1,   40},   //40
	{-50,    0   ,  1,   50},   //50
	{-60,    0   ,  1,   50},   //60
    {-70,    0   ,  1,   50},   //70
    {-80,    0   ,  1,   50},   //70
};

#define G_TB_SIZE (11)
const real_gain_tb l500m_tb[G_TB_SIZE] = 
{
    {20,  -1,  0},//+20
    {20,  -1,  10},//+10
    {10,  -1,  10},//0
    {0,  -1,  10},//-10
    {10,  0,  10},//-20
    { 0,  0,  10},//-30
    { 0,  0,  20},//-40
    { 0,  0,  30},//-50
    { 0,  1,  20},//-60
    { 0,  1,  30},//-70
    { 0,  1,  30},//-80
};
const real_gain_tb mix4g_tb[G_TB_SIZE] = 
{
    {30,  -1,  0},//+20
    {20,  -1,  0},//+10
    {10,  -1,  0},//0
    {10,  -1,  10},//-10
    {10,  -1,  20},//-20
    { 0,  -1,  20},//-30
    { 0,  0,  10},//-40
    { 0,  0,  20},//-50
    { 0,  0,  30},//-60
    { 0,  1,  20},//-70
    { 0,  1,  30},//-80
};
const real_gain_tb th4g_tb[G_TB_SIZE] = 
{
    {30,  -1,  0},//+20
    {20,  -1,  0},//+10
    {10,  -1,  0},//0
    {10,  -1,  10},//-10
    {10,  -1,  20},//-20
    { 0,  -1,  20},//-30
    { 0,  0,  10},//-40
    { 0,  0,  20},//-50
    { 0,  0,  30},//-60
    { 0,  1,  20},//-70
    { 0,  1,  30},//-80
};
const real_gain_tb l6g_tb[G_TB_SIZE] = 
{
    {30,  -1,  0},//+20
    {20,  -1,  0},//+10
    {10,  -1,  0},//0
    {0,  -1,  0},//-10
    {10,  0,  0},//-20
    { 0,  0,  0},//-30
    { 0,  0,  10},//-40
    { 0,  0,  20},//-50
    { 0,  1,  10},//-60
    { 0,  1,  20},//-70
    { 0,  1,  30},//-80
};
const real_gain_tb g6g_tb[G_TB_SIZE] = 
{
    {30,  0,  0},//+20
    {20,  0,  0},//+10
    {10,  0,  0},//0
    { 0,  0,  0},//-10
    { 0,  0,  10},//-20
    { 0,  0,  20},//-30
    { 0,  0,  30},//-40
    { 0,  1,  20},//-50
    { 0,  1,  30},//-60
    { 0,  1,  30},//-70
    { 0,  1,  30},//-80
};

extern uint8_t rb_ver(void);
#define GAIN_TB_SIZE 	(sizeof(tb_port1) / sizeof(gain_tb_t))

static uint64_t mix_freq(void)
{
	uint64_t mix = P1_CHANNEL4_FREQ;

	if(rb_ver() == RB_VER_10P8G){
		mix = P1_CHANNEL4_FREQ_1;
	}else if(rb_ver() >= RB_VER_4G){
		mix = P1_CHANNEL4_FREQ_3;
	}

	return mix;
}
#if __SIZEOF_POINTER__ == 4
fft_buf_t gain_control(current_gain_t *val, fe_sweep_user_t *sweep)
#else
void gain_control(current_gain_t *val, uint8_t port)
#endif
{
#if 0
#if __SIZEOF_POINTER__ == 4
	gain_tb_t *table = sweep->mode == P1_ONLY ? tb_port1 : tb_port2;
#else
	gain_tb_t *table = port == 1 ? tb_port1 : tb_port2;
#endif
	int8_t index = (table[0].ref - val->ref) / 10;
	if(index < 0)
	{
		index = 0;
	}
	else if(index >= GAIN_TB_SIZE)
	{
		index = GAIN_TB_SIZE - 1;
	}
	gain_tb_t set = table[index];

	if(val->is_att_manual == true)
	{
		set.att = val->att;

        for(int i = 0; i < GAIN_TB_SIZE; i++)
        {
            if(table[i].att == set.att)
            {
                index = i;
                break;
            }
        }
		if(index < 0)
		{
			index = 0;
		}
		else if(index >= GAIN_TB_SIZE)
		{
			index = GAIN_TB_SIZE - 1;
		}

		if(val->ref > table[index].ref)
		{
			val->ref = table[index].ref;
		}
	}
    if(val->is_preamp_manual == true)
    {
        set.preamp = val->preamp;
		if((val->ref > 0) && (val->preamp == true))
		{
			val->ref = 0;
		}
    }
	val->att = set.att;
	val->if_gain = set.if_gain;
    val->preamp = set.preamp;

	printf_str("gain control ref = %d, att = %d, if gain = %d, preamp = %d\n",
		val->ref, val->att, val->if_gain, val->preamp);
#if __SIZEOF_POINTER__ == 4
	sweep->p1.is_auto_gain = false;
	sweep->p1.gain_in = val->if_gain;
	sweep->p1.att_ext = val->att;
	sweep->p1.gain_ext = val->preamp;

	sweep->p2 = sweep->p1;

	fft_buf_t buf_set = engine_lib.rx_sweep_ctl(sweep);

	return buf_set;
#endif
#else
#if __SIZEOF_POINTER__ == 4
	int8_t index = (20 - val->ref) / 10;
	if(index < 0)
	{
		index = 0;
	}
	if(!sweep->p1.is_auto_gain)
	{
		sweep->p1.gain = index;

		if(sweep->p1.gain > (G_TB_SIZE - 1))
		{
			sweep->p1.gain = (G_TB_SIZE - 1);
		}
		else if(sweep->p1.gain < 0)
		{
			sweep->p1.gain = 0;
		}

		const real_gain_tb * tb = g6g_tb;
		if(sweep->range.start <= P1_CHANNEL6_FREQ)
		{
			if(sweep->range.start <= mix_freq())
			{
				tb = (rb_ver() >= RB_VER_4G) ? mix4g_tb : l500m_tb;
			}
			else
			{
				tb = (rb_ver() >= RB_VER_4G) ? th4g_tb : l6g_tb;
			}
		}

		real_gain_tb cur_tb = tb[(int)sweep->p1.gain];

		if(!val->is_att_manual)
		{
			val->att = cur_tb.att;
		}

		if(!val->is_preamp_manual)
		{
			val->preamp = cur_tb.lna;
		}

		if(!val->is_ifgain_manual)
		{
			val->if_gain = cur_tb.adc_gain;
		}
	}

	sweep->p1.is_att_ext_manual = val->is_att_manual;
	sweep->p1.att_ext = val->att;

	sweep->p1.is_gain_ext_manual = val->is_preamp_manual;
	sweep->p1.gain_ext = val->preamp;

	sweep->p1.is_gain_in_manual = val->is_ifgain_manual;
	sweep->p1.gain_in = val->if_gain;

	sweep->p1.is_limit = val->is_limit;
	sweep->p1.att_limit = val->att_limit;
	sweep->p1.gain_ext_limit = val->gain_ext_limit;
	sweep->p1.gain_in_limit = val->gain_in_limit;

	sweep->p2 = sweep->p1;

	fft_buf_t buf_set = engine_lib.rx_sweep_ctl(sweep);

	return buf_set;
#endif
#endif


}
#if __SIZEOF_POINTER__ == 4
void gain_ctl_ref2att_dp(int16_t p1ref, int16_t p2ref, fe_sweep_user_t *sweep)
#else
void gain_ctl_ref2att_dp(int16_t p1ref, int16_t p2ref)
#endif
{
	real_gain_tb ctl1, ctl2;
#if __SIZEOF_POINTER__ == 4
	int8_t index1 = (20 - p1ref) / 10;
	int8_t index2 = (20 - p2ref) / 10;
	if(index1 < 0)
	{
		index1 = 0;
	}
	if(index2 < 0)
	{
		index2 = 0;
	}	


	sweep->p1.gain = index1;
	sweep->p2.gain = index2;

	if(sweep->p1.gain > (G_TB_SIZE - 1))
	{
		sweep->p1.gain = (G_TB_SIZE - 1);
	}
	if(sweep->p2.gain > (G_TB_SIZE - 1))
	{
		sweep->p2.gain = (G_TB_SIZE - 1);
	}		


	const real_gain_tb * tb = g6g_tb;
	if(sweep->range.start <= P1_CHANNEL6_FREQ)
	{
		if(sweep->range.start <= (rb_ver() == 2 ? P1_CHANNEL4_FREQ_1 : P1_CHANNEL4_FREQ))
		{
			tb = l500m_tb;
		}
		else
		{
			tb = l6g_tb;
		}
	}

	ctl1 = tb[(int)sweep->p1.gain];
	ctl2 = tb[(int)sweep->p2.gain];

	sweep->p1.is_att_ext_manual = true;
	sweep->p1.att_ext = ctl1.att;

	sweep->p1.is_gain_ext_manual = true;
	sweep->p1.gain_ext = ctl1.lna;

	sweep->p1.is_gain_in_manual = true;
	sweep->p1.gain_in = ctl1.adc_gain;

	sweep->p1.is_limit = false;
	sweep->p1.att_limit = false;
	sweep->p1.gain_ext_limit = false;
	sweep->p1.gain_in_limit = false;

	sweep->p2 = sweep->p1;
	sweep->p2.att_ext = ctl2.att;
	sweep->p2.gain_ext = ctl2.lna;
	sweep->p2.gain_in = ctl2.adc_gain;

	fft_buf_t buf_set = engine_lib.rx_sweep_ctl(sweep);

#endif
}
_get_real_spec_span * get_real_spec_span = NULL;

/**
  *	@brief	function: get stitching fft data
  *	@param	*fft_data:start address of the one frame;unit: linear power(mW:the detect method is average or rms) or logarithm(dBm:default,apeak,peak,npeak)
  *	@param	data_len:per stitch segment's length;
  *	@param	seg_w_pos:current writing segment's position
  */
bool itf_spec_get_fft_data(float * fft_data, uint16_t data_len)
{
#if __SIZEOF_POINTER__ == 8

	float * ptr = selftest();
//	sim_create_sinwave(10,data_len-2);
	uint16_t i;
	if(disbuff_onoff == true)
	{
		for(i=0; i<data_len-8; i++)
		{
			fft_data[i] = ptr[i] - 50;
//			fft_data[i] = sim_sin[i];
		}

		tx_sweep_str = (sweep_str *)(&fft_data[data_len-8]);
		tx_sweep_str->start = spec_start;
		tx_sweep_str->stop = spec_stop;
		tx_sweep_str->is_overload = false;
		tx_sweep_str->current = tx_sweep_str->current + spec_bw;

		if(end_seg_dot > 0)
		{
			if(tx_sweep_str->current > spec_stop + (spec_bw>>1))
				tx_sweep_str->current = spec_start + (spec_bw>>1);
		}
		else
		{
			if(tx_sweep_str->current > spec_stop)
				tx_sweep_str->current = spec_start + (spec_bw>>1);
		}
		if(tx_sweep_str->current < spec_start || tx_sweep_str->current > (spec_stop + spec_bw))
			tx_sweep_str->current = spec_start + (spec_bw>>1);
	}

#else
    bool ret = false;
    while(ret == false)
    {
        if(engine_lib.shm_get_fast((uint8_t *)fft_data , data_len * 4, true) != 0)
        {
            usleep(50000);
        }
        else
        {
            ret = true;
        }
    }
	#if DATA_DEBUG
	if((data_cnt != -1) && (++data_cnt < 20))
	{
		if(fp_fft)
		{
			fwrite(fft_data, 4, data_len - 6, fp_fft);
		}
	}
	else
	{
		data_cnt = -1;

	}
	#endif    
    return ret;
#endif
}

/*
 * function:get real span and segment data length
 * */
//_get_real_spec_span * itf_get_real_spec_param(int64_t  center, int64_t span)
//{
//
//
//
//}

/**
  *	@brief	function: set spec parameter
  *	@param	start: start of the frequency,
  *	@param	stop:stop of the frequency,
  *	@param	FFT_dot: fft data dots
  *	@param	seg_BW:the bandwidth of the stitch segment
  */
_get_real_spec_span *  itf_set_spec_param(int64_t start, int64_t stop, PORT portx, float reflev,float *ret_reflev)
{
	gain.ref = reflev;
	static _get_real_spec_span real_spec_span;


#if __SIZEOF_POINTER__ == 4

	int64_t span = stop - start;

	if(span > MAXIMUM_SPAN)
	{
		span = MAXIMUM_SPAN;
	}

	rx_sweep.mode = portx == PORT1 ? P2_ONLY : P1_ONLY;
	rx_sweep.bw = span;
	rx_sweep.range.start = start;
	rx_sweep.range.stop = stop;
	rx_sweep.range.delay = 0;

	fft_buf_t buf_set = gain_control(&gain, &rx_sweep);

	*ret_reflev = reflev;

	real_spec_span.seg_data_len =  buf_set.point;
	real_spec_span.real_seg_BW = buf_set.span;

	return &real_spec_span;
#else
	gain_control(&gain, 1);


	real_spec_span.seg_data_len = 1536;		//seg_data_len * (real_span/span) >= 800 points
	if(spec_span < SEG_MAX_BW)
	{
		real_spec_span.real_seg_BW = spec_span + 21;
		if(spec_detect == SPEC_APEAK)
			real_spec_span.seg_data_len = 2622;
		else
			real_spec_span.seg_data_len = 800;
	}
	else
	{
		real_spec_span.real_seg_BW = SEG_MAX_BW;
		real_spec_span.seg_data_len = 3076;
	}

	if(b_spec_att_auto == false)
	{
		if(spec_preatt == 20 && reflev > 10)
		{
			*ret_reflev = 10;
		}
		else if(spec_preatt == 10 && reflev > 0)
		{
			*ret_reflev = 0;
		}
		else if(spec_preatt == 0 && reflev > -10)
		{
			*ret_reflev = -10;
		}
		else
		{
			*ret_reflev = reflev;
		}
	}
	else
	{
		*ret_reflev = reflev;
	}

	return &real_spec_span;

#endif
}

/**
  *	@brief	function: set spec detect method
  *	@param	dtc_mtd: SPEC_APEAK, SPEC_PEAK, SPEC_NPEAK, SPEC_AVERAGE, SPEC_RMS, SPEC_SAMPLE
  */
void itf_set_spec_detect_method(SPEC_DETECT dtc_mtd)
{
#if __SIZEOF_POINTER__ == 4
    engine_detector_type type = dtc_mtd;
    engine_lib.rx_ui_det_type(type);
#endif
}

bool itf_set_spec_displaybuffer_onoff(bool onoff)
{
#if __SIZEOF_POINTER__ == 4

	#if DATA_DEBUG
	if(onoff)
	{
		if(!fp_fft)
		{
			fp_fft = fopen(FFT_FILE, "w");
		}
	}
	else
	{
		data_cnt = 0;
		if(fp_fft)
		{
			fclose(fp_fft);
			fp_fft = NULL;
		}
	}
	#endif

	fft_trigger trigger =
	{
		.is_start = onoff,
		.is_double_chan = false,
	};
    engine_lib.rx_ui_fft_trigger(&trigger);
#endif
	return onoff;
}
/*
 * is_set:	true:set sweeptime;	false:return sweeptime
 * */
void ui_data_speed_set(bool is_set, float set_sweeptime, float *ret_sweeptime)
{
#if __SIZEOF_POINTER__ == 4
  if(is_set)
  {
      *ret_sweeptime = engine_lib.rx_ui_speed(set_sweeptime);
  }
  else
  {
      *ret_sweeptime = engine_lib.sweep_time();
  }

#endif
#ifdef	USE_SIMULATION_PARAM
	if(is_set == false)
	{
		*ret_sweeptime += 1;
		if(*ret_sweeptime > 9999 )
			*ret_sweeptime = 1;
	}
	else
	{
	}
#endif

}

void rbw_mode_set(bool is_manual)
{
#if __SIZEOF_POINTER__ == 4
	engine_lib.rx_rbw_manual(is_manual);
#endif
}
/*
 * is_set:true set rbw
 * *rbw:return actual valid rbw value or manual set rbw value
 * */
void rbw_value(int32_t *rbw, bool is_set)
{
#if __SIZEOF_POINTER__ == 4
    fft_rbw_t set =
    {
      .is_set = is_set,
      .val = *rbw,
    };
	engine_lib.rx_rbw_val(&set);

    *rbw = set.val;
#endif
}

/*
 * is_set:	true manual set preATT
 * *retatt:	manual set att value
 * *ret_reflev:	return reflev.
 * */
void read_or_set_preatt_value(int32_t *retatt, bool is_set,float *ret_reflev)
{
	gain.is_att_manual = is_set;

    gain.att = *retatt;

#if __SIZEOF_POINTER__ == 4
    gain_control(&gain, &rx_sweep);
#else
    gain_control(&gain, 1);
#endif
    *ret_reflev = gain.ref;
    // *retatt = gain.att;
}

/*
 * is_auto:true:amp auto,false:amp manual.
 * */
void set_preamp_auto_or_off(bool is_auto, uint8_t amp_gain)
{
#ifdef	USE_SIMULATION_PARAM
		if(is_auto)
		{
			debug("AMP auto\n");
		}
		else
		{
			if(amp_gain == 1)		//actual gain: -20dB
				debug("AMP gain 0dB\n");
			else if(amp_gain == 2)	//actual gain: 0dB
				debug("AMP gain 20dB\n");
			else					//actual gain: 20dB
				debug("AMP gain 40dB\n");
		}
#endif
	gain.is_preamp_manual = !is_auto;

	if(amp_gain == 1)
	{
		gain.preamp = -1;
	}
	else if(amp_gain == 2)
	{
		gain.preamp = 0;
	}
	else
	{
		gain.preamp = 1;
	}

#if __SIZEOF_POINTER__ == 4
		gain_control(&gain, &rx_sweep);
#else
		gain_control(&gain, 1);
#endif
}
uint8_t get_spec_preamp_xxdB(void)
{
#ifdef	USE_SIMULATION_PARAM
//	if(preamp == 40dB)
//		return 3;
//	else if(preamp == 20dB)
//		return 2;
//	else if(preamp == 0dB)
		return spec_preamp;
#endif
}

/*
 * is_auto:true:
is_auto:true
		debug("into zero span\n");
is_auto:false
		debug("exit zero span\n");
 * */
void into_or_exit_spec_zero_span(bool is_into)
{
#ifdef	USE_SIMULATION_PARAM
	if(is_into)
		debug("into zero span\n");
	else
		debug("exit zero span\n");
#endif
#if __SIZEOF_POINTER__ == 4
    engine_lib.spec_sweep_mode(is_into);
#endif
}

/**
  *	@brief	function: set spec trigger mode
  *	@param	mode: SPEC_FREERUN, SPEC_VIDEO, SPEC_IFPOWER
  */
void set_spec_trigger(SPEC_TRIG_MODE trigger_mode, float trigger_lev)
{
#if __SIZEOF_POINTER__ == 4
    trig_t trig;

    trig.is_trig = trigger_mode == SPEC_IFPOWER ? true : false;
    trig.lev = trigger_lev;
    engine_lib.spec_zero_trig(&trig);
#endif
}

/**
  *	@brief	function: single sweep action
  *	@param	mode: restart transfer data from the first frame
  */
void itf_spec_sweep_single_action(void)
{
#ifdef	USE_SIMULATION_PARAM
	if(tx_sweep_str != NULL)
		tx_sweep_str->current = spec_start + (spec_bw>>1);
#endif

#if __SIZEOF_POINTER__ == 4
    rx_sweep.range.delay = 1;
    gain_control(&gain, &rx_sweep);
#endif
}
