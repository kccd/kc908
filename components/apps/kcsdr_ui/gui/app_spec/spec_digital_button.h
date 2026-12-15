

#ifndef SPEC_DIGITAL_BUTTON_H_
#define SPEC_DIGITAL_BUTTON_H_

extern __modebasicparamset modebasicparamset;

extern uint8_t spec_edit_flag;
extern uint8_t marker_cnt;
extern lv_obj_t * ta_current;
void spec_dig_btn_init(void);
void spec_enter_func(void);

int spec_af_func(void *param);
int spec_rfcf_func(void *param);
int spec_lev_func(void *param);

#endif /* SPEC_DIGITAL_BUTTON_H_ */
