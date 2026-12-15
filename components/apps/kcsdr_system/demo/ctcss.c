#include <stdio.h>
#include <stdlib.h>
#include <liquid/liquid.h>
#include <assert.h>
#include <math.h>
#include <pthread.h>
#include <string.h>

#include "ctcss.h"
#include "chirpz.h"
#include "../debug.h"


#define USE_CHIRPZ  (1)

#ifndef M_PI
#define M_PI    3.14159265f
#endif

#define DEC_1       (8)
#define DEC_2       (4)
#define FFT_LEN     (1024)
#define STR_FREQ    (40.0f)
#define STOP_FREQ   (300.0f)
#define BASIC_STEP  ((STOP_FREQ - STR_FREQ) / FFT_LEN)

struct signal
{
    int index;
    float lev;
};

struct signal_list
{
    struct signal container[FFT_LEN / 2];
    int     cnt;
};

static struct
{
    uint32_t            len;
    firdecim_crcf       decim_1;
    firdecim_crcf       decim_2;
    float  complex      *in;
    float  complex      *out;
    float               *result;
    fftplan             fftp;
    ctcss_list_t        result_list;
    struct signal_list  signal;
    pthread_mutex_t     ret_mtx;
#if USE_CHIRPZ
    float               start_freq;
#endif
}ctcss_val;

const float win_dec_1[] =
{
    -1.182849042292e-07,-1.183417620407e-06,-6.076264803956e-06,-1.754876706541e-05,
   -3.6124952702e-05,-5.694105638832e-05,-6.602402822269e-05,-3.820054935961e-05,
  6.037606531939e-05,0.0002624509723629,0.0005819341798621,0.0009908805908848,
   0.001397922105582, 0.001638221243739, 0.001485894613797,0.0006968591017063,
  -0.0009172555190386,-0.003394043123162,-0.006525180823354,-0.009790317967165,
   -0.01235027818822, -0.01312179627747, -0.01093885122632,-0.004782593853372,
   0.005961289290319,  0.02127519733979,  0.04037293016904,  0.06170163759574,
    0.08310284736994,   0.1021166591081,   0.1163770686632,   0.1240203658897,
     0.1240203658897,   0.1163770686632,   0.1021166591081,  0.08310284736994,
    0.06170163759574,  0.04037293016904,  0.02127519733979, 0.005961289290319,
  -0.004782593853372, -0.01093885122632, -0.01312179627747, -0.01235027818822,
  -0.009790317967165,-0.006525180823354,-0.003394043123162,-0.0009172555190386,
  0.0006968591017063, 0.001485894613797, 0.001638221243739, 0.001397922105582,
  0.0009908805908848,0.0005819341798621,0.0002624509723629,6.037606531939e-05,
  -3.820054935961e-05,-6.602402822269e-05,-5.694105638832e-05, -3.6124952702e-05,
  -1.754876706541e-05,-6.076264803956e-06,-1.183417620407e-06,-1.182849042292e-07
};
const float win_dec_2[] =
{
    0.0006544361481594,0.0002655448305509,-0.0002973506709241,-0.0009081019265957,
  -0.001344955949833,-0.001322630705603,-0.0006173092260242,0.0007537452460607,
   0.002399326008098, 0.003584282891818, 0.003480879148712, 0.001585115551647,
  -0.001877389976497,-0.005786242137452,-0.008374617871302,-0.007896446863077,
   -0.00350188014412, 0.004053806215598,  0.01226118138413,  0.01749295471909,
    0.01633924337863, 0.007217952043138, -0.00837685215196, -0.02559791171498,
   -0.03725370517308,  -0.0359442132829, -0.01668803287941,  0.02087619133485,
    0.07158163239433,   0.1255938102859,   0.1709068654309,   0.1967406736621,
     0.1967406736621,   0.1709068654309,   0.1255938102859,  0.07158163239433,
    0.02087619133485, -0.01668803287941,  -0.0359442132829, -0.03725370517308,
   -0.02559791171498, -0.00837685215196, 0.007217952043138,  0.01633924337863,
    0.01749295471909,  0.01226118138413, 0.004053806215598, -0.00350188014412,
  -0.007896446863077,-0.008374617871302,-0.005786242137452,-0.001877389976497,
   0.001585115551647, 0.003480879148712, 0.003584282891818, 0.002399326008098,
  0.0007537452460607,-0.0006173092260242,-0.001322630705603,-0.001344955949833,
  -0.0009081019265957,-0.0002973506709241,0.0002655448305509,0.0006544361481594
};

