#include <stdbool.h>
#include <pthread.h>
#include <math.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <liquid/liquid.h>
#include <sndfile.h>
#include <assert.h>

#include "./demo.h"
#include "../debug.h"
#include "../deviceDriver/axiDma.h"
#include "../deviceDriver/audio.h"
#include "../deviceDriver/fpgaCtl.h"
#include "../deviceDriver/audio_sql.h"
#include "../ds/rb.h"
#include "./fir.h"
#include "./field.h"
#include "../WebRtcMoudle/signal_processing_library.h"
#include "../WebRtcMoudle/noise_suppression.h"
#include "../WebRtcMoudle/gain_control.h"
#include "../engine/engine.h"
#include "../eth/eth.h"
#include "../cal/cal.h"
#include "../sysCfg.h"
#include "../eth/cbinaryparser.h"
#include "resamp.h"
#include "../config/file_record.h"
#include "ctcss.h"
#include "cdcss.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

#define IQ_TYPE     int32_t

#define IQ_FRAME_COUNT      (2000)
#define FAKE_BUF_SIZE       (sizeof(IQ_TYPE) * ADUIO_SOURCE_LEN)
#define FIR_BUF_SIZE        (IQ_FRAME_COUNT * 2)

#define TIME_DEBUG   0
#define TIME_TRIGGER    (100)
#define RING_BUFFER_SIZE    (10)

#define DEMO_DISPLAY          (0)

#define CW_FREQ             (1000)

#ifndef M_PI
#define M_PI 3.141592653
#endif

#define AUDIO_SOURCE_MAXIMUM    (255)

#define USE_AUDIO_TRIGGER   0
#define USE_AUDIO_SQUELCH   1

#define USE_THREAD_RECORD   1

#if DBG_STREAM_SEND
#define STREAM_NUMBER       (10)
static int demo_stream_send(void);
#endif

#define DEMODU_LESS_THREAD  (1)

typedef struct
{
    ampmodem            demod;
    ampmodem            lsb;
    ampmodem            usb;
}demodu_am;
typedef struct
{
    freqdem             demod;
}demodu_fm;
typedef struct 
{
    squelch             set;
    bool                is_silence;
    bool                is_speaker_on;
}squelch_set;
typedef struct 
{
    record_obj          *obj;
    bool                is_running;
    bool                is_saving;
    bool                is_timeout;
    bool                is_exit;
#if USE_THREAD_RECORD    
    struct ring_buffer  *rb;
    struct ring_buffer  *rb_sql;
    pthread_t           handle;
    sem_t               trigger;
#endif    
    int8_t              status;
    uint32_t            rate;
    uint16_t            rcv_len;
}demo_record_t;
typedef struct
{
    demoTypeEnum        en_type;
    bool                is_data_running;
    bool                is_demo_running;
    bool                is_audio_running;
    bool                is_sound_running;
    bool                is_source_running;
    bool                is_changing;
    bool                sound_cancel;
    bool                source_cancel;
    uint32_t            iqPairNum;
    IQ_TYPE             *out_buf;
    uint32_t            out_frame;
    uint8_t             fake_buf[FAKE_BUF_SIZE];
    IQ_TYPE             fir_buf_demo[FIR_BUF_SIZE];
#ifdef USE_NE10  
    float               *fir_in;
#else
    float complex       *fir_in;
#endif    
    struct source_par   *fir_out;
    float complex       *field_in;
#if !DEMODU_LESS_THREAD     
    float complex       *demodu_in;
    struct ring_buffer  *fir_rb;
    struct ring_buffer  *demodu_rb;
#endif    
    struct source_par   *fir_audio_out;
    float               *wave_source;
    float               *resample_in;
    float               rate;
    struct ring_buffer  *wave_rb;
    struct ring_buffer  *field_rb;
#if DBG_STREAM_SEND
    struct ring_buffer  *stream_rb;
    struct ring_buffer  *stream_rb2;
    bool                write_en;
    struct binaryParser stream_parser;
    struct binaryParser stream_parser2;
    uint8_t             *stream_send_buf;
#endif
#if USE_AUDIO_TRIGGER    
    uint8_t             play_delay;
    sem_t               playback;
#endif    
    fir_resample            rsp;
    float               rsp_ratio;
    fir_resample            *field_audio_rsp;
    demodu_am           am;
    demodu_fm           fm;
    nco_crcf            nco;
    float               nco_freq;
    pthread_rwlock_t    change_lock;
    pthread_rwlock_t    rsp_lock;
    pthread_rwlock_t    field_lock;

    sem_t               fir_trigger; 
    sem_t               demo_trigger;    
    sem_t               field_trigger; 
    sem_t               audio_trigger; 
    int16_t             *audio_buf;
    struct ring_buffer  *audio_rb;
    bool                audio_bw_div;
    bool                demo_bw_div;
    NsHandle            *audio_ns;
    bool                use_nc;
    bool                use_audio_agc;
    bool                use_audio_sql;
    bool                use_sound_mute;
    uint8_t             agc_level;
    float               mult;
    audio_attach        attach;
    float               current_field;
    squelch_set         sql;  
    bool                audio_force_play;
    float               field_freq; 

    demo_record_t       audio_record; 
    demo_record_t       iq_record;
    float complex       *ctcss_buf;
    struct ring_buffer  *ctcss_rb;
    float complex       *cdcss_buf;
    struct ring_buffer  *cdcss_rb;
    bool                ctcss_silence;
    uint8_t             ctdcss_analyze;
    cs_control_t        ctdcss_sql;
    uint32_t            demodu_out_len;
    bool                demodu_skip;
}demoStatStr;

static demoStatStr str_demo;

struct demoFuncStr demo;
static pthread_t t_data;
static pthread_t t_fir;
static pthread_t t_demo;
static pthread_t t_sound;
static pthread_t t_field;
static pthread_t t_source;
static pthread_t t_audio_op;

#if DEMO_DISPLAY

// #define DIS_SOURCE
// #define DIS_FIR
// #define DIS_DEMODU_FE_AGC
// #define DIS_DEMODU
#define DIS_RESAMPLE_WAV
// #define DIS_RESAMPLE_ASCII
// #define DIS_RESAMPLE_RAW
// #define DIS_DEMODU_FIR
// #define DIS_AGC
// #define DIS_NC
// #define DIS_SOUND

// #define DIS_FIELD_RESAMPLE
// #define DIS_AUDIO_DELAY


#ifdef DIS_RESAMPLE_WAV
#define FILE_NAME_RESAMPLE  "./resample_out.wav"
#else
#define FILE_NAME_RESAMPLE  "./resample_out"
#endif

#ifdef DIS_RESAMPLE_WAV
SNDFILE    *sf_resample;
#elif defined(DIS_RESAMPLE_ASCII) || defined(DIS_RESAMPLE_RAW)
FILE   *fp_resample;
#endif

#ifdef DIS_FIR
#define FILE_NAME_FIR_I  "./fir_i_f100k"
#define FILE_NAME_FIR_Q  "./fir_q_f100k"
FILE       *fp_fir_i;
FILE       *fp_fir_q;
#endif

#ifdef DIS_DEMODU
#define FILE_NAME_DEMODU  "/home/root/demodu_result"
FILE       *fp_demodu;
#endif

#ifdef DIS_DEMODU_FIR
#define FILE_NAME_DEMODU_FIR "./demodu_fir_f100k"
FILE       *fp_demodu_fir;
#endif

#ifdef DIS_SOURCE
#define FILE_NAME_SOURCE_SIN "./source_sin"
FILE       *fp_source_sin;
#define FILE_NAME_SOURCE_COS "./source_cos"
FILE       *fp_source_cos;
#endif

#ifdef DIS_AGC
#define FILE_NAME_AGC_IN "/home/root/agc_in"
#define FILE_NAME_AGC_OUT "/home/root/agc_out"
FILE       *fp_agc_in;
FILE       *fp_agc_out;
#endif

#ifdef DIS_NC
#define FILE_NAME_NC_OUT  "/home/root/nc"
FILE       *fp_nc_out;
#endif

#ifdef DIS_DEMODU_FE_AGC
#define FILE_NAME_FE_AGC_IN "/home/root/fe_agc_in"
#define FILE_NAME_FE_AGC_OUT "/home/root/fe_agc_out"
FILE       *fe_agc_in;
FILE       *fe_agc_out;
#endif

#ifdef DIS_FIELD_RESAMPLE
#define FILE_NAME_FIELD_RSP "./field_rsp"
#define FILE_NAME_FIELD_RSP_D "./field_rsp_d"
FILE       *fp_field_rsp;
FILE       *fp_field_rsp_d;
#endif

#ifdef DIS_SOUND
#define FILE_NAME_SOUND "./sound"
FILE       *fp_sound;
#endif

#ifdef DIS_AUDIO_DELAY
#define FILE_NAME_AUDIO_DELAY "./audio_delay"
FILE       *fp_audio_delay;
#endif

#endif

#define RECORD_AUDIO_RAW    (0)

#if RECORD_AUDIO_RAW
#define FILE_NAME_AUDIO_RAW "/home/root/audio_raw"
FILE    *fp_audio_raw;
#endif

