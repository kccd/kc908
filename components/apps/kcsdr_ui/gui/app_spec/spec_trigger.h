/*
 * spec_trigger.h
 *
 *  Created on: Feb 26, 2020
 *      Author: kchsc
 */

#ifndef GUI_APP_SPEC_SPEC_TRIGGER_H_
#define GUI_APP_SPEC_SPEC_TRIGGER_H_




void spec_trig_video_func(void);
void spec_trig_ifpower_func(void);
void spec_trig_freerun_func(void);

void exit_trg_lab_set_text(uint8_t sign_db);
void spec_trg_add(void);
void spec_trg_sub(void);

void spec_trigger_unit_update(void);
void spec_trigger_display(void);
void spec_trigger_and_line_update(void);

void spec_display_trigger(bool enable);
uint8_t spec_trigger_compare(void);


#endif /* GUI_APP_SPEC_SPEC_TRIGGER_H_ */
