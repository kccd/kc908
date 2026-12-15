#ifndef __ENGINE_LIB_H__
#define __ENGINE_LIB_H__
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

/**
 * @brief engine 通信接口使用手册(ver1.0.0)
 * @note 只需要将 engineLib.c 和 engineLib.h 拷贝至工程目录下即可
 */

/**
 * @brief 使用前的准备
 * @note 在使用engine前需要先初始化该库，然后再连接至engine,如下所示
 *
 *  engine_lib_init();
 *  if(engine_lib.connect() == false)
 *  {
 *      //连接失败
 *  }
 *  //连接成功，可以进行其他操作
 */

struct voltage
{
    uint16_t    usb;
    uint16_t    pin;
    uint16_t    vbta;
    uint8_t     capacity;
};
struct user_input
{
    uint16_t key;
    int16_t   encoder_up;
    int16_t   encoder_down;
    int16_t   encoder_user;    
    int8_t   addkey_speed;
    int8_t   subkey_speed;
};
struct temp_press
{
    float   rb_temp;
    float   mb_temp;
    float   cpu_temp;
    float   adc_temp;    
    float   pressure;
    float   altitude;
};
struct version
{
    char     sys_ver[30];
    uint32_t mb;
    uint32_t rb;
    uint32_t engine;
    uint32_t pm;
    uint32_t rfm;
    uint64_t rf_id;
    uint8_t  dvs_id[10];
};
struct amp_low_level
{
    bool    is_manual;
    uint8_t att;
    int8_t  amp;
};

typedef enum
{
    P1_ONLY = 1,
    P2_ONLY,
    PORT_ALL,
}fe_sweep_mode_t;
typedef struct
{
    bool        is_auto_gain;
    uint8_t     att_ext;
    int         gain_ext;
    uint8_t     gain_in;
    int16_t     gain;
    bool        is_att_ext_manual;
    bool        is_gain_ext_manual;
    bool        is_gain_in_manual;
	bool 		is_limit;    
    int8_t      att_limit;
    int8_t      gain_ext_limit;
    int8_t      gain_in_limit;
}fe_port_user_t;
typedef struct
{
    int64_t     start;
    int64_t     stop;
    uint16_t    delay;
}fe_range_t;
typedef struct 
{
    fe_sweep_mode_t     mode;
    fe_port_user_t      p1;
    fe_port_user_t      p2;    
    uint32_t            bw; 
    fe_range_t          range;
}fe_sweep_user_t;


#define NAME_LEN    (8)

#ifdef _MSC_VER
#pragma pack(push, 1)
#endif
struct head
{
    uint8_t ck;
    uint8_t type;
#ifdef _MSC_VER
};
#pragma pack(pop)
#else
}__attribute__((__packed__));
#endif

#ifdef _MSC_VER
#pragma pack(push, 1)
#endif
struct devname
{
    struct head h;
    char    val[NAME_LEN];
#ifdef _MSC_VER
};
#pragma pack(pop)
#else
}__attribute__((__packed__));
#endif

#ifdef _MSC_VER
#pragma pack(push, 1)
#endif
struct range
{
    struct head h;
    uint16_t str;
    uint16_t stop;
#ifdef _MSC_VER
};
#pragma pack(pop)
#else
}__attribute__((__packed__));
#endif

struct user_custom
{
    struct devname name;
    struct range p1rx;
    struct range p2rx;
    struct range p1tx;
    struct range p2tx;
};
typedef struct 
{
    uint8_t     port;
    uint64_t    freq;
    float       lev;
    uint8_t     status;
}cal_cmd;
typedef enum
{
    ENGINE_WINDOW_RECTANGULAR,
    ENGINE_WINDOW_HAMMING,
    ENGINE_WINDOW_HANNING,
    ENGINE_WINDOW_BLACKMAN,
    ENGINE_WINDOW_TRIANGULAR,
    ENGINE_WINDOW_KAISER,
    ENGINE_WINDOW_FLATTOP,
}engine_window_type;
typedef enum
{
    DEMO_THROUGH = 6,
    DEMO_AGC = 1,
    DEMO_GARDNER = 2,
}demodu_chan;
typedef enum
{
    ENGINE_PEAK = 1,
    ENGINE_NPEAK,
    ENGINE_AVERAGE,
    ENGINE_RMS,
    ENGINE_NONE,
    ENGINE_AUTO,
    ENGINE_SAMPLE,
}engine_detector_type;
typedef enum
{
    OP_OK,
    OP_ERR_UPDATE_PM,
}statusEnum;
typedef enum
{
    EN_NONE,
    //analog demodualtion
    EN_FM,
    EN_AM,
    EN_USB,
    EN_LSB,
    EN_CW,
    EN_IQ,
    EN_END,
}demoTypeEnum;