static bool demo_dataInit(void)
{
    bool b_return = true;

    agc_str_init();
    agc.init();

    field_str_init();
    field.init();
    ctcss_str_init();
    ctcss.init();



    // 200k
    audio_sql_str_init();
    audio_sql.init(256);
    
    resample_str_init();
    str_demo.en_type = EN_NONE;
    str_demo.is_data_running = false;
    str_demo.is_demo_running = false;
    str_demo.is_audio_running = false;
    str_demo.is_sound_running = false;
    str_demo.is_source_running = false;

    str_demo.use_audio_agc = true;
    str_demo.use_audio_sql = true;

    str_demo.nco_freq = CW_FREQ;

    str_demo.field_audio_rsp = field.audio_resample_get();
    str_demo.use_nc = true;

    str_demo.iq_record.status = RCD_COMPLETE;
    str_demo.audio_record.status = RCD_COMPLETE;
#if __SIZEOF_POINTER__ == 4
    str_demo.iqPairNum = IQ_FRAME_COUNT * 8 / sizeof(IQ_TYPE);
#else
    str_demo.iqPairNum = 4096;
#endif
    str_demo.out_frame = str_demo.iqPairNum / 2;
    INFO("demodulate frame = %d\n", str_demo.out_frame);
#if USE_AUDIO_TRIGGER    
    if(sem_init(&str_demo.playback, 0, 0) != 0)
    {
        ERR("thread play sem init error! \n");
    }
#endif    
    if(sem_init(&str_demo.demo_trigger, 0, 0) != 0)
    {
        ERR("thread demodu trigger sem init error! \n");
    }
    if(sem_init(&str_demo.field_trigger, 0, 0) != 0)
    {
        ERR("thread demodu trigger sem init error! \n");
    }  
    if(sem_init(&str_demo.audio_trigger, 0, 0) != 0)
    {
        ERR("thread demodu trigger sem init error! \n");
    } 
    if(sem_init(&str_demo.fir_trigger, 0, 0) != 0)
    {
        ERR("thread demodu trigger sem init error! \n");
    }

#if USE_THREAD_RECORD 
    int ret = sem_init(&str_demo.audio_record.trigger, 0, 0);
    assert(ret == 0);    
    ret = sem_init(&str_demo.iq_record.trigger, 0, 0);
    assert(ret == 0);
#endif    

    WebRtcNs_Create(&str_demo.audio_ns);
    WebRtcNs_Init(str_demo.audio_ns, AUDIO_RATE);
    WebRtcNs_set_policy(str_demo.audio_ns, 0);
    memset(str_demo.fake_buf, 0, FAKE_BUF_SIZE);

    // 16k
    int malloc_size = str_demo.iqPairNum * sizeof(IQ_TYPE);
#ifdef USE_NE10
    // 16k     
    str_demo.fir_in = (float *)malloc(malloc_size);
#else
    str_demo.fir_in = (float complex *)malloc(malloc_size);
#endif    
    ASSERT(str_demo.fir_in != NULL);

    // 16k
    str_demo.wave_source = (float *)malloc(malloc_size);
    ASSERT(str_demo.wave_source != NULL);
    memset(str_demo.wave_source, 0, malloc_size);

    // 16k
    str_demo.resample_in = (float *)malloc(malloc_size);
    ASSERT(str_demo.resample_in != NULL);
    memset(str_demo.resample_in, 0, malloc_size);

    // 32768
    uint32_t ctcss_len = ctcss.request_cpl_len();
    // 256k
    str_demo.ctcss_buf = (float complex *)malloc(ctcss_len * sizeof(float complex));
    ASSERT(str_demo.ctcss_buf);
    // 768k
    str_demo.ctcss_rb = rb.create(ctcss_len * 3 * sizeof(float complex));

    // 960000
    int resample_len = malloc_size * 60;
    // 937.5k
    str_demo.out_buf = (IQ_TYPE *)malloc(resample_len);
    ASSERT(str_demo.out_buf != NULL);    

    // 16k
    str_demo.field_in = (float complex *)malloc(malloc_size);
    ASSERT(str_demo.field_in);  
#if !DEMODU_LESS_THREAD       
    str_demo.demodu_in = (float complex *)malloc(malloc_size);
    ASSERT(str_demo.demodu_in); 
    str_demo.fir_rb = rb.create(malloc_size * RING_BUFFER_SIZE);
    str_demo.demodu_rb = rb.create(malloc_size * RING_BUFFER_SIZE);
#endif
    
    // 9375k
    str_demo.wave_rb = rb.create(resample_len * RING_BUFFER_SIZE);
    // 156.25k
    str_demo.field_rb = rb.create(malloc_size * RING_BUFFER_SIZE);
    // 312.5k
    str_demo.audio_buf = (int16_t *)malloc(str_demo.iqPairNum * sizeof(IQ_TYPE) * 20);
    ASSERT(str_demo.audio_buf);
    // 156.25k
    str_demo.audio_rb = rb.create(malloc_size * RING_BUFFER_SIZE); 

    str_demo.audio_record.rate = AUDIO_RATE;
    str_demo.audio_record.rcv_len = ONCE_POINT * sizeof(int16_t);
    str_demo.iq_record.rcv_len = str_demo.iqPairNum * sizeof(IQ_TYPE);
    
#if DBG_STREAM_SEND
    int32_t buf_size = ONCE_POINT * sizeof(int16_t) * STREAM_NUMBER;

    str_demo.stream_rb = rb.create(buf_size);
    ASSERT(str_demo.stream_rb);
    str_demo.stream_rb2 = rb.create(buf_size);
    ASSERT(str_demo.stream_rb2);    
    str_demo.write_en = true;

    str_demo.stream_send_buf = (uint8_t *)malloc(buf_size);
    ASSERT(str_demo.stream_send_buf);

    uint8_t *parser_buf = (uint8_t *)malloc(256);
    ASSERT(parser_buf);

    binaryParser_init(&str_demo.stream_parser,
    formatRadio,
    256,
    parser_buf);
    binaryParser_init(&str_demo.stream_parser2,
    formatRadio,
    256,
    parser_buf);    

    eth.stream_send_set(demo_stream_send);
#endif    

    str_demo.attach = ATTACH_A_DEMODU; //ATTACH_A_DEMODU;

    str_demo.nco = nco_crcf_create(LIQUID_NCO);
    nco_crcf_set_phase(str_demo.nco, 0);

    float mod_index = 0.8f;
    float fc = 0.0f;
    liquid_ampmodem_type am_type = LIQUID_AMPMODEM_DSB;
    int suppressed_carrier = 0;

    str_demo.am.demod = ampmodem_create(mod_index, fc, am_type, suppressed_carrier);

    am_type = LIQUID_AMPMODEM_USB;
    str_demo.am.usb = ampmodem_create(mod_index, fc, am_type, suppressed_carrier);

    am_type = LIQUID_AMPMODEM_LSB;
    str_demo.am.lsb = ampmodem_create(mod_index, fc, am_type, suppressed_carrier);

    //第一级重采样从产生的速率要略高于音频速率，以保证音频流不会断
    //第二级重采样再来根据阈值进行抽取
    str_demo.rsp.current_audio_rate = AUDIO_RATE + AUDIO_OFFSET ;//+ 550;

    str_demo.mult = 16000;

    dcs_api_init(str_demo.rsp.current_audio_rate);
    // 2048
    uint32_t cdcss_len = dcs.request_len();
    // 16k
    str_demo.cdcss_buf = (float complex *)malloc(cdcss_len * sizeof(float complex));
    ASSERT(str_demo.cdcss_buf);
    // 48k
    str_demo.cdcss_rb = rb.create(cdcss_len * 3 * sizeof(float complex));

    pthread_rwlock_init(&str_demo.change_lock, NULL);
    pthread_rwlock_init(&str_demo.rsp_lock, NULL);
    pthread_rwlock_init(&str_demo.field_lock, NULL);


    fir.demodu_prepare();   

    return b_return;
}  
static void demo_sound_stream_ctl(struct ring_buffer *rb, fir_resample *cur_sample);
static bool demo_am(void)
{
    bool ret = false;
    if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)
    {
        for(uint16_t i = 0; i < str_demo.fir_out->len; i++)
        {
#if DEMODU_LESS_THREAD
            ampmodem_demodulate(str_demo.am.demod, str_demo.fir_out->buf[i], &str_demo.resample_in[i]);
#else
            ampmodem_demodulate(str_demo.am.demod, str_demo.demodu_in[i], &str_demo.resample_in[i]);
#endif
            str_demo.rsp.x[i] = str_demo.resample_in[i];
        }
#if DEMO_DISPLAY

#ifdef DIS_DEMODU
        fwrite(str_demo.resample_in, 4, str_demo.fir_out->len, fp_demodu);
#endif

#endif
        pthread_rwlock_unlock(&str_demo.change_lock);
        ret = true;
        str_demo.demodu_out_len = str_demo.fir_out->len;
    }

    return ret;
}
static bool demo_fm(void)
{
    bool ret = false;
    // static float bw = 0.00001f;
    // static float dc_val = 0.00001f;
    // static float par = 1 -  0.00001f;
    // printf("%d\n", __LINE__);
    if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)
    {
        for(uint16_t i = 0; i < str_demo.fir_out->len; i++)
        {
#if DEMODU_LESS_THREAD
            freqdem_demodulate(str_demo.fm.demod, str_demo.fir_out->buf[i], &str_demo.resample_in[i]);
#else
            freqdem_demodulate(str_demo.fm.demod, str_demo.demodu_in[i], &str_demo.resample_in[i]);
#endif

            // dc_val = bw * str_demo.resample_in[i] + par * dc_val;
            // str_demo.resample_in[i] -= dc_val;

            str_demo.rsp.x[i] = str_demo.resample_in[i];
        }

//         str_demo.fir_audio_out = fir.audio_filter(str_demo.rsp.x);
// #if DEMO_DISPLAY

// #ifdef DIS_DEMODU_FIR
//         for(uint32_t i = 0; i < str_demo.fir_audio_out->len; i++)
//         {
//             str_demo.resample_in[i] = crealf(str_demo.fir_audio_out->buf[i]);
//         }
//         fwrite(str_demo.resample_in, 4, str_demo.fir_audio_out->len, fp_demodu_fir);
// #endif

// #endif
#if DEMO_DISPLAY

#ifdef DIS_DEMODU
        fwrite(str_demo.resample_in, 4, str_demo.fir_out->len, fp_demodu);
#endif

#endif
        pthread_rwlock_unlock(&str_demo.change_lock);
        ret = true;
        str_demo.demodu_out_len = str_demo.fir_out->len;
    }
    // printf("%d\n", __LINE__);
    return ret;
}
static bool demo_cw(void)
{
    bool ret = false;
    if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)
    {
#if DEMODU_LESS_THREAD
        nco_crcf_mix_block_up(str_demo.nco,
        str_demo.fir_out->buf, str_demo.rsp.x, str_demo.fir_out->len);
#else
        nco_crcf_mix_block_up(str_demo.nco,
        str_demo.demodu_in, str_demo.rsp.x, str_demo.fir_out->len);
#endif

#if DEMO_DISPLAY

#ifdef DIS_DEMODU
        float val = 0;
        for(int i = 0; i < str_demo.fir_out->len; i++)
        {
            val = creal(str_demo.rsp.x[i]);
            fwrite(&val, 4, 1, fp_demodu);
        }
#endif

#endif
        pthread_rwlock_unlock(&str_demo.change_lock);
        ret = true;
        str_demo.demodu_out_len = str_demo.fir_out->len;
    }

    return ret;
}
static bool demo_lsb(void)
{
    bool ret = false;
    if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)
    {
#if DEMODU_LESS_THREAD
        fir.demodu_ssb(true, str_demo.fir_out->buf,
        str_demo.resample_in,
        str_demo.fir_out->len);
#else
        fir.demodu_ssb(true, str_demo.demodu_in,
        str_demo.resample_in,
        str_demo.fir_out->len);
#endif
        for(uint16_t i = 0; i < str_demo.fir_out->len; i++)
        {
            // ampmodem_demodulate(str_demo.am.lsb, str_demo.demodu_in[i], &str_demo.resample_in[i]);
            str_demo.rsp.x[i] = str_demo.resample_in[i];
        }
        pthread_rwlock_unlock(&str_demo.change_lock);

#if DEMO_DISPLAY

#ifdef DIS_DEMODU
        fwrite(str_demo.resample_in, 4, str_demo.fir_out->len, fp_demodu);
#endif

#endif
        ret = true;
        str_demo.demodu_out_len = str_demo.fir_out->len;
    }
    return ret;
}
static bool demo_usb(void)
{
    bool ret = false;
    if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)
    {
#if DEMODU_LESS_THREAD
        fir.demodu_ssb(false, str_demo.fir_out->buf,
        str_demo.resample_in,
        str_demo.fir_out->len);
#else
        fir.demodu_ssb(false, str_demo.demodu_in,
        str_demo.resample_in,
        str_demo.fir_out->len);
#endif
        for(uint16_t i = 0; i < str_demo.fir_out->len; i++)
        {
            // ampmodem_demodulate(str_demo.am.usb, str_demo.demodu_in[i], &str_demo.resample_in[i]);
            str_demo.rsp.x[i] = str_demo.resample_in[i];
        }
        pthread_rwlock_unlock(&str_demo.change_lock);

#if DEMO_DISPLAY

#ifdef DIS_DEMODU
        fwrite(str_demo.resample_in, 4, str_demo.fir_out->len, fp_demodu);
#endif

#endif
        ret = true;
        str_demo.demodu_out_len = str_demo.fir_out->len;
    }

    return ret;
}
static bool demo_iq(void)
{
    bool ret = false;
    if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)
    {
#if DEMODU_LESS_THREAD
        memcpy(str_demo.rsp.x, str_demo.fir_out->buf, str_demo.fir_out->len * sizeof(float complex));
#else        
        memcpy(str_demo.rsp.x, str_demo.demodu_in, str_demo.fir_out->len * sizeof(float complex));
#endif        
#if DEMO_DISPLAY

#ifdef DIS_DEMODU
        float val = 0;
        for(int i = 0; i < str_demo.fir_out->len; i++)
        {
            val = creal(str_demo.demodu_in[i]);
            fwrite(&val, 4, 1, fp_demodu);  
        }
#endif 

#endif        
        pthread_rwlock_unlock(&str_demo.change_lock);
        ret = true;
        str_demo.demodu_out_len = str_demo.fir_out->len;
    }

    return ret;
}

