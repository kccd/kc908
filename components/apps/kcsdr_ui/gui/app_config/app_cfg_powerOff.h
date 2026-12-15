#ifndef APP_CFG_POWEROFF_H
#define APP_CFG_POWEROFF_H

extern void appCfg_powerOff(void);
extern void init_poweroff(bool dison_off);

extern void recvShutDownSave(FILE *tp);
extern void recvShutDownSave_peak_list(FILE *tp);
extern void recvShutDownSaveWinParam(FILE *tp);
extern void itfomtShutdownWriteParam(FILE *tp);
extern int recv_set_save_config(void (*write_fun)( FILE *fp_Write_tp),uint8_t style);
extern int itfomt_set_save_config(void (*write_fun)( FILE *fp_Write_tp));
extern int cfg_set_save_config(void (*write_fun)( FILE *fp_Write_tp),uint8_t style);
extern void cfgShutdownWriteParam(FILE *fp_Write_tp);
extern void cfgShutdownWriteParam_rst_onlyUse(FILE *fp_Write_tp);
extern bool spec_param_save(void);
extern int src_set_save_config(void (*write_fun)( FILE *fp_Write_tp),uint8_t style);
extern void srcShutdownWriteParam(FILE *tp);
extern void srcShutdownWriteTempFileParam(FILE *tp);
extern void resetRecvNochan(void);
extern void recvShutDownSave_rst(FILE *tp);

extern int tx_set_save_config(void (*write_fun)( FILE *fp_Write_tp),uint8_t style);
extern void txShutdownWriteParam(FILE *tp);
extern void txShutdownWriteTempFileParam(FILE *tp);

extern void recvShutDownSave_apeak_Mask_list(FILE *tp);

#endif
