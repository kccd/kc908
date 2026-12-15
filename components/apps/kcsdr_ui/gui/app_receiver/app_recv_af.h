#ifndef APP_RECV_AF_H
#define APP_RECV_AF_H
#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"

extern void appRecv_af_bscInit(uint8_t chan);
extern void recvRefreshLevSql(bool is_init);
extern void recvRefreshTone(bool is_init);
extern void recvRefreshCWTone(void);
extern void recv_LevSql_refresh(void);
#endif