static bool demo_demodulate(void)
{

#if !DEMODU_LESS_THREAD
    rb.read(str_demo.demodu_rb, str_demo.fir_out->len * sizeof(float complex),
            (uint8_t *)str_demo.demodu_in);
#endif
    switch (str_demo.en_type) {
    case EN_AM: return demo_am();
    case EN_FM: return demo_fm();
    case EN_USB: return demo_usb();
    case EN_LSB: return demo_lsb();
    case EN_CW: return demo_cw();
    case EN_IQ: return demo_iq();
    default: return false;
    }
}
static void * thread_audio(void *parameter);
static bool demo_levsql_mute_ctdcss(void)
{
    bool ret = true;

    if(str_demo.sql.set.is_on)
    {
        pthread_rwlock_wrlock(&str_demo.field_lock);
        if(str_demo.current_field < str_demo.sql.set.lev)
        {
            ret = false;
        }
        pthread_rwlock_unlock(&str_demo.field_lock);
    }

    return ret;
}
static void demo_resample(void)
{
    unsigned int num_written = 0;
    float complex *rsp_buf = str_demo.rsp.y;


    bool levsql_mute = demo_levsql_mute_ctdcss();
    if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)
    {       
        msresamp_crcf_execute(str_demo.rsp.q, 
        str_demo.rsp.x,str_demo.demodu_out_len, str_demo.rsp.y,&num_written);

        // log_debug("rsp in = %d, out = %d\n", str_demo.demodu_out_len, num_written);

        // resample.exec(str_demo.rsp.x,str_demo.demodu_out_len, str_demo.rsp.y,&num_written, 
        // str_demo.rsp_ratio);
        if(((str_demo.ctdcss_analyze & CS_CDC) ||
        (str_demo.ctdcss_sql.type == CS_CDC)) && levsql_mute)
        {
            rb.write(str_demo.cdcss_rb, num_written * sizeof(float complex),
            (uint8_t *)str_demo.rsp.y);
            while(rb.read(str_demo.cdcss_rb, dcs.request_len() * sizeof(float complex),
            str_demo.cdcss_buf))
            {
                dcs.exec(str_demo.cdcss_buf);
            }
        }

        pthread_rwlock_unlock(&str_demo.change_lock);     
    }

    rsp_buf = str_demo.rsp.y;

  
#if DEMO_DISPLAY
    for(uint16_t i = 0; i < num_written; i++)
    {
        str_demo.resample_in[i] = crealf(str_demo.rsp.y[i]);
    }

#ifdef DIS_RESAMPLE_WAV
    sf_write_float(sf_resample, str_demo.resample_in, num_written);
#elif defined(DIS_RESAMPLE_ASCII)
    for(uint16_t i = 0; i < num_written; i++)
    {
        fprintf(fp_resample, "%f,", str_demo.resample_in[i]);
    }
#elif defined(DIS_RESAMPLE_RAW) 
    fwrite(str_demo.resample_in,4,num_written,fp_resample);   
#endif 

#endif     
#if DEMO_DISPLAY

#ifdef DIS_DEMODU_FIR
    for(uint32_t i = 0; i < num_written; i++)
    {
        str_demo.resample_in[i] = crealf(rsp_buf[i]);       
    } 
    if(fp_demodu_fir)
    {
        fwrite(str_demo.resample_in, 4, num_written, fp_demodu_fir);        
    }     
#endif

#endif 

    float complex *buf = rsp_buf;
    uint16_t buf_len = num_written;   
    bool    finished = false;
    bool    enable_audio_sql = false;

#if USE_AUDIO_SQUELCH 
    if((str_demo.use_audio_sql == true) &&
     (str_demo.use_sound_mute == false))
    {
        if((str_demo.sql.set.is_on == false) ||
           ((str_demo.sql.set.is_on == true) &&
           (str_demo.audio_force_play == false)))
           {
               enable_audio_sql = true;
           }
    }

    if(enable_audio_sql == true)
    {
        audio_sql.push(buf, buf_len);
    }
#endif    
    do
    {
#if USE_AUDIO_SQUELCH 
        if(enable_audio_sql == true)
        {
            finished = false;

            val_t val = audio_sql.squelch(NULL, 3400);
        
            if(val.finished)
            {
                finished = true;
                buf = val.out_buf;
                buf_len = val.out_size;
            }
        }       
        else 
        {
            finished = true;
        }
#else 
        finished = true;        
#endif        
                
        if(finished == true)
        {
            if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)
            {
                str_demo.fir_audio_out = fir.audio_filter(buf, buf_len);

                if((str_demo.ctdcss_analyze & CS_CTC) && levsql_mute)
                {
                    rb.write(str_demo.ctcss_rb, str_demo.fir_audio_out->len * sizeof(float complex),
                    (uint8_t *)buf);
                    if(rb.read(str_demo.ctcss_rb, ctcss.request_cpl_len() * sizeof(float complex),
                    str_demo.ctcss_buf))
                    {
                        ctcss.filter(str_demo.ctcss_buf);
                        uint32_t fft_len;
                        ctcss.fft(str_demo.ctcss_buf, &fft_len);
                        ctcss.exec(str_demo.rsp.current_audio_rate);
                    }
                }

                switch(str_demo.ctdcss_sql.type)
                {
                    case CS_CTC:
                    {
                        if(!str_demo.use_sound_mute)
                        {
                            ctcss.sql_rate(str_demo.rsp.current_audio_rate);
                            for(int i = 0; i < str_demo.fir_audio_out->len; i++)
                            {
                                str_demo.ctcss_silence = ctcss.sql_mute(crealf(buf[i]));
                            }
                        }
                    }break;
                    case CS_CDC:
                    {
                        if(!str_demo.use_sound_mute)
                        {
                            str_demo.ctcss_silence = dcs.sql_mute();
                        }
                    }break;
                    default:
                    {
                        str_demo.ctcss_silence = false;
                    }break;
                }


            #if RECORD_AUDIO_RAW
                for(int i = 0; i < str_demo.fir_audio_out->len; i++)
                {
                    float in = crealf(str_demo.fir_audio_out->buf[i]);
                    fwrite(&in, sizeof(float), 
                    1, fp_audio_raw);
                }
            #endif                

                if(str_demo.use_audio_agc == true)
                {
            #ifdef DIS_DEMODU_FE_AGC
                    for(uint16_t i = 0; i < str_demo.demodu_out_len; i++)
                    {
                        float in = crealf(str_demo.fir_audio_out->buf[i]);
                        fwrite(&in, sizeof(float), 
                        1, fe_agc_in);
                    }
            #endif        
                    if(str_demo.use_audio_agc == true)
                    {   
                        agc.exec(str_demo.fir_audio_out->buf, str_demo.fir_audio_out->buf, 
                        str_demo.fir_audio_out->len);
                    }


            #ifdef DIS_DEMODU_FE_AGC
                    for(uint16_t i = 0; i < str_demo.demodu_out_len; i++)
                    {
                        float in = crealf(str_demo.fir_audio_out->buf[i]);
                        fwrite(&in, sizeof(float), 
                        1, fe_agc_out);
                    }
            #endif        
                }                 
                for(uint32_t i = 0; i < str_demo.fir_audio_out->len; i++)
                {
                    str_demo.audio_buf[i] = crealf(str_demo.fir_audio_out->buf[i]) * str_demo.mult;
                    if(crealf(str_demo.fir_audio_out->buf[i]) * str_demo.mult > 32700)
                    {
                        log_warn("audio data overflow : %f\n", crealf(str_demo.fir_audio_out->buf[i]));
                    }
                }
                rb.write(str_demo.audio_rb, str_demo.fir_audio_out->len * sizeof(int16_t),
                (uint8_t *)str_demo.audio_buf);
                
                pthread_rwlock_unlock(&str_demo.change_lock);   
            }

            static uint16_t audio_cnt = 0;

            audio_cnt += str_demo.fir_audio_out->len;

            uint8_t trigger_cnt = audio_cnt / ONCE_POINT;
            if(trigger_cnt)
            {
                for(uint8_t i = 0; i < trigger_cnt; i++)
                {
#if DEMODU_LESS_THREAD    
                    thread_audio(NULL);                
#else
                    if(sem_post(&str_demo.audio_trigger) != 0)
                    {
                        ERR("sem post error!\n");
                    }
#endif              
                        
                }
                demo_sound_stream_ctl(str_demo.wave_rb, &str_demo.rsp);  
                audio_cnt = audio_cnt % ONCE_POINT;
            }
        }
