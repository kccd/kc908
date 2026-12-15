#ifndef __TIME_FIFO_H__
#define __TIME_FIFO_H__

#include <stdint.h>
#include <pthread.h>
#include <stdbool.h>

// #define FIFO_DBG

#ifdef FIFO_DBG
#include <stdio.h>
#define FIFO_TRACE printf
#else
#define FIFO_TRACE(...)
#endif

typedef struct
{
    uint8_t *buf;
    uint32_t size;
    int32_t head;
    int32_t tail;
    bool    is_cover;
    uint32_t num;
    pthread_mutex_t mutex;
}fifo_obj;

struct timefifo_api
{
    fifo_obj * (* create)(uint32_t size);
    bool (*write)(fifo_obj *obj, const uint8_t *buf, uint32_t size);
    bool (*read)(fifo_obj *obj, uint8_t *buf, uint32_t size, uint32_t  offset, int32_t *index);
    bool (*read_idx)(fifo_obj *obj, uint8_t *buf, uint32_t size, int32_t index);
    uint32_t (*contents_num)(fifo_obj *obj);
    void (*clear)(fifo_obj *obj);
};
extern struct timefifo_api timefifo;

extern void timefifo_api_init(void);
#endif
