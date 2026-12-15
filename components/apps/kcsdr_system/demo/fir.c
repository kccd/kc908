#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <NE10.h>
#include <pthread.h>
#include "./fir.h"
#include "../debug.h"
#include "../deviceDriver/fpgaCtl.h"
#include "../demo/demo.h"
#include "../deviceDriver/audio.h"
#include "../deviceDriver/fpga_fir.h"
#include "../deviceDriver/rfBoard.h"

#define USE_IIR_BP      (1)
#define USE_IIR_BP_DBG  (0)

#define dbg DEBUG
DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

extern const float demo_amp_buf[ALPHA_BUF_SIZE];
extern const float alpha_buf[ALPHA_BUF_SIZE];
extern const float demo_lambda_buf[ALPHA_BUF_SIZE];
struct fir_func_str fir;

struct bw_range
{
    uint32_t    str;
    uint32_t    stop;
};
struct ne10_decfilter
{
    ne10_fir_decimate_instance_f32_t fir;
    ne10_float32_t                   st[8192*2];
};
struct ne10_filter
{
    ne10_fir_instance_f32_t         fir;
    ne10_float32_t                   st[8192*2];
};
struct demodu_fir_compensate
{
    float lev1;
    float lev2;
};

static struct 
{
    struct win_par      win_kaiser;
    struct win_par      win_kaiser_cascade;
    struct win_par      win_audio;
    struct source_par   decim_out;
    struct source_par   decim_cascade_out;
    struct source_par   decim_audio_out;
    uint16_t            decim_factor;
    uint16_t            decim_cascade;
    uint32_t            demo_bw;
    uint32_t            audio_bw;
#ifdef USE_NE10
    struct ne10_decfilter  fir_i;
    struct ne10_decfilter  fir_q;
    struct ne10_decfilter  fir_i_cascade;
    struct ne10_decfilter  fir_q_cascade;    
    float               f_buf[8192*2];
#else    
    firdecim_crcf       decim_obj;
#endif    
    firfilt_crcf        audio_obj;
    uint16_t            audio_len;
    firfilt_crcf        filt_obj;
    float               ssb_i[8192];

    firfilt_crcf        ssb_obj[3];
    firfilt_crcf        *ssb_obj_p;
#if USE_IIR_BP    
    iirfilt_crcf        audio_bp;
#endif    
    uint16_t            group_delay_len; 
    float               ssb_alpha;
    float               ssb_q_hat;   
    bool                use_demo_fir;
    bool                use_cascade;
    struct demodu_fir_compensate    compensate;
    pthread_mutex_t     mutex_audio_fir;
    uint32_t            bw_limit;
    bool                use_audio_hpf;
}fir_val;