#if !USE_AUDIO_SQUELCH
        finished = false;
#endif        
        if(enable_audio_sql == false)
        {
            finished = false;
        }
    }while(finished == true);   
   
}

#if DEMODU_LESS_THREAD
static void demo_record_clear(demo_record_t *record);
static void *thread_data(void *parameter)
{
    dmaData         str_dma;
    IQ_TYPE         *iq_buf;
#if TIME_DEBUG
    struct timeval start;
    struct timeval end;
    gettimeofday(&start, NULL);
    uint16_t time_dis = 0;
    unsigned long timer = 0;
    unsigned long timer1 = 0;
#endif

    while(1)
    {
        //get iq data from dma
#if TIME_DEBUG        
        gettimeofday(&start, NULL);
#endif

#if __SIZEOF_POINTER__ == 4         
        if(sem_wait(axidma.once(false)) != 0)
        {
            ERR("demo sem wait error!\n");
        }
#endif       

#if TIME_DEBUG
        gettimeofday(&end, NULL);
        timer += (1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec);
        if(++time_dis >= TIME_TRIGGER)
        {
            DEBUG("t %lu\n", timer / time_dis);
            timer = 0;
        }
        gettimeofday(&start, NULL);
#endif        
        
        str_dma = axidma.buf_get(false);
        if(str_dma.pbuf == NULL)
        {
            continue;
        }
        if(rfBoard.has_locked(true) == false)
        {
            continue;
        }
        iq_buf = (IQ_TYPE *)str_dma.pbuf;   
   
        if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)   
        {
            if((str_demo.iq_record.is_running == true) &&
               (str_demo.iq_record.is_saving == false) &&
               (str_demo.iq_record.is_timeout == false) &&
               (str_demo.iq_record.is_exit == false))
            {
                if(rb.write(str_demo.iq_record.rb, 
                str_demo.iqPairNum * sizeof(IQ_TYPE),
                (uint8_t *)iq_buf) == true)
                {
                    if(sem_post(&str_demo.iq_record.trigger) != 0)
                    {
                        ERR("sem post error!\n");
                    }
                }
                else
                {
                    str_demo.iq_record.is_timeout = true;
                    ERR("iq consumers' speed is slower than producer!\n"); 
                }               
            } 
            pthread_rwlock_unlock(&str_demo.change_lock);
        }

        /**** do fir ****/
        fir.int2_float(iq_buf, str_demo.wave_source, str_demo.iqPairNum); 
        for(uint16_t i = 0; i < str_demo.out_frame; i++)
        {
            str_demo.fir_in[i] = str_demo.wave_source[2*i];
            str_demo.fir_in[i + str_demo.out_frame] = str_demo.wave_source[2*i + 1];
        } 
        //doing fir
        if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)
        {
            str_demo.fir_out = fir.kaiser_filter(str_demo.fir_in);                       
            pthread_rwlock_unlock(&str_demo.change_lock);
        }
        if((str_demo.is_changing == true) || (!str_demo.fir_out)) 
        {
            continue;
        }  
        //trigger field
        rb.write(str_demo.field_rb, 
        str_demo.fir_out->len * sizeof(float complex), 
        (uint8_t *)str_demo.fir_out->buf); 
        if(sem_post(&str_demo.field_trigger) != 0)
        {
            ERR("sem post error!\n");
        } 
        /**** do fir end****/

        /**** do demodulation ***/
        if((str_demo.attach == ATTACH_A_DEMODU) ||
           (str_demo.attach == ATTACH_D_DEMODU))
           {
                if((demo_demodulate() == true) &&
                (str_demo.is_audio_running == true) &&
                (str_demo.is_changing == false))
                {
                    demo_resample();
                } 
           }
        /**** do demodulation  end***/  
#if TIME_DEBUG
        gettimeofday(&end, NULL);
        timer1 += (1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec);
        if(time_dis >= TIME_TRIGGER)
        {
            DEBUG("h %lu\n", timer1 / time_dis);
            timer1 = 0;
            time_dis = 0;
        }        
