#ifndef APP_RECV_ENCODE_DOWN_H
#define APP_RECV_ENCODE_DOWN_H
#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"

typedef enum
{
	VOL_ENCODE = 0,
	LEVSQL_ENCODE,
	TONE_ENCODE,
	THD_ENCODE,
}encode_status_enum;

typedef struct{
//	lv_obj_t *recvEncodeTop_obj;
//	lv_style_t bck_style;
	char buf[100];
}apprecv_encode_t;

extern int recv_encode_down_down(void * param);
extern void recv_encode_down_sub_en(uint8_t speed_lev);
extern void recv_encode_down_add_en(uint8_t speed_lev);
extern int recv_encode_down_exit(void * param);

extern int recv_encode_up_add(void * param);
extern int recv_encode_up_sub(void * param);
#endif
