




#ifndef SPEC_PEAK_RECORD_H_
#define SPEC_PEAK_RECORD_H_

#define	OCCURRENCE_PROBABILITY	1

typedef struct peak_occur_prob
{
	uint32_t occur_cnt;
	uint32_t total_cnt;
	int64_t occur_freq;
	float occur_amp;
	int64_t occur_start_time;	//time stamp
	int64_t occur_off_time;		//time stamp
	int32_t occur_offaccum_time;
	uint8_t occur_cnted_flag;
	uint8_t occcur_totalcnt_ignore;
	struct peak_occur_prob * next;

}peak_occur_prob_list;

typedef struct peak_occur_per
{
	int64_t peak_freq_per_frame[400];
	float  peak_amp_per_frame[400];
}str_peak_occur_per_frame;

#define RAINBOW_H 200
#define RAINBOW_W 8
#define RAINBOW_START_POS_X	162
#define RAINBOW_START_POS_Y	(281)
typedef struct spec_rainbow_v
{
	lv_obj_t *line_boder;
	lv_style_t line_boder_style;
	lv_point_t line_boder_points[5];
	lv_obj_t *line[RAINBOW_H];
	lv_style_t line_style[RAINBOW_H];
	lv_point_t line_points[RAINBOW_H][2];
}str_peak_occur_rainbow;



//extern int64_t peak_freq_per_frame[400];
extern str_peak_occur_per_frame peak_occur_per_frame;
extern uint16_t pl_index_per_frame;

extern uint8_t peak_list_row_index;
extern uint8_t peak_filename_row_index;
extern bool spec_peakrecord_hidden;
extern lv_obj_t * peak_record_table;
extern peak_record20Str peak_record_read;
extern peak_record200Str peak_record200;
extern bool b_peak_list_read_display;

extern bool spec_peak_freqround_onoff_enable;

extern int8_t peak_start_jump_flag;

extern lv_obj_t * occufilter_slider;

void peak_record_table_create(void);
void peak_filename_table_create(void);
void peak_record_table_delete(void);
void peak_record_table_reflesh(void);
void peak_record_clear(void);
void peak_record_func(void);
void peak_record_hidden(void);
void peak_toreceiver_func(void);
void  spec_peak_list_add(void);
void  spec_peak_list_sub(void);
uint8_t peak_toreceiver_comfirm_func(uint8_t row_index);
void peak_toreceiver_back_func(void);
void peak_list_bg_clear(void);
void spec_peak_threshold_func(void);
void exit_peakthreshold_lab_set_text(uint8_t sign_db);
void spec_peakthreshold_add(void);
void spec_peakthreshold_sub(void);
void spec_peak_threshold_unit_update(void);
void spec_peak_threshold_display(void);
void spec_peak_threshold_and_line_update(void);

void spec_peak_freqgap_func(void);
void exit_peakfreqgap_lab_set_text(uint32_t mult);
void spec_peak_freqgap_display(void);
void spec_peakfreqgap_add(void);
void spec_peakfreqgap_sub(void);
void peak_record_spam_modify_refresh(float threshold_dBm);

void peak_filename_table_reflesh(void);
void peak_readlist_func(void);
void peak_filename_comfirm_func(uint8_t row_index);
void peak_readlist_back_func(void);
void  spec_peak_filename_add(void);
void spec_peak_filename_sub(void);
void peak_filename_bg_clear(void);
void spec_peak_filename_table_hidden(bool hid);
void power_on_read_peaklist(void);

void peak_occurrence_probability_counter(float threshold_dBm);
peak_occur_prob_list * peak_delete_occur_prob_list(peak_occur_prob_list * pHead);

void spec_peak_highoccuset_display(void);
void spec_peak_highoccuset_func(void);
void spec_peakOFH_add(void);
void spec_peakOFH_encode_add(void);
void spec_peakOFH_sub(void);
void spec_peakOFH_encode_sub(void);
void exit_peakOFH_lab_set_text(void);
void spec_peak_lowoccuset_display(void);
void spec_peak_lowoccuset_func(void);
void spec_peakOFL_add(void);
void spec_peakOFL_encode_add(void);
void spec_peakOFL_sub(void);
void spec_peakOFL_encode_sub(void);
void exit_peakOFL_lab_set_text(void);
void spec_peak_filter_midorside_func(void);
void spec_peak_freqround_onoff_func(void);
void spec_peak_occurfilter_onoff_func(void);

void spec_peak_startfreq_func(void);
void exit_peakstartfreq_lab_set_text(uint32_t mult);
void spec_peak_startfreq_display(void);
void spec_peakstartfreq_add(void);
void spec_peakstartfreq_sub(void);
void spec_peak_spacefreq_func(void);
void exit_peakspacefreq_lab_set_text(uint32_t mult);
void spec_peak_spacefreq_display(void);
void spec_peakspacefreq_add(void);
void spec_peakspacefreq_sub(void);

void occufilter_slider_init(void);
void occufilter_rainbow_init(void);
void occufilter_rainbow_hidden(bool hidden);


#endif