#endif                                          
    }

    return (void *)0;
}
#else
static void demo_record_clear(demo_record_t *record);
static void *thread_data(void *parameter)
{
    dmaData         str_dma;
    IQ_TYPE         *iq_buf;
#if TIME_DEBUG
    struct timeval start;
    struct timeval end;
    gettimeofday(&start, NULL);
    uint16_t time_dis = 0;
#endif

    while(1)
    {
        //get iq data from dma
#if __SIZEOF_POINTER__ == 4         
        if(sem_wait(axidma.once(false)) != 0)
        {
            ERR("demo sem wait error!\n");
        }
#endif        
        str_dma = axidma.buf_get(false);
        if(str_dma.pbuf == NULL)
        {
            continue;
        }         
        iq_buf = (IQ_TYPE *)str_dma.pbuf;   
   
        if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)   
        {
            rb.write(str_demo.fir_rb, 
            str_demo.iqPairNum * sizeof(IQ_TYPE),
            (uint8_t *)iq_buf);
    #if TIME_DEBUG
            // gettimeofday(&end, NULL);
            // if(++time_dis >= TIME_TRIGGER)
            // {
            //     time_dis = 0;
            //     unsigned long timer = 1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec;
            //     DEBUG("t %lu\n", timer); 
            // }
            // start = end;
    #endif
            if(sem_post(&str_demo.fir_trigger) != 0)
            {
                ERR("sem post error!\n");
            }

            if((str_demo.iq_record.is_running == true) &&
               (str_demo.iq_record.is_saving == false))
            {
#if USE_THREAD_RECORD                 
                if(rb.write(str_demo.iq_record.rb, 
                str_demo.iqPairNum * sizeof(IQ_TYPE),
                (uint8_t *)iq_buf) == true)
                {
                    if(sem_post(&str_demo.iq_record.trigger) != 0)
                    {
                        ERR("sem post error!\n");
                    }
                }
                else
                {
                    ERR("iq consumers' speed is slower than producer!\n"); 
                }
#else
                if(config.have_sdcard() == false)
                {
                    str_demo.iq_record.status = -1;
                    DEBUG("don't have sd card!\n");
                    demo_record_clear(&str_demo.iq_record);
                }
                if((str_demo.iq_record.status = file_record.write(
                str_demo.iq_record.obj, 
                (uint8_t *)iq_buf,
                str_demo.iq_record.rcv_len)) != 0)
                {
                    demo_record_clear(&str_demo.iq_record);
                }
#endif                
            } 
            pthread_rwlock_unlock(&str_demo.change_lock);
        }
    }

    return (void *)0;
} 
#endif
static void demo_play_trigger(void)
{
#if USE_AUDIO_TRIGGER    
    if(str_demo.play_delay != RING_BUFFER_SIZE)
    {
        if(++str_demo.play_delay >= RING_BUFFER_SIZE)
        {
            str_demo.play_delay = RING_BUFFER_SIZE;
            INFO("start play!\n");
            if(sem_post(&str_demo.playback) != 0)
            {
                ERR("sem post error!\n");
            }
        }
    }
#endif    
}
static uint32_t field_stable_th_get(void)
{
    float trigger_time = (1000.0f / str_demo.iq_record.rate) * IQ_FRAME_COUNT;
    float th = 50.0 / trigger_time;
    uint32_t ret = th;
    if(th != (int)th){
        ret += 1;
    }
    return ret;
}
static void *thread_field(void *parameter)
{  
    // if(nice(-17) == -1)
    // {
    //     perror("can not set nice:");
    //     assert(0);
    // }
    uint32_t field_stable_cnt = 0;
    while(1)
    {
        if(sem_wait(&str_demo.field_trigger) != 0)
        {
        }

        rb.read(str_demo.field_rb, str_demo.fir_out->len * sizeof(float complex),
                (uint8_t *)str_demo.field_in);

        pthread_rwlock_wrlock(&str_demo.field_lock);
        str_demo.current_field = field.exec(str_demo.field_in, str_demo.fir_out->len); 
        cal.rx_demo_channel(&str_demo.current_field);
        pthread_rwlock_unlock(&str_demo.field_lock);

        str_demo.field_freq = field.freq_get(str_demo.current_field);

        

        if(str_demo.attach != ATTACH_FIELD)
        {
            if(str_demo.use_sound_mute == false)
            {
                if(str_demo.sql.set.is_on == true)
                {
                    if((str_demo.current_field >= str_demo.sql.set.lev) &&
                       (++field_stable_cnt >= field_stable_th_get()))
                    {
                        if(str_demo.current_field >= (str_demo.sql.set.lev + 20))
                        {
                            str_demo.audio_force_play = true;
                        }
                        else 
                        {
                            str_demo.audio_force_play = false;
                        }
                        str_demo.sql.is_silence = str_demo.ctcss_silence;
                    }
                    else 
                    {
                        if(str_demo.current_field < str_demo.sql.set.lev){
                            field_stable_cnt = 0;
                        }
                        
                        str_demo.sql.is_silence = true;
                        str_demo.audio_force_play = false;
                    }
                }
                else 
                {
                    str_demo.sql.is_silence = str_demo.ctcss_silence;
                    str_demo.audio_force_play = false;
                }
            }
            else 
            {
                str_demo.sql.is_silence = true;
            }
        }  
        else 
        {
            str_demo.sql.is_silence = false;
        }             
    }
    return (void *)0;
}
static void thread_source(void)
{     
    struct source_gen *source = field.generate_sin_wave(str_demo.field_freq);
    fir.float2_int(source->audio_source, str_demo.out_buf, source->len);
#if DEMO_DISPLAY               
    #ifdef DIS_FIELD_RESAMPLE
        for(uint16_t i = 0; i < source->len / 2; i++)
        {
            fwrite(&source->audio_source[2 * i],4,1,fp_field_rsp);   
            fwrite(&str_demo.out_buf[2 * i],4,1,fp_field_rsp_d);  
        }
    #endif
#else

    rb.write(str_demo.wave_rb, source->len * sizeof(IQ_TYPE),(uint8_t *)str_demo.out_buf);
    demo_sound_stream_ctl(str_demo.wave_rb, str_demo.field_audio_rsp);         
    str_demo.field_audio_rsp->is_reset = false;        
    demo_play_trigger();
#endif
}
#if (!DEMODU_LESS_THREAD)
static void *thread_fir(void *parameter)
{
    // if(nice(-19) == -1)
    // {
    //     perror("can not set nice:");
    //     assert(0);
    // }    
    while(1)
    {
        if(sem_wait(&str_demo.fir_trigger) != 0)
        {
        }
        rb.read(str_demo.fir_rb, str_demo.iqPairNum * sizeof(IQ_TYPE),
                    (uint8_t *)str_demo.fir_buf_demo);    
        //convert to complex
        fir.int2_float(str_demo.fir_buf_demo, str_demo.wave_source, str_demo.iqPairNum);  
    #if DEMO_DISPLAY

    #ifdef DIS_SOURCE
        for(uint16_t i = 0; i < str_demo.iqPairNum / 2; i++)
        {
            fwrite(&str_demo.wave_source[2 * i],4,1,fp_source_sin);
            fwrite(&str_demo.wave_source[2 * i + 1],4,1,fp_source_cos);
        }
    #endif

    #endif   
    #ifdef USE_NE10
        for(uint16_t i = 0; i < str_demo.out_frame; i++)
        {
            str_demo.fir_in[i] = str_demo.wave_source[2*i];
            str_demo.fir_in[i + str_demo.out_frame] = str_demo.wave_source[2*i + 1];
        }
        //doing fir
        if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)
        {
            str_demo.fir_out = fir.kaiser_filter(str_demo.fir_in);            
            pthread_rwlock_unlock(&str_demo.change_lock);  
        }
    #else
        for(uint16_t i = 0; i < str_demo.out_frame; i++)
        {
            str_demo.fir_in[i] = str_demo.wave_source[2*i] + str_demo.wave_source[2*i + 1]*I;
        }
        //doing fir
        if(pthread_rwlock_tryrdlock(&str_demo.change_lock) == 0)
        {
            str_demo.fir_out = fir.kaiser_filter(str_demo.fir_in);            
            pthread_rwlock_unlock(&str_demo.change_lock);  
        }
    #endif 
        if(str_demo.is_changing == true) 
        {
            continue;
        }

        if(str_demo.is_demo_running == true)
        {
            rb.write(str_demo.demodu_rb, 
            str_demo.fir_out->len * sizeof(float complex), 
            (uint8_t *)str_demo.fir_out->buf); 
        }   
  
        rb.write(str_demo.field_rb, 
        str_demo.fir_out->len * sizeof(float complex), 
        (uint8_t *)str_demo.fir_out->buf);         

        if(str_demo.is_demo_running == true)
        {
            if(sem_post(&str_demo.demo_trigger) != 0)
            {
                ERR("sem post error!\n");
            }
        }

        if(sem_post(&str_demo.field_trigger) != 0)
        {
            ERR("sem post error!\n");
        }    
    }
   
}
#endif
static void * thread_demo(void *parameter)
{
#if TIME_DEBUG
    uint16_t time_dis = 0;
    struct timeval start;
    struct timeval end;
#endif
    // if(nice(-18) == -1)
    // {
    //     perror("can not set nice:");
    // }
    while(1)
    {
        if(sem_wait(&str_demo.demo_trigger) != 0)
        {
        }        
    #if TIME_DEBUG
        // if(++time_dis >= TIME_TRIGGER)
        // {
        //     gettimeofday(&start, NULL);
        // }
    #endif
        demo_demodulate();
        if((str_demo.is_audio_running == true) &&
        (str_demo.is_changing == false))
        {
            demo_resample();
        }
    #if TIME_DEBUG
        // if(++time_dis >= TIME_TRIGGER)
        // {
        //     time_dis = 0;
        //     gettimeofday(&end, NULL);
        //     unsigned long timer = 1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec;
        //     start = end;
        //     printf("d %lu\n", timer);
        // }
    #endif
    }

    return (void *)0;
}
#if DBG_STREAM_SEND && (!STREAM_PROTOCOL_ETH)
int sendbyte(uint8_t onebyte)
{
    write(STDOUT_FILENO, &onebyte, 1);
    return 0;
}
#endif
#if DBG_STREAM_SEND
static int demo_stream_send(void)
{
    int ret = 0;
    if(str_demo.write_en == false)
    {
        int32_t buf_size = ONCE_POINT * sizeof(int16_t) * STREAM_NUMBER;
        int32_t timestamp = 0;
        uint8_t sdr_binary_type = SDR_BINARY_BB;

        rb.read(str_demo.stream_rb, buf_size, str_demo.stream_send_buf);

        ret = sendLongPacket(&str_demo.stream_parser,
        LONGPKT_SDR_BINARY, 3,
        &timestamp, 4,
        &sdr_binary_type, 1,
        str_demo.stream_send_buf, buf_size);

        rb.read(str_demo.stream_rb2, buf_size, str_demo.stream_send_buf);

        sdr_binary_type = SDR_BINARY_IQ;
        ret = sendLongPacket(&str_demo.stream_parser2,
        LONGPKT_SDR_BINARY, 3,
        &timestamp, 4,
        &sdr_binary_type, 1,
        str_demo.stream_send_buf, buf_size);

        str_demo.write_en = true;
    }

    return ret;
}
#endif