#if USE_IIR_BP_DBG
#define FILE_NAME_AUDIO_HP_IN   "/home/root/audio_hp_in"
#define FILE_NAME_AUDIO_HP_OUT  "/home/root/audio_hp_out"
FILE *fp_audio_hp_in;
FILE *fp_audio_hp_out;
#endif
static void src_int_to_float_array (const int *in, float *out, int len)
{
#ifdef USE_NE10
    const float div = 1.0f * 0x80000000;
    for(int i = 0; i < len; i++)
    {
        fir_val.f_buf[i] = in[i];
    }
    ne10_divc_float_neon(out, fir_val.f_buf, div, len);
#else    
	while(len)
	{	
        len-- ;
		out[len] = (float) ((in[len]) / (1.0f * 0x80000000));
	}
#endif     
} 
static void src_float_to_int_array (float *in, int *out, int len)
{	
    float scaled_value ;
	while(len)
	{	
        len--;
        if(in[len] > 1)
        {
            in[len] = 1;
        }
        else if(in[len] < -1)
        {
            in[len] = -1;
        }

		scaled_value = in[len] * (8.0f * 0x10000000) ;
		out [len] =  (lrint (scaled_value)) ;
	}

} 
static void fir_window_gaussian(float *win, uint16_t point, float alpha_val)
{
    uint16_t u16_point = point;
    float k,beta,theta;
    float alpha = alpha_val;

    for(uint16_t i = 0; i < u16_point; i++)
    {
        if(u16_point % 2 == 1)
        {
            k = i - (u16_point - 1) / 2;
        }
        else
        {
            k = i - (u16_point / 2);
        }
        beta = 2 * alpha * k / (u16_point - 1);
        theta = powf(beta, 2);
        win[i] = exp(-1 * theta / 2);
    }
}
static void fir_gain2 (float num[],  int num_order, float *x_out)
{
    int i;
    float sum = 0;

    for (i = num_order - 1; i >= 0; i--)
    {
        sum += num[i];
    }

    *x_out = 20 * log10f(fabsf(sum));
}
static void fir_win_kaiser(float cutoff, float cutoff_cascade, int32_t audio_buf_len)
{
    float fc = cutoff;
    float ft = fir_val.win_kaiser.transition;
    float as = fir_val.win_kaiser.stop_band;
    float mu = 0.0f;

    dbg("****** create kaiser window *****\n");
    dbg("filter cutoff frequency = %f\n", fc);
    dbg("filter transition = %f\n", ft);
    dbg("stop band att(dB) = %f\n", as);
    dbg("fractional timing offset = %f\n", mu);

    unsigned int h_len = estimate_req_filter_len(ft, as);

    dbg("filter length = %d\n", h_len);
    fir_val.win_kaiser.len = h_len;

    fir_val.win_kaiser.buf = (float *)realloc(fir_val.win_kaiser.buf, h_len * sizeof(float));
    ASSERT(fir_val.win_kaiser.buf);

    liquid_firdes_kaiser(h_len, fc, as, mu, fir_val.win_kaiser.buf);

    fir_gain2(fir_val.win_kaiser.buf, h_len, &fir_val.compensate.lev1);
    // printf("lev1: %f\n", fir_val.compensate.lev1);
    // for(int i = 0; i < h_len; i++)
    // {
    //     printf("%f,", fir_val.win_kaiser.buf[i]);
    //     if((i + 1) % 10 == 0)
    //     {
    //         printf("\n");
    //     } 
    // }
    // printf("\n");  

    fir_val.compensate.lev2 = 0;

    if(fir_val.use_cascade == true)
    {
        fc = cutoff_cascade;
        fir_val.win_kaiser_cascade.len = h_len;
        fir_val.win_kaiser_cascade.buf = (float *)realloc(fir_val.win_kaiser_cascade.buf, h_len * sizeof(float));

        ASSERT(fir_val.win_kaiser_cascade.buf);   
        liquid_firdes_kaiser(h_len, fc, as, mu, fir_val.win_kaiser_cascade.buf);    

        fir_gain2(fir_val.win_kaiser_cascade.buf, h_len, &fir_val.compensate.lev2);

        // printf("lev2: %f\n", fir_val.compensate.lev2);
        // for(int i = 0; i < h_len; i++)
        // {
        //     printf("%f,", fir_val.win_kaiser_cascade.buf[i]);
        //     if((i + 1) % 10 == 0)
        //     {
        //         printf("\n");
        //     } 
        // }
        // printf("\n");          
    }

    if(fir_val.decim_factor >= 2)
    {
#ifdef USE_NE10
        if(ne10_fir_decimate_init_float(&fir_val.fir_i.fir, 
                                        fir_val.win_kaiser.len,
                                        fir_val.decim_factor,
                                        fir_val.win_kaiser.buf,
                                        fir_val.fir_i.st,
                                        demo.wave_len_get()) != NE10_OK)
        {
            ERR("Failed to initialise FIR instance structure!\n");
        }
        if(ne10_fir_decimate_init_float(&fir_val.fir_q.fir, 
                                        fir_val.win_kaiser.len,
                                        fir_val.decim_factor,
                                        fir_val.win_kaiser.buf,
                                        fir_val.fir_q.st,
                                        demo.wave_len_get()) != NE10_OK)
        {
            ERR("Failed to initialise FIR instance structure!\n");
        }       
#else          
        fir_val.decim_obj = firdecim_crcf_create(fir_val.decim_factor, fir_val.win_kaiser.buf, fir_val.win_kaiser.len);
#endif        
    }
    else
    {
        fir_val.filt_obj = firfilt_crcf_create(fir_val.win_kaiser.buf, fir_val.win_kaiser.len);
    }
    
    fir_val.decim_out.len = demo.wave_len_get() / fir_val.decim_factor;
    fir_val.decim_out.buf = (float complex*)realloc(fir_val.decim_out.buf, sizeof(float complex) * fir_val.decim_out.len);
    ASSERT(fir_val.decim_out.buf);

    if(fir_val.use_cascade == true)
    {
        if(ne10_fir_decimate_init_float(&fir_val.fir_i_cascade.fir, 
                                        fir_val.win_kaiser_cascade.len,
                                        fir_val.decim_cascade,
                                        fir_val.win_kaiser_cascade.buf,
                                        fir_val.fir_i_cascade.st,
                                        fir_val.decim_out.len) != NE10_OK)
        {
            ERR("Failed to initialise FIR instance structure!\n");
        }
        if(ne10_fir_decimate_init_float(&fir_val.fir_q_cascade.fir, 
                                        fir_val.win_kaiser_cascade.len,
                                        fir_val.decim_cascade,
                                        fir_val.win_kaiser_cascade.buf,
                                        fir_val.fir_q_cascade.st,
                                        fir_val.decim_out.len) != NE10_OK)
        {
            ERR("Failed to initialise FIR instance structure!\n");
        }  

        fir_val.decim_cascade_out.len = fir_val.decim_out.len / fir_val.decim_cascade;
        fir_val.decim_cascade_out.buf = (float complex*)realloc(fir_val.decim_cascade_out.buf, 
        sizeof(float complex) * fir_val.decim_cascade_out.len);
        ASSERT(fir_val.decim_cascade_out.buf);

        DEBUG("cacade decimate len = %d\n", fir_val.decim_cascade_out.len);
    } 


    fir_val.decim_audio_out.len = audio_buf_len * 1.5;
    fir_val.audio_len = fir_val.decim_audio_out.len;
    fir_val.decim_audio_out.buf = (float complex*)realloc(fir_val.decim_audio_out.buf, sizeof(float complex) * fir_val.decim_audio_out.len);   
    ASSERT(fir_val.decim_audio_out.buf);  
}
static void fir_win_audio(float cutoff, float transition, float stop_band)
{
    float fc = cutoff;
    float ft = transition;
    float as = stop_band;
    float mu = 0.0f;

    dbg("****** create audio window *****\n");
    dbg("filter cutoff frequency = %f\n", fc);
    dbg("filter transition = %f\n", ft);
    dbg("stop band att(dB) = %f\n", as);
    dbg("fractional timing offset = %f\n", mu);

    unsigned int h_len = estimate_req_filter_len(ft, as);

    dbg("filter length = %d\n", h_len);
    fir_val.win_audio.len = h_len;

    fir_val.win_audio.buf = (float *)realloc(fir_val.win_audio.buf, h_len * sizeof(float));
    ASSERT(fir_val.win_audio.buf);

    liquid_firdes_kaiser(h_len, fc, as, mu, fir_val.win_audio.buf);

    fir_val.audio_obj = firfilt_crcf_create(fir_val.win_audio.buf, fir_val.win_audio.len);
}
#ifdef USE_NE10
static struct source_par *fir_decim(float *wave)
#else
static struct source_par *fir_decim(float complex *wave)
#endif
{
    uint16_t len = demo.wave_len_get();

    if(fir_val.use_demo_fir == true)
    {
        if(fir_val.decim_factor >= 2)
        {
    #ifdef USE_NE10
            ne10_fir_decimate_float_neon(&fir_val.fir_i.fir,
            // ne10_fir_decimate_float(&fir_val.fir_i.fir,
            wave, 
            wave,
            len);
            ne10_fir_decimate_float_neon(&fir_val.fir_q.fir,
            // ne10_fir_decimate_float(&fir_val.fir_q.fir,
            wave + len, 
            wave + len,
            len); 

            for(uint16_t i = 0; i < len / fir_val.decim_factor; i++)
            {
                fir_val.decim_out.buf[i] = wave[i] + wave[i+len]*I;
            }          
    #else         
            firdecim_crcf_execute_block(fir_val.decim_obj, wave, fir_val.decim_out.len, fir_val.decim_out.buf); 
    #endif  
            if(fir_val.use_cascade == true)
            {
                ne10_fir_decimate_float_neon(&fir_val.fir_i_cascade.fir,
                // ne10_fir_decimate_float(&fir_val.fir_i.fir,
                wave, 
                wave,
                len / fir_val.decim_factor);
                ne10_fir_decimate_float_neon(&fir_val.fir_q_cascade.fir,
                // ne10_fir_decimate_float(&fir_val.fir_q.fir,
                wave + len, 
                wave + len,
                len / fir_val.decim_factor);

                uint16_t cascade_len = len / fir_val.decim_factor / fir_val.decim_cascade;
                for(uint16_t i = 0; i < cascade_len ; i++)
                {
                    fir_val.decim_cascade_out.buf[i] = wave[i] + wave[i+len]*I;
                }                 
            }      
        }
        else
        {
            firfilt_crcf_execute_block(fir_val.filt_obj, wave, fir_val.decim_out.len, fir_val.decim_out.buf);
        }
    }
    else 
    {
        for(uint16_t i = 0; i < len; i++)
        {
            fir_val.decim_out.buf[i] = wave[i] + wave[i+len]*I;
        }
    }

    if(fir_val.use_cascade == true)
    {
        return &fir_val.decim_cascade_out;
    }
    return &fir_val.decim_out;  
}
static struct source_par *fir_audio(float complex *wave, uint32_t len)
{

