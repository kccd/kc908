#include "app_itfomt_init_value.h"
#include "app_itfomt_rw_txt.h"
#include "app_itfomt_basic.h"
#include "app_itfomt_spec_basic.h"
#include <stdio.h>

extern itfomt_basic_t * itfomt_basic;
extern itfomtSaveValue_t itfomtSaveValue;
extern char itfomt_ini[100];


void itfomtBootReadParam(void)
{
//	snprintf(itfomt_ini_path,100,"%s",cfg_ini_path);

	bool flag_read = false;
	if(itfomt_fopen_fil("./gui/app_itfomt.ini") != 0)
	 {
//		itfomtSaveValue.itfomt_mode = 0;
	 }
	 else
	 {
		 flag_read = itfomt_set_read_itfomt("MODE");
		 	 if(flag_read == true)
		 		 if(atoi(itfomt_ini) == 0 || atoi(itfomt_ini) == 1)
		 	 itfomtSaveValue.itfomt_mode = atoi(itfomt_ini);
//		 printf_str("MOde-->%d\n",itfomtSaveValue.itfomt_mode);
		 flag_read = itfomt_set_read_itfomt("SIG_FREQ");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >= 0 && atof(itfomt_ini) <= KC908FreqRange.RX_PORT12_MAXFREQ)
			 itfomtSaveValue.freq_value = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_FREQ_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >= 0)
			 itfomtSaveValue.freq_step = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_LEV_SHIFT");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >-200 && atof(itfomt_ini) < 200)
			 itfomtSaveValue.level_shift = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_LEV_SHIFT_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.level_shift_step = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_PHASE_SHIFT");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >= -360 && atof(itfomt_ini) <= 360)
			 itfomtSaveValue.phase_shift = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_PHASE_SHIFT_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.phase_shift_step = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_BW");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.ps_bw = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_BW_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.ps_bw_step = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_REFA");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >-140 && atof(itfomt_ini) < 20)
			 itfomtSaveValue.ps_gain1 = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_REFA_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.ps_gain1_step = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_DBDIVA");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.dbDivA = atoi(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_REFB");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >-140 && atof(itfomt_ini) < 20)
			 itfomtSaveValue.ps_gain2 = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_REFB_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.ps_gain2_step = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_DBDIVB");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.dbDivB = atoi(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_TRIGLEV");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >-160 && atof(itfomt_ini) < 20)
			 itfomtSaveValue.triggerLev = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_TRIGLEV_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.triggerLev_step = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_AVGTIMES");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >= 1  && atof(itfomt_ini) <= 20)
			 itfomtSaveValue.AverTimes = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_AVGTIMES_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >= 0  && atof(itfomt_ini) <= 50)
			 itfomtSaveValue.AverTimes_step = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("REFPORT");
		 	 if(flag_read == true)
		 		if(atoi(itfomt_ini) == PORT1 || atoi(itfomt_ini) == PORT2)
			 itfomtSaveValue.base_port = atoi(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_ABLEN");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.ablen = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SIG_ABLEN_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.ablen_step = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SPEC_CENTER");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >= 0 && atof(itfomt_ini) <= KC908FreqRange.RX_PORT12_MAXFREQ)
			 itfomtSaveValue.center_spec = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SPEC_CENTER_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >= 0)
			 itfomtSaveValue.center_step_spec = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SPEC_SPAN");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.span_spec = atof(itfomt_ini);
