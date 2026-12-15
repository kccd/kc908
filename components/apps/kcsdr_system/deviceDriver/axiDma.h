#ifndef __AXIDMA_H__
#define __AXIDMA_H__
#include <stdint.h>
#include <stdbool.h>
#include <semaphore.h>

typedef struct
{
    unsigned char *pbuf;
    uint16_t index;
}dmaData;

typedef enum {
    TX_ALLOC_FREE,
    TX_ALLOC_ANALOG,
    TX_ALLOC_FILE,
}tx_alloc_t;
struct axidmaFuncStr
{
    bool    (*dataInit)(void);
    bool    (*start)(bool is_fft);
    dmaData (*buf_get)(bool is_fft);
    int32_t (*buf_size)(bool is_fft);
    bool    (*stop)(bool is_fft);
    sem_t * (*once)(bool is_fft);
    sem_t * (*thread_sem)(bool is_fft);
    void    (*period_set)(bool is_fft, uint32_t period);
    bool    (*data_control)(bool is_fft, bool is_start);
    void    (*ref_time)(void);
    bool    (*status)(bool is_fft);
    int32_t * (*send_buf)(void);
    void    (*send_str)(uint32_t period_bytes);
    void    (*send_stop)(void);
    uint32_t (*tx_size)(uint32_t period_bytes);
    bool    (*tx_mem)(tx_alloc_t alloc_lev);
};

extern struct axidmaFuncStr axidma;
extern void axidma_strInit(void);
#endif

