#include "app_itfomt_rw_txt.h"
#include "string.h"
#include "app_itfomt_init_value.h"
#include <stdbool.h>
#ifdef use_pc_linux

#else
extern char cfg_ini_path[100];
#endif
char itfomt_ini[100];

FILE *fpRead_itfomt_fil;
int itfomt_fopen_fil(char * path)
{
#ifdef use_pc_linux
//	if(NULL == (fpRead_itfomt_fil = fopen("./gui/app_itfomt.ini","r")))
	if(NULL == (fpRead_itfomt_fil = fopen(path,"r")))
#else
	char itfomt_ini_path_temp[40];
	snprintf(itfomt_ini_path_temp,40,"%sapp_itfomt.ini",cfg_ini_path);
	if(NULL == (fpRead_itfomt_fil = fopen(itfomt_ini_path_temp,"r")))
#endif
	{
		printf_str("app_itfomt.ini is not exist!");
		return -1;
	}
	else
	{
		return 0;
	}
}

void itfomt_fclose_fil(void)
{
	fclose(fpRead_itfomt_fil);
}

void itfomt_f_sanf_getValue(char * buf,char *buf_save)
{

	int i = 0,j = 0;
	int buf_len = 0;
//	buf_len = sizeof(buf)/sizeof(char);
	buf_len = 100;
//	printf_str("str=%s;len = %d\n",buf,buf_len);
	while(i < buf_len)
	{
		if(buf[i] == '=')
		{
			break;
		}
		i++;
	}
	while(i < buf_len)
	{
		i++;
		if(buf[i] != ';')
		{
			buf_save[j] = buf[i];
			j++;
		}
		else
		{
			break;
		}
	}
//	printf_str("i = %d;j = %d;buf_len = %d\n",i,j,buf_len);
}

bool itfomt_set_read_itfomt(char *head)
{
	char itfomt_ini_t[100];
	int i = 0;
	memset(itfomt_ini, 0, sizeof(itfomt_ini));
	memset(itfomt_ini_t, 0, sizeof(itfomt_ini_t));
	do{
		if(fgets(itfomt_ini,sizeof(itfomt_ini) - 1,fpRead_itfomt_fil) == NULL)
		{
			return false;
			break;
		}
		if((sscanf(itfomt_ini,"[%[0-9a-zA-Z^ _]]",itfomt_ini_t) == 1))
		{
			if(strcmp(head,itfomt_ini_t) == 0)
			{
				i = i + 1;
				break;
			}
		}
	}while(feof(fpRead_itfomt_fil) == 0);
	if(feof(fpRead_itfomt_fil) != 0)
	{
		return false;
	}
	memset(itfomt_ini_t, 0, sizeof(itfomt_ini_t));
	itfomt_f_sanf_getValue(itfomt_ini,itfomt_ini_t);
	fseek(fpRead_itfomt_fil,0,SEEK_SET);
	snprintf(itfomt_ini,100,"%s",itfomt_ini_t);
	return true;
}

//static void F_printf(FILE *fp_Write_tp,char * str,char * value)
//{
//	snprintf(itfomt_ini,100,str,value);
//    fputs(itfomt_ini,fp_Write_tp);
//}
//itfomtShutdownWriteParam
int itfomt_set_save_config(void (*write_fun)( FILE *fp_Write_tp))
{
	   FILE *fp_Write_tp;
#ifdef use_pc_linux
//	    fp_Write_in = fopen("./gui/app_config/sysitfomtini.txt","r");
		fp_Write_tp = fopen("./gui/temp.txt","w");
#else
		char itfomt_ini_path_temp[40];
		char itfomt_ini_path_temp_t[40];
//		sprintf(itfomt_ini_path_temp,"%ssysitfomtini.txt",cfg_ini_path);
//		fp_Write_in = fopen(itfomt_ini_path_temp,"r");
		snprintf(itfomt_ini_path_temp_t,40,"%stemp.txt",cfg_ini_path);
		fp_Write_tp = fopen(itfomt_ini_path_temp_t,"w");
#endif
		if( fp_Write_tp == NULL)
		{
			printf_str("temp.txt is write error!");
			return -1;
		}
		write_fun(fp_Write_tp);
		fclose(fp_Write_tp);

#ifdef use_pc_linux
	remove("./gui/app_itfomt.ini");//删除原文件
	rename("./gui/temp.txt","./gui/app_itfomt.ini");//将临时文件名改为原文件名
#else

	snprintf(itfomt_ini_path_temp,40,"%sapp_itfomt.ini",cfg_ini_path);
	snprintf(itfomt_ini_path_temp_t,40,"%stemp.txt",cfg_ini_path);
	remove(itfomt_ini_path_temp);
	rename(itfomt_ini_path_temp_t,itfomt_ini_path_temp);
#endif
	return 0;
}

