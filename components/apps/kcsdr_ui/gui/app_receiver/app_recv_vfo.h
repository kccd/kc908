#ifndef APP_RECV_VFO_H
#define APP_RECV_VFO_H
#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"
#include "../common/enter_str.h"


//#define USE_OLD_DESCRP

#ifdef USE_OLD_DESCRP
	#define DESCRP_NUM 12
#endif

typedef struct{
lv_obj_t * ch_father_obj;
lv_style_t top_style;
lv_style_t listbck_style;
lv_style_t txtbkrd_style;
lv_style_t bck_style;

lv_style_t Find_style;

lv_obj_t * ch_top_obj;
lv_obj_t * ch_toptxt_obj;
lv_obj_t * ch_list_bckobj;

lv_obj_t * ch_pageTop_obj;
lv_style_t ch_pageTop_style;
lv_obj_t * ch_pageTopLab_obj;

lv_obj_t * ch_page_obj;
lv_page_ext_t * now_page_ext;
lv_style_t pageBG_style;
lv_style_t pageSCRL_style;
lv_style_t pageSB_style;

lv_obj_t * ch_bck_obj[1000];
lv_style_t selnow_style;
lv_style_t selnot_style;

lv_obj_t * ch_index_obj[1000];
lv_obj_t * ch_freq_obj[1000];
lv_obj_t * ch_descrp_obj[1000];

lv_obj_t * ch_port_obj[50];
lv_obj_t * ch_lev_obj[50];

lv_obj_t * ch_Descrp_obj;


char buf_str[10];
char buf_str_temp[10];
char buf_str_txt[20];
uint8_t find_str_num;
lv_obj_t * ch_findBCK_obj;
lv_obj_t * ch_findlab_obj;
lv_style_t lab_style;

lv_obj_t * ch_msgbcktop_obj;
lv_obj_t * ch_msgtoptxt_obj;
lv_obj_t * ch_msgbck_obj;
lv_obj_t * ch_msgtxt_obj;
#ifdef USE_OLD_DESCRP
lv_obj_t * ch_disName_obj[DESCRP_NUM];
lv_obj_t * ch_disCtntBck_obj[DESCRP_NUM];
lv_style_t ch_disCtntBck_style;
lv_obj_t * ch_disCtnt_obj[DESCRP_NUM];
lv_obj_t * ch_disUnitBck_obj[DESCRP_NUM];
lv_obj_t * ch_disUnit_obj[DESCRP_NUM];
#else
lv_obj_t * ch_disBckTop[6];
lv_style_t ch_disBckTop_style;
lv_obj_t * ch_disCT_Top[11];
lv_obj_t * ch_disCT_Num[11];
lv_style_t ch_disCT_Num_style;
#endif
bool runstop_flag;
bool CH_Enter_flag;


}apprecv_ch_t;

struct appRecvWM_list_t
{
	uint16_t ID;
	apprecvSaveValue_t * parList_ptr;
	lv_obj_t * obj_background;
	int (*funok)(void* param);
	struct appRecvWM_list_t *next,*prev;
};
typedef struct appRecvWM_list_t appRecvWM_list ;



typedef struct{
double center;
uint8_t port;
float lev;
}apprecv_peaklist_t;

#define PEAKLIST_NUM 100
extern apprecv_peaklist_t apprecv_peaklist[PEAKLIST_NUM];
extern apprecv_ch_t * apprecv_ch;
extern int appRecvChannelSave(void * param);
extern int appRecvChannel(void * param);
extern void Exit_Chan(void);
extern void recv_peaklist_load_init(lv_obj_t * farther_obj);

#endif
