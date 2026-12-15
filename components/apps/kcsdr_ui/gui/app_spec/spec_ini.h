
#ifndef SPEC_INI_H
#define SPEC_INI_H



#define 	SPEC_PEAK_LIST_NAME_STRLEN	33

extern char spec_peaklist_filename[10][SPEC_PEAK_LIST_NAME_STRLEN + 1];
extern uint32_t list_file_cnt;

bool spec_param_save(void);
bool spec_param_load(void);
void spec_param_bound_check(void);
bool spec_peak_listsave(void);
bool spec_peak_listread(void);
bool spec_peak_file_load_to_table(const char *filename);


#endif