#if DEMODU_LESS_THREAD
static int16_t left[ONCE_POINT];
static int16_t right[ONCE_POINT];
static int16_t low_band[ONCE_POINT / 2];
static int16_t high_band[ONCE_POINT / 2];
static int16_t low_out[ONCE_POINT / 2];
static int16_t high_out[ONCE_POINT / 2];
static int32_t filter_state1[6], filter_state2[6];
static int32_t synth_state1[6], synth_state2[6];
struct timeval audio_start;
struct timeval audio_end;
static uint16_t audio_time_dis = 0;
static unsigned long audio_timer = 0;
#endif
static void * thread_audio(void *parameter)
{
#if !DEMODU_LESS_THREAD    
    int16_t left[ONCE_POINT];
    int16_t right[ONCE_POINT];
    int16_t low_band[ONCE_POINT / 2];
    int16_t high_band[ONCE_POINT / 2];
    int16_t low_out[ONCE_POINT / 2];
    int16_t high_out[ONCE_POINT / 2];
    int32_t filter_state1[6], filter_state2[6];
    int32_t synth_state1[6], synth_state2[6];

    memset(filter_state1, 0, sizeof(filter_state1));
    memset(filter_state2, 0, sizeof(filter_state1));
    memset(synth_state1, 0, sizeof(synth_state1));
    memset(synth_state2, 0, sizeof(synth_state1));


    while(1)
    {
        if(sem_wait(&str_demo.audio_trigger) != 0)
        {
        }     
#endif                   
        
        rb.read(str_demo.audio_rb, ONCE_POINT * sizeof(int16_t), (uint8_t *)left);
        memcpy(right, left, sizeof(int16_t) * ONCE_POINT);
#ifdef DIS_AGC
        if(fp_agc_in && fp_agc_out)
        fwrite(left, sizeof(int16_t), 
        ONCE_POINT, fp_agc_in);
#endif
#if DBG_STREAM_SEND
        if((str_demo.write_en) &&
        (rb.write(str_demo.stream_rb2, ONCE_POINT * sizeof(int16_t), (uint8_t *)left) == false))
        {

        }
#endif         
#ifdef DIS_AGC
        if(fp_agc_in && fp_agc_out)
        fwrite(left, sizeof(int16_t), 
        ONCE_POINT, fp_agc_out);
#endif         

        if((str_demo.use_nc == true) &&
           (str_demo.en_type != EN_CW))
        {
            WebRtcSpl_AnalysisQMF(left, ONCE_POINT,
            low_band, high_band,
            filter_state1, filter_state2);

            if(!WebRtcNs_Process(str_demo.audio_ns, 
            low_band, high_band, 
            low_out, high_out))
            {
                WebRtcSpl_SynthesisQMF(low_out, high_out,
                ONCE_POINT / 2 ,
                left, 
                synth_state1, synth_state2);
                memcpy(right, left, sizeof(int16_t) * ONCE_POINT);
            }
            else 
            {
                ERR("WebRtcNs_Process failed\n");
            }
        }
 #ifdef DIS_NC
        if(fp_nc_out)
        fwrite(left, sizeof(int16_t), 
        ONCE_POINT, fp_nc_out);
 #endif              
        
        for(uint16_t i = 0; i < ONCE_POINT; i++)
        {
            str_demo.out_buf[2 * i] = (uint32_t)left[i] << 16;
            str_demo.out_buf[2 * i + 1] = str_demo.out_buf[2 * i];
        }
#if DBG_STREAM_SEND
        if((str_demo.write_en) &&
        (rb.write(str_demo.stream_rb, ONCE_POINT * sizeof(int16_t), (uint8_t *)left) == false))
        {
            str_demo.write_en = false;
            #if !STREAM_PROTOCOL_ETH
            engine.separate_thread(demo_stream_send);
            #endif
        }
#endif        
        if(str_demo.attach == ATTACH_A_DEMODU || \
           str_demo.attach == ATTACH_D_DEMODU)
        {
            // gettimeofday(&audio_end, NULL);
            // audio_timer += (1000000 * (audio_end.tv_sec - audio_start.tv_sec) + audio_end.tv_usec - audio_start.tv_usec);
            // if(++audio_time_dis >= TIME_TRIGGER)
            // {
            //     DEBUG("audio g: %lu\n", audio_timer / audio_time_dis);
            //     audio_timer = 0;
            //     audio_time_dis = 0;
            // }            
            // audio_start = audio_end;
            rb.write(str_demo.wave_rb, ONCE_POINT * sizeof(IQ_TYPE) * 2,(uint8_t *)str_demo.out_buf);         

            demo_play_trigger();
        }

        if((str_demo.audio_record.is_running == true) && 
            (str_demo.audio_record.is_saving == false) &&
            (str_demo.audio_record.is_timeout == false) &&
            (str_demo.audio_record.is_exit == false))
        {
#if USE_THREAD_RECORD                
            if(rb.write(str_demo.audio_record.rb, sizeof(left), left) == true)
            {
                if(!demo.is_silence())
                {
                    rb.write(str_demo.audio_record.rb_sql, sizeof(left), left);
                }                
                sem_post(&str_demo.audio_record.trigger);
            }
            else
            {
                str_demo.audio_record.is_timeout = true;
                ERR("audio consumers' speed is slower than producer!\n"); 
            }
#else
            if(config.have_sdcard() == false)
            {
                str_demo.audio_record.status = -1;
                DEBUG("don't have sd card!\n");
                demo_record_clear(&str_demo.audio_record);
            }
            if((str_demo.audio_record.status = file_record.write(
            str_demo.audio_record.obj, 
            (uint8_t *)left,
            str_demo.audio_record.rcv_len)) != 0)
            {
                demo_record_clear(&str_demo.audio_record);
            }                
#endif                
        }
#if !DEMODU_LESS_THREAD    
    }
#endif    

    return (void *)0;
}
static void demo_sound_stream_ctl(struct ring_buffer *rb_in, fir_resample *cur_sample)
{
   int32_t cur_times = rb.contents_size(rb_in) / (sizeof(IQ_TYPE) * ADUIO_SOURCE_LEN);
   cur_times -= cur_sample->frame_times;

    // log_debug("current times = %d, str_demo.rsp.current_audio_rate = %d\n", 
    // cur_times, str_demo.rsp.current_audio_rate);

    if((str_demo.attach < ATTACH_D_DEMODU) &&
          (cur_times > 5)){
        uint8_t read_tmp[FAKE_BUF_SIZE];
        rb.read(rb_in, FAKE_BUF_SIZE, read_tmp);

        log_debug("========> drop one frame!\n");
    }
}
static void * thread_play(void *parameter)
{
    audio.playback_open();
#if USE_AUDIO_TRIGGER    
    if(sem_wait(&str_demo.playback) != 0)
    {
    }
#endif      
    uint16_t frame_count = ADUIO_SOURCE_LEN / 2;
    
#if TIME_DEBUG
    uint16_t time_dis = 0;
    struct timeval start;
    struct timeval end;
#endif    
    bool ret = true;
    audio.play_fill();
    while(1)
    {
        ret = rb.read(str_demo.wave_rb, ADUIO_SOURCE_LEN * sizeof(IQ_TYPE),
                (uint8_t *)str_demo.fake_buf);
        // if(ret == false){
        //     log_debug("------------can't read audio from rb-----------------\n");
        // }
    #if TIME_DEBUG
        if(++time_dis >= TIME_TRIGGER)
        {
            gettimeofday(&start, NULL);
        }
    #endif 
        if((str_demo.sql.is_silence == true) || (ret == false) ||
          (str_demo.is_changing == true))
        {
            memset(str_demo.fake_buf, 0, sizeof(IQ_TYPE) * ADUIO_SOURCE_LEN);
            pm.hit_custom_down(false);
            str_demo.sql.is_speaker_on = false;
        }    
        else 
        {
            audio.vol_control((IQ_TYPE *)str_demo.fake_buf);
            pm.hit_custom_down(true);
            str_demo.sql.is_speaker_on = true;
        }
        // usleep(9800);
        if(!audio.play(str_demo.fake_buf, frame_count))
        {
            rb.flush(str_demo.wave_rb, str_demo.wave_rb->size, NULL);
        }
        if(str_demo.sound_cancel == true)
        {
            
            goto quick_exit;
        }  
    #if TIME_DEBUG
        // if(time_dis >= TIME_TRIGGER)
        // {
        //     time_dis = 0;
        //     gettimeofday(&end, NULL);
        //     unsigned long timer = 1000000 * (end.tv_sec - start.tv_sec) + end.tv_usec - start.tv_usec;
        //     printf("p:%lu,\n", timer);
        // }
    #endif  
    }
quick_exit:
    audio.waiting_complete();
    str_demo.sound_cancel = false;
    DEBUG("sound thread exit\n");
    return (void *)0;
}
static void demo_state_clear(void)
{
#if !DEMODU_LESS_THREAD    
    rb.flush(str_demo.fir_rb, str_demo.fir_rb->size, NULL);
    rb.flush(str_demo.demodu_rb, str_demo.demodu_rb->size, NULL);
#endif    
    rb.flush(str_demo.wave_rb, rb.contents_size(str_demo.wave_rb), NULL);
    rb.flush(str_demo.field_rb, rb.contents_size(str_demo.field_rb), NULL);
}
static void demo_record_mem_alloc(void) {
    int malloc_size = str_demo.iqPairNum * sizeof(IQ_TYPE);

    if (!str_demo.audio_record.rb) {
        // 156.25k     
        str_demo.audio_record.rb = rb.create(malloc_size * RING_BUFFER_SIZE);
        ASSERT(str_demo.audio_record.rb);
    }

    if (!str_demo.audio_record.rb_sql) {
        // 156.25k
        str_demo.audio_record.rb_sql = rb.create(malloc_size * RING_BUFFER_SIZE);
        ASSERT(str_demo.audio_record.rb_sql);
    }

    if (!str_demo.iq_record.rb) {
        // 184M    
        str_demo.iq_record.rb = rb.create(malloc_size * 200 * 60);
        ASSERT(str_demo.iq_record.rb);
    }
}
static void demo_mem_alloc(void) {
    
}

static void demo_record_mem_free(void) {
    rb.destory(str_demo.audio_record.rb);
    rb.destory(str_demo.audio_record.rb_sql);
    rb.destory(str_demo.iq_record.rb);

    str_demo.audio_record.rb = NULL;
    str_demo.audio_record.rb_sql = NULL;
    str_demo.iq_record.rb = NULL;
}
static void demo_mem_free(void) {

}
static void demo_start(void)
{
    INFO("\n");
    if(str_demo.is_data_running == false)
    {
        audio.wave_file_stop();
        demo_mem_alloc();

        fir.out_bw(0);
        str_demo.is_data_running = true;    

        axidma.period_set(false, IQ_FRAME_COUNT * 2);
        fpga.demodulate_channel(DEMO_THROUGH);
    
        INFO("waiting semaphore\n");
#if __SIZEOF_POINTER__ == 4
        // if(sem_wait(axidma.thread_sem(false)) != 0)
        // {
        //     ERR("sem wait error!\n");
        // }
#endif      
        INFO("waiting semaphore done\n");

        pthread_attr_t  attr;

        attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO - 3);
        if(pthread_create(&t_data,&attr,thread_data,NULL) != 0)
        {
            ERR("create data thread error -> %s\n", errorGet(errno));
        }
        #if (!DEMODU_LESS_THREAD) 
        attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO - 3);
        if(pthread_create(&t_fir,&attr,thread_fir,NULL) != 0)
        {
            ERR("create data thread error -> %s\n", errorGet(errno));
        }
        #endif      
        attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO - 6);      
        if(pthread_create(&t_field,&attr,thread_field,NULL) != 0)
        {
            ERR("create field thread error -> %s\n", errorGet(errno));
        } 

     demo.demodulate(str_demo.en_type);
     demo.audio_attach_set(str_demo.attach);
#if DEMO_DISPLAY

#ifdef DIS_FIR
    fp_fir_i = fopen(FILE_NAME_FIR_I, "w");
    ASSERT(fp_fir_i);
    fp_fir_q = fopen(FILE_NAME_FIR_Q, "w");
    ASSERT(fp_fir_q);    
#endif  

#ifdef DIS_DEMODU
    fp_demodu = fopen(FILE_NAME_DEMODU, "w");
    ASSERT(fp_demodu);
#endif   

#ifdef DIS_DEMODU_FIR
    fp_demodu_fir = fopen(FILE_NAME_DEMODU_FIR, "w");
    ASSERT(fp_demodu_fir);
#endif    

#ifdef DIS_RESAMPLE_WAV
    SF_INFO resample = {
        .samplerate = AUDIO_RATE,
        .channels = 1,
        .format = SF_FORMAT_WAV | SF_FORMAT_FLOAT
    };
    sf_resample = sf_open(FILE_NAME_RESAMPLE, SFM_WRITE, &resample);
    ASSERT(sf_resample);
#elif defined(DIS_RESAMPLE_ASCII) || defined(DIS_RESAMPLE_RAW)
    fp_resample = fopen(FILE_NAME_RESAMPLE, "w");
    ASSERT(fp_resample);
#endif

#ifdef DIS_SOURCE
    fp_source_sin = fopen(FILE_NAME_SOURCE_SIN, "w");
    ASSERT(fp_source_sin);
    fp_source_cos = fopen(FILE_NAME_SOURCE_COS, "w");
    ASSERT(fp_source_cos);    
#endif

#ifdef DIS_AGC
    fp_agc_in = fopen(FILE_NAME_AGC_IN, "w");
    ASSERT(fp_agc_in);
    fp_agc_out = fopen(FILE_NAME_AGC_OUT, "w");
    ASSERT(fp_agc_out);    
#endif

#ifdef DIS_NC
    fp_nc_out = fopen(FILE_NAME_NC_OUT, "w");
    ASSERT(fp_nc_out);
#endif

#ifdef DIS_DEMODU_FE_AGC
    fe_agc_in = fopen(FILE_NAME_FE_AGC_IN, "w");
    ASSERT(fe_agc_in);
    fe_agc_out = fopen(FILE_NAME_FE_AGC_OUT, "w");
    ASSERT(fe_agc_out);    
#endif

#ifdef DIS_SOUND
    fp_sound = fopen(FILE_NAME_SOUND, "w");
    ASSERT(fp_sound);
#endif

