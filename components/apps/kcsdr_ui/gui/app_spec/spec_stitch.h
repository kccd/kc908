
#ifndef SPEC_STITCH_H_
#define	SPEC_STITCH_H_

extern uint8_t interpolation_flag;
extern uint8_t interpolation_flag_apeak;


typedef struct
{
	int64_t start;
	int64_t stop;
	int64_t current;
	bool     is_overload;
}sweep_str;

extern uint8_t suspend_flag;

void srpthread_init(void);
void srpthread_suspend(void);
void srpthread_resume(void);

void spec_wr_cnt_clear(void);

void * spec_pthread_getfunc(void *arg);
void * spec_pthread_calfunc(void *arg);

void spec_detect_cal_func_onstop(SPEC_DETECT dtc_m);























#endif
