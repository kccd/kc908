/*
 * queue.c
 *
 *  Created on: Dec 30, 2019

 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "spec_display.h"
#include "spec_queue.h"

spec_stitch_pos_str spec_stitch_pos;
Queue spec_data_seg;

/**
 * Queue_Init - init a queue
 * @q: pointer of queue
 * @size: size of buffer in queue
 *
 * Must be called when started.
 */
void queue_init(void)
{
//    q->buf = (char *)malloc(sizeof(char) * size);
	spec_data_seg.buf = &spec_stitch_pos;
	spec_data_seg.read = 0;
	spec_data_seg.write = 0;
	spec_data_seg.size = SPEC_STITCH_QUEUE_SIZE;
	spec_data_seg.space = SPEC_STITCH_QUEUE_SIZE;
}

void queue_clear(void)
{
	spec_data_seg.read = 0;
	spec_data_seg.write = 0;
	spec_data_seg.size = SPEC_STITCH_QUEUE_SIZE;
	spec_data_seg.space = SPEC_STITCH_QUEUE_SIZE;
}

/**
 * Queue_Destroy - destroy a queue
 * @q: pointer of queue
 */
void queue_destroy(void)
{
//    free(q->buf);
}

/**
 * Queue_Empty - tests whether a queue is empty
 * @q: the queue to test
 */
bool queue_empty(void)
{
    return (spec_data_seg.space == spec_data_seg.size);
}

/**
 * Queue_Full - tests whether a queue is full
 * @q: the queue to test
 */
bool queue_full(void)
{
    return (spec_data_seg.space == 0);
}

/**
 * AddQueue - add a byte to queue
 * @q: the queue to add to
 * @val: the char to add
 */
//bool add_queue(Queue *q, char val)
bool add_queue(uint8_t f_rw_pos, uint16_t s_rw_pos)
{
    if (!queue_full())
    {
//        q->buf[q->write] = val;
    	spec_data_seg.buf->frame_rw_pos[spec_data_seg.write] = f_rw_pos;
    	spec_data_seg.buf->seg_rw_pos[spec_data_seg.write] = s_rw_pos;
    	spec_data_seg.write = (spec_data_seg.write + 1) % spec_data_seg.size;
    	spec_data_seg.space--;
        return true;
    }
    else
    {
    	debug("queue full\n");
    	return false;
    }
}

/**
 * DelQueue - delete a byte from queue
 * @q: the queue to delete from
 * @val: the char deleted
 */
//bool del_queue(Queue *q, char *val)
bool del_queue(uint8_t * f_rw_pos, uint16_t * s_rw_pos)
{
    if (!queue_empty())
    {
//        *val = q->buf[q->read];
    	*f_rw_pos = spec_data_seg.buf->frame_rw_pos[spec_data_seg.read];
    	*s_rw_pos = spec_data_seg.buf->seg_rw_pos[spec_data_seg.read];
    	spec_data_seg.read = (spec_data_seg.read + 1) % spec_data_seg.size;
    	spec_data_seg.space++;
        return true;
    }
    else
	{
		debug("queue empty\n");
		return false;
	}
}

void just_test_queue(void)
{
	uint16_t i;
	uint8_t r_f_rw_pos;
	uint16_t r_s_rw_pos;
	for(i=0; i<257; i++)
	{
		add_queue(257-i, i);
	}
	for(i=0; i<257; i++)
	{
		del_queue(&r_f_rw_pos, &r_s_rw_pos);
		debug("r_f_rw_pos=%d,r_s_rw_pos=%d\n", r_f_rw_pos, r_s_rw_pos);
	}
	debug("test finished\n");
}

/**
 * WriteQueue - write buffers to queue
 * @q: the queue to write in
 * @buf: pointer of write buffer
 * @len: length of write buffer
 */
//int write_queue(Queue *q, char *buf, unsigned int len)
//{
//    unsigned int ret = 0;
//    unsigned int rest = q->size - q->write;
//
//    if (!Queue_Full(q)) {
//        if (q->space >= len) {
//            ret = len;
//            if (rest >= len) {
//                memcpy(q->buf + q->write, buf, len);
//                q->write = (q->write + len) % q->size;
//                q->space -= len;
//            } else {
//                memcpy(q->buf + q->write, buf, rest);
//                q->write = 0;
//                memcpy(q->buf, buf + rest, len - rest);
//                q->write = len -rest;
//                q->space -= len;
//            }
//        } else {
//            ret = q->space;
//            if (rest >= q->space) {
//                memcpy(q->buf + q->write, buf, q->space);
//                q->write = (q->write + q->space) % q->size;
//                q->space = 0;
//            } else {
//                memcpy(q->buf + q->write, buf, rest);
//                q->write = 0;
//                memcpy(q->buf, buf + rest, q->space - rest);
//                q->write = q->space -rest;
//                q->space = 0;
//            }
//        }
//    }
//    return ret;
//}

/**
 * ReadQueue - read buffers from queue
 * @q: the queue to read from
 * @buf: pointer of read buffer
 * @len: read length
 */
//int read_queue(Queue *q, char *buf, unsigned int len)
//{
//    unsigned int rest = q->size - q->read;
//    unsigned int ret = 0;
//
//    if (!Queue_Empty(q)) {
//        if (Avail(q) >= len) {
//            ret = len;
//            if (rest >= len) {
//                memcpy(buf, q->buf + q->read, len);
//                q->read = (q->read + len) % q->size;
//                q->space += len;
//            } else {
//                memcpy(buf, q->buf + q->read, rest);
//                q->read = 0;
//                memcpy(buf + rest, q->buf, len - rest);
//                q->read = len -rest;
//                q->space += len;
//            }
//            return len;
//        } else {
//            ret = Avail(q);
//            if (rest >= Avail(q)) {
//                memcpy(buf, q->buf + q->read, Avail(q));
//                q->read = (q->read + Avail(q)) % q->size;
//                q->space = q->size;
//            } else {
//                memcpy(buf, q->buf + q->read, rest);
//                q->read = 0;
//                memcpy(buf + rest, q->buf, Avail(q) - rest);
//                q->read = Avail(q) -rest;
//                q->space = q->size;
//            }
//        }
//    }
//    return ret;
//}


