#ifndef __POSTURE_H__
#define __POSTURE_H__

#include <stdbool.h>

struct posture_api
{
	bool (*init)(void);
	void (*filter)(float ax, float ay, float az,
				   float gx, float gy, float gz,
				   float mx, float my, float mz);
    void (*filter_6axis)(float ax, float ay, float az,
                    float gx, float gy, float gz);                   
	void (*result)(float *yaw, float *pitch, float *roll);
};
extern struct posture_api pose;
extern void posture_str_init(void);
#endif
