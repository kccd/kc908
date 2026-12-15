#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "./rb.h"
#include "../debug.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DISABLE);

struct ring_buffer_func rb;

static struct ring_buffer * rb_create(uint32_t size)
{
    INFO("create ring buffer size = %d\n", size);
    struct ring_buffer * rb_val = (struct ring_buffer *)malloc(sizeof(struct ring_buffer));
    assert(rb_val != NULL);
    rb_val->buf = (uint8_t *)malloc(size);
    assert(rb_val->buf != NULL);
    // memset(rb_val->buf, 0, size);
    rb_val->size = size;
    rb_val->empty_size = size;
    rb_val->write_index = rb_val->read_index = 0;
    rb_val->flush = false;
    pthread_mutexattr_t attr = mutex_robust();
    if(pthread_mutex_init(&rb_val->mutex_data, &attr) != 0)
    {
        ERR("mutex init error!\n");
    }
    return rb_val;
}
static bool rb_destory(struct ring_buffer *rb_val)
{
    bool ret = true;
    if((rb_val == NULL) || (rb_val->buf == NULL))
    {
        ERR("rb buffer is NULL!\n");
        ret = false;
        goto quick_out;
    }

    free(rb_val->buf);
    free(rb_val);

quick_out:
    return ret;
}
static bool rb_write(struct ring_buffer *rb_val, uint32_t size, uint8_t *buf)
{
    bool ret = true;
    if((rb_val == NULL) || (rb_val->buf == NULL))
    {
        ERR("rb buffer is NULL!\n");
        ret = false;
        goto quick_out;
    }
    uint32_t write_size = size;
    mutex_get(&rb_val->mutex_data);     
    if(rb_val->empty_size < size)
    {
        ERR("ring buffer is full!\n");
        ERR("size = %u, empty size = %u, write_index = %u, read index = %u\n",
        rb_val->size,
        rb_val->empty_size, rb_val->write_index, rb_val->read_index);
        // print_stack();
        ret = false;
        if(pthread_mutex_unlock(&rb_val->mutex_data) != 0)
        {
            perror("unlock mutex failed!");
        }        
        goto quick_out;
    } 
    rb_val->empty_size -= write_size;   

    INFO("request write size = %d, actually write size = %d, so empty size = %d\n",
            size, write_size, rb_val->empty_size);
    uint32_t first_cp = write_size;
    uint32_t second_cp = 0;
    uint32_t start_index = rb_val->write_index;
    if(rb_val->write_index + write_size >= rb_val->size)
    {
        first_cp = rb_val->size - rb_val->write_index;
        second_cp = write_size - first_cp;
        rb_val->write_index = second_cp;
    }
    else
    {
        rb_val->write_index += write_size;
    }

    INFO("write start index = %d, first_cp = %d, second_cp = %d, now write_index = %d\n",
            start_index, first_cp, second_cp, rb_val->write_index);
    memcpy(rb_val->buf + start_index, buf, first_cp);
    memcpy(rb_val->buf, buf + first_cp, second_cp);
    if(pthread_mutex_unlock(&rb_val->mutex_data) != 0)
    {
        perror("unlock mutex failed!");
    }     

quick_out:
    return ret;
}
static bool rb_read(struct ring_buffer *rb_val, uint32_t size, uint8_t *buf)
{
    bool ret = true;
    if((rb_val == NULL) || (rb_val->buf == NULL))
    {
        ERR("rb buffer is NULL!\n");
        ret = false;
        goto quick_out;
    }
    mutex_get(&rb_val->mutex_data);    
    uint32_t read_size = size;
    uint32_t full_size = rb_val->size - rb_val->empty_size;
    if(full_size < size)
    {
        if(rb_val->flush == false)
        {
            // ERR("ring buffer is empty!\n");
            // ERR("size = %u, empty size = %u, write_index = %u, read index = %u\n",
            // rb_val->size,
            // rb_val->empty_size, rb_val->write_index, rb_val->read_index);            
            // print_stack();
            ret = false;
            if(pthread_mutex_unlock(&rb_val->mutex_data) != 0)
            {
                perror("unlock mutex failed!");
            }            
            goto quick_out;
        }
        else 
        {
            read_size = full_size;
        }
    }
    
    rb_val->empty_size += read_size;   

    INFO("request read size = %d, actually read size = %d, so empty size = %d\n",
            size, read_size, rb_val->empty_size);
    uint32_t first_cp = read_size;
    uint32_t second_cp = 0;
    uint32_t start_index = rb_val->read_index;

    if(rb_val->read_index + read_size >= rb_val->size)
    {
        first_cp = rb_val->size - rb_val->read_index;
        second_cp = read_size - first_cp;
        rb_val->read_index = second_cp;
    }
    else
    {
        rb_val->read_index += read_size;
    }


    if(rb_val->flush == false)
    {
        INFO("read start index = %d, first_cp = %d, second_cp = %d, now READ_index = %d\n",
                start_index, first_cp, second_cp, rb_val->read_index);
        memcpy(buf, rb_val->buf + start_index, first_cp);
        memcpy(buf + first_cp, rb_val->buf, second_cp);
    }   
    if(pthread_mutex_unlock(&rb_val->mutex_data) != 0)
    {
        perror("unlock mutex failed!");
    }      
quick_out:
    return ret;
}
static void rb_flush(struct ring_buffer *rb, uint32_t size, uint8_t *buf)
{
    rb->flush = true;
    rb_read(rb, size, buf);
    rb->flush = false;
}
static uint32_t rb_contents_size(struct ring_buffer *rb)
{
    mutex_get(&rb->mutex_data);
    uint32_t contents = rb->size - rb->empty_size;
    if(pthread_mutex_unlock(&rb->mutex_data) != 0)
    {
        perror("unlock mutex failed!");
    }

    return contents;    
}

void rb_strinit(void)
{
    rb.create = rb_create;
    rb.destory = rb_destory;
    rb.write = rb_write;
    rb.read = rb_read;
    rb.flush = rb_flush;
    rb.contents_size = rb_contents_size;
}
