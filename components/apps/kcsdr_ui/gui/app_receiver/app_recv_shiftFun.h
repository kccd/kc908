#ifndef APP_RECV_SHIFTFUN_H
#define APP_RECV_SHIFTFUN_H
#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"
extern int recv_shift_port_chg(void * param);
extern int recv_shift_IF_BW_chg(void * param);
extern int recv_shift_Tone(void * param);
extern int recv_shift_levSql(void * param);
extern int recv_shift_demod(void * param);
extern int recv_shift_Marker(void * param);
extern int recv_shift_step(void * param);

extern int recv_shift_mute(void * param);
extern void recv_shift_mute_refresh(void);
extern void recv_shift_mute_cancal(void);
extern void recv_shift_mute_refresh_init(void);

extern int recv_shift_Att(void * param);
extern int recv_shift_dot_vfo_segmentation_chg(void * param);
extern void recv_vfo_segmentation_icon_refresh(void);

extern int Record_Start_IQ(void * param);
extern void recv_recording_exit(void);


extern int Record_Start_AF(void * param);
extern int recvMarkerShiftToMax(void * param);
extern int recvChgDispStyle(void * param);
#endif