    fir_val.decim_audio_out.len = len;
    if(fir_val.audio_len < len)
    {
        len = fir_val.audio_len;
        fir_val.decim_audio_out.len = fir_val.audio_len;
    }
    firfilt_crcf_execute_block(fir_val.audio_obj, wave, len, fir_val.decim_audio_out.buf);
    for(int i = 0; i < len; i++){
        wave[i] = fir_val.decim_audio_out.buf[i];
    }
#if USE_IIR_BP
#if USE_IIR_BP_DBG
    for(int i = 0; i < len; i++)
    {
        float in = crealf(fir_val.decim_audio_out.buf[i]);
        fwrite(&in, sizeof(float), 1, fp_audio_hp_in);
    }
#endif
    if(fir_val.use_audio_hpf) {
        iirfilt_crcf_execute_block(fir_val.audio_bp, fir_val.decim_audio_out.buf, 
                                    len, 
                                    fir_val.decim_audio_out.buf);
    }        

#if USE_IIR_BP_DBG                                
    for(int i = 0; i < len; i++)
    {
        float out = crealf(fir_val.decim_audio_out.buf[i]);
        fwrite(&out, sizeof(float), 1, fp_audio_hp_out);
    }
#endif                                      
#endif                                

    return &fir_val.decim_audio_out;  
}
static void fir_audio_hpf(bool enable)
{
    fir_val.use_audio_hpf = enable;
}

#define DEFAULT_INPUT_FREQ  (96000)
#define DEFAULT_CUTOFF_FREQ_MINIMUM (1e-3f)
#define DEFAULT_CUTOFF_FREQ_MAXIMUM (0.5f)
#define DEFAULT_FIR_DECIM_MINIMUM   (1)
#define FIR_BW_MINIMUM  (2000)
#define FIR_BW_MAXIMUM  (1000000)

