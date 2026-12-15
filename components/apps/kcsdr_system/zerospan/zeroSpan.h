#ifndef __ZERO_SPAN_H__
#define __ZERO_SPAN_H__

#include <stdbool.h>
#include <stdint.h>

#define SPEC_ZERO_SPAN_P        (800)

typedef enum
{
    SWEEP,
    ZERO_SPAN,
}spec_mode;
typedef struct 
{
    bool is_trig;
    float lev;
}trig_t;

struct zerospan_api
{
    bool (*init)(void);
    bool (*start)(void);
    bool (*stop)(void);
    uint32_t (*get_sweep_time)(void);
    void (*set_sweep_time)(float time);
    void (*set_trig_lev)(const trig_t * trig);
};

extern struct zerospan_api zerospan;

extern void zerospan_str_init(void);
#endif