#ifdef DIS_AUDIO_DELAY
    fp_audio_delay = fopen(FILE_NAME_AUDIO_DELAY, "w");
    ASSERT(fp_audio_delay);
#endif

#ifdef DIS_FIELD_RESAMPLE
    fp_field_rsp = fopen(FILE_NAME_FIELD_RSP, "w");
    ASSERT(fp_field_rsp);
    fp_field_rsp_d = fopen(FILE_NAME_FIELD_RSP_D, "w");
    ASSERT(fp_field_rsp_d);    
#endif 

#endif

#if RECORD_AUDIO_RAW
    fp_audio_raw = fopen(FILE_NAME_AUDIO_RAW, "w");
    ASSERT(fp_audio_raw);    
#endif 
    }
}
static void demo_sound_start(void)
{
    INFO("\n");
    if((str_demo.is_sound_running == false)
    && (str_demo.is_data_running == true))
    {
        str_demo.is_sound_running = true;   
        audio.hand_pw(true);
#if USE_AUDIO_TRIGGER        
        str_demo.play_delay = 0;
#endif        
        rb.flush(str_demo.wave_rb, str_demo.wave_rb->size, NULL);    

        pthread_attr_t  attr;

        attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO);

        if(pthread_create(&t_sound,&attr,thread_play,NULL) != 0)
        {
            ERR("create demo thread error -> %s\n", errorGet(errno));
        }
        int status = pthread_detach(t_sound);
        ASSERT(status == 0); 
    }
}
static void demo_sound_stop(void)
{
    if(str_demo.is_sound_running == true)
    {
        str_demo.is_sound_running = false;
        str_demo.sound_cancel = true;
#if USE_AUDIO_TRIGGER         
        sem_post(&str_demo.playback);
#endif        
        while(str_demo.sound_cancel == true)
        {
            usleep(10000);
        }
        pm.hit_custom_down(false);
        str_demo.sql.is_speaker_on = false;
#if USE_AUDIO_TRIGGER         
        while(sem_trywait(&str_demo.playback) == 0);
#endif        
    }
}
static bool demo_is_speaker_on(void)
{
    return str_demo.sql.is_speaker_on;
}
static void demo_audio_start(void)
{
    INFO("\n");
    if(str_demo.is_audio_running == false)
    {
        str_demo.is_audio_running = true;
        // audio_sql.clear();

        pthread_attr_t  attr;

        #if !DEMODU_LESS_THREAD 
        attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO - 5);        
        if(pthread_create(&t_audio_op,NULL,thread_audio,NULL) != 0)
        {
            ERR("create demo thread error -> %s\n", errorGet(errno));
        }
        #endif
    }
}
static void demo_audio_stop(void)
{
    if(str_demo.is_audio_running == true)
    {
        str_demo.is_audio_running = false;
        #if !DEMODU_LESS_THREAD 
        engine.thread_cancel(t_audio_op);

        while(sem_trywait(&str_demo.audio_trigger) == 0);
        #endif
    } 
}
static void demo_demodulate_start(void)
{
    INFO("\n");
    if(str_demo.is_demo_running == false)
    {
        str_demo.is_demo_running = true;

        pthread_attr_t  attr;

        #if !DEMODU_LESS_THREAD
        rb.flush(str_demo.demodu_rb, str_demo.demodu_rb->size, NULL);
        attr = engine.rtThreadSet(KCSDR_RT_THREAD_MAXIMUM_PRIO - 4);        
        if(pthread_create(&t_demo,&attr,thread_demo,NULL) != 0)
        {
            ERR("create demo thread error -> %s\n", errorGet(errno));
        }
        #endif
    }
}
static void demo_demodulate_stop(void)
{
    if(str_demo.is_demo_running == true)
    {
        str_demo.is_demo_running = false;
        #if !DEMODU_LESS_THREAD
        engine.thread_cancel(t_demo);
        while(sem_trywait(&str_demo.demo_trigger) == 0);
        #endif
    }
}
static void demo_source_start(void)
{
    if(str_demo.is_source_running == false)
    {
        str_demo.is_source_running = true;
        engine.timer_start(field.trigger_time_get(), thread_source);
    }
}
static void demo_source_stop(void)
{
    engine.timer_stop();
    str_demo.is_source_running = false;
    usleep(field.trigger_time_get() * 2);
}
static void demo_record_stop(demo_record_t *record);
static void demo_stop(void)
{
    INFO("\n");
    if(str_demo.is_data_running == true)
    {
        str_demo.is_data_running = false;

        demo_record_stop(&str_demo.iq_record);
        demo_record_stop(&str_demo.audio_record);
        demo_sound_stop();
        demo_audio_stop();
        demo_source_stop();
        demo_demodulate_stop();

        engine.thread_cancel(t_field);  
        while(sem_trywait(&str_demo.field_trigger) == 0);
        //we have to release lock to avoid deadlock
        pthread_rwlock_tryrdlock(&str_demo.field_lock);
        pthread_rwlock_unlock(&str_demo.field_lock);
        
#if !DEMODU_LESS_THREAD        
        engine.thread_cancel(t_fir);    
        while(sem_trywait(&str_demo.fir_trigger) == 0);
#endif        
        engine.thread_cancel(t_data);
        audio.hand_pw(false);                     
        
        demo_state_clear();

        for(int i = 0; i < str_demo.change_lock.__data.__nr_readers; i++)
        {
            pthread_rwlock_unlock(&str_demo.change_lock);
        }     
        INFO("waiting for demo thread exit done.\n"); 

#if DEMO_DISPLAY

#ifdef DIS_FIR
        fclose(fp_fir_i);
        fclose(fp_fir_q);
#endif

#ifdef DIS_DEMODU
        fclose(fp_demodu);
#endif

#ifdef DIS_DEMODU_FIR
        fclose(fp_demodu_fir);
        fp_demodu_fir = NULL;
#endif

#ifdef DIS_RESAMPLE_WAV
        sf_close(sf_resample);
#elif defined(DIS_RESAMPLE_ASCII) || defined(DIS_RESAMPLE_RAW)
        fclose(fp_resample);
#endif

#ifdef DIS_SOURCE
        fclose(fp_source_sin);
        fclose(fp_source_cos);
#endif

#ifdef DIS_AGC
        fclose(fp_agc_in);
        fclose(fp_agc_out);

        fp_agc_in = NULL;
        fp_agc_out = NULL;
#endif

#ifdef DIS_NC
        fclose(fp_nc_out);
        fp_nc_out = NULL;
#endif

#ifdef DIS_DEMODU_FE_AGC
        fclose(fe_agc_in);
        fclose(fe_agc_out);
#endif

#ifdef DIS_SOUND
        fclose(fp_sound);
#endif

#ifdef DIS_AUDIO_DELAY
        fclose(fp_audio_delay);
        fp_audio_delay = NULL;
#endif

#ifdef DIS_FIELD_RESAMPLE
        fclose(fp_field_rsp);
        fclose(fp_field_rsp_d);
#endif

#endif
#if RECORD_AUDIO_RAW
    fclose(fp_audio_raw);
#endif


        demo_mem_free();
    }
}
static bool demo_is_audio_bw_div(void)
{
    return str_demo.audio_bw_div;
}
static bool demo_is_demo_bw_div(void)
{
    return str_demo.demo_bw_div;
}
static void demodu_agc(uint8_t agc_level);
static void demo_demodulate_type(demoTypeEnum en_type)
{
    if ((unsigned)en_type > EN_IQ) en_type = EN_NONE;
    str_demo.en_type = en_type;
    INFO("demodulate type = %d\n", en_type);
    if((str_demo.is_demo_running == false) && (en_type != EN_NONE))
    {
        if((str_demo.en_type == EN_CW) || (str_demo.en_type == EN_IQ))
        {
            str_demo.audio_bw_div = true;
        }
        else
        {
            str_demo.audio_bw_div = false;
        }

        if((str_demo.en_type == EN_USB) || (str_demo.en_type == EN_LSB))
        {
            str_demo.demo_bw_div = false;
        }
        else
        {
            str_demo.demo_bw_div = true;
        }
        demo.is_changing(true);
        fir.set_audio_bw(0);
#ifndef USE_SLEF_AGC
        agc.reset();        
#endif        
        demo.is_changing(false);       
        demo_demodulate_start();
        if((str_demo.attach == ATTACH_A_DEMODU) ||\
           (str_demo.attach == ATTACH_D_DEMODU))
           {
               demo_audio_start();
               demo_sound_start();
           }
    }
#ifdef USE_SLEF_AGC    
    agc.reset(en_type);
#endif
    demodu_agc(str_demo.agc_level);    

    if(en_type == EN_NONE)
    {
        demo_demodulate_stop();
        if((str_demo.attach == ATTACH_A_DEMODU) ||\
           (str_demo.attach == ATTACH_D_DEMODU))
           {
               demo_audio_stop();
               demo_sound_stop();
               demo_source_stop();
           }        
    }

    demo_state_clear();
}