const float hilbert_hp_1[] = 
{
2.998515518086e-05,  -0.0510349919303,-1.07350808741e-05, -0.03156628048769,
  -1.042240735638e-05, -0.04251485824275,-9.659757447203e-06, -0.05771157737718,
  -3.839858145824e-05, -0.08053045621822,3.376726842963e-05,  -0.1197483579679,
  7.110145403203e-06,  -0.2075910339994, 3.57181389878e-05,  -0.6350812956827,
                   0,   0.6350812956827,-3.57181389878e-05,   0.2075910339994,
  -7.110145403203e-06,   0.1197483579679,-3.376726842963e-05,  0.08053045621822,
  3.839858145824e-05,  0.05771157737718,9.659757447203e-06,  0.04251485824275,
  1.042240735638e-05,  0.03156628048769, 1.07350808741e-05,   0.0510349919303,
  -2.998515518086e-05
};
const float hilbert_hp_2[] = 
{
    6.075912170816e-06,-0.004312014401433,-3.939338057933e-06,-0.001743389726261,
  4.301638190992e-08,-0.002092916974469,2.103542574849e-07,-0.002485591058874,
  2.119222734652e-07,-0.002923744706527,-2.348999759026e-08,-0.003410840903554,
  7.731712346957e-08,-0.003952097237585, 2.10855410979e-07,-0.004554343373992,
  2.850149271918e-07,-0.005223761906022,2.226532766402e-07,-0.005963647224419,
  -3.108290276014e-07,-0.006778422938213,-1.250461026632e-07,-0.007681257393257,
  7.643755595999e-07,-0.008687382629293,-4.022970769761e-07,-0.009790750169352,
  3.043529668868e-07, -0.01102494909071,2.695422985078e-07, -0.01239719418158,
  3.545756395854e-07, -0.01393471050661,2.253179327174e-07, -0.01566511870501,
  2.709360172232e-07, -0.01762551949706, 1.46077233791e-07, -0.01986631374203,
  2.360622118661e-07, -0.02245498479028, 3.06724769338e-07, -0.02548276560023,
  -7.843620037699e-08, -0.02908090039687,6.521675984111e-08, -0.03344588113553,
  3.047755487518e-07, -0.03887689774661,-1.404417654053e-07, -0.04585385389145,
  5.318411516391e-08, -0.05521874233915,4.154386611729e-08, -0.06854831492636,
  -5.435530840159e-08, -0.08923635529537,-4.092019302296e-08,  -0.1260985742923,
  8.634706213183e-08,  -0.2114691235311,-1.399178684945e-07,  -0.6363734486083,
                   0,   0.6363734486083,1.399178684945e-07,   0.2114691235311,
  -8.634706213183e-08,   0.1260985742923,4.092019302296e-08,  0.08923635529537,
  5.435530840159e-08,  0.06854831492636,-4.154386611729e-08,  0.05521874233915,
  -5.318411516391e-08,  0.04585385389145,1.404417654053e-07,  0.03887689774661,
  -3.047755487518e-07,  0.03344588113553,-6.521675984111e-08,  0.02908090039687,
  7.843620037699e-08,  0.02548276560023,-3.06724769338e-07,  0.02245498479028,
  -2.360622118661e-07,  0.01986631374203,-1.46077233791e-07,  0.01762551949706,
  -2.709360172232e-07,  0.01566511870501,-2.253179327174e-07,  0.01393471050661,
  -3.545756395854e-07,  0.01239719418158,-2.695422985078e-07,  0.01102494909071,
  -3.043529668868e-07, 0.009790750169352,4.022970769761e-07, 0.008687382629293,
  -7.643755595999e-07, 0.007681257393257,1.250461026632e-07, 0.006778422938213,
  3.108290276014e-07, 0.005963647224419,-2.226532766402e-07, 0.005223761906022,
  -2.850149271918e-07, 0.004554343373992,-2.10855410979e-07, 0.003952097237585,
  -7.731712346957e-08, 0.003410840903554,2.348999759026e-08, 0.002923744706527,
  -2.119222734652e-07, 0.002485591058874,-2.103542574849e-07, 0.002092916974469,
  -4.301638190992e-08, 0.001743389726261,3.939338057933e-06, 0.004312014401433,
  -6.075912170816e-06};
