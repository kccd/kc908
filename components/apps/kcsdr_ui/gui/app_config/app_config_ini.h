#ifndef APP_CONFIG_INI_H_
#define APP_CONFIG_INI_H_
#include "string.h"
#include <stdbool.h>
#include <stdio.h>
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>

//#define READINIDEBUG

#define SAVE_FILE_PATH_LEN  200
extern char cfg_ini_path[100];

/***获取文本信息中的字符串
 *str_format:[A_B]=C;
 *getStr:[A_B]=C;
 *Head:A
 *DataHead:A_B
 *Data_str:C
 *返回值：0 所有值都获取成功
 *返回值：-1 获取数据失败C
 *返回值：-2 获取头失败A
 *返回值：-3 或者文件头失败A_B
 */
extern int cfgGetHeadStr(char *getStr,char *Head,char *DataHead,char *Data_str);


/*获取一个字符串中的数据，并转换为无符号的16位整形，数据最大值为9999
 *CHID：输入的字符串：exp:av123b1
 *datanum:表示CHID的字符串长度
 *返回值是字符串中的数据大小：exp:1231
 */
extern uint16_t cfgGetCHNumID(char * CHID,int datanum);

#endif
