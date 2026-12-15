#include <liquid/liquid.h>
#include <stdio.h>
#include <math.h>
#include "./agc.h"
#include "../debug.h"

struct agc_func_str agc;

#ifdef USE_SLEF_AGC
#define DB_2_LINEAR(db) (powf(10, (db * 1e-3f / 20.0f)))
#define AGC_BUF_SIZE    (8192)
struct self_agc
{
    float gain;
    int   avg_num;
    float ref;
    float fast_decay;
    float mid_decay;
    float decay;
    float slow_decay;
    float fast_attack;
    float mid_attack;
    float attack;
    float slow_attack;
    float gain_min;
    float gain_max;
    float output_limit;
    float buf[AGC_BUF_SIZE];
    float input_mult;
};
#endif

static struct
{
    agc_crcf            obj;

#ifdef USE_SLEF_AGC
    struct self_agc     self;
#endif
    bool                reset;
    demoTypeEnum        type;
    AgcResponseLevel    response_level;
    pthread_mutex_t     mutex_data;    
}agc_val;

static bool agc_init(void)
{
    bool ret = true;

    agc_val.obj = agc_crcf_create();
    agc.bw_set(0.01f);

    pthread_mutexattr_t attr = mutex_robust();
    if (pthread_mutex_init(&agc_val.mutex_data, &attr) != 0) {
        log_error("mutex init error!\n");
    }
#ifdef USE_SLEF_AGC
    agc_val.self.gain = 1.0f;
    agc_val.self.avg_num = 32;
    agc_val.self.ref = 0.15f; //fm,am :0.25 ;cw :0.18;iq : 0.15
    agc_val.self.gain_min = 1e-6f;
    agc_val.self.gain_max = 1e6f;
    agc_val.self.fast_attack = DB_2_LINEAR(150);
    agc_val.self.mid_attack = DB_2_LINEAR(70);
    agc_val.self.attack = DB_2_LINEAR(40);//fm,am : 40 ;cw : 5;iq : 15
    agc_val.self.slow_attack = DB_2_LINEAR(10);
    agc_val.self.slow_decay = DB_2_LINEAR(-10);
    agc_val.self.decay = DB_2_LINEAR(-80);
    agc_val.self.mid_decay = DB_2_LINEAR(-150);
    agc_val.self.fast_decay = DB_2_LINEAR(-200);
    agc_val.self.output_limit = 0.95f;
    agc_val.self.input_mult = 1;
#endif
    agc_val.response_level = kAgcSlow;//kAgcFast; //kAgcMid; //kAgcSlow;   

    return ret;
}


