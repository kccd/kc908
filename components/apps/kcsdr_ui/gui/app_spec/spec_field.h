

#ifndef SPEC_FIELD_H_
#define SPEC_FIELD_H_


#define		SPEC_FIELD_DBUVM_POS_X		(273)
#define		SPEC_FIELD_UNIT_POS_X		(344)



extern float spec_GantdB;
extern ONOFF_flag field_onoff[4];



void field_func(uint8_t x, menuStr * cur_menu);
void spec_field_alloff(void);
void off_current_field(uint8_t x);
void spec_field_lab_pos_refresh(void);

void update_fieldx_dBuVm(uint8_t mrk_x, float dBm, int64_t freq, float GantdB);

void exit_Gant_lab_set_text(bool sign_db);
void spec_Gant_add(void);
void spec_Gant_sub(void);


void mrk_field_func(void);
void spec_mrk_field_alloff(void);
void on_current_field(uint8_t x);


#endif