const float hilbert_hp_3[] ={
0,-0.003784179688,              0,-0.0007629394531,              0,
  -0.0008544921875,              0,-0.0009155273438,              0,-0.001007080078,
                0,-0.001098632813,              0,-0.001220703125,              0,
  -0.001312255859,              0,-0.001403808594,              0,-0.001525878906,
                0,-0.001647949219,              0,-0.001800537109,              0,
  -0.001922607422,              0,-0.002075195313,              0,-0.002227783203,
                0,-0.002380371094,              0,-0.002532958984,              0,
  -0.002716064453,              0,-0.002899169922,              0,-0.003082275391,
                0,-0.003295898438,              0,-0.003509521484,              0,
  -0.003753662109,              0,-0.003967285156,              0,-0.004241943359,
                0,-0.004486083984,              0,-0.004760742188,              0,
  -0.005065917969,              0, -0.00537109375,              0,-0.005706787109,
                0,-0.006042480469,              0,-0.006408691406,              0,
  -0.006774902344,              0,-0.007202148438,              0,-0.007629394531,
                0,-0.008087158203,              0,-0.008575439453,              0,
  -0.009094238281,              0,-0.009643554688,              0, -0.01025390625,
                0, -0.01089477539,              0, -0.01159667969,              0,
   -0.01235961914,              0, -0.01318359375,              0, -0.01406860352,
                0, -0.01504516602,              0, -0.01614379883,              0,
   -0.01736450195,              0, -0.01870727539,              0,  -0.0202331543,
                0, -0.02197265625,              0, -0.02395629883,              0,
   -0.02630615234,              0, -0.02905273438,              0, -0.03234863281,
                0,  -0.0364074707,              0, -0.04153442383,              0,
   -0.04818725586,              0, -0.05722045898,              0, -0.07019042969,
                0, -0.09051513672,              0,  -0.1270141602,              0,
    -0.2120361328,              0,  -0.6365661621,              0,   0.6365661621,
                0,   0.2120361328,              0,   0.1270141602,              0,
    0.09051513672,              0,  0.07019042969,              0,  0.05722045898,
                0,  0.04818725586,              0,  0.04153442383,              0,
     0.0364074707,              0,  0.03234863281,              0,  0.02905273438,
                0,  0.02630615234,              0,  0.02395629883,              0,
    0.02197265625,              0,   0.0202331543,              0,  0.01870727539,
                0,  0.01736450195,              0,  0.01614379883,              0,
    0.01504516602,              0,  0.01406860352,              0,  0.01318359375,
                0,  0.01235961914,              0,  0.01159667969,              0,
    0.01089477539,              0,  0.01025390625,              0, 0.009643554688,
                0, 0.009094238281,              0, 0.008575439453,              0,
   0.008087158203,              0, 0.007629394531,              0, 0.007202148438,
                0, 0.006774902344,              0, 0.006408691406,              0,
   0.006042480469,              0, 0.005706787109,              0,  0.00537109375,
                0, 0.005065917969,              0, 0.004760742188,              0,
   0.004486083984,              0, 0.004241943359,              0, 0.003967285156,
                0, 0.003753662109,              0, 0.003509521484,              0,
   0.003295898438,              0, 0.003082275391,              0, 0.002899169922,
                0, 0.002716064453,              0, 0.002532958984,              0,
   0.002380371094,              0, 0.002227783203,              0, 0.002075195313,
                0, 0.001922607422,              0, 0.001800537109,              0,
   0.001647949219,              0, 0.001525878906,              0, 0.001403808594,
                0, 0.001312255859,              0, 0.001220703125,              0,
   0.001098632813,              0, 0.001007080078,              0,0.0009155273438,
                0,0.0008544921875,              0,0.0007629394531,              0,
   0.003784179688,              0
    };