//		 	printf_str("span == %f\n",itfomtSaveValue.span_spec);
		 flag_read = itfomt_set_read_itfomt("SPEC_SPAN_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.span_step_spec = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SPEC_REFA");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >-140 && atof(itfomt_ini) < 20)
			 itfomtSaveValue.RefLevA_spec = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SPEC_REFA_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.RefLevA_step_spec = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SPEC_DBDIVA");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.RefA_scale_spec = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SPEC_REFB");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) >-140 && atof(itfomt_ini) < 20)
			 itfomtSaveValue.RefLevB_spec = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SPEC_REFB_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.RefLevB_step_spec = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SPEC_DBDIVB");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.RefB_scale_spec = atof(itfomt_ini);

		 flag_read = itfomt_set_read_itfomt("SPEC_RBW");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.rbw_spec = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SPEC_RBW_STEP");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.rbw_step_spec = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SPEC_ABLEN");
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.ABlen_spec = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("SPEC_ABLEN_STEP");
//		 printf_str("flag_read->%d\n",flag_read);
		 	 if(flag_read == true)
		 		if(atof(itfomt_ini) > 0)
			 itfomtSaveValue.ABlen_step_spec = atof(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("M1_FLAG");
//		 printf_str("flag_read->%d\n",flag_read);
			 if(flag_read == true)
				if(atoi(itfomt_ini) == 0 || atoi(itfomt_ini) == 1)
					    itfomtSaveValue.mrk_OnOff_flag[0] = atoi(itfomt_ini);
	      flag_read = itfomt_set_read_itfomt("M2_FLAG");
				 if(flag_read == true)
					if(atoi(itfomt_ini) == 0 || atoi(itfomt_ini) == 1)
						itfomtSaveValue.mrk_OnOff_flag[1] = atoi(itfomt_ini);
	      flag_read = itfomt_set_read_itfomt("M3_FLAG");
			 if(flag_read == true)
				if(atoi(itfomt_ini) == 0 || atoi(itfomt_ini) == 1)
					    itfomtSaveValue.mrk_OnOff_flag[2] = atoi(itfomt_ini);
	      flag_read = itfomt_set_read_itfomt("M4_FLAG");
				 if(flag_read == true)
					if(atoi(itfomt_ini) == 0 || atoi(itfomt_ini) == 1)
						itfomtSaveValue.mrk_OnOff_flag[3] = atoi(itfomt_ini);

		 flag_read = itfomt_set_read_itfomt("M1_POS_X");
					 if(flag_read == true)
						if(atoi(itfomt_ini) >= 0)
				        itfomtSaveValue.mrk_x[0] = atoi(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("M2_POS_X");
					 if(flag_read == true)
						if(atoi(itfomt_ini) >= 0)
						itfomtSaveValue.mrk_x[1] = atoi(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("M3_POS_X");
					 if(flag_read == true)
						if(atoi(itfomt_ini) >= 0)
						itfomtSaveValue.mrk_x[2] = atoi(itfomt_ini);
		 flag_read = itfomt_set_read_itfomt("M4_POS_X");
					 if(flag_read == true)
						if(atoi(itfomt_ini) >= 0)
						itfomtSaveValue.mrk_x[3] = atoi(itfomt_ini);

		 itfomt_fclose_fil();
	 }

}

void itfomtShutdownWriteParam(FILE *tp)
{
	fprintf(tp,"[MODE]=%1d;\n",itfomtSaveValue.itfomt_mode);
	fprintf(tp,"[SIG_FREQ]=%lf;\n",itfomtSaveValue.freq_value);
	fprintf(tp,"[SIG_FREQ_STEP]=%lf;\n", itfomtSaveValue.freq_step);
	fprintf(tp,"[SIG_LEV_SHIFT]=%f;\n", itfomtSaveValue.level_shift);
	fprintf(tp,"[SIG_LEV_SHIFT_STEP]=%f;\n", itfomtSaveValue.level_shift_step);
	fprintf(tp,"[SIG_PHASE_SHIFT]=%f;\n", itfomtSaveValue.phase_shift);
	fprintf(tp,"[SIG_PHASE_SHIFT_STEP]=%f;\n", itfomtSaveValue.phase_shift_step);
	fprintf(tp,"[SIG_BW]=%f;\n", itfomtSaveValue.ps_bw);
	fprintf(tp,"[SIG_BW_STEP]=%f;\n", itfomtSaveValue.ps_bw_step);
	fprintf(tp,"[SIG_REFA]=%f;\n", itfomtSaveValue.ps_gain1);
	fprintf(tp,"[SIG_REFA_STEP]=%f;\n", itfomtSaveValue.ps_gain1_step);
	fprintf(tp,"[SIG_DBDIVA]=%d;\n", itfomtSaveValue.dbDivA);
	fprintf(tp,"[SIG_REFB]=%f;\n", itfomtSaveValue.ps_gain2);
	fprintf(tp,"[SIG_REFB_STEP]=%f;\n", itfomtSaveValue.ps_gain2_step);
	fprintf(tp,"[SIG_DBDIVB]=%d;\n", itfomtSaveValue.dbDivB);
	fprintf(tp,"[SIG_TRIGLEV]=%f;\n", itfomtSaveValue.triggerLev);
	fprintf(tp,"[SIG_TRIGLEV_STEP]=%f;\n", itfomtSaveValue.triggerLev_step);
	fprintf(tp,"[SIG_AVGTIMES]=%lf;\n", itfomtSaveValue.AverTimes);
	fprintf(tp,"[SIG_AVGTIMES_STEP]=%lf;\n", itfomtSaveValue.AverTimes_step);
	fprintf(tp,"[REFPORT]=%d;\n", itfomtSaveValue.base_port);
	fprintf(tp,"[SIG_ABLEN]=%f;\n", itfomtSaveValue.ablen);
	fprintf(tp,"[SIG_ABLEN_STEP]=%lf;\n", itfomtSaveValue.ablen_step);
	fprintf(tp,"[SPEC_CENTER]=%lf;\n", itfomtSaveValue.center_spec);
	fprintf(tp,"[SPEC_CENTER_STEP]=%lf;\n", itfomtSaveValue.center_step_spec);
	fprintf(tp,"[SPEC_SPAN]=%lf;\n", itfomtSaveValue.span_spec);
	fprintf(tp,"[SPEC_SPAN_STEP]=%lf;\n", itfomtSaveValue.span_step_spec);
	fprintf(tp,"[SPEC_REFA]=%lf;\n", itfomtSaveValue.RefLevA_spec);
	fprintf(tp,"[SPEC_REFA_STEP]=%lf;\n", itfomtSaveValue.RefLevA_step_spec);
	fprintf(tp,"[SPEC_DBDIVA]=%lf;\n", itfomtSaveValue.RefA_scale_spec);
	fprintf(tp,"[SPEC_REFB]=%lf;\n", itfomtSaveValue.RefLevB_spec);
	fprintf(tp,"[SPEC_REFB_STEP]=%lf;\n", itfomtSaveValue.RefLevB_step_spec);
	fprintf(tp,"[SPEC_DBDIVB]=%lf;\n", itfomtSaveValue.RefB_scale_spec);
	fprintf(tp,"[SPEC_RBW]=%f;\n", itfomtSaveValue.rbw_spec);
	fprintf(tp,"[SPEC_RBW_STEP]=%f;\n", itfomtSaveValue.rbw_step_spec);
	fprintf(tp,"[SPEC_ABLEN]=%lf;\n", itfomtSaveValue.ABlen_spec);
	fprintf(tp,"[SPEC_ABLEN_STEP]=%lf;\n", itfomtSaveValue.ABlen_step_spec);
	fprintf(tp,"[M1_FLAG]=%1d;\n", itfomtSaveValue.mrk_OnOff_flag[0]);
	fprintf(tp,"[M2_FLAG]=%1d;\n", itfomtSaveValue.mrk_OnOff_flag[1]);
	fprintf(tp,"[M3_FLAG]=%1d;\n", itfomtSaveValue.mrk_OnOff_flag[2]);
	fprintf(tp,"[M4_FLAG]=%1d;\n", itfomtSaveValue.mrk_OnOff_flag[3]);
	fprintf(tp,"[M1_POS_X]=%d;\n", itfomtSaveValue.mrk_x[0]);
	fprintf(tp,"[M2_POS_X]=%d;\n", itfomtSaveValue.mrk_x[1]);
	fprintf(tp,"[M3_POS_X]=%d;\n", itfomtSaveValue.mrk_x[2]);
	fprintf(tp,"[M4_POS_X]=%d;\n", itfomtSaveValue.mrk_x[3]);
}

void itfomtItfInitSigMode(void)
{
//	itf_itfomt_RefPort(itfomtSaveValue.base_port);
	itf_set_itfomt_freq((int64_t)(itfomtSaveValue.freq_value * 1e6));
	itf_set_itfomt_AverTimes(itfomtSaveValue.AverTimes);
	itf_set_itfomt_Ref(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2);
	itf_itfomt_set_bw((int64_t)(itfomtSaveValue.ps_bw * 1e3));//(kHz)
	itf_get_realtime_value(&itfomt_basic->itfomt_realRefresh);
}

void itfomtItfInitSpecMode(void)
{


}
