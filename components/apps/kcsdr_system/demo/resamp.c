#include <stdio.h>
#include <math.h>
#include "hb_taps.h"
#include "resamp.h"
#include "../debug.h"

struct resample_func_str   resample;

#define MAXIMUM_NUM     (32000)

static float hb_state[hb_ntaps];
static unsigned int hb_pos = 0;
static float sym_phase = 0.0;
static float in_buf[MAXIMUM_NUM];
static float out_buf[MAXIMUM_NUM];

static int resamp(const float *in, int insize, float *out, int *outsize, float sym_adj)
{
    if(!in || !out || !outsize) {
        return -1;
    }
    if(*outsize < insize) {
        return -1;
        //reserve enough space for out
    }

    unsigned int o = 0;
    for(int i = 0; i < insize; i++) {
        //calculate new phase after read input
        float new_sym_phase = sym_phase - 1.0f;
        //read input
        hb_pos = (hb_pos + 1 ) % hb_ntaps;
        hb_state[hb_pos] = in[i];
        //need to produce output
        if(new_sym_phase < 0) {
            //get fractional phase
            int idx = round(sym_phase < 0 ? 0 : sym_phase * hb_nsteps);
            //update new phase
            sym_phase = new_sym_phase + sym_adj;
            // interpolator
            float y = 0.0;
            for(int j = 0; j < hb_ntaps; j++) {
		unsigned int hb_idx = (hb_pos - j) % hb_ntaps;
                y += hb_taps[idx][j] * hb_state[hb_idx];
            }
            out[o++] = y;
        } else {
            //no output
            sym_phase = new_sym_phase;
        }
    }
    *outsize = o;
    return 0;
}
void rsp_exec(float complex *in, uint16_t in_num, float complex *out, uint16_t *out_num,float ratio)
{
    if(in_num > MAXIMUM_NUM)
    {
        log_warn("in num is out of range: %d\n", in_num);
        in_num = MAXIMUM_NUM;
    }

    for(int i = 0; i < in_num; i++)
    {
        in_buf[i] = crealf(in[i]);
    }
    int out_number = in_num;

    resamp(in_buf, in_num, out_buf, &out_number, ratio);
    for(int i = 0; i < out_number; i++)
    {
        out[i] = out_buf[i];
    }

    *out_num = out_number;
}
/*
int main(int argc, char *argv[])
{
    if(argc < 3) {
        printf("usage: %s [in.f32] [out.f32]\n", argv[0]);
        return -1;
    }

    FILE *in = fopen(argv[1], "rb");
    FILE *out = fopen(argv[2], "wb");
    if(!in || !out) {
        printf("failed to open files\n");
        return -2;
    }

    float inbuf[1024];
    int insize;
    float outbuf[1024];
    int outsize;

    while(1) {
        insize = fread(inbuf, sizeof(float), 1024, in);
        outsize = 1024;
        resamp(inbuf, insize, outbuf, &outsize, 96.0/44.1);
        fwrite(outbuf, sizeof(float), outsize, out);
        if(insize < 1024) break;
    }

    fclose(in);
    fclose(out);
    return 0;
}
*/
void resample_str_init(void)
{
    resample.exec = rsp_exec;
}