const static float fft_win[] = {0.000977,0.002930,0.004883,0.006836,0.008789,0.010742,0.012695,0.014648,0.016602,0.018555,0.020508,0.022461,0.024414,0.026367,0.028320,0.030273,0.032227,0.034180,0.036133,0.038086,0.040039,0.041992,0.043945,0.045898,0.047852,0.049805,0.051758,0.053711,0.055664,0.057617,0.059570,0.061523,0.063477,0.065430,0.067383,0.069336,0.071289,0.073242,0.075195,0.077148,0.079102,0.081055,0.083008,0.084961,0.086914,0.088867,0.090820,0.092773,0.094727,0.096680,0.098633,0.100586,0.102539,0.104492,0.106445,0.108398,0.110352,0.112305,0.114258,0.116211,0.118164,0.120117,0.122070,0.124023,0.125977,0.127930,0.129883,0.131836,0.133789,0.135742,0.137695,0.139648,0.141602,0.143555,0.145508,0.147461,0.149414,0.151367,0.153320,0.155273,0.157227,0.159180,0.161133,0.163086,0.165039,0.166992,0.168945,0.170898,0.172852,0.174805,0.176758,0.178711,0.180664,0.182617,0.184570,0.186523,0.188477,0.190430,0.192383,0.194336,0.196289,0.198242,0.200195,0.202148,0.204102,0.206055,0.208008,0.209961,0.211914,0.213867,0.215820,0.217773,0.219727,0.221680,0.223633,0.225586,0.227539,0.229492,0.231445,0.233398,0.235352,0.237305,0.239258,0.241211,0.243164,0.245117,0.247070,0.249023,0.250977,0.252930,0.254883,0.256836,0.258789,0.260742,0.262695,0.264648,0.266602,0.268555,0.270508,0.272461,0.274414,0.276367,0.278320,0.280273,0.282227,0.284180,0.286133,0.288086,0.290039,0.291992,0.293945,0.295898,0.297852,0.299805,0.301758,0.303711,0.305664,0.307617,0.309570,0.311523,0.313477,0.315430,0.317383,0.319336,0.321289,0.323242,0.325195,0.327148,0.329102,0.331055,0.333008,0.334961,0.336914,0.338867,0.340820,0.342773,0.344727,0.346680,0.348633,0.350586,0.352539,0.354492,0.356445,0.358398,0.360352,0.362305,0.364258,0.366211,0.368164,0.370117,0.372070,0.374023,0.375977,0.377930,0.379883,0.381836,0.383789,0.385742,0.387695,0.389648,0.391602,0.393555,0.395508,0.397461,0.399414,0.401367,0.403320,0.405273,0.407227,0.409180,0.411133,0.413086,0.415039,0.416992,0.418945,0.420898,0.422852,0.424805,0.426758,0.428711,0.430664,0.432617,0.434570,0.436523,0.438477,0.440430,0.442383,0.444336,0.446289,0.448242,0.450195,0.452148,0.454102,0.456055,0.458008,0.459961,0.461914,0.463867,0.465820,0.467773,0.469727,0.471680,0.473633,0.475586,0.477539,0.479492,0.481445,0.483398,0.485352,0.487305,0.489258,0.491211,0.493164,0.495117,0.497070,0.499023,0.500977,0.502930,0.504883,0.506836,0.508789,0.510742,0.512695,0.514648,0.516602,0.518555,0.520508,0.522461,0.524414,0.526367,0.528320,0.530273,0.532227,0.534180,0.536133,0.538086,0.540039,0.541992,0.543945,0.545898,0.547852,0.549805,0.551758,0.553711,0.555664,0.557617,0.559570,0.561523,0.563477,0.565430,0.567383,0.569336,0.571289,0.573242,0.575195,0.577148,0.579102,0.581055,0.583008,0.584961,0.586914,0.588867,0.590820,0.592773,0.594727,0.596680,0.598633,0.600586,0.602539,0.604492,0.606445,0.608398,0.610352,0.612305,0.614258,0.616211,0.618164,0.620117,0.622070,0.624023,0.625977,0.627930,0.629883,0.631836,0.633789,0.635742,0.637695,0.639648,0.641602,0.643555,0.645508,0.647461,0.649414,0.651367,0.653320,0.655273,0.657227,0.659180,0.661133,0.663086,0.665039,0.666992,0.668945,0.670898,0.672852,0.674805,0.676758,0.678711,0.680664,0.682617,0.684570,0.686523,0.688477,0.690430,0.692383,0.694336,0.696289,0.698242,0.700195,0.702148,0.704102,0.706055,0.708008,0.709961,0.711914,0.713867,0.715820,0.717773,0.719727,0.721680,0.723633,0.725586,0.727539,0.729492,0.731445,0.733398,0.735352,0.737305,0.739258,0.741211,0.743164,0.745117,0.747070,0.749023,0.750977,0.752930,0.754883,0.756836,0.758789,0.760742,0.762695,0.764648,0.766602,0.768555,0.770508,0.772461,0.774414,0.776367,0.778320,0.780273,0.782227,0.784180,0.786133,0.788086,0.790039,0.791992,0.793945,0.795898,0.797852,0.799805,0.801758,0.803711,0.805664,0.807617,0.809570,0.811523,0.813477,0.815430,0.817383,0.819336,0.821289,0.823242,0.825195,0.827148,0.829102,0.831055,0.833008,0.834961,0.836914,0.838867,0.840820,0.842773,0.844727,0.846680,0.848633,0.850586,0.852539,0.854492,0.856445,0.858398,0.860352,0.862305,0.864258,0.866211,0.868164,0.870117,0.872070,0.874023,0.875977,0.877930,0.879883,0.881836,0.883789,0.885742,0.887695,0.889648,0.891602,0.893555,0.895508,0.897461,0.899414,0.901367,0.903320,0.905273,0.907227,0.909180,0.911133,0.913086,0.915039,0.916992,0.918945,0.920898,0.922852,0.924805,0.926758,0.928711,0.930664,0.932617,0.934570,0.936523,0.938477,0.940430,0.942383,0.944336,0.946289,0.948242,0.950195,0.952148,0.954102,0.956055,0.958008,0.959961,0.961914,0.963867,0.965820,0.967773,0.969727,0.971680,0.973633,0.975586,0.977539,0.979492,0.981445,0.983398,0.985352,0.987305,0.989258,0.991211,0.993164,0.995117,0.997070,0.999023,0.999023,0.997070,0.995117,0.993164,0.991211,0.989258,0.987305,0.985352,0.983398,0.981445,0.979492,0.977539,0.975586,0.973633,0.971680,0.969727,0.967773,0.965820,0.963867,0.961914,0.959961,0.958008,0.956055,0.954102,0.952148,0.950195,0.948242,0.946289,0.944336,0.942383,0.940430,0.938477,0.936523,0.934570,0.932617,0.930664,0.928711,0.926758,0.924805,0.922852,0.920898,0.918945,0.916992,0.915039,0.913086,0.911133,0.909180,0.907227,0.905273,0.903320,0.901367,0.899414,0.897461,0.895508,0.893555,0.891602,0.889648,0.887695,0.885742,0.883789,0.881836,0.879883,0.877930,0.875977,0.874023,0.872070,0.870117,0.868164,0.866211,0.864258,0.862305,0.860352,0.858398,0.856445,0.854492,0.852539,0.850586,0.848633,0.846680,0.844727,0.842773,0.840820,0.838867,0.836914,0.834961,0.833008,0.831055,0.829102,0.827148,0.825195,0.823242,0.821289,0.819336,0.817383,0.815430,0.813477,0.811523,0.809570,0.807617,0.805664,0.803711,0.801758,0.799805,0.797852,0.795898,0.793945,0.791992,0.790039,0.788086,0.786133,0.784180,0.782227,0.780273,0.778320,0.776367,0.774414,0.772461,0.770508,0.768555,0.766602,0.764648,0.762695,0.760742,0.758789,0.756836,0.754883,0.752930,0.750977,0.749023,0.747070,0.745117,0.743164,0.741211,0.739258,0.737305,0.735352,0.733398,0.731445,0.729492,0.727539,0.725586,0.723633,0.721680,0.719727,0.717773,0.715820,0.713867,0.711914,0.709961,0.708008,0.706055,0.704102,0.702148,0.700195,0.698242,0.696289,0.694336,0.692383,0.690430,0.688477,0.686523,0.684570,0.682617,0.680664,0.678711,0.676758,0.674805,0.672852,0.670898,0.668945,0.666992,0.665039,0.663086,0.661133,0.659180,0.657227,0.655273,0.653320,0.651367,0.649414,0.647461,0.645508,0.643555,0.641602,0.639648,0.637695,0.635742,0.633789,0.631836,0.629883,0.627930,0.625977,0.624023,0.622070,0.620117,0.618164,0.616211,0.614258,0.612305,0.610352,0.608398,0.606445,0.604492,0.602539,0.600586,0.598633,0.596680,0.594727,0.592773,0.590820,0.588867,0.586914,0.584961,0.583008,0.581055,0.579102,0.577148,0.575195,0.573242,0.571289,0.569336,0.567383,0.565430,0.563477,0.561523,0.559570,0.557617,0.555664,0.553711,0.551758,0.549805,0.547852,0.545898,0.543945,0.541992,0.540039,0.538086,0.536133,0.534180,0.532227,0.530273,0.528320,0.526367,0.524414,0.522461,0.520508,0.518555,0.516602,0.514648,0.512695,0.510742,0.508789,0.506836,0.504883,0.502930,0.500977,0.499023,0.497070,0.495117,0.493164,0.491211,0.489258,0.487305,0.485352,0.483398,0.481445,0.479492,0.477539,0.475586,0.473633,0.471680,0.469727,0.467773,0.465820,0.463867,0.461914,0.459961,0.458008,0.456055,0.454102,0.452148,0.450195,0.448242,0.446289,0.444336,0.442383,0.440430,0.438477,0.436523,0.434570,0.432617,0.430664,0.428711,0.426758,0.424805,0.422852,0.420898,0.418945,0.416992,0.415039,0.413086,0.411133,0.409180,0.407227,0.405273,0.403320,0.401367,0.399414,0.397461,0.395508,0.393555,0.391602,0.389648,0.387695,0.385742,0.383789,0.381836,0.379883,0.377930,0.375977,0.374023,0.372070,0.370117,0.368164,0.366211,0.364258,0.362305,0.360352,0.358398,0.356445,0.354492,0.352539,0.350586,0.348633,0.346680,0.344727,0.342773,0.340820,0.338867,0.336914,0.334961,0.333008,0.331055,0.329102,0.327148,0.325195,0.323242,0.321289,0.319336,0.317383,0.315430,0.313477,0.311523,0.309570,0.307617,0.305664,0.303711,0.301758,0.299805,0.297852,0.295898,0.293945,0.291992,0.290039,0.288086,0.286133,0.284180,0.282227,0.280273,0.278320,0.276367,0.274414,0.272461,0.270508,0.268555,0.266602,0.264648,0.262695,0.260742,0.258789,0.256836,0.254883,0.252930,0.250977,0.249023,0.247070,0.245117,0.243164,0.241211,0.239258,0.237305,0.235352,0.233398,0.231445,0.229492,0.227539,0.225586,0.223633,0.221680,0.219727,0.217773,0.215820,0.213867,0.211914,0.209961,0.208008,0.206055,0.204102,0.202148,0.200195,0.198242,0.196289,0.194336,0.192383,0.190430,0.188477,0.186523,0.184570,0.182617,0.180664,0.178711,0.176758,0.174805,0.172852,0.170898,0.168945,0.166992,0.165039,0.163086,0.161133,0.159180,0.157227,0.155273,0.153320,0.151367,0.149414,0.147461,0.145508,0.143555,0.141602,0.139648,0.137695,0.135742,0.133789,0.131836,0.129883,0.127930,0.125977,0.124023,0.122070,0.120117,0.118164,0.116211,0.114258,0.112305,0.110352,0.108398,0.106445,0.104492,0.102539,0.100586,0.098633,0.096680,0.094727,0.092773,0.090820,0.088867,0.086914,0.084961,0.083008,0.081055,0.079102,0.077148,0.075195,0.073242,0.071289,0.069336,0.067383,0.065430,0.063477,0.061523,0.059570,0.057617,0.055664,0.053711,0.051758,0.049805,0.047852,0.045898,0.043945,0.041992,0.040039,0.038086,0.036133,0.034180,0.032227,0.030273,0.028320,0.026367,0.024414,0.022461,0.020508,0.018555,0.016602,0.014648,0.012695,0.010742,0.008789,0.006836,0.004883,0.002930,0.000977};

