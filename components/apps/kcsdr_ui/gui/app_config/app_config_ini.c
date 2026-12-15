#include "app_config_ini.h"
/***获取文本信息中的字符串,注：输入字符串中至少需要一个下划线，即A_B
 *str_format:[A_B_D]=C;
 *getStr:[A_B_D]=C;
 *Head:A
 *DataHead:A_B_D
 *Data_str:C
 *返回值：0 所有值都获取成功
 *返回值：-1 获取数据失败C
 *返回值：-2 获取头失败A
 *返回值：-3 或者文件头失败A_B_D
 */
int cfgGetHeadStr(char *getStr,char *Head,char *DataHead,char *Data_str)
{
	int status = 0;
	if((sscanf(getStr,"[%[a-zA-Z0-9^ _]]",DataHead) == 1))
	{
		if((sscanf(getStr,"%*[^=]=%[^;]",Data_str) != 1))
		   status = -1;

		if((sscanf(DataHead,"%[^_]",Head) != 1))
			status = -2;
	}
	else
 		status = -3;
	return  status;
}

/*获取一个字符串中的数据，并转换为无符号的16位整形，数据最大值为9999
 *CHID：输入的字符串：exp:av123b1
 *datanum:表示CHID的字符串长度
 *返回值是字符串中的数据大小：exp:1231
 */
uint16_t cfgGetCHNumID(char * CHID,int datanum)
{
	int i = 0,j = 0;
	char Num[5] = {0};
	uint16_t ret = 0;
	for(i = 0; i < datanum; i++)
	{
		 if(isdigit(CHID[i]) != 0)
		 {
			 Num[j] = CHID[i];
			 j++;
		 }
		 if(CHID[i] == 0)
		 {
			 break;
		 }
	}
	ret = atoi(Num);
	return ret;
}

