#include "src_iq_rd_basic.h"
src_iq_rd_filePath src_iqrd_filePath ={"","","",false};
bool src_load_IQ_flag = false;//正在加载文件的的标志(添加文件路径)(用于标识文件管理,此时在添加路径)
bool src_load_IQ_status_flag = false;//获取是否载入成功的标志
char src_iq_rd_status_buf[100];
lv_task_t *src_iq_rd_load_task;