typedef struct 
{
    uint8_t     val;
    bool        is_p1;
}gain_t;
typedef struct 
{
    float p1_lev;
    float p2_lev;
    float lev_rel;
    float phase_rel;
}ret_data_t;

typedef struct 
{
    float lev;
    int8_t port;
}int_trigger_t;
typedef struct 
{
    float   lev;
    bool    is_on;
}squelch;
typedef enum
{
    ATTACH_FIELD,
    ATTACH_A_DEMODU,
    ATTACH_D_DEMODU,
    ATTACH_NONE,
}audio_attach;
typedef struct 
{
    bool is_start;
    bool is_double_chan;
}fft_trigger;
typedef struct 
{
    uint32_t val;
    bool     have_fir;
}demode_bw;

typedef struct 
{
    uint16_t point;
    uint32_t span;
}fft_buf_t;
typedef struct 
{
    float x;
    float y;
    float z;
}mpu_val;

typedef enum
{
    MODU_OFF,
    MODU_AM,
    MODU_FM,
    MODU_PM,
    MODU_IQ,
}rf_source_type;
typedef struct 
{
    rf_source_type  type;
    uint32_t        freq;
    uint32_t        deviation;
}rf_source_val;

#define RECORD_NAME_LEN (50)

typedef struct 
{
    uint8_t type;
    bool    is_start;
    char    name[RECORD_NAME_LEN];
}file_record_t;
typedef struct 
{
    uint8_t att;
    int8_t lna;
    uint8_t adc_gain;
}real_gain_tb;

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
typedef struct 
{
    bool is_trig;
    float lev;
}trig_t;

typedef struct 
{
    bool is_set;
    uint32_t val;
}fft_rbw_t;

#define FREQ_LIST_SIZE (10)

typedef struct
{
    int16_t freq_list[FREQ_LIST_SIZE];
    uint8_t cnt;
}ctcss_list_t;

typedef enum
{
    CS_OFF,
    CS_CTC,
    CS_CDC,
}cs_type_t;

typedef struct
{
    cs_type_t type;
    int16_t   freq;
    uint8_t   polar;
}cs_control_t;
typedef struct
{
    cs_type_t   type;
    bool        is_enable;
}cs_analyze_t;

typedef struct
{
    uint16_t    freq;
    float       loss;
}cable_loss;

typedef struct {
    char path[100];
    float start;
    float stop;
}file_load;
#define ADDR_INFO_LEN       (20)

struct net_info
{
    char ip[ADDR_INFO_LEN];
    char msk[ADDR_INFO_LEN];
    char gw[ADDR_INFO_LEN];
    char dns[ADDR_INFO_LEN];
};
typedef struct {
    bool run;
    char path[255];
}audio_file_info;

