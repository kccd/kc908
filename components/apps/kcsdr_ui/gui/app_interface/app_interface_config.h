#ifndef __APP_INTERFACE_CONFIG_H__
#define	__APP_INTERFACE_CONFIG_H__
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>



//#include "../app_config/app_config.h"


 typedef struct
 {
	  double battery_voltage;
	  double charge_voltage;
	  double usb_voltage;
	  uint8_t battery_capacity;
 }cfg_voltage;

 typedef struct
 {
	  double pressure;
	  double altitude;
	  double MB_temperature;
	  double RB_temperature;
	  double pressure_shift;
	  double altitude_shift;

	  double CPU_temperature;
	  double ADC_temperature;
 }cfg_pressure;

 typedef struct
 {
	  char ct_hard_mb_ver[30];
	  char ct_hard_rb_ver[30];
	  char ct_soft_linux_ver[30];
	  char ct_soft_power_mb_ver[30];
	  char ct_soft_rb_ver[30];
 }update_ct_ver_str;
extern update_ct_ver_str update_ct_ver;



 typedef struct
 {
	  int vco_syscal_tune;
	  uint8_t status;
 }itf_vco_syscal;

 typedef struct
 {
	 uint8_t port;
	 uint64_t freq;
	 float lev;
	 uint8_t status;
 }itf_slope_syscal;

 typedef struct
 {
	 uint8_t port;//(暂定端口1 或者端口2)
	 uint64_t freq;//(Hz)

	 uint8_t status;//如果数据为:0xff,退出校准,0为启动校准,1为正在校准,2为存储校准值;
 }itf_rsp_syscal;


extern void itf_get_ct_ver_ifm(update_ct_ver_str *update_ct_ver);
extern char * itf_get_update_sw_ver(void);
extern int itf_get_update_progress_rate(void);
extern void itf_get_update_flag(bool flag);
extern void itf_get_update_path(char *path);
extern void itf_reboot_system(bool reboot);
extern void itf_powerOFF_system(void);
extern void itf_TFT_light_set(int light_num);
extern void itf_KEY_light_set(int light_num);
extern void itf_knob_dir_set(char dir);
//extern void itf_apo_timer_set(int min);
extern void itf_beep_set(bool bat);
extern void itf_get_vlg(cfg_voltage * voltage);
extern float itf_get_chg_vlg(void);
extern void itf_get_pressure(cfg_pressure *pressure);
extern char* itf_get_serial(void);
extern char * itf_get_path_for_value(void);
extern void itf_beep_sound(int type);
extern char *  itf_set_syscal_txrsp(itf_rsp_syscal cal_cmd);
extern bool itf_get_power_off_status(void);
extern uint8_t itf_get_charge_status(void);
extern bool itf_get_rssi_flag(void);
extern char * itf_get_gyro_str(void);
extern uint8_t itf_get_eKey(void);
extern   uint8_t itf_sdCard_status(void);
extern uint8_t itf_GetUsb30Status(void);
extern char * itf_GetUsb30_IP_addr(void);
extern void itf_SetUsb30LocalMode(void);
//extern bool itf_SetUsb30RemoteMode(void);
extern bool itf_SetUsb30RemoteOpen(void);
extern bool itf_SetUsb30RemoteClose(void);
extern bool itf_GetAttStatus(void);
extern void itf_SetEXT_AMP_Control(bool ONOFF);
extern uint8_t itf_GetCalStatus(void);
extern uint16_t itf_getCompressAngle(void);
extern float itf_getRollAngle(void);
extern void itf_headphone_mute_set(uint8_t headphone_set);
extern float itf_getTiltAngle(void);
extern bool itf_GetCompassCalFlag(void);
extern bool itf_GetKey_isNew_flag(void);
extern void itf_set_ref_clock_adj_offset(int16_t value,bool onoff);
extern void itf_set_cable_loss(float cable_loss);
extern void itf_set_at_freq(uint16_t at_freq);

extern float itf_WAV_getPlayBack_time(void);
extern void itf_WAV_setStartTime(float startTime);
extern void itf_WAV_playBack_runStop(uint8_t runStop,char * filePath);

extern void itf_export_log_start(void);
extern uint8_t itf_export_log_get_status(void);
extern bool itf_clear_log_start(void);
#endif





