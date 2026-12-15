#ifndef ENCODEDOWNVOL_H
#define ENCODEDOWNVOL_H
#include "common.h"
#include "../app_receiver/app_recv_encode_down.h"

typedef struct{
	lv_obj_t *EncodeTop_obj;
	lv_style_t bck_style;
	char buf[100];
}encodeDown_t;

extern int encode_down_down(void * param);
extern int encode_down_add(void * param);
extern int encode_down_sub(void * param);
extern void encodeDownCrtBck_obj(char * str);
extern int encode_down_exit(void * param);
#endif