struct lib_func_str
{
    void (*waiting_for_server)(void);
    bool (*connect)(void);
    bool (*time_set)(struct tm *time);
    bool (*voltage_get)(struct voltage *vol);
    bool (*key_get)(struct user_input *input);
    bool (*temp_press_get)(struct temp_press *tp);
    bool (*version_get)(struct version *ver);
    bool (*update_set)(char *buf, uint8_t size);
    int  (*shm_get)(uint8_t *buf, uint32_t size, bool is_block);
    int  (*shm_get_fast)(uint8_t *buf, uint32_t size, bool is_block);
    bool  (*log_get)(uint8_t *buf, uint32_t size);
    void (*process_get)(int8_t *status);
    void (*buz)(bool is_on);
    void (*lcd_light)(uint8_t light);
    void (*key_light)(uint8_t light);
    void (*ui_path_get)(char *buf);
    void (*rx_bw)(uint32_t bw);
    void (*rx_ui_fir)(uint16_t fir);
    void (*rx_ui_win)(engine_window_type type);
    void (*rx_ui_fft_point)(uint16_t point);
    void (*rx_ui_det_acc)(uint16_t acc);
    void (*rx_ui_det_type)(engine_detector_type type);
    void (*rx_field_det_type)(engine_detector_type type);
    void (*rx_ui_det_unit)(bool b_islinear);
    void (*rx_ui_fft_trigger)(const fft_trigger *val);
    uint32_t (*rx_ui_speed)(float speed);
    void (*rx_fe_att)(gain_t *att);
    void (*rx_fe_amp)(gain_t *gain);
    void (*rx_demodu_fir)(uint16_t fir);
    void (*rx_squelch)(squelch *par);
    void (*rx_demodu_nc)(bool is_on);
    void (*sound_mute)(bool is_on);
    void (*rx_demodu_chan)(demodu_chan chan);
    void (*rx_demodu_trigger)(bool is_start);
    void (*rx_demodu_type)(demoTypeEnum demo);
    void (*rx_demodu_audio)(audio_attach audio);
    void (*rx_demodu_cw_freq)(float freq);
    void (*rx_demodu_sound_sql)(bool is_sql);
    void (*rx_demodu_agc)(uint8_t agc_level);
    void (*rx_demodu_audio_hpf)(bool is_on);
    void (*rx_field)(float *val);
    uint32_t (*rx_demodu_bw)(demode_bw bw);
    void (*serial_num)(char *serial);
    void (*sys_freq_range)(struct user_custom *custom);
    void (*beep_warn)(int warn);
    void (*source_cal)(cal_cmd *cmd, uint8_t *buf);
    void (*tx_control)(bool is_start);
    void (*rx_rbw_manual)(bool set);
    void (*rx_rbw_val)(fft_rbw_t *rbw);
    void (*audio_volume)(uint8_t vol);
    uint32_t (*audio_bw)(uint32_t bw);
    void (*audio_channel)(uint8_t channel);
    void (*rx_level_tone)(float val);
    void (*audio_device)(uint8_t dev);
    void (*audio_record_channel)(bool is_hand);
    void (*interferometer_trigger)(bool is_start);
    void (*interferometer_ref_set)(bool is_chan1);
    void (*interferometer_avg_cnt)(uint16_t cnt);
    void (*interferometer_trigger_lev)(float lev);    
    void (*interferometer_mode_set)(bool is_single);
    bool (*interferometer_fft_grep)(uint16_t grep_index, ret_data_t *ret);
    bool (*interferometer_ref_data)(ret_data_t *ret);
    void (*interferometer_rbw_mode)(bool manual);
    void (*interferometer_sweep_trigger)(int_trigger_t *trigger);
    fft_buf_t (*interferometer_fft_set)(void);
    uint32_t (*interferometer_rbw_value)(uint32_t val);  
    void (*power_off)(void);  
    bool (*is_charging)(void);
    void (*waterfall_sw)(bool is_on);
    bool (*overload_status)(void);
    mpu_val (*mpu_accel_get)(void);
    mpu_val (*mpu_angle_get)(void);
    uint8_t (*user_key)(void);
    void (*record_op)(uint8_t op);
    uint32_t (*rf_source)(rf_source_val *val);
    bool (*sdcard_det)(void);
    void (*file_record_ctl)(file_record_t *record);
    int8_t (*file_record_status)(void);
    uint32_t (*sweep_time)(void);
    bool (*usb30_stat)(void);
    void (*usb30_local)(void);
    void (*rx_gain_get)(real_gain_tb *gain);
    void (*rx_gain_range)(uint8_t range);
    void (*reset)(void);
    void (*cb_extamp)(bool is_on);
    bool (*cal_existence)(void);
    void (*usb3_sw)(bool is_on);
    void (*tx_cal_get)(tx_cal *cal, const tx_lev *lev);
    void (*spec_sweep_mode)(bool is_zerospan);
    void (*spec_zero_trig)(const trig_t *trig);
    bool (*board_version)(void);
    void (*demo_dds_offset)(int32_t offset);
    void (*speaker_mute)(bool mute);
    void (*xtal_adj)(int16_t offset);
    void (*ctcss_list)(ctcss_list_t *list);
    void (*ctcss_type)(const cs_control_t *ctl);
    void (*ctcss_analyze)(const cs_analyze_t *analyze);
    void (*ctcss_dcs_ret)(ctcss_list_t *list);
    bool (*demodu_speaker_stat)(void);
    void (*cal_cable_loss)(const cable_loss *loss);
    struct net_info *(*get_net_info)(void);
    char* (*update_version)(void);
    void (*tx_init)(bool inout);
    uint8_t (*tx_file_open)(file_load* load_par);
    int8_t (*tx_load_process)(void);
    int8_t (*tx_send_process)(void);
    bool (*tx_load_finished)(void);
    void (*tx_file_data_reverse)(bool reverse);

    fft_buf_t (*rx_sweep_ctl)(fe_sweep_user_t *rx);
    void (*tx_sweep_ctl)(fe_sweep_user_t *tx);

    void (*wave_file_play)(const audio_file_info* info);
    void (*wave_file_offset)(float offset);
    float (*wave_file_process)(void);

    void (*copy_log_to_sdcard)(void);
    uint8_t (*copy_log_stat)(void);
    void (*log_clear)(void);
};
extern struct lib_func_str engine_lib;
extern void engine_lib_init(void);
#endif

