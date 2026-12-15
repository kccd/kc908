#ifndef APP_RECV_DEMOD_H
#define APP_RECV_DEMOD_H

#include "app_recv_basic.h"
#include <math.h>
#include "app_recv.h"
#include "app_recv_common.h"

extern int recvModuMenuButton_onlyDemod(void *param);
extern int recvModuDemodBWMenu(void * param);
extern void recvModuChangeDemod_mode_refresh(void);
extern void recvRfreshDemodBWCul(double freq,bool is_save);

#endif
