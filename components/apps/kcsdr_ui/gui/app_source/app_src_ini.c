#include "app_source_basic.h"
#include "../app_config/app_config_ini.h"
extern srcSaveValue_str  srcSaveVal;
static char Head_str[30];
static char DataHead_str[30];
static char Data_str[50];

#ifdef use_pc_linux

#else
extern char cfg_ini_path[100];
#endif
char src_ini[100];
FILE *fpRead_src_fil;

int src_fopen_fi(uint8_t style)
{
#ifdef use_pc_linux
	char src_ini_path_temp[SAVE_FILE_PATH_LEN];
	if(style == 0)
		snprintf(src_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_src.ini","./gui/");
	else if(style == 1)
		snprintf(src_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_src_temp_file.ini","./gui/");


	if(NULL == (fpRead_src_fil = fopen(src_ini_path_temp,"r")))
#else
	char src_ini_path_temp[SAVE_FILE_PATH_LEN];
	if(style == 0)
		snprintf(src_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_src.ini",cfg_ini_path);
	else if(style == 1)
		snprintf(src_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_src_temp_file.ini",cfg_ini_path);
	if(NULL == (fpRead_src_fil = fopen(src_ini_path_temp,"r")))
#endif
	{
		printf_str("app_src.ini is not exist!");
		return -1;
	}
	else
	{
		return 0;
	}
}
static void src_fclose_fi(void)
{
	fclose(fpRead_src_fil);
}
void srcShutdownWriteParam(FILE *tp)
{
	fprintf(tp,"[OUT_PORT]=%d;\n",srcSaveVal.OutPort);
	fprintf(tp,"[FREQ]=%.6f;\n",srcSaveVal.freq_value);
	fprintf(tp,"[FREQ_STEP]=%.6f;\n",srcSaveVal.freq_step);
	fprintf(tp,"[AMP]=%.0f;\n",srcSaveVal.amp_value);
	fprintf(tp,"[AMP_STEP]=%.0f;\n",srcSaveVal.amp_step);
	fprintf(tp,"[DEMOD_MODE]=%d;\n",srcSaveVal.demodMode);
	fprintf(tp,"[AM_FREQ]=%.3f;\n",srcSaveVal.AmFreq);
	fprintf(tp,"[AM_FREQ_STEP]=%.3f;\n",srcSaveVal.AmFreq_step);
	fprintf(tp,"[AM_DEPTH]=%d;\n",srcSaveVal.AmDepth);
	fprintf(tp,"[AM_DEPTH_STEP]=%d;\n",srcSaveVal.AmDepth_step);
	fprintf(tp,"[AM_SRC_FROM]=%d;\n",srcSaveVal.AmSrcFrom);
	fprintf(tp,"[FM_FREQ]=%.3f;\n",srcSaveVal.FmFreq);
	fprintf(tp,"[FM_FREQ_STEP]=%.3f;\n",srcSaveVal.FmFreq_step);
	fprintf(tp,"[FM_DEVIATION]=%.3f;\n",srcSaveVal.FmDeviation);
	fprintf(tp,"[FM_DEVIATION_STEP]=%.3f;\n",srcSaveVal.FmDeviation_step);
	fprintf(tp,"[FM_SRC_FROM]=%d;\n",srcSaveVal.FmSrcFrom);
	fprintf(tp,"[PM_FREQ]=%.3f;\n",srcSaveVal.PmFreq);
	fprintf(tp,"[PM_FREQ_STEP]=%.3f;\n",srcSaveVal.PmFreq_step);
	fprintf(tp,"[PM_DEVIATION]=%d;\n",srcSaveVal.PmDeviation);
	fprintf(tp,"[PM_DEVIATION_STEP]=%u;\n",srcSaveVal.PmDeviation_step);
	fprintf(tp,"[PM_SRC_FROM]=%d;\n",srcSaveVal.PmSrcFrom);
	fprintf(tp,"[IQ_SEND_MODE]=%u;\n",srcSaveVal.IQ_Send_mode);
}
void srcShutdownWriteTempFileParam(FILE *tp)
{
	fprintf(tp,"[SAVE_CURSOR_MARKER]=%d;\n",appSrc_leaveStatus.cursor_marker);
}
static void checkSrcMatchStr(void)
{
	if(srcSaveVal.OutPort != PORT1 && srcSaveVal.OutPort != PORT2)
	srcSaveVal.OutPort = PORT1;

		if(srcSaveVal.OutPort == PORT1)
		{
		   if(srcSaveVal.freq_value < KC908FreqRange.TX_PORT1_MINFREQ || srcSaveVal.freq_value > KC908FreqRange.TX_PORT1_MAXFREQ)
		   srcSaveVal.freq_value = 1000.0;
		}
		else if(srcSaveVal.OutPort == PORT2)
		{
		   if(srcSaveVal.freq_value < KC908FreqRange.TX_PORT2_MINFREQ || srcSaveVal.freq_value > KC908FreqRange.TX_PORT2_MAXFREQ)
		   srcSaveVal.freq_value = 1000.0;
		}

		if(srcSaveVal.OutPort == PORT1)
		{
		   if(srcSaveVal.freq_step <= 0 || srcSaveVal.freq_step > KC908FreqRange.TX_PORT1_MAXFREQ)
		   srcSaveVal.freq_step = 1;
		}
		else if(srcSaveVal.OutPort == PORT2)
		{
		   if(srcSaveVal.freq_step <= 0 || srcSaveVal.freq_step > KC908FreqRange.TX_PORT2_MAXFREQ)
		   srcSaveVal.freq_step = 1;
		}

		if(srcSaveVal.amp_value < -200 || srcSaveVal.amp_value > 100)
		srcSaveVal.amp_value = 0;

		if(srcSaveVal.amp_step <= 0 || srcSaveVal.amp_step > 119)
		srcSaveVal.amp_step = 1.0;

		if(srcSaveVal.demodMode >= Src_Demod_Other)
		srcSaveVal.demodMode = Src_Demod_OFF;


		if(srcSaveVal.AmFreq < 0 || srcSaveVal.AmFreq > 1000.0)
		srcSaveVal.AmFreq = 1.0;


		if(srcSaveVal.AmFreq_step <= 0 || srcSaveVal.AmFreq_step > 1000.0)
		srcSaveVal.AmFreq_step = 1.0;


		if(srcSaveVal.AmDepth < 0 || srcSaveVal.AmDepth > 100.0)
		srcSaveVal.AmDepth = 100;

		if(srcSaveVal.AmDepth_step <= 0 || srcSaveVal.AmDepth_step > 100.0)
		srcSaveVal.AmDepth_step = 1;

		if(srcSaveVal.AmSrcFrom >= Src_MIC_Other)
		srcSaveVal.AmSrcFrom = Src_COS_INTERNAL;


		if(srcSaveVal.FmFreq < 0 || srcSaveVal.FmFreq > 1000.0)
		srcSaveVal.FmFreq = 1.0;

		if(srcSaveVal.FmFreq_step <= 0 || srcSaveVal.FmFreq_step > 1000.0)
		srcSaveVal.FmFreq_step = 1.0;

		if(srcSaveVal.FmDeviation < 0 || srcSaveVal.FmDeviation > 1000.0)
		srcSaveVal.FmDeviation = 1.0;

		if(srcSaveVal.FmDeviation_step <= 0 || srcSaveVal.FmDeviation_step > 1000.0)
		srcSaveVal.FmDeviation_step = 1.0;

		if(srcSaveVal.FmSrcFrom >= Src_MIC_Other)

		srcSaveVal.FmSrcFrom = Src_COS_INTERNAL;

		if(srcSaveVal.PmFreq < 0 || srcSaveVal.PmFreq > 1000.0)
		srcSaveVal.PmFreq = 1.0;

		if(srcSaveVal.PmFreq_step <= 0 || srcSaveVal.PmFreq_step > 1000.0)
		srcSaveVal.PmFreq_step = 1.0;

		if(srcSaveVal.PmDeviation > 36000)
		srcSaveVal.PmDeviation = 180;

		if(srcSaveVal.PmDeviation_step == 0 || srcSaveVal.PmDeviation_step > 36000)
		srcSaveVal.PmDeviation_step = 1;

		if(srcSaveVal.PmSrcFrom >= Src_MIC_Other)
		srcSaveVal.PmSrcFrom = Src_COS_INTERNAL;

		if(srcSaveVal.IQ_Send_mode != 0 && srcSaveVal.IQ_Send_mode !=1)
		srcSaveVal.IQ_Send_mode = 0;

}
static int srcMatchStr(void)
{
	if(strcmp(DataHead_str,"OUT_PORT") == 0)
	{
		srcSaveVal.OutPort = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FREQ") == 0)
	{

		srcSaveVal.freq_value = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FREQ_STEP") == 0)
	{
		srcSaveVal.freq_step = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMP") == 0)
	{
		srcSaveVal.amp_value = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMP_STEP") == 0)
	{
		srcSaveVal.amp_step = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"DEMOD_MODE") == 0)
	{
		int mode = atoi(Data_str);
        srcSaveVal.demodMode = mode >= Src_Demod_OFF && mode <= Src_Demod_IQ ? mode : Src_Demod_OFF;
		return 0;
	}
	if(strcmp(DataHead_str,"AM_FREQ") == 0)
	{
		srcSaveVal.AmFreq = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AM_FREQ_STEP") == 0)
	{
		srcSaveVal.AmFreq_step = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AM_DEPTH") == 0)
	{
		srcSaveVal.AmDepth = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AM_DEPTH_STEP") == 0)
	{
		srcSaveVal.AmDepth_step = atoi(Data_str);
		return 0;
	}

	if(strcmp(DataHead_str,"AM_SRC_FROM") == 0)
	{
		srcSaveVal.AmSrcFrom = atoi(Data_str);
		return 0;
	}

	if(strcmp(DataHead_str,"FM_FREQ") == 0)
	{
		srcSaveVal.FmFreq = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FM_FREQ_STEP") == 0)
	{
		srcSaveVal.FmFreq_step = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FM_DEVIATION") == 0)
	{
		srcSaveVal.FmDeviation = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FM_DEVIATION_STEP") == 0)
	{
		srcSaveVal.FmDeviation_step = atof(Data_str);
		return 0;
	}

	if(strcmp(DataHead_str,"FM_SRC_FROM") == 0)
	{
		srcSaveVal.FmSrcFrom = atoi(Data_str);
		return 0;
	}

	if(strcmp(DataHead_str,"PM_FREQ") == 0)
	{
		srcSaveVal.PmFreq = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"PM_FREQ_STEP") == 0)
	{
		srcSaveVal.PmFreq_step = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"PM_DEVIATION") == 0)
	{
		srcSaveVal.PmDeviation = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"PM_DEVIATION_STEP") == 0)
	{
		srcSaveVal.PmDeviation_step = atoi(Data_str);
		return 0;
	}

	if(strcmp(DataHead_str,"PM_SRC_FROM") == 0)
	{
		srcSaveVal.PmSrcFrom = atoi(Data_str);
		return 0;
	}

	if(strcmp(DataHead_str,"IQ_SEND_MODE") == 0)
	{
		srcSaveVal.IQ_Send_mode = atoi(Data_str);
		return 0;
	}
	return 0;
}

static int srcMatchStrTempFile(void)
{
	if(strcmp(DataHead_str,"SAVE_CURSOR_MARKER") == 0)
	{
		if(atoi(Data_str) >= 0 || atoi(Data_str) <= 100)
			appSrc_leaveStatus.cursor_marker = atoi(Data_str);
		return 0;
	}
	return 0;
}
static int srcMatchStruct(uint8_t style)
{
	int getstatus = 0;
	getstatus = cfgGetHeadStr(src_ini,Head_str,DataHead_str,Data_str);
//	printf_str("head =%s;\nheaddata=%s;\ndata_str=%s\n",Head_str,DataHead_str,Data_str);
	if(getstatus != 0)return getstatus;
	if(style == 0)
		srcMatchStr();
	else if(style == 1)
		srcMatchStrTempFile();
	return 0;
}
static void srcBootReadBasicParam(uint8_t style)
{
  if(src_fopen_fi(style) != 0)
	{
		return;
	}
	int getstatus = -1;

	do{
		if(fgets(src_ini,sizeof(src_ini) - 1,fpRead_src_fil) == NULL)
		{
			break;
		}
		getstatus = srcMatchStruct(style);
		if(getstatus != 0)
		{
#ifdef READINIDEBUG
		if(getstatus != -3)
		{
			 printf_str("status = %d;head =%s;headdata=%s;data_str=%s\n",getstatus,Head_str,DataHead_str,Data_str);
		}
		else
		{
			if(strcmp(src_ini,"\n") != 0)
			printf_str("read data is NULL or >>:%s\n",src_ini);
		}
#endif
		}
	}while(feof(fpRead_src_fil) == 0);
	src_fclose_fi();
}


void srcBootReadParam(void)
{
	srcBootReadBasicParam(0);
	checkSrcMatchStr();
	srcBootReadBasicParam(1);
#ifdef use_pc_linux
	remove("./gui/app_src_temp_file.ini");//删除原文件
#else
	char src_ini_path_temp[SAVE_FILE_PATH_LEN];
	snprintf(src_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_src_temp_file.ini",cfg_ini_path);
	remove(src_ini_path_temp);
#endif
}

//srcShutdownWriteParam
int src_set_save_config(void (*write_fun)( FILE *fp_Write_tp),uint8_t style)
{
	   FILE *fp_Write_tp;
#ifdef use_pc_linux
		fp_Write_tp = fopen("./gui/temp.ini","w");
#else
		char src_ini_path_temp[SAVE_FILE_PATH_LEN];
		char src_ini_path_temp_t[SAVE_FILE_PATH_LEN];
		snprintf(src_ini_path_temp_t,SAVE_FILE_PATH_LEN,"%stemp.ini",cfg_ini_path);
		fp_Write_tp = fopen(src_ini_path_temp_t,"w");
#endif
		if(fp_Write_tp == NULL)
		{
#ifdef READINIDEBUG
			printf_str("temp.ini is write error!");
#endif
			return -1;
		}
		write_fun(fp_Write_tp);
		fclose(fp_Write_tp);

#ifdef use_pc_linux
		if(style == 0)
		{
			remove("./gui/app_src.ini");//删除原文件
			rename("./gui/temp.ini","./gui/app_src.ini");//将临时文件名改为原文件名
		}
		else if(style == 1)
		{
			remove("./gui/app_src_temp_file.ini");
			rename("./gui/temp.ini","./gui/app_src_temp_file.ini");
		}
#else
		if(style == 0)
		{
			snprintf(src_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_src.ini",cfg_ini_path);
		}
		else if(style == 1)
		{
			snprintf(src_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_src_temp_file.ini",cfg_ini_path);
		}
	snprintf(src_ini_path_temp_t,SAVE_FILE_PATH_LEN,"%stemp.ini",cfg_ini_path);
	remove(src_ini_path_temp);
	rename(src_ini_path_temp_t,src_ini_path_temp);
#endif
	return 0;
}