static void demo_nco_freq(float freq)
{
    str_demo.nco_freq = freq;

    float theta = 2 * M_PI * str_demo.nco_freq / str_demo.rate;
    nco_crcf_set_frequency(str_demo.nco, theta);
}
static float demo_get_frame_time(float iq_speed)
{
    return(1000.0 * 2000.0 / iq_speed / ONCE_TIME);
}
static float demo_get_input_rate(void)
{
    return str_demo.rate;
}
static int32_t demo_rate_set(float rate, float kf_val, float fir_in)
{
    if(rate > 500000)
    {
        ERR("demodu rate outof range: %f\n", rate);
        return str_demo.out_frame;
    }
    static bool is_malloced = false;
    str_demo.rate = rate;
    str_demo.iq_record.rate = fir_in;
    INFO("reset play rate = %f\n", rate);
    INFO("iq rate = %f\n", fir_in);

    field.tone_len_rst(IQ_FRAME_COUNT * 1000 / fir_in);

    if(is_malloced == true)
    {
        freqdem_destroy(str_demo.fm.demod);
    }
    is_malloced = true;
    /**
     *  @resample
     */

    str_demo.rsp.current_input_rate = demo_get_input_rate();
    str_demo.rsp.out_frame = str_demo.out_frame * 20;

    str_demo.rsp_ratio = str_demo.rsp.current_input_rate / str_demo.rsp.current_audio_rate;
    uint32_t ny = field.reset_samp(&str_demo.rsp);
    /**
     *  @fm
     */
    float kf = kf_val;
    str_demo.fm.demod = freqdem_create(kf);

    /**
     *  @nco
     */
    demo_nco_freq(str_demo.nco_freq);
#ifndef USE_SLEF_AGC
    agc.reset();
#endif    
    return ny;
}
static uint16_t demo_wave_len_get(void)
{
    return str_demo.out_frame;
}
static void  demo_audio_attach_set(audio_attach attach)
{
    INFO("audio attach = %d\n", attach);
    if (attach == ATTACH_D_DEMODU) attach = ATTACH_NONE;
    str_demo.attach = attach;
    switch(attach)
    {
        case ATTACH_A_DEMODU:
        case ATTACH_D_DEMODU:
        {
            if(str_demo.is_demo_running == true)
            {
                demo_audio_start();
                demo_sound_start();
            }
            else 
            {
                demo_sound_stop();
            }
            demo_source_stop();
        }break;
        case ATTACH_FIELD:
        {
            demo_audio_stop();
            demo_source_start();
            demo_sound_start();
        }break;
        case ATTACH_NONE:
        {
            demo_audio_stop();
            demo_sound_stop();
            demo_source_stop();
        }break;
        default:break;
    }
}
static void demo_is_changing(bool status)
{
    str_demo.is_changing = status;
    if(status == true)
    {
        pthread_rwlock_wrlock(&str_demo.change_lock);
    }
    else 
    {
        pthread_rwlock_unlock(&str_demo.change_lock);  
    }  
}

static float demo_field_get(void)
{
    static float history = 0;

    if(pthread_rwlock_tryrdlock(&str_demo.field_lock) == 0)
    {
        history = str_demo.current_field;

        pthread_rwlock_unlock(&str_demo.field_lock);
    }
    
    return history;
}
static void demo_rx_squelch(const squelch *sql)
{
    str_demo.sql.set = *sql;
}
static bool demo_is_silence(void)
{
    return str_demo.sql.is_silence;
}
static void demo_nc(bool is_on)
{
    str_demo.use_nc = is_on;
}
static void demo_sound_mute(bool is_on)
{
    str_demo.use_sound_mute = is_on;
}
static void demo_audio_sql(bool is_on)
{
    str_demo.use_audio_sql = is_on;
}
static void demodu_agc(uint8_t agc_level)
{
    str_demo.agc_level = agc_level;
    str_demo.use_audio_agc = agc_level;
    agc.AgcResponse(agc_level);

    if(str_demo.use_audio_agc)
    {
        str_demo.mult = 32000;
    }
    else if(str_demo.en_type == EN_FM)
    {
        str_demo.mult = 12000;
    }
    else
    {
        str_demo.mult = 650000;
    }
}
static void demo_record_clear(demo_record_t *record)
{
    record->is_saving = true;
    file_record.stop(record->obj);
    record->is_running = false;
    record->is_saving = false;
#if USE_THREAD_RECORD    
    while(sem_trywait(&record->trigger) == 0);
    rb.flush(record->rb, 
    record->rb->size, NULL);

    if(record->rb_sql)
    {
        rb.flush(record->rb_sql, 
        record->rb_sql->size, NULL);    
    }
#endif    
}
static void demo_drop_caches(void) {
    system("echo 3 > /proc/sys/vm/drop_caches");
}
#if USE_THREAD_RECORD
static void *thread_record_audio(void *parameter)
{
    demo_record_t *record = (demo_record_t *)parameter;
    uint8_t buf[record->rcv_len];
    bool ret = false;
    int status = 0;

    demo_record_mem_alloc();

    record->is_running = true;
    record->status = RCD_ING;
    while(1)
    {
        status = sem_wait(&record->trigger);
        if(status != 0)
        {
            perror("sem wait failed:");
        }
        ret = rb.read(record->rb,
        record->rcv_len, buf);
        log_debug("read ret = %d, contents size = %u\n", ret, rb.contents_size(record->rb));
        if ((record->is_timeout == true || record->is_exit == true) &&
            rb.contents_size(record->rb) == 0)
        {
            record->status = RCD_SAVING;    
            break;
        }

        if(config.have_sdcard() == false)
        {
            record->status = RCD_FAILED;
            DEBUG("don't have sd card!\n");
            break;
        }
        if((record->status = file_record.write(
            record->obj, 
            (uint8_t *)buf,
            record->rcv_len)) != 0)
        {
            record->status = RCD_SAVING;
            break;
        }
        //save audio file with SQL
        if(record->obj->type == RCD_AUDIO)
        {
            if(rb.read(record->rb_sql, record->rcv_len, buf))
            {
                file_record.write_sql(
                record->obj, 
                (uint8_t *)buf,
                 record->rcv_len
                );
            }
        }

        if (record->is_timeout == true ||
            record->is_exit == true) {
                record->status = RCD_SAVING;
            }
    }
    pthread_detach(record->handle);
    demo_record_clear(record);

    if(record->status == RCD_SAVING)
    {
        if (record->is_timeout == true) {
            record->status = RCD_COMPLETE_TIMEOUT;
            record->is_timeout = false;
            record->is_exit = false;
        } else if(record->is_exit == true) {
            record->status = RCD_COMPLETE;
            record->is_exit = false;
            record->is_timeout = false;
        } else {
            record->status = RCD_COMPLETE_SPACEOUT;
        }
        if((str_demo.attach != ATTACH_A_DEMODU) &&
           (str_demo.attach != ATTACH_D_DEMODU))
           {
               demo_audio_stop();
           }
    }

    demo_record_mem_free();
}
#endif
static void demodu_record_start(uint8_t type, char *name, demo_record_t *record)
{
    if(record->is_running == false && (str_demo.is_data_running))
    {
        record->obj = file_record.create(type,
        name, record->rate);
        record->status = RCD_ING;

        if((str_demo.attach != ATTACH_A_DEMODU) &&
           (str_demo.attach != ATTACH_D_DEMODU))
           {
               demo_audio_start();
           }
#if USE_THREAD_RECORD        
        int ret = pthread_create(&record->handle,
        NULL, thread_record_audio, record);
        assert(ret == 0);                
#else 
        record->is_running = true;
        record->status = 0;        
#endif        
    } else {
        record->status = RCD_FAILED;
        log_debug("record thread is already running!\n");
    }
}
static void demo_record_stop(demo_record_t *record)
{
#if USE_THREAD_RECORD    
    if(record->is_running == true)
    {
        // post one more semaphore to avoid thread wait forever
        if (sem_post(&record->trigger)) {
            log_error("Can't post semaphore!\n");
        }

        record->is_exit = true;
    }
#else
    demo_record_clear(record);
    record->status = 1;
#endif    
}
static int demodu_record_mkdir(char *name_buf, uint16_t buf_len, uint8_t type)
{
    int ret = 0;
    uint32_t sdcard_path;
    config.sdcard_path_get(&sdcard_path);  

    struct stat st;
    const char *iq_dir = type == RCD_AUDIO ? "demodu_record" : "IQ_record";
    snprintf(name_buf, buf_len, "%s%s", (char *)sdcard_path, iq_dir);

    if(stat(name_buf, &st) == -1)
    {
        if(mkdir(name_buf, S_IRWXU) != 0)
        {
            perror("can't create dir :");
            ret = -1;
            goto quick_out;
        }
    }
    strcat(name_buf, "/");

quick_out:
    return ret;
}
static void demodu_record(uint8_t type, bool is_start, char *name)
{
    if(is_start == true)
    {
        char file_name[100];

        if(demodu_record_mkdir(file_name, sizeof(file_name), type) != 0)
        {
            str_demo.iq_record.status = RCD_FAILED;
            str_demo.audio_record.status = RCD_FAILED;

            return;
        }

        strcat(file_name, name);
        // strcat(file_name, ".wav");
        // DEBUG("record path: %s\n", file_name);

        demodu_record_start(type, file_name, 
        type == RCD_AUDIO ? &str_demo.audio_record : &str_demo.iq_record);
    }
    else
    {
        DEBUG("stop %s record!\n", type == RCD_AUDIO ? "audio" : "iq");
        demo_record_stop(type == RCD_AUDIO ? 
        &str_demo.audio_record : &str_demo.iq_record);
    }
}
static int demo_record_status(void)
{
    return str_demo.audio_record.is_running ?
    str_demo.audio_record.status :
    str_demo.iq_record.status;
}
static void demo_ctcss_analyze(const cs_analyze_t *analyze)
{
    str_demo.ctdcss_analyze &= ~analyze->type;
    if(analyze->is_enable)
    {
        str_demo.ctdcss_analyze |= analyze->type;
    }
}
static void demo_ctcss_sql(const cs_control_t *ctl)
{
    str_demo.ctdcss_sql = *ctl;
    ctcss.sql_freq((float)ctl->freq / 10);

    if(!ctl->type)
    {
        str_demo.ctdcss_sql.freq = 0;
    }

    dcs.sql_freq(str_demo.ctdcss_sql.freq, ctl->polar);
}
static void demo_demodu_skip(bool skip)
{
    str_demo.demodu_skip = skip;
}
void demo_strInit(void)
{
    demo.dataInit = demo_dataInit;
    demo.start = demo_start;
    demo.stop = demo_stop;
    demo.rate_set = demo_rate_set;
    demo.wave_len_get = demo_wave_len_get;
    demo.audio_attach_set = demo_audio_attach_set;
    demo.is_changing = demo_is_changing;
    demo.demodulate = demo_demodulate_type;
    demo.field_get = demo_field_get;
    demo.rx_squelch = demo_rx_squelch;
    demo.is_silence = demo_is_silence;
    demo.cw_freq = demo_nco_freq;
    demo.nc = demo_nc;
    demo.demodu_agc = demodu_agc;
    demo.is_audio_bw_div = demo_is_audio_bw_div;
    demo.is_demo_bw_div = demo_is_demo_bw_div;
    demo.audio_sql = demo_audio_sql;
    demo.mute = demo_sound_mute;
    demo.record = demodu_record;
    demo.record_status = demo_record_status;
    demo.ctcss_analyze = demo_ctcss_analyze;
    demo.ctcss_sql = demo_ctcss_sql;
    demo.is_speaker_on = demo_is_speaker_on;
    demo.demodu_skip = demo_demodu_skip;
}
