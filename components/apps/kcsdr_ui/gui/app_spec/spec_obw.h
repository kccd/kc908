

#ifndef SPEC_OBW_H_
#define SPEC_OBW_H_



typedef struct{
	float total_power;
	float lower_power;
	float upper_power;
	int64_t lower_freq;
	int64_t upper_freq;
	int64_t obw_bw_freq;
	int64_t obw_center_freq;
	uint16_t lower_freq_posx;
	uint16_t upper_freq_posx;

}_spec_obw_data_str;

extern plot_arrayStr * str_obw_array;	//amp:linear unit
extern _spec_obw_data_str spec_obw_data_str;
extern bool spec_meas_obw_enable;


void spec_meas_obw_func(void);

void peak_record_table_create(void);
void peak_record_table_delete(void);
void peak_record_table_reflesh(void);

#endif































