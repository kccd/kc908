#ifndef __CB_H__
#define __CB_H__

#include <stdint.h>
#include <stdbool.h>

typedef struct 
{
    float x;
    float y;
    float z;
}mpu_val;
struct cbFuncStr
{
    bool (*dataInit)(void);
    bool (*startKeyScan)(void);
    bool (*barometer)(float *pf32_temp, float *pf32_pressure, float *pf32_elevation,
    float *cpu_temp);
    void (*buz_switch)(bool is_on);
    void (*beep_warn_on)(int flag);
    void (*led0_switch)(bool is_on);
    void (*led1_switch)(bool is_on);
    bool (*is_ptt_on)(void);
    void (*audio_amp_ctl)(bool is_on);
    bool (*is_key_ptt_on)(void);
    bool (*is_key_dash_on)(void);
    void (*key_light)(uint8_t percent);
    void (*power_off_msg)(void);
    void (*det)(bool is_on);
    bool (*is_jack)(void);
    mpu_val (*accel_get)(void);
    mpu_val (*angle_get)(void);
    mpu_val (*mag_get)(void);
    void (*refresh_monitor)(void);
    void (*speaker_mute_set)(bool is_mute);
    void (*consume_input_event)(void);
};
extern struct cbFuncStr cb;
extern void cb_strInit(void);

#endif