struct ctcss_api ctcss;

#define CTCSS_LIST_SIZE	(50)

typedef struct
{
	float d1;
    float d2;
    float wr;
    float wi;
    int len;
    int processed;
}goertzel_t;

static struct
{
    float freq;
    float level;
    int len;
    int rate;
    bool mute;
    float adj;
    uint8_t filter_cnt;

	goertzel_t goertzel_l;
	goertzel_t goertzel_c;
	goertzel_t goertzel_r;
}squelch_val;

static void goertzel_set_params(goertzel_t *obj, int rate, int len, float freq)
{
	obj->d1 = 0.0;
    obj->d2 = 0.0;

    float w = 2.0f * M_PI * freq / rate;
    obj->wr = 2.0f * cosf(w);
    obj->wi = sinf(w);
    obj->len = len;
    obj->processed = 0;
}
static void goertzel_input(goertzel_t *obj, float input)
{
    float y = input + obj->wr * obj->d1 - obj->d2;
    obj->d2 = obj->d1;
    obj->d1 = y;
    obj->processed++;
}
static float complex goertzel_output(goertzel_t *obj)
{
	float real = (0.5f * obj->wr * obj->d1 - obj->d2) / obj->len;
	float imag = (obj->wi * obj->d1) / obj->len;

	obj->d1 = 0.0;
    obj->d2 = 0.0;
    obj->processed = 0;

    float complex ret = real + imag * I;

    return ret;
}
static bool goertzel_ready(const goertzel_t *obj)
{
	return obj->processed == obj->len;
}

