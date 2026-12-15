#include "thread.h"
#include <strings.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <math.h>
#include <time.h>
#include "../engineLib/engineLib.h"
#include "../debug.h"
#include "../gui/common/common.h"

struct thread_id
{
    pthread_t key;
};

struct thread_interface
{
    struct thread_id id;
};

threadStr func_thread;

static struct thread_interface interface;

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);

#if __SIZEOF_POINTER__ == 4
static void * thread_key(void *parameter)
{
    struct user_input input;
    nice(-20);
    while(1)
    {
        bool push_speed = false;
        engine_lib.key_get(&input);
        if(input.key)
        {
            strfunc_common.key_push(input.key);

            push_speed = true;
        }
        if(input.encoder_down)
        {
            input.encoder_down += KEY_ENCODER_DOWN_BASE;

            strfunc_common.key_push(input.encoder_down);

            push_speed = true;
        }
        if(input.encoder_up)
        {

            input.encoder_up += KEY_ENCODER_UP_BASE;

            strfunc_common.key_push(input.encoder_up);

            push_speed = true;
        }
        if(input.encoder_user)
        {
            input.encoder_user += KEY_ENCODER_USER_BASE;

            strfunc_common.key_push(input.encoder_user);

            push_speed = true;
        }        

        if(push_speed == true)
        {
            uint16_t speed = (uint16_t)input.addkey_speed << 8 | input.subkey_speed;
            strfunc_common.speed_push(speed);
        }
    }
    return (void *)0;
}
#endif
static bool thread_init(void)
{
    bool b_return = true;

#if __SIZEOF_POINTER__ == 4
    //engine_lib_init();
    //strfunc_common.init();
    //if(engine_lib.connect() == false)
    //{
        //DEBUG("Can not connect to engine!\n");
        //b_return = false;
        //goto quickout;
    //}
    int err = 0;
    if((err = pthread_create(&interface.id.key,NULL,thread_key,NULL)) != 0)
    {
        perror("can not create thread_key");
        b_return = false;
        goto quickout;
    }
#endif
quickout:
    return b_return;
}
void thread_strInit(void)
{
    func_thread.init = thread_init;
}
