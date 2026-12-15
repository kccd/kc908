#include "app_tx_basic.h"
#include "../app_config/app_config_ini.h"
//#include "../app_config/app_config_ini.h"
extern txSaveValue_str  txSaveVal;
static char Head_str[30];
static char DataHead_str[30];
static char Data_str[50];

#ifdef use_pc_linux

#else
extern char cfg_ini_path[100];
#endif
char tx_ini[100];
FILE *fpRead_tx_fil;

int tx_fopen_fi(uint8_t style)
{
#ifdef use_pc_linux
	char tx_ini_path_temp[SAVE_FILE_PATH_LEN];
	if(style == 0)
		snprintf(tx_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_tx.ini","./gui/");
	else if(style == 1)
		snprintf(tx_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_tx_temp_file.ini","./gui/");


	if(NULL == (fpRead_tx_fil = fopen(tx_ini_path_temp,"r")))
#else
	char tx_ini_path_temp[SAVE_FILE_PATH_LEN];
	if(style == 0)
		snprintf(tx_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_tx.ini",cfg_ini_path);
	else if(style == 1)
		snprintf(tx_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_tx_temp_file.ini",cfg_ini_path);
	if(NULL == (fpRead_tx_fil = fopen(tx_ini_path_temp,"r")))
#endif
	{
		printf_str("app_tx.ini is not exist!");
		return -1;
	}
	else
	{
		return 0;
	}
}
static void tx_fclose_fi(void)
{
	fclose(fpRead_tx_fil);
}

void txShutdownWriteParam(FILE *tp)
{
	fprintf(tp,"[OUT_PORT]=%d;\n",txSaveVal.OutPort);
	fprintf(tp,"[FREQ_VALUE]=%ld;\n",txSaveVal.freq_value);
	fprintf(tp,"[FREQ_STEP]=%ld;\n",txSaveVal.freq_step);
	fprintf(tp,"[AMP_VALUE]=%f;\n",txSaveVal.amp_value);
	fprintf(tp,"[AMP_STEP]=%f;\n",txSaveVal.amp_step);
	fprintf(tp,"[AMPTRIG_MODE]=%d;\n",txSaveVal.ampTrig_mode);
	fprintf(tp,"[AMPTRIG_KEYMODE]=%d;\n",txSaveVal.ampTrig_KeyMode);
	fprintf(tp,"[AMPTRIG_KEYAUTOPROGMODE]=%d;\n",txSaveVal.ampTrig_KeyAutoProgMode);
	fprintf(tp,"[AMPTRIG_AUTOWPM]=%d;\n",txSaveVal.ampTrig_AutoWpm);
	fprintf(tp,"[AMPTRIG_AUTOWPM_STEP]=%d;\n",txSaveVal.ampTrig_AutoWpm_step);
	fprintf(tp,"[MODUONOFF_VALUE]=%d;\n",txSaveVal.moduONOFF_value);
	fprintf(tp,"[MODUTRIG_MODE]=%d;\n",txSaveVal.moduTrig_mode);
	fprintf(tp,"[MODUTRIG_KEYMODE]=%d;\n",txSaveVal.moduTrig_KeyMode);
	fprintf(tp,"[MODUTRIG_KEYAUTOPROGMODE]=%d;\n",txSaveVal.moduTrig_KeyAutoProgMode);
	fprintf(tp,"[MODUTRIG_AUTOWPM]=%d;\n",txSaveVal.moduTrig_AutoWpm);
	fprintf(tp,"[MODUTRIG_AUTOWPM_STEP]=%d;\n",txSaveVal.moduTrig_AutoWpm_step);
	fprintf(tp,"[MODUMODE]=%d;\n",txSaveVal.moduMode);
	fprintf(tp,"[MODUSIGSRCMODE]=%d;\n",txSaveVal.moduSigSrcMode);
	fprintf(tp,"[MODUSIGSRCTYPE]=%d;\n",txSaveVal.moduSigSrcType);
	fprintf(tp,"[AMFREQ]=%ld;\n",txSaveVal.AmFreq);
	fprintf(tp,"[AMDEPTH]=%d;\n",txSaveVal.AmDepth);
	fprintf(tp,"[AMDUTY]=%d;\n",txSaveVal.AmDuty);
	fprintf(tp,"[FMFREQ]=%ld;\n",txSaveVal.FmFreq);
	fprintf(tp,"[FMDEVIATION]=%ld;\n",txSaveVal.FmDeviation);
	fprintf(tp,"[FMDUTY]=%d;\n",txSaveVal.FmDuty);
	fprintf(tp,"[PMFREQ]=%ld;\n",txSaveVal.PmFreq);
	fprintf(tp,"[PMDEVIATION]=%d;\n",txSaveVal.PmDeviation);
	fprintf(tp,"[PMDUTY]=%d;\n",txSaveVal.PmDuty);

	fprintf(tp,"[AMFREQSTEP]=%ld;\n",txSaveVal.AmFreqStep);
	fprintf(tp,"[AMDEPTHSTEP]=%d;\n",txSaveVal.AmDepthStep);
	fprintf(tp,"[AMDUTYSTEP]=%d;\n",txSaveVal.AmDutyStep);
	fprintf(tp,"[FMFREQSTEP]=%ld;\n",txSaveVal.FmFreqStep);
	fprintf(tp,"[FMDEVIATIONSTEP]=%ld;\n",txSaveVal.FmDeviationStep);
	fprintf(tp,"[FMDUTYSTEP]=%d;\n",txSaveVal.FmDutyStep);
	fprintf(tp,"[PMFREQSTEP]=%ld;\n",txSaveVal.PmFreqStep);
	fprintf(tp,"[PMDEVIATIONSTEP]=%d;\n",txSaveVal.PmDeviationStep);
	fprintf(tp,"[PMDUTYSTEP]=%d;\n",txSaveVal.PmDutyStep);
}
void txShutdownWriteTempFileParam(FILE *tp)
{
	fprintf(tp,"[SAVE_CURSOR_MARKER]=%d;\n",appTx_leaveStatus.cursor_marker);
}
static void checktxMatchStr(void)
{
	if(txSaveVal.OutPort != PORT1 && txSaveVal.OutPort != PORT2)
	txSaveVal.OutPort = PORT1;

	if(txSaveVal.OutPort == PORT1)
	{
	   if(txSaveVal.freq_value < KC908FreqRange.TX_PORT1_MINFREQ || txSaveVal.freq_value > KC908FreqRange.TX_PORT1_MAXFREQ)
	   txSaveVal.freq_value = 1000.0;
	}
	else if(txSaveVal.OutPort == PORT2)
	{
	   if(txSaveVal.freq_value < KC908FreqRange.TX_PORT2_MINFREQ || txSaveVal.freq_value > KC908FreqRange.TX_PORT2_MAXFREQ)
	   txSaveVal.freq_value = 1000.0;
	}

	if(txSaveVal.OutPort == PORT1)
	{
	   if(txSaveVal.freq_step <= 0 || txSaveVal.freq_step > KC908FreqRange.TX_PORT1_MAXFREQ)
	   txSaveVal.freq_step = 1;
	}
	else if(txSaveVal.OutPort == PORT2)
	{
	   if(txSaveVal.freq_step <= 0 || txSaveVal.freq_step > KC908FreqRange.TX_PORT2_MAXFREQ)
	   txSaveVal.freq_step = 1;
	}

	if(txSaveVal.amp_value < -200 || txSaveVal.amp_value > 100)
	txSaveVal.amp_value = 0;

	if(txSaveVal.amp_step <= 0 || txSaveVal.amp_step > 119)
	txSaveVal.amp_step = 1.0;

	if(txSaveVal.ampTrig_mode > 2)
	txSaveVal.ampTrig_mode = 0;

	if(txSaveVal.ampTrig_KeyMode > 1)
	txSaveVal.ampTrig_KeyMode = 0;

	if(txSaveVal.ampTrig_KeyAutoProgMode > 1)
	txSaveVal.ampTrig_KeyAutoProgMode = 0;

	if(txSaveVal.ampTrig_AutoWpm < 5 || txSaveVal.ampTrig_AutoWpm > 99)
	txSaveVal.ampTrig_AutoWpm = 99;

	if(txSaveVal.ampTrig_AutoWpm_step < 1 || txSaveVal.ampTrig_AutoWpm_step > 99)
	txSaveVal.ampTrig_AutoWpm_step = 1;
	if(txSaveVal.moduONOFF_value > 1)
	txSaveVal.moduONOFF_value = 0;
	if(txSaveVal.moduTrig_mode > 2)
	txSaveVal.moduTrig_mode = 0;
	if(txSaveVal.moduTrig_KeyMode > 1)
	txSaveVal.moduTrig_KeyMode = 0;
	if(txSaveVal.moduTrig_KeyAutoProgMode > 1)
	txSaveVal.moduTrig_KeyAutoProgMode = 0;

	if(txSaveVal.moduTrig_AutoWpm < 5 || txSaveVal.moduTrig_AutoWpm > 99)
	txSaveVal.moduTrig_AutoWpm = 99;

	if(txSaveVal.moduTrig_AutoWpm_step < 1 || txSaveVal.moduTrig_AutoWpm_step > 99)
	txSaveVal.moduTrig_AutoWpm_step = 1;

	if(txSaveVal.moduMode > 2)
	txSaveVal.moduMode = 0;
	if(txSaveVal.moduSigSrcMode > 1)
	txSaveVal.moduSigSrcMode = 0;
	if(txSaveVal.moduSigSrcType > 1)
	txSaveVal.moduSigSrcType = 0;


	if(txSaveVal.AmFreq < 1 || txSaveVal.AmFreq > 1e6)
	txSaveVal.AmFreq = 1e3;


	if(txSaveVal.AmFreqStep < 1 || txSaveVal.AmFreqStep > 1e6)
	txSaveVal.AmFreqStep = 1e3;

	if(txSaveVal.AmDepth < 0 || txSaveVal.AmDepth > 100.0)
	txSaveVal.AmDepth = 100;

	if(txSaveVal.AmDepthStep <= 0 || txSaveVal.AmDepthStep > 100.0)
	txSaveVal.AmDepthStep = 1;

	if(txSaveVal.AmDuty < 0 || txSaveVal.AmDuty > 100.0)
	txSaveVal.AmDuty = 100;

	if(txSaveVal.AmDutyStep <= 0 || txSaveVal.AmDutyStep > 100.0)
	txSaveVal.AmDutyStep = 1;


	if(txSaveVal.FmFreq < 1 || txSaveVal.FmFreq > 1e6)
	txSaveVal.FmFreq = 1e3;

	if(txSaveVal.FmFreqStep < 1 || txSaveVal.FmFreqStep > 1e6)
	txSaveVal.FmFreqStep = 1e3;

	if(txSaveVal.FmDeviation < 0 || txSaveVal.FmDeviation > 1e6)
	txSaveVal.FmDeviation = 1e3;

	if(txSaveVal.FmDeviationStep <= 0 || txSaveVal.FmDeviationStep > 1e6)
	txSaveVal.FmDeviationStep = 1e3;

	if(txSaveVal.FmDuty < 0 || txSaveVal.FmDuty > 100.0)
	txSaveVal.FmDuty = 100;

	if(txSaveVal.FmDutyStep <= 0 || txSaveVal.FmDutyStep > 100.0)
	txSaveVal.FmDutyStep = 1;


	if(txSaveVal.PmFreq < 1 || txSaveVal.PmFreq > 1e6)
	txSaveVal.PmFreq = 1e3;

	if(txSaveVal.PmFreqStep < 1 || txSaveVal.PmFreqStep > 1e6)
	txSaveVal.PmFreqStep = 1e3;

	if(txSaveVal.PmDeviation < 0 || txSaveVal.PmDeviation > 1e6)
	txSaveVal.PmDeviation = 0;

	if(txSaveVal.PmDeviationStep <= 0 || txSaveVal.PmDeviationStep > 1e6)
	txSaveVal.PmDeviationStep = 1;

	if(txSaveVal.PmDuty < 0 || txSaveVal.PmDuty > 100.0)
	txSaveVal.PmDuty = 100;

	if(txSaveVal.PmDutyStep <= 0 || txSaveVal.PmDutyStep > 100.0)
	txSaveVal.PmDutyStep = 1;
}
static int txMatchStr(void)
{
	if(strcmp(DataHead_str,"OUT_PORT") == 0)
	{
		txSaveVal.OutPort = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FREQ_VALUE") == 0)
	{
		txSaveVal.freq_value = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FREQ_STEP") == 0)
	{
		txSaveVal.freq_step = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMP_VALUE") == 0)
	{
		txSaveVal.amp_value = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMP_STEP") == 0)
	{
		txSaveVal.amp_step = atof(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMPTRIG_MODE") == 0)
	{
		txSaveVal.ampTrig_mode = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMPTRIG_KEYMODE") == 0)
	{
		txSaveVal.ampTrig_KeyMode = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMPTRIG_KEYAUTOPROGMODE") == 0)
	{
		txSaveVal.ampTrig_KeyAutoProgMode = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMPTRIG_AUTOWPM") == 0)
	{
		txSaveVal.ampTrig_AutoWpm = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMPTRIG_AUTOWPM_STEP") == 0)
	{
		txSaveVal.ampTrig_AutoWpm_step = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"MODUONOFF_VALUE") == 0)
	{
		txSaveVal.moduONOFF_value = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"MODUTRIG_MODE") == 0)
	{
		txSaveVal.moduTrig_mode = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"MODUTRIG_KEYMODE") == 0)
	{
		txSaveVal.moduTrig_KeyMode = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"MODUTRIG_KEYAUTOPROGMODE") == 0)
	{
		txSaveVal.moduTrig_KeyAutoProgMode = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"MODUTRIG_AUTOWPM") == 0)
	{
		txSaveVal.moduTrig_AutoWpm = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"MODUTRIG_AUTOWPM_STEP") == 0)
	{
		txSaveVal.moduTrig_AutoWpm_step = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"MODUMODE") == 0)
	{
		txSaveVal.moduMode = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"MODUSIGSRCMODE") == 0)
	{
		txSaveVal.moduSigSrcMode = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"MODUSIGSRCTYPE") == 0)
	{
		txSaveVal.moduSigSrcType = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMFREQ") == 0)
	{
		txSaveVal.AmFreq = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMDEPTH") == 0)
	{
		txSaveVal.AmDepth = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMDUTY") == 0)
	{
		txSaveVal.AmDuty = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FMFREQ") == 0)
	{
		txSaveVal.FmFreq = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FMDEVIATION") == 0)
	{
		txSaveVal.FmDeviation = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FMDUTY") == 0)
	{
		txSaveVal.FmDuty = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"PMFREQ") == 0)
	{
		txSaveVal.PmFreq = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"PMDEVIATION") == 0)
	{
		txSaveVal.PmDeviation = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"PMDUTY") == 0)
	{
		txSaveVal.PmDuty = atoi(Data_str);
		return 0;
	}

	if(strcmp(DataHead_str,"AMFREQSTEP") == 0)
	{
		txSaveVal.AmFreqStep = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMDEPTHSTEP") == 0)
	{
		txSaveVal.AmDepthStep = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"AMDUTYSTEP") == 0)
	{
		txSaveVal.AmDutyStep = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FMFREQSTEP") == 0)
	{
		txSaveVal.FmFreqStep = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FMDEVIATIONSTEP") == 0)
	{
		txSaveVal.FmDeviationStep = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"FMDUTYSTEP") == 0)
	{
		txSaveVal.FmDutyStep = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"PMFREQSTEP") == 0)
	{
		txSaveVal.PmFreqStep = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"PMDEVIATIONSTEP") == 0)
	{
		txSaveVal.PmDeviationStep = atoi(Data_str);
		return 0;
	}
	if(strcmp(DataHead_str,"PMDUTYSTEP") == 0)
	{
		txSaveVal.PmDutyStep = atoi(Data_str);
		return 0;
	}
	return 0;
}

static int txMatchStrTempFile(void)
{
	if(strcmp(DataHead_str,"SAVE_CURSOR_MARKER") == 0)
	{
		if(atoi(Data_str) >= 0 || atoi(Data_str) <= 100)
			appTx_leaveStatus.cursor_marker = atoi(Data_str);
		return 0;
	}
	return 0;
}
static int txMatchStruct(uint8_t style)
{
	int getstatus = 0;
	getstatus = cfgGetHeadStr(tx_ini,Head_str,DataHead_str,Data_str);
//	printf_str("head =%s;\nheaddata=%s;\ndata_str=%s\n",Head_str,DataHead_str,Data_str);
	if(getstatus != 0)return getstatus;
	if(style == 0)
		txMatchStr();
	else if(style == 1)
		txMatchStrTempFile();
	return 0;
}
static void txBootReadBasicParam(uint8_t style)
{
  if(tx_fopen_fi(style) != 0)
	{
		return;
	}
	int getstatus = -1;

	do{
		if(fgets(tx_ini,sizeof(tx_ini) - 1,fpRead_tx_fil) == NULL)
		{
			break;
		}
		getstatus = txMatchStruct(style);
		if(getstatus != 0)
		{
#ifdef READINIDEBUG
		if(getstatus != -3)
		{
			 printf_str("status = %d;head =%s;headdata=%s;data_str=%s\n",getstatus,Head_str,DataHead_str,Data_str);
		}
		else
		{
			if(strcmp(tx_ini,"\n") != 0)
			printf_str("read data is NULL or >>:%s\n",tx_ini);
		}
#endif
		}
	}while(feof(fpRead_tx_fil) == 0);
	tx_fclose_fi();
}


void txBootReadParam(void)
{
	txBootReadBasicParam(0);
	checktxMatchStr();
	txBootReadBasicParam(1);
#ifdef use_pc_linux
	remove("./gui/app_tx_temp_file.ini");//删除原文件
#else
	char tx_ini_path_temp[SAVE_FILE_PATH_LEN];
	snprintf(tx_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_tx_temp_file.ini",cfg_ini_path);
	remove(tx_ini_path_temp);
#endif
}

//txShutdownWriteParam
int tx_set_save_config(void (*write_fun)( FILE *fp_Write_tp),uint8_t style)
{
	   FILE *fp_Write_tp;
#ifdef use_pc_linux
		fp_Write_tp = fopen("./gui/temp.ini","w");
#else
		char tx_ini_path_temp[SAVE_FILE_PATH_LEN];
		char tx_ini_path_temp_t[SAVE_FILE_PATH_LEN];
		snprintf(tx_ini_path_temp_t,SAVE_FILE_PATH_LEN,"%stemp.ini",cfg_ini_path);
		fp_Write_tp = fopen(tx_ini_path_temp_t,"w");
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
			remove("./gui/app_tx.ini");//删除原文件
			rename("./gui/temp.ini","./gui/app_tx.ini");//将临时文件名改为原文件名
		}
		else if(style == 1)
		{
			remove("./gui/app_tx_temp_file.ini");
			rename("./gui/temp.ini","./gui/app_tx_temp_file.ini");
		}
#else
		if(style == 0)
		{
			snprintf(tx_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_tx.ini",cfg_ini_path);
		}
		else if(style == 1)
		{
			snprintf(tx_ini_path_temp,SAVE_FILE_PATH_LEN,"%sapp_tx_temp_file.ini",cfg_ini_path);
		}
	snprintf(tx_ini_path_temp_t,SAVE_FILE_PATH_LEN,"%stemp.ini",cfg_ini_path);
	remove(tx_ini_path_temp);
	rename(tx_ini_path_temp_t,tx_ini_path_temp);
#endif
	return 0;
}