static float ctcss_tones[CTCSS_LIST_SIZE] =
{
	67.0,  69.3,  71.9,  74.4,  77.0,  79.7,  82.5,  85.4,  88.5,  91.5,
	94.8,  97.4, 100.0, 103.5, 107.2, 110.9, 114.8, 118.8, 123.0, 127.3,
   131.8, 136.5, 141.3, 146.2, 151.4, 156.7, 159.8, 162.2, 165.5, 167.9,
   171.3, 173.8, 177.3, 179.9, 183.5, 186.2, 189.9, 192.8, 196.6, 199.5,
   203.5, 206.5, 210.7, 218.1, 225.7, 229.1, 233.6, 241.8, 250.3, 254.1
};
static void ctcss_tone_init(void)
{
	squelch_val.freq = 225.7;
	squelch_val.level = 0.005f;
	squelch_val.len = 1024;
	squelch_val.rate = 32000;
    squelch_val.adj = 1;
    squelch_val.mute = true;
}
static int ctcss_find_tone(float freq)
{
	for(int i = 0; i < CTCSS_LIST_SIZE; i++)
	{
		if(fabs(ctcss_tones[i] - freq) < 0.001f)
		{
			return i;
		}
	}

	return -1;
}

static void ctcss_compute_freqs(float freq, float *f_l, float *f_r)
{
	int i = ctcss_find_tone(freq);

    // Non-standard tones or edge tones get 2% guard band, otherwise
    // guards are set at adjacent ctcss tone frequencies
    if (i == -1 || i <= 2)
    {
        if(i <= 2)
        {
            *f_l = freq * 0.97f;
            squelch_val.adj = 0.985f;
        }
        else
        {
            *f_l = freq * 0.98f;
            squelch_val.adj = 1;
        }
    }
    else
        *f_l = ctcss_tones[i - 1];

    if (i == -1 || i == (CTCSS_LIST_SIZE - 1) || (i <= 2))
    {
        if(i <= 2)
        {
            *f_r = freq * 1.03f;
            squelch_val.adj = 0.985f;
        }
        else
        {
            *f_r = freq * 1.02f;
            squelch_val.adj = 1;
        }
    }
    else
        *f_r = ctcss_tones[i + 1];
}
static void ctcss_update_fft_params(void)
{
	float f_l, f_r;
	ctcss_compute_freqs(squelch_val.freq, &f_l, &f_r);

	goertzel_set_params(&squelch_val.goertzel_l,
						squelch_val.rate,
						squelch_val.len,
						f_l);

	goertzel_set_params(&squelch_val.goertzel_c,
						squelch_val.rate,
						squelch_val.len,
						squelch_val.freq);

	goertzel_set_params(&squelch_val.goertzel_r,
						squelch_val.rate,
						squelch_val.len,
						f_r);
}

