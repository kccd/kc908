#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "timeFifo.h"
#include "../debug.h"
struct timefifo_api timefifo;

static fifo_obj * timefifo_create(uint32_t size)
{
    fifo_obj *obj = (fifo_obj *)malloc(sizeof(fifo_obj));
    assert(obj != NULL);
    memset(obj, 0, sizeof(fifo_obj));
    obj->buf = (uint8_t *)malloc(size);
    assert(obj->buf != NULL);
    obj->size = size;

    pthread_mutexattr_t attr = mutex_robust();
    pthread_mutex_init(&obj->mutex, &attr);

    return obj;
}
static bool timefifo_write(fifo_obj *obj, const uint8_t *buf, uint32_t size)
{
    if((!obj) || (!buf) || (obj->size < size))
    {
        return false;
    }

    mutex_get(&obj->mutex);

    int str = obj->tail;
    int first_copy = obj->size - obj->tail;
    int second_copy = 0;
    if(first_copy >= size)
    {
        first_copy = size;
    }
    else
    {
        second_copy = size - first_copy;
    }

    obj->tail += first_copy + second_copy;
    obj->num += first_copy + second_copy;
    if(obj->num > obj->size)
    {
        obj->num = obj->size;
    }
    if(obj->tail >= obj->size)
    {
        obj->tail -= obj->size;

        obj->is_cover = true;
    }
    if(obj->is_cover)
    {
        obj->head = obj->tail;
    }
    FIFO_TRACE("write start index = %d, first_copy = %d, second_copy = %d\n"
               "tail = %d, head = %d, is_cover = %d\n",
               str, first_copy, second_copy, obj->tail, obj->head, obj->is_cover);

    memcpy(obj->buf + str, buf, first_copy);
    memcpy(obj->buf, buf + first_copy, second_copy);

    pthread_mutex_unlock(&obj->mutex);

    return true;
}
static bool timefifo_read(fifo_obj *obj, uint8_t *buf, uint32_t size, uint32_t  offset, int32_t *index)
{
    if((!obj) || (!buf) || (obj->num < size) || (offset >= obj->num)
    ||(!index))
    {
        return false;
    }

    mutex_get(&obj->mutex);

    int str = obj->head + offset;
    if(str >= obj->size)
    {
        str -= obj->size;
    }
    *index = str;

    int first_copy = obj->size - str;
    int second_copy = 0;
    if(first_copy >= size)
    {
        first_copy = size;
    }
    else
    {
        second_copy = size - first_copy;
    }


    FIFO_TRACE("read start index = %d, first_copy = %d, second_copy = %d\n"
               "tail = %d, head = %d\n",
               str, first_copy, second_copy, obj->tail, obj->head);

    memcpy(buf, obj->buf + str, first_copy);
    memcpy(buf + first_copy, obj->buf, second_copy);

    pthread_mutex_unlock(&obj->mutex);

    return true;
}
static bool timefifo_read_idx(fifo_obj *obj, uint8_t *buf, uint32_t size, int32_t index)
{
    if((!obj) || (!buf) || (obj->num < size))
    {
        return false;
    }

    mutex_get(&obj->mutex);

    int str = index;
    if((str > 0) && (str >= obj->size))
    {
        str -= obj->size;
    }
    else if(str < 0)
    {
        str += obj->size;
    }

    int first_copy = obj->size - str;
    int second_copy = 0;
    if(first_copy >= size)
    {
        first_copy = size;
    }
    else
    {
        second_copy = size - first_copy;
    }


    FIFO_TRACE("[idx]read start index = %d, first_copy = %d, second_copy = %d\n"
               "tail = %d, head = %d\n",
               str, first_copy, second_copy, obj->tail, obj->head);

    memcpy(buf, obj->buf + str, first_copy);
    memcpy(buf + first_copy, obj->buf, second_copy);

    pthread_mutex_unlock(&obj->mutex);

    return true;
}
static void timefifo_clear(fifo_obj *obj)
{
    mutex_get(&obj->mutex);
    obj->head = 0;
    obj->tail = 0;
    obj->is_cover = 0;
    obj->num = 0;
    pthread_mutex_unlock(&obj->mutex);
}
static uint32_t timefifo_contents_num(fifo_obj *obj)
{
    mutex_get(&obj->mutex);

    uint32_t num = obj->num;
    pthread_mutex_unlock(&obj->mutex);
    return num;
}
void timefifo_api_init(void)
{
    timefifo.create = timefifo_create;
    timefifo.write = timefifo_write;
    timefifo.read = timefifo_read;
    timefifo.contents_num = timefifo_contents_num;
    timefifo.clear = timefifo_clear;
    timefifo.read_idx = timefifo_read_idx;
}