static bool fir_init(void)
{
    bool ret = true;

    fir_val.decim_factor = DEFAULT_FIR_DECIM_MINIMUM;
    fir_val.win_kaiser.cutoff = 0.15f;
    fir_val.win_kaiser.transition = 0.05f;
    fir_val.win_kaiser.stop_band = 80.0f;
    fir_val.win_kaiser.input_freq = DEFAULT_INPUT_FREQ;
    fir_val.win_audio.cutoff = 0.15f;
    fir_val.win_audio.transition = 0.05f;
    fir_val.win_audio.stop_band = 80.0f;    
    fir_val.demo_bw = 10000;
    fir_val.audio_bw = 10000;
    fir_val.ssb_alpha = 0.01f;
    fir_val.ssb_q_hat = 0.0f;
#if USE_IIR_BP
    fir_val.audio_bp = iirfilt_crcf_create_prototype(
                    LIQUID_IIRDES_ELLIP,
                    LIQUID_IIRDES_HIGHPASS,
                    LIQUID_IIRDES_SOS,
                    10,
                    //300Hz HPF in 32KHz bw
                    0.009375f,
                    0.5f,
                    0.1f,
                    80.0f
    );
#if USE_IIR_BP_DBG
    fp_audio_hp_in = fopen(FILE_NAME_AUDIO_HP_IN, "w");
    fp_audio_hp_out = fopen(FILE_NAME_AUDIO_HP_OUT, "w");
#endif    
#endif    

#ifdef USE_NE10
    if(ne10_init() != NE10_OK)
    {
        ERR("Failed to initialise Ne10.\n");
        ASSERT(0);
    }
    
#endif
    pthread_mutexattr_t attr = mutex_robust();
    if(pthread_mutex_init(&fir_val.mutex_audio_fir, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }

    fir_val.bw_limit = AUDIO_RATE;

    return ret;
}
static void fir_demodu_prepare(void)
{
    fir_val.ssb_obj[0] = firfilt_crcf_create(hilbert_hp_3, sizeof(hilbert_hp_3) / sizeof(hilbert_hp_3[0]));
    assert(fir_val.ssb_obj[0]);
    fir_val.ssb_obj[1] = firfilt_crcf_create(hilbert_hp_2, sizeof(hilbert_hp_2) / sizeof(hilbert_hp_2[0]));
    assert(fir_val.ssb_obj[1]);    
    fir_val.ssb_obj[2] = firfilt_crcf_create(hilbert_hp_1, sizeof(hilbert_hp_1) / sizeof(hilbert_hp_1[0]));
    assert(fir_val.ssb_obj[2]);    
}
static void fir_bw_limit(uint32_t limit){
    fir_val.bw_limit = limit;
}
#define AUDIO_RATE_MINIMUM 2000
static int32_t fir_out_bw(uint32_t freq)
{
    int ret = 0;
    static uint32_t his_freq = UINT32_MAX;

    if(freq == 0)
    {
        freq = fir_val.demo_bw;
    }

    fir_val.demo_bw = freq;

    uint32_t request_freq = freq;
    uint32_t fir_input_freq = 0;
    bool     mult = true;
    bool     cascade = false;
    
    if(freq <= FIR_BW_MINIMUM)
    {
        request_freq = fir_val.bw_limit;
        cascade = true;
    }
    else if(freq <= fir_val.bw_limit) 
    {
        request_freq = fir_val.bw_limit;
    }

    if(freq > FIR_BW_MAXIMUM)
    {
        request_freq = FIR_BW_MAXIMUM;
    }  

    fir_input_freq = request_freq;

    if(request_freq > 100000)
    {
        mult = false;
    }

    if(cascade == true)
    {
        fir_input_freq *= 2.38095;
        fir_val.win_kaiser.input_freq = fpga.demodulate_freq(fir_input_freq);
        fir_val.win_kaiser.cutoff = 0.06;

        ret = freq; 
    }
    else if(mult == true)
    {
        fir_input_freq *= 2.38095;
        
        fir_val.win_kaiser.input_freq = fpga.demodulate_freq(fir_input_freq);
        
        fir_val.win_kaiser.cutoff = freq / fir_val.win_kaiser.input_freq / 
        (demo.is_demo_bw_div() ? 2 : 1);
        
        if(fir_val.win_kaiser.cutoff > DEFAULT_CUTOFF_FREQ_MAXIMUM)
        {
            ERR("cutoff outof range [%f]\n", fir_val.win_kaiser.cutoff);
            fir_val.win_kaiser.cutoff = DEFAULT_CUTOFF_FREQ_MAXIMUM;
            freq = fir_val.win_kaiser.cutoff * fir_val.win_kaiser.input_freq;
        }

        ret = freq;        
    }    
    else 
    {
        fir_val.win_kaiser.input_freq = fpga.demodulate_freq(fir_input_freq);

        ret = fir_val.win_kaiser.input_freq;
        fir_val.win_kaiser.cutoff = 0.5;
    }
    INFO("set fir out bw = %d, in bw = %d\n", freq, request_freq);    

    INFO("get real fir input freq = %f, decimation = %d\n", 
    fir_val.win_kaiser.input_freq, fir_val.decim_factor);  

    INFO("get cutoff = %f\n", fir_val.win_kaiser.cutoff);  
    

    if((fir_val.win_kaiser.input_freq < FIR_BW_MAXIMUM) &&
    (his_freq != freq))
    {
        his_freq = freq;
        
        float kf = fir_val.win_kaiser.cutoff;
    
        demo.is_changing(true);
        if(cascade == true)
        {
            fir_val.decim_factor = 8;
            fir_val.use_demo_fir = true;
            fir_val.decim_cascade = 2;
            fir_val.use_cascade = true;

            kf = freq / (fir_val.win_kaiser.input_freq * fir_val.win_kaiser.cutoff);
            kf /= (demo.is_demo_bw_div() ? 2 : 1);

            INFO("cascade cutoff = %f\n", kf);
        }
        else if(mult == true)
        {
            fir_val.decim_factor = 2;
            fir_val.use_demo_fir = true;
            fir_val.decim_cascade = 1;
            fir_val.use_cascade = false;
        }
        else 
        {
            fir_val.decim_factor = 1;
            fir_val.use_demo_fir = false;
            fir_val.decim_cascade = 1;
            fir_val.use_cascade = false;
        }

        int32_t audio_buf_len = demo.rate_set(fir_val.win_kaiser.input_freq / fir_val.decim_factor
                                              / fir_val.decim_cascade , kf,
                                              fir_val.win_kaiser.input_freq);
        
        fir_win_kaiser(fir_val.win_kaiser.cutoff,
        kf,
        audio_buf_len);

        INFO("real demodulation bw = %d\n", ret);

        fir.set_audio_bw(fir_val.audio_bw);
        demo.is_changing(false);
    }

    return ret;
}
static uint32_t fir_audio_bw(uint32_t bw)
{
    float div = demo.is_audio_bw_div() ? 2.0 : 1;

    mutex_get(&fir_val.mutex_audio_fir);     
    if(bw == 0)
    {
        bw = fir_val.audio_bw;
    }

    fir_val.win_audio.cutoff = bw / (AUDIO_RATE * div);
    if(fir_val.win_audio.cutoff > DEFAULT_CUTOFF_FREQ_MAXIMUM)
    {
        fir_val.win_audio.cutoff = DEFAULT_CUTOFF_FREQ_MAXIMUM;
        bw = fir_val.win_audio.cutoff * AUDIO_RATE * div;
    }

    fir_val.audio_bw = bw;

    INFO("audio bw is %d, cutoff = %f\n", bw, fir_val.win_audio.cutoff);

    fir.audio_win(fir_val.win_audio.cutoff,
    fir_val.win_audio.transition,
    fir_val.win_audio.stop_band);

    pthread_mutex_unlock(&fir_val.mutex_audio_fir);

    return bw;
}
static float linear_interpolation(float x, float x0, float x1,float y0, float y1)
{
    float result = 0;
    if(x1 != x0)
    {
        result = (y0 + (y1 - y0) * (x - x0)/(x1 - x0));
    }
    else
    {
        result = y0;
    }

    return result;
}
static void alpha_get(rbw_t *rbw)
{
    int32_t low = 0;
    int32_t high = ALPHA_BUF_SIZE - 1;
    int32_t mid = 0;

    while(low <= high)
    {
        mid = (low + high) / 2;

        if(demo_lambda_buf[mid] > rbw->final_lambda)
        {
            high = mid - 1;
        }
        else 
        {
            if((mid == (ALPHA_BUF_SIZE - 1)) ||
            (demo_lambda_buf[mid + 1] > rbw->final_lambda)
            )
            {
                break;
            }
            low = mid + 1;
        }
    }

    float x = rbw->final_lambda;
    uint16_t start = mid;
    uint16_t stop = mid + 1;
    if(stop >= ALPHA_BUF_SIZE)
    {
        stop = mid;
    }
    float x0 = demo_lambda_buf[start];
    float x1 = demo_lambda_buf[stop];
    float y0 = alpha_buf[start];
    float y1 = alpha_buf[stop];   

    // printf("get lambda x0 = %f, x = %f, x1 = %f\n", x0, x, x1);
    rbw->alpha = linear_interpolation(x, x0, x1, y0, y1);   
    // printf("get alpha y0 = %f, y1 = %f, alpha = %f\n", y0, y1, rbw->alpha);

    y0 = demo_amp_buf[start];
    y1 = demo_amp_buf[stop];
    float amp = linear_interpolation(x, x0, x1, y0, y1);
    rbw->level_offset = amp - demo_amp_buf[0] + RBW_OFFSET;
    // printf("get amp y0 = %f, y1 = %f, amp = %f, offset = %f\n", y0, y1, amp,
    // rbw->level_offset);    
}
static void rbw_limit(uint32_t *rbw, float tmp, float *lambda)
{
    uint32_t rbw_adj_step = 0;

    if((*rbw > 10000) && (*rbw < 100000)) {rbw_adj_step = 10;}
    else if((*rbw > 100000) && (*rbw < 1000000)) {rbw_adj_step = 100;}
    else if((*rbw > 1000000) && (*rbw < 10000000)) {rbw_adj_step = 1000;}

    if((rbw_adj_step) && (*rbw % rbw_adj_step))
    {
        *rbw = (*rbw / rbw_adj_step + 1) * rbw_adj_step;
        *lambda = (float) *rbw / tmp;
        if(*lambda > demo_lambda_buf[ALPHA_BUF_SIZE - 1])
        {
            *rbw -= rbw_adj_step;
            *lambda = (float) *rbw / tmp;
        }
    }
}
static bool lambda_get_auto(rbw_t *rbw, uint16_t fft_point, float *win)
{
    bool ret = true;
    float tmp = (float)rbw->final_fftfs / (float)fft_point;
    float lambda = demo_lambda_buf[0];
    float rbw_val = tmp * lambda;
    uint32_t rbw_int = rbw_val;
    if(rbw_int != rbw_val)
    {
        rbw_int += 1;
        lambda = rbw_int / tmp;
    }
    rbw_limit(&rbw_int, tmp, &lambda);

    rbw->final_lambda = lambda;
    rbw->real_rbw = rbw_int;
    return ret;
}

static bool lambda_get_maual(rbw_t *rbw, uint16_t fft_point, float *win)
{
    bool ret = true;
    float tmp = (float)rbw->final_fftfs / (float)fft_point;
    float lambda = rbw->real_rbw / tmp;

    bool lambda_rst = false;

    // printf("fftfs = %d, fft point = %d, lambda = %f\n", 
    // rbw->final_fftfs, fft_point, lambda);
    if(lambda < demo_lambda_buf[0])
    {
        // printf("\nrbw is too small!\n");
        lambda = demo_lambda_buf[0];
        lambda_rst = true;
    }
    else if(lambda > demo_lambda_buf[ALPHA_BUF_SIZE - 1])
    {
        // printf("\nrbw is too large!\n");
        lambda = demo_lambda_buf[ALPHA_BUF_SIZE - 1];
        lambda_rst = true;
    }   

    uint32_t rbw_int = rbw->real_rbw;
    if(lambda_rst == true)
    {
        float rbw_val = tmp * lambda;
        rbw_int = rbw_val;
        if(rbw_int != rbw_val)
        {
            // printf("reset --> rbw(%f), lambda(%f)\n", rbw_val, lambda);
            rbw_int += 1;
            lambda = rbw_int / tmp;
        }
        if(lambda > demo_lambda_buf[ALPHA_BUF_SIZE - 1])
        {
            lambda = demo_lambda_buf[ALPHA_BUF_SIZE - 1];
        }
        // printf("\n=====>get rbw = %d, lambda = %f\n", rbw_int, lambda);          
    }    
    rbw_limit(&rbw_int, tmp, &lambda);

    rbw->real_rbw =  rbw_int;
    rbw->final_lambda = lambda;

    return ret;
}
static uint32_t fir_rbw_set(rbw_t *rbw, uint16_t fft_point, float *win)
{
    if(rbw->is_manual == true)
    {
        lambda_get_maual(rbw, fft_point, win);
    }
    else 
    {
        lambda_get_auto(rbw, fft_point, win);
    }
    alpha_get(rbw);

    fir_window_gaussian(win, fft_point, rbw->alpha);   

    // printf("final rbw is %d\n", rbw->real_rbw);

    return rbw->real_rbw;  
}
static float fir_compensate_handle(uint16_t fir, uint16_t fft_point, float *compensate)
{
    float offset = 0;
    float com_max = 0;
    if(fir != 1)
    {
        uint16_t cic = fir / 2;
        float step = 0.5f / ((uint32_t)fft_point * (uint32_t)cic);
        uint16_t point = fft_point / 2;

        float numerator, denominator;
        uint16_t j = 0;

        for(int16_t i = 1; i <= point; i++, j++)
        {
            numerator = sinf(M_PI * cic * step * i);
            denominator = sinf(M_PI * step * i);
            compensate[j + point] = powf(numerator / denominator, 6);
            compensate[j + point] = 20 * log10(compensate[j + point]);

            if(com_max < compensate[j + point])
            {
                com_max = compensate[j + point];
            }          
        }

        float temp = compensate[2 * point - 1];
        for(uint16_t i = 0; i < point;i++)
        {
            compensate[i + point] -= temp;
            compensate[point - i - 1] = compensate[i + point];
        }

        float ret = 6 * log2(cic);
        int result = ret;

        if(ret > (int)ret)
        {
            result += 1;
        }
        offset = com_max - 20 * log10(powf(2, result));
    }
    else
    {
        memset(compensate, 0, fft_point * sizeof(float));
        //直通与抽取通道的差值
        offset = 17.2;
    }

    return offset;
}
#define GROUP_DELAY_BUF     128
static float group_delay_buf[GROUP_DELAY_BUF] = {0};
static uint16_t group_delay_cnt = 0;

static float group_delay_wire(float in)
{
    float y = group_delay_buf[group_delay_cnt];
    group_delay_buf[group_delay_cnt++] = in;

    group_delay_cnt %= fir_val.group_delay_len;

    return y;
}
static void fir_demodu_ssb(bool is_lsb, float complex *in, float *out, int size)
{
    if(fir_val.demo_bw < 100000)
    {
        fir_val.ssb_obj_p = &fir_val.ssb_obj[0];
        fir_val.group_delay_len = GROUP_DELAY_BUF;
    }
    else if(fir_val.demo_bw < 200000)
    {
        fir_val.ssb_obj_p = &fir_val.ssb_obj[1];
        fir_val.group_delay_len = 64;
    }
    else
    {
        fir_val.ssb_obj_p = &fir_val.ssb_obj[2];
        fir_val.group_delay_len = 16;
    }
    
    for(int i = 0; i < size; i++)
    {
        fir_val.ssb_i[i] = group_delay_wire(crealf(in[i]));

        in[i] = cimagf(in[i]);
    }  

    firfilt_crcf_execute_block(*fir_val.ssb_obj_p, in, size, in);

    if(is_lsb)
    {
        for(int i = 0; i < size; i++)
        {
            out[i] = fir_val.ssb_i[i] + crealf(in[i]);
        }
    }
    else 
    {
        for(int i = 0; i < size; i++)
        {
            out[i] = fir_val.ssb_i[i] - crealf(in[i]);
        }
    }

    for(int i = 0; i < size; i++)
    {
        fir_val.ssb_q_hat = (fir_val.ssb_alpha)*out[i] +
                        (1 - fir_val.ssb_alpha)*fir_val.ssb_q_hat;
        out[i] -= fir_val.ssb_q_hat;
    }
}
static float  fir_offset_get(void)
{
    return 
    - fir_val.compensate.lev1 - 
    fir_val.compensate.lev2;
}
void fir_str_init(void)
{
    fir.init = fir_init;
    fir.kaiser_filter = fir_decim;
    fir.out_bw = fir_out_bw;
    fir.audio_filter = fir_audio;
    fir.audio_win = fir_win_audio;
    fir.set_audio_bw = fir_audio_bw;
    fir.int2_float = src_int_to_float_array;
    fir.float2_int = src_float_to_int_array;
    fir.window_gaussian = fir_window_gaussian;
    fir.rbw_set = fir_rbw_set;
    fir.compensate_handle = fir_compensate_handle;
    fir.demodu_ssb = fir_demodu_ssb;
    fir.demodu_prepare = fir_demodu_prepare;
    fir.offset = fir_offset_get;
    fir.bw_limit = fir_bw_limit;
    fir.audio_hpf = fir_audio_hpf;
}