static bool ctcss_mute(float in)
{
	goertzel_input(&squelch_val.goertzel_l, in);
	goertzel_input(&squelch_val.goertzel_c, in);
	goertzel_input(&squelch_val.goertzel_r, in);

	float rounder = 100000;
    float d_out_l, d_out_c, d_out_r;
    if (goertzel_ready(&squelch_val.goertzel_c))
    {
        d_out_l = floorf(rounder * cabsf(goertzel_output(&squelch_val.goertzel_l))) / rounder;
        d_out_c = floorf(rounder * cabsf(goertzel_output(&squelch_val.goertzel_c))) / rounder;
        d_out_r = floorf(rounder * cabsf(goertzel_output(&squelch_val.goertzel_r))) / rounder;

        bool mute_ret = (d_out_c < squelch_val.level || d_out_c < d_out_l * squelch_val.adj || d_out_c < d_out_r * squelch_val.adj);
        if(mute_ret != squelch_val.mute)
        {
            if(++squelch_val.filter_cnt >= 5)
            {
                squelch_val.mute = mute_ret;
                squelch_val.filter_cnt = 0;
            }
        }
        else
        {
            squelch_val.filter_cnt = 0;
        }

        // printf("d_out_l=%f d_out_c=%f d_out_r=%f, mute = %d\n",
        // d_out_l, d_out_c, d_out_r,
        // squelch_val.mute);
    }

    return squelch_val.mute;
}
static void ctcss_set_freq(float freq)
{
	squelch_val.freq = freq;
    squelch_val.filter_cnt = 0;
	ctcss_update_fft_params();
}
static void ctcss_set_level(float lev)
{
	squelch_val.level = lev;
}
static void ctcss_set_len(int len)
{
	squelch_val.len = len;
    squelch_val.filter_cnt = 0;
	ctcss_update_fft_params();
}
static void ctcss_set_rate(int rate)
{
    static int rate_tmp = -1;

    if(rate_tmp != rate)
    {
        rate_tmp = rate;

        squelch_val.rate = rate;
        squelch_val.filter_cnt = 0;
        ctcss_update_fft_params();
    }
}