#define AGC_LIMIT   (2)
static void agc_bw_set(float bw)
{
    agc_crcf_set_bandwidth(agc_val.obj, bw);
}
#ifdef USE_SLEF_AGC
static void agc_self_exec(float *buf, int size)
{
    int avg_cnt = 0;
    float power = 0;

    for(int i = 0; i < size; i++)
    {
        buf[i] = buf[i] * agc_val.self.gain * agc_val.self.input_mult;
        power += buf[i] * buf[i];       

        if(++avg_cnt >= agc_val.self.avg_num)
        {
            power = power / avg_cnt;

            if (power > agc_val.self.ref) {
                float decay_val = agc_val.self.slow_decay;

                if (power > (7 * agc_val.self.ref)) {
                    decay_val = agc_val.self.fast_decay;
                } else if (power > (4 * agc_val.self.ref)) {
                    decay_val = agc_val.self.mid_decay;
                } else if (power > (2 * agc_val.self.ref)) {
                    decay_val = agc_val.self.decay;
                }

                agc_val.self.gain *= decay_val;
                if (agc_val.self.gain < agc_val.self.gain_min) {
                    agc_val.self.gain = agc_val.self.gain_min;
                }                
            } else if (power < agc_val.self.ref) {
                float attack_val = agc_val.self.slow_attack;

                if (power < (0.4f * agc_val.self.ref)) {
                    attack_val = agc_val.self.fast_attack;
                } else if (power < (0.7f * agc_val.self.ref)) {
                    attack_val = agc_val.self.mid_attack;
                } else if (power < (0.9f * agc_val.self.ref)) {
                    attack_val = agc_val.self.attack;
                }

                agc_val.self.gain *= attack_val;

                if (agc_val.self.gain > agc_val.self.gain_max) {
                    agc_val.self.gain = agc_val.self.gain_max;
                }
            }

            power = 0;
            avg_cnt = 0;
        }

        if (buf[i] > agc_val.self.output_limit) {
            buf[i] = agc_val.self.output_limit;

            // log_warn("agc too large!\n");
        } else if (buf[i] < -agc_val.self.output_limit) {
            buf[i] = -agc_val.self.output_limit;

            // log_warn("agc too small!\n");
        }
    }
}
#endif
static void agc_exec(float complex *in, float complex *out, uint32_t size)
{
    if(size > AGC_BUF_SIZE)
    {
        log_warn("agc size out of range: %d\n", size);
        size = AGC_BUF_SIZE;
    }
#ifndef USE_SLEF_AGC
    if(agc_val.reset == true)
    {
        printf("reset agc parameters!\n");
        agc_val.reset = false;
        agc_crcf_reset(agc_val.obj);
    }
    agc_crcf_execute_block(agc_val.obj, in, size, out);
    for(int i = 0; i < size; i++)
    {
        if(crealf(out[i]) > AGC_LIMIT)
        {
            out[i] = AGC_LIMIT;
        }
        else if(crealf(out[i]) < -AGC_LIMIT)
        {
            out[i] = -AGC_LIMIT;
        }
    }
#else    
    for(int i = 0; i < size; i++)
    {
        agc_val.self.buf[i] = crealf(in[i]);
    }

    mutex_get(&agc_val.mutex_data);
    agc_self_exec(agc_val.self.buf, size);
    if (pthread_mutex_unlock(&agc_val.mutex_data) != 0) {
        perror("unlock mutex failed!");
    }     

    for(int i = 0; i < size; i++)
    {
        out[i] = agc_val.self.buf[i];
    }
#endif    
}
#ifdef USE_SLEF_AGC
static void agc_speed_modify(void) {
    typedef struct {
        float fast;
        float mid;
        float normal;
        float slow;
    }Attack;

    // 3s
    // 1s
    // 0.1s
    static const Attack fm_attack[] = {
        {0, 0, 0, 0}, // off
        {20, 20, 20, 10}, // slow
        {80, 40, 20, 10}, // mid
        {150, 100, 50, 10}, // fast
    };

    static const Attack am_attack[] = {
        {0, 0, 0, 0}, // off
        {15, 12, 10, 10}, // slow
        {40, 20, 15, 10}, // mid
        {150, 100, 50, 10}, // fast
    };

    static const Attack usb_attack[] = {
        {0, 0, 0, 0}, // off
        {15, 12, 10, 10}, // slow
        {40, 20, 15, 10}, // mid
        {150, 100, 50, 10}, // fast
    };

    static const Attack lsb_attack[] = {
        {0, 0, 0, 0}, // off
        {15, 12, 10, 10}, // slow
        {40, 20, 15, 10}, // mid
        {150, 100, 50, 10}, // fast
    };

    static const Attack cw_attack[] = {
        {0, 0, 0, 0}, // off
        {10, 10, 10, 10}, // slow
        {30, 15, 12, 10}, // mid
        {150, 100, 50, 10}, // fast
    };

    static const Attack iq_attack[] = {
        {0, 0, 0, 0}, // off
        {13, 12, 11, 10}, // slow
        {30, 15, 12, 10}, // mid
        {150, 100, 50, 10}, // fast
    };                


    switch (agc_val.type) {
        case EN_FM: {
            agc_val.self.input_mult = 1;
            agc_val.self.ref = 0.023f;
            agc_val.self.fast_attack = 
            DB_2_LINEAR(fm_attack[agc_val.response_level].fast);
            agc_val.self.mid_attack = 
            DB_2_LINEAR(fm_attack[agc_val.response_level].mid);
            agc_val.self.attack = 
            DB_2_LINEAR(fm_attack[agc_val.response_level].normal);
            agc_val.self.slow_attack = 
            DB_2_LINEAR(fm_attack[agc_val.response_level].slow);            
        }break;        
        case EN_AM: {
            agc_val.self.input_mult = 2;
            agc_val.self.ref = 0.023f;
            agc_val.self.fast_attack = 
            DB_2_LINEAR(am_attack[agc_val.response_level].fast);
            agc_val.self.mid_attack = 
            DB_2_LINEAR(am_attack[agc_val.response_level].mid);
            agc_val.self.attack = 
            DB_2_LINEAR(am_attack[agc_val.response_level].normal);
            agc_val.self.slow_attack = 
            DB_2_LINEAR(am_attack[agc_val.response_level].slow);             
        }break;
        case EN_USB: {
            agc_val.self.input_mult = 100;
            agc_val.self.ref = 0.15f;
            agc_val.self.fast_attack = 
            DB_2_LINEAR(usb_attack[agc_val.response_level].fast);
            agc_val.self.mid_attack = 
            DB_2_LINEAR(usb_attack[agc_val.response_level].mid);
            agc_val.self.attack = 
            DB_2_LINEAR(usb_attack[agc_val.response_level].normal);
            agc_val.self.slow_attack = 
            DB_2_LINEAR(usb_attack[agc_val.response_level].slow);             
        }break;        
        case EN_LSB: {
            agc_val.self.input_mult = 100;
            agc_val.self.ref = 0.15f;
            agc_val.self.fast_attack = 
            DB_2_LINEAR(lsb_attack[agc_val.response_level].fast);
            agc_val.self.mid_attack = 
            DB_2_LINEAR(lsb_attack[agc_val.response_level].mid);
            agc_val.self.attack = 
            DB_2_LINEAR(lsb_attack[agc_val.response_level].normal);
            agc_val.self.slow_attack = 
            DB_2_LINEAR(lsb_attack[agc_val.response_level].slow);             
        }break;
        case EN_CW: {
            agc_val.self.input_mult = 100;
            agc_val.self.ref = 0.18f;
            agc_val.self.fast_attack = 
            DB_2_LINEAR(cw_attack[agc_val.response_level].fast);
            agc_val.self.mid_attack = 
            DB_2_LINEAR(cw_attack[agc_val.response_level].mid);
            agc_val.self.attack = 
            DB_2_LINEAR(cw_attack[agc_val.response_level].normal);
            agc_val.self.slow_attack = 
            DB_2_LINEAR(cw_attack[agc_val.response_level].slow);             
        }break;
        case EN_IQ: {
            agc_val.self.input_mult = 100;
            agc_val.self.ref = 0.15f;
            agc_val.self.fast_attack = 
            DB_2_LINEAR(iq_attack[agc_val.response_level].fast);
            agc_val.self.mid_attack = 
            DB_2_LINEAR(iq_attack[agc_val.response_level].mid);
            agc_val.self.attack = 
            DB_2_LINEAR(iq_attack[agc_val.response_level].normal);
            agc_val.self.slow_attack = 
            DB_2_LINEAR(iq_attack[agc_val.response_level].slow);             
        }break;
        default: {
            agc_val.self.input_mult = 1;
            agc_val.self.ref = 0.023f;
            agc_val.self.fast_attack = DB_2_LINEAR(10);
            agc_val.self.mid_attack = DB_2_LINEAR(10);
            agc_val.self.attack = DB_2_LINEAR(8);
            agc_val.self.slow_attack = DB_2_LINEAR(3);             
        }break;
    } 
}

static void agc_AgcResponse(AgcResponseLevel level) {

    log_debug("agc level: %d\n", level);
    mutex_get(&agc_val.mutex_data);
    agc_val.response_level = level;
    agc_speed_modify();
    if (pthread_mutex_unlock(&agc_val.mutex_data) != 0) {
        perror("unlock mutex failed!");
    }    
}

static void agc_reset(demoTypeEnum type)
{
    mutex_get(&agc_val.mutex_data);
    agc_val.type = type;
    agc_speed_modify();
    if (pthread_mutex_unlock(&agc_val.mutex_data) != 0) {
        perror("unlock mutex failed!");
    }    
}
#else 
static void agc_reset(void)
{
    agc_val.reset = true;
}
#endif

void agc_str_init(void)
{
    agc.init = agc_init;
    agc.bw_set = agc_bw_set;
    agc.exec = agc_exec;
    agc.reset = agc_reset;
    agc.AgcResponse = agc_AgcResponse;
}