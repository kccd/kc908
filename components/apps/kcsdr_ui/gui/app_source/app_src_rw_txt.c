//#include "string.h"
//#include <stdio.h>
//#include <stdbool.h>
//#include "../app_config/app_config.h"
//#ifdef use_pc_linux
//
//#else
//extern char cfg_ini_path[100];
//#endif
//extern char src_ini[100];
//extern FILE *fpRead_src_fil;
//
//int src_fopen_fil(char * path)
//{
//#ifdef use_pc_linux
//	if(NULL == (fpRead_src_fil = fopen(path,"r")))
//#else
//	char src_ini_path_temp[40];
//	snprintf(src_ini_path_temp,40,"%sapp_src.ini",cfg_ini_path);
//	if(NULL == (fpRead_src_fil = fopen(src_ini_path_temp,"r")))
//#endif
//	{
//		printf("app_src.ini is not exist!");
//		return -1;
//	}
//	else
//	{
//		return 0;
//	}
//}
//
//void src_fclose_fil(void)
//{
//	fclose(fpRead_src_fil);
//}
//
//void src_f_sanf_getValue(char * buf,char *buf_save)
//{
//
//	int i = 0,j = 0;
//	int buf_len = 0;
////	buf_len = sizeof(buf)/sizeof(char);
//	buf_len = 100;
////	printf("str=%s;len = %d\n",buf,buf_len);
//	while(i < buf_len)
//	{
//		if(buf[i] == '=')
//		{
//			break;
//		}
//		i++;
//	}
//	while(i < buf_len)
//	{
//		i++;
//		if(buf[i] != ';')
//		{
//			buf_save[j] = buf[i];
//			j++;
//		}
//		else
//		{
//			break;
//		}
//	}
//}
//
//bool src_set_read_src(char *head)
//{
//	char src_ini_t[100];
//	int i = 0;
//	memset(src_ini, 0, sizeof(src_ini));
//	memset(src_ini_t, 0, sizeof(src_ini_t));
//	do{
//		if(fgets(src_ini,sizeof(src_ini) - 1,fpRead_src_fil) == NULL)
//		{
//			return false;
//			break;
//		}
//		if((sscanf(src_ini,"[%[0-9a-zA-Z^ _]]",src_ini_t) == 1))
//		{
//			if(strcmp(head,src_ini_t) == 0)
//			{
//				i = i + 1;
//				break;
//			}
//		}
//	}while(feof(fpRead_src_fil) == 0);
//	if(feof(fpRead_src_fil) != 0)
//	{
//		return false;
//	}
//	memset(src_ini_t, 0, sizeof(src_ini_t));
//	src_f_sanf_getValue(src_ini,src_ini_t);
//	fseek(fpRead_src_fil,0,SEEK_SET);
//	snprintf(src_ini,100,"%s",src_ini_t);
//	return true;
//}
//
//