static void filter_init(void)
{
    ctcss_val.decim_1 = firdecim_crcf_create(DEC_1, win_dec_1, sizeof(win_dec_1) / sizeof(float));
    ctcss_val.decim_2 = firdecim_crcf_create(DEC_2, win_dec_2, sizeof(win_dec_2) / sizeof(float));

    ctcss_val.len = FFT_LEN * DEC_1 * DEC_2;
}
static void fft_init(void)
{
    ctcss_val.in = (float complex *)malloc(FFT_LEN * sizeof(float complex));
    assert(ctcss_val.in);
    ctcss_val.out = (float complex *)malloc(FFT_LEN * sizeof(float complex));
    assert(ctcss_val.out);
    ctcss_val.fftp = fft_create_plan(FFT_LEN, ctcss_val.in, ctcss_val.out, LIQUID_FFT_FORWARD, 0);
    ctcss_val.result = (float *)malloc(FFT_LEN * sizeof(float));
    assert(ctcss_val.result);
}
static void ctcss_init(void)
{
    filter_init();
    fft_init();
    ctcss_tone_init();
    pthread_mutexattr_t attr = mutex_robust();
    pthread_mutex_init(&ctcss_val.ret_mtx, &attr);

#if USE_CHIRPZ
    chirpz_str_init();

    chirpz_t val = {
        FFT_LEN,
        1000,
        STR_FREQ,
        STOP_FREQ,
    };

    chirpz.init(&val);
#endif
}
static void ctcss_filter(float complex *in)
{
    firdecim_crcf_execute_block(ctcss_val.decim_1, in, ctcss_val.len / DEC_1, in);
    firdecim_crcf_execute_block(ctcss_val.decim_2, in, ctcss_val.len / DEC_1 / DEC_2, in);
}
static uint32_t ctcss_request_cpl_len(void)
{
    return ctcss_val.len;
}
static float *ctcss_fft(float complex *in, uint32_t *fft_len)
{
    for(int i = 0; i < FFT_LEN; i++)
    {
        ctcss_val.in[i] = in[i] * fft_win[i];
    }
#if USE_CHIRPZ
    float* ret = chirpz.exec(ctcss_val.in, FFT_LEN);

    memcpy(ctcss_val.result, ret, FFT_LEN * sizeof(float));

    // static bool display = true;

    // if (display) {
    //     for (int i= 0; i < FFT_LEN; ++i) {
    //         printf("%f\n", ctcss_val.result[i]);
    //     }
    // }
#else
    fft_execute(ctcss_val.fftp);

    *fft_len = FFT_LEN;

    for(int i = 0, j = FFT_LEN / 2; i < FFT_LEN; i++)
    {
        ctcss_val.result[i] = cabsf(ctcss_val.out[j]);
        if(++j >= FFT_LEN)
        {
            j = 0;
        }
    }
#endif

    return ctcss_val.result;
}
static int lev_compare(const void *a, const void *b)
{
    const struct signal *first = (const struct signal *)a;
    const struct signal *second = (const struct signal *)b;

    int ret = 0;
    if(first->lev < second->lev)
    {
        ret = 1;
    }
    else if(first->lev > second->lev)
    {
        ret = -1;
    }

    return ret;
}
static bool ctcss_signal_list_equal(const struct signal_list *temp,
                                    const struct signal_list *ref) {
    bool ret = true;

    if (temp->cnt == ref->cnt) {
        for (int i = 0; i < ref->cnt; ++i) {
            if (temp->container[i].index != ref->container[i].index) {
                printf("index isn't equal!\n");
                ret = false;
                break;
            }

            if (fabs(temp->container[i].lev - ref->container[i].lev) > 1) {
                printf("lev isn't equal[%d]: %f, %f\n",
                i,
                temp->container[i].lev,
                ref->container[i].lev);
                ret = false;
                break;
            }
        }
    } else {
        printf("cnt isn't equal!\n");
        ret = false;
    }

    return ret;
}
static void ctcss_display_refresh(const struct signal_list *val, float step) {
    static struct signal_list temp_val = {0};
    static int refresh_cnt = 0;

    // if (!ctcss_signal_list_equal(&temp_val, val)) {
    //     temp_val = *val;
    //     refresh_cnt = 0;
    // } else if (++refresh_cnt >= 1) {
        refresh_cnt = 0;

        ctcss_val.result_list.cnt = val->cnt;

        // printf("raw: %f\n", (val->container[0].index * step + ctcss_val.start_freq));
        for(int i = 0; i < val->cnt; i++)
        {
#if USE_CHIRPZ
            ctcss_val.result_list.freq_list[i] =
            (val->container[i].index * step + ctcss_val.start_freq + 0.05f)
            * 10;
#else
            ctcss_val.result_list.freq_list[i] =
            (val->container[i].index - FFT_LEN / 2)
            * step * 10;
#endif

            // printf("%d -> step = %f, index = %d, %f\n", i,
            // step, ctcss_val.signal.container[i].index,
            // ctcss_val.result_list.freq_list[i]);
        }
    // }
}
#define TH_LEV  (6)
static void ctcss_exec(int samp_rate)
{
#if USE_CHIRPZ
    float ratio = (float)samp_rate / DEC_1 / DEC_2 / 1000.0f;
    float step = ratio * BASIC_STEP;
    int str_index = 0;
    int stop_index = FFT_LEN;
    ctcss_val.start_freq = STR_FREQ * ratio;
#else
    float step = (float)samp_rate / DEC_1 / DEC_2 / FFT_LEN;
    int str_index = FFT_LEN / 2 + STR_FREQ / step;
    int stop_index = FFT_LEN / 2 + STOP_FREQ / step;
#endif

    bool found_peak = false;
    bool found_valley = false;
    float peak_val = 0;
    float valley_val = 0;
    int peak_index = 0;

    float avg = 0;
    float sum = 0;
    for(int i = str_index; i < stop_index; i++)
    {
        sum += ctcss_val.result[i];
    }
    avg = sum / (stop_index - str_index);

    for(int i = str_index; i < stop_index; i++)
    {
        if((ctcss_val.result[i - 1] < ctcss_val.result[i]) &&
           (ctcss_val.result[i] > ctcss_val.result[i + 1]))
           {
               peak_val = ctcss_val.result[i];
               found_peak = true;
               peak_index = i;

               if(found_valley)
               {
                   if((peak_val / valley_val > 2) &&
                   (peak_val > (avg * TH_LEV)))
                   {
                       ctcss_val.signal.
                       container[ctcss_val.signal.cnt].index = peak_index;
                       ctcss_val.signal.
                       container[ctcss_val.signal.cnt].lev = peak_val;
                       ctcss_val.signal.cnt++;
                       found_peak = false;

                    //    printf("found signal1 -> %d, %f, %f, %f\n", i,
                    //    ctcss_val.result[i - 1],
                    //    ctcss_val.result[i],
                    //    ctcss_val.result[i + 1]);
                   }

                   found_valley = 0;
               }
           }
        else if((ctcss_val.result[i - 1] > ctcss_val.result[i]) &&
           (ctcss_val.result[i] < ctcss_val.result[i + 1]))
           {
               valley_val = ctcss_val.result[i];
               found_valley = true;

               if(found_peak)
               {
                   if((peak_val / valley_val > 2) &&
                        (peak_val > (avg * TH_LEV)))
                   {
                       ctcss_val.signal.
                       container[ctcss_val.signal.cnt].index = peak_index;
                       ctcss_val.signal.
                       container[ctcss_val.signal.cnt].lev = peak_val;
                       ctcss_val.signal.cnt++;

                    //    printf("found signal2 -> %d\n", i);
                   }

                   found_peak = 0;
               }
           }
    }

    if(ctcss_val.signal.cnt)
    {
        qsort(ctcss_val.signal.container,
        ctcss_val.signal.cnt,
        sizeof(struct signal),
        lev_compare);

        // printf("result:\n");
        int cnt = ctcss_val.signal.cnt < FREQ_LIST_SIZE ?
                ctcss_val.signal.cnt : FREQ_LIST_SIZE;



        mutex_get(&ctcss_val.ret_mtx);
        ctcss_display_refresh(&ctcss_val.signal, step);
        pthread_mutex_unlock(&ctcss_val.ret_mtx);
        // printf("\n");
    }

    ctcss_val.signal.cnt = 0;
}
static const ctcss_list_t *ctcss_result(void)
{
    static ctcss_list_t result = {0};
    mutex_get(&ctcss_val.ret_mtx);
    result = ctcss_val.result_list;
    pthread_mutex_unlock(&ctcss_val.ret_mtx);

    return &result;
}
void ctcss_str_init(void)
{
    ctcss.init = ctcss_init;
    ctcss.filter = ctcss_filter;
    ctcss.fft = ctcss_fft;
    ctcss.request_cpl_len = ctcss_request_cpl_len;
    ctcss.result = ctcss_result;
    ctcss.exec = ctcss_exec;
    ctcss.sql_freq = ctcss_set_freq;
    ctcss.sql_rate = ctcss_set_rate;
    ctcss.sql_mute = ctcss_mute;
}