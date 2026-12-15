/*
 * queue.h
 *
 *  Created on: Dec 30, 2019
 */

#ifndef GUI_APP_SPEC_SPEC_QUEUE_H_
#define GUI_APP_SPEC_SPEC_QUEUE_H_


#define		SPEC_STITCH_QUEUE_SIZE	255



typedef struct
{
	uint16_t seg_rw_pos[SPEC_STITCH_QUEUE_SIZE];
	uint8_t frame_rw_pos[SPEC_STITCH_QUEUE_SIZE];
}spec_stitch_pos_str;

/**
 * Queue - queue structure
 * @buf: queue buffer
 * @read: position of read
 * @write: position of write
 * @size: buffer size
 * @space: writable buffer size
 */
typedef struct {
//    char *buf;
    spec_stitch_pos_str *buf;
    unsigned int read;
    unsigned int write;
    unsigned int size;
    unsigned int space;
} Queue;

#define Avail(q) (q->size - q->space)


extern spec_stitch_pos_str spec_stitch_pos;
extern Queue spec_data_seg;


void queue_init(void);
void queue_clear(void);
void queue_destroy(void);
bool queue_empty(void);
bool queue_full(void);
bool add_queue( uint8_t f_rw_pos, uint16_t s_rw_pos);
bool del_queue( uint8_t *f_rw_pos, uint16_t *s_rw_pos);
void just_test_queue(void);

//void queue_init(Queue *q, int size);
//void queue_destroy(Queue *q);
//bool queue_empty(Queue *q);
//bool queue_full(Queue *q);
//bool add_queue(Queue *q, char val);
//bool del_queue(Queue *q, char *val);
//int write_queue(Queue *q, char *buf, unsigned int len);
//int read_queue(Queue *q, char *buf, unsigned int len);

#endif /* GUI_APP_SPEC_SPEC_QUEUE_H_ */
