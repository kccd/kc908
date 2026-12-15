

#ifndef SPEC_SEMI_TRANSPARENT_H_
#define SPEC_SEMI_TRANSPARENT_H_


#define 	SPEC_SHIFT_STEP_BK_SIZE_X 430
#define 	SPEC_SEMI_SPACE_SIZE_X 10
//	SPEC_SHIFT_STEP_LAB_SIZE_X = ( (SPEC_SHIFT_STEP_BK_SIZE_X - SPEC_SEMI_SPACE_SIZE_X) / 3) - SPEC_SEMI_SPACE_SIZE_X;
#define 	SPEC_SHIFT_STEP_LAB_SIZE_X 130

#define 	SPEC_PEAK_FREQGAP_BK_SIZE_X 430
#define 	SPEC_PEAK_FREQGAP_LAB_SIZE_X 130



typedef struct {
lv_obj_t *bankground_obj;
lv_style_t bankground_sty;
lv_obj_t *button_obj[12];
lv_style_t button_sty;
lv_style_t button_sel_sty;
lv_obj_t *on_button_lab[12];
lv_style_t on_button_lab_sty;
uint8_t button_index;
}semi_transparent_win;

typedef struct {
lv_obj_t *lab_semi_input;
lv_style_t lab_semi_input_sty;
lv_obj_t *lab_semi_input_val;
lv_style_t lab_semi_input_val_sty;

}semi_transparent_input;


extern bool spec_into_sft_step_flag;
extern bool spec_into_peak_freqgap_flag;
extern bool spec_into_rbw_step_flag;
extern semi_transparent_input semi_transp_input;

extern semi_transparent_win semi_transp_step_win;
extern semi_transparent_win semi_transp_freqgap_win;
extern uint8_t spec_step_flag;


int spec_shift_step_func(void);
void spec_shift_step_exit(void);
void spec_shift_step_add(void);
void spec_shift_step_sub(void);

int spec_peak_freqgap_func_nouse(void);
void spec_peak_freqgap_add(void);
void spec_peak_freqgap_sub(void);
void spec_peak_freqgap_mult10_func(void);
void spec_peak_freqgap_div10_func(void);
void spec_peak_freqgap_back_func(void);
void spec_peak_freqgap_round_func(void);

int spec_rbw_step_func(void);
void spec_rbw_step_exit(void);
void spec_rbw_step_add(void);
void spec_rbw_step_sub(void);
void spec_rbw_step_mult10_func(void);
void spec_rbw_step_div10_func(void);
void spec_rbw_step_back_func(void);
void spec_rbw_step_round_func(void);

void into_input_set_edit(void);

void spec_center_step_mult10_func(void);
void spec_center_step_div10_func(void);
//void spec_step_step_func(void);
void spec_center_step_round_func(uint8_t style);
void spec_step_back_func(void);
void spec_step_sub_center_custom_func(void);
void spec_step_sub_center_10_func(uint8_t span_div_x);
void spec_step_sub_back_func(void);

void spec_semi_transp_input_hidden(void);

void spec_step_exit_active_centerorspan_type(void);
void spec_step_exit_active_rbw_type(void);

void spec_semi_input_display_delay_off(void);




#endif
