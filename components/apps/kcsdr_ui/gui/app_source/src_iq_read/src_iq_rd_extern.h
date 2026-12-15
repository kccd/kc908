#ifndef GUI_APP_SRC_IQ_RD_EXTERN_H_
#define GUI_APP_SRC_IQ_RD_EXTERN_H_

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "../../common/win_msg.h"

typedef struct {
char real_file_path[200];
char relative_file_path[200];
char old_relative_file_path[200];

uint64_t file_samplerate;
uint64_t ChunkSize;

float start_time;
float stop_time;

float start_time_old;
float stop_time_old;

bool file_path_flag;
}src_iq_rd_filePath;

extern char src_iq_rd_status_buf[100];
extern src_iq_rd_filePath src_iqrd_filePath;
extern bool src_load_IQ_status_flag;
extern bool src_load_IQ_flag;
extern char src_iq_rd_file_path[200];
extern lv_font_t kcfont24equaldgt;
extern lv_task_t *src_iq_rd_load_task;

extern int src_iq_rd_basic(void * param);
extern void src_iq_rd_recover_mem(void);
extern void cfg_src_iq_load_enter_fun(void);
extern void cfg_src_iq_load_exit_fun(void);
#endif
