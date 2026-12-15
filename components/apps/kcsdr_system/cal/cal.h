#ifndef __CAL_H__
#define __CAL_H__
#include <stdint.h>
#include <stdbool.h>

#define CAL_ATT_STEP (3)
#define CAL_IN_AMP_STEP (5)
#define CAL_EXT_AMP_STEP (2)

#define DB_2_LINEAR(db)         (powf(10, (db + 107)/20.0f))
#define LINEAR_2_DB(linear)     (20 * log10f(linear) - 107)

typedef struct 
{
    uint8_t     port;
    uint64_t    freq;
    float       lev;
    uint8_t     status;
}cal_cmd;


struct fir_offset_tab
{
    uint16_t fir;
    float    offset;    
};

typedef struct 
{
    uint64_t freq;
    float base;
    float att[CAL_ATT_STEP];
    float amp[CAL_IN_AMP_STEP];
    float ext_amp[CAL_EXT_AMP_STEP];
    float rssi_limit;
    float field_limit;
    uint8_t status;
}cal_fr_ret;

typedef struct
{
    cal_cmd     cmd;
    cal_fr_ret  data;
}cal_fr;

typedef struct 
{
    bool have_cal;
    float maximum;
    float linear;
}tx_cal;
typedef struct 
{
    uint8_t port;
    uint32_t freq1;
    uint32_t freq2;
}tx_lev;

struct slope_data
{
    float a;
    float b;
};

typedef struct
{
    uint16_t    freq;
    float       loss;
}cable_loss;
struct cal_func
{
    bool (*dataInit)(void);
    void (*raw_data_get)(int32_t *buf, uint16_t size);
    bool (*freq_txres_statue)(cal_cmd *cmd);
    bool (*rx_fft_channel)(int32_t *in, float *out, uint16_t size, uint64_t freq, uint32_t span);
    void (*rx_demo_channel)(float *inout);
    void (*rx_interferometer_channel)(float *p1_inout, float *p2_inout);
    void (*tx_source_channel)(tx_cal *cal, const tx_lev *lev);
    uint8_t (*rx_basic_amp)(void);
    uint16_t (*xtal_offset)(void);
    void (*interferometer_single)(float *p1_lev, float *p2_lev);
    bool (*rx_rssi_overload)(void);
    void (*limit_rssi_set)(float h, float r);
    void (*limit_fft_set)(float h, float r);
    void (*limit_field_set)(float h, float r);
    void (*set_limit_range)(uint8_t range);
    bool (*have_cal)(void);
    void (*rssi_ck)(uint64_t freq, uint64_t time_elapse);
    void (*adc_tx_lev)(float *request, uint64_t freq, bool is_p1);
    int32_t (*tx_offset)(void);
    void (*set_tx_offset)(int32_t offset);
    void (*set_cable_loss)(const cable_loss *loss);
    bool (*is_tx_cal)(void);
};

extern struct cal_func cal;
extern void cal_strInit(void);
#endif

