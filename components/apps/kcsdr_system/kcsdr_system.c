/*
 * Placeholder PetaLinux user application.
 *
 * Replace this with your application code
 */
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <pthread.h>
#include <stdio.h>
#include <sys/resource.h>
#include <fcntl.h>
#include <signal.h>
#include <stdlib.h>
#include <errno.h>

#include "debug.h"
#include "sysCfg.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);
/*ASSERT(0);*/
/*ERR("error message\r\n");*/
/*INFO("info message\r\n");*/
/*DEBUG("debug message\r\n");*/

#include "./commandLine/commandLine.h"
#include "./engine/engine.h"
#include "./eth/eth.h"
#include "./usb3_0/usb3_0.h"
#include "./config/config.h"
#include "./eth/server.h"

#ifdef DAEMON_PROCESS
bool daemonize(void)
{
    bool b_return = true;
    pid_t               pid;
    //struct sigaction    sa;
    /**
     * @note clear file creation mask.
     */
    umask(0);
    /**
     * @note become a session leader to lose controlling TTY.
     */
    if((pid = fork()) < 0)
    {
        printf("engine -> error: can not fork!\n");
        b_return = false;
        goto out;
    }
    else if(pid != 0) /// parent
    {
        exit(0);
    }
    setsid();
    /**
     *@note  ensure future opens won't allocate controlling TTYs.
     */
    //sa.sa_handler = SIG_IGN;
    //sigemptyset(&sa.sa_mask);
    //sa.sa_flags = 0;
    //if(sigaction(SIGHUP, &sa, NULL) < 0)
    //{
        //printf("engine -> error: can not ignore SIGHUP!\n");
        //b_return = false;
        //goto out;
    //}
    if((pid = fork()) < 0)
    {
        printf("engine -> error: can not fork again!\n");
        b_return = false;
        goto out;
    }
    else if(pid != 0)/// parent
    {
        exit(0);
    }
    /**
     * @note change the current working directory to the home so
     * we won't prevent file systems from beging unmounted
     */
    if(chdir("/home/root") < 0)
    {
        printf("engine -> error: can not change directory to home!\n");
        b_return = false;
        goto out;
    }
    /**
     * @note attach file descriptors 0, 1, 2 to home directory
     */
    //FILE  *f_out, *f_err;

    //f_out = freopen(STDOUT_FILE, "a", stdout);
    //f_err = freopen(STDERR_FILE, "a", stderr);
    //if((f_out == NULL) || (f_err == NULL))
    //{
        //printf("engine -> error: can not open 1, 2 file! %p, %p, ",
                //f_out, f_err);
        //b_return = false;
    //}

out:
    return b_return;
}
#endif
static pthread_mutex_t     mutex_log;

static void log_lock(bool lock, void *udata)
{
	pthread_mutex_t *mtx = (pthread_mutex_t *)udata;
	if(lock)
    {
        int ret = pthread_mutex_lock(mtx);
        if(ret == EOWNERDEAD)
        {
            if(pthread_mutex_consistent(mtx))
            {
                perror("pthread_mutex_consistent failed:");
            }
        }
    }
    else 
    {
        pthread_mutex_unlock(mtx);       
    }
}
int main(int argc, char *argv[])
{
#ifdef DAEMON_PROCESS
    printf("\n**********************************************\n");
    printf("engine[daemon] -> is running!\n");
    printf("\n**********************************************\n");
    if(daemonize() == false)
    {
        printf("engine -> exit!\n");
        return 0;
    }
#endif
    /*
     *data initializtion
     */
    log_open();

    pthread_mutexattr_t attr = mutex_robust();    
	if(pthread_mutex_init(&mutex_log, &attr) != 0)
    {
        log_fatal("mutex init error!\n");
    }

    log_set_lock(log_lock, &mutex_log);

    reopen_log_file();

	bool b_status = true;

    server_str_init();
    server.init();


    eth_strInit();
    if((b_status = eth.dataInit()) == false)
    {
        ERR("eth data initialization failed\n");
    }       

    //get config
    config_func_str_init();
#if __SIZEOF_POINTER__ == 4
    config.init();
#endif

#ifdef USE_SHELL
	cmd_strInit();
#endif
	engine_strInit();
    usb3_strInit();

#ifdef USE_SHELL
	if((b_status = cmd.dataInit()) == false)
	{
		ERR("command data initialization failed!\n");
	}
#endif

	if((b_status = engine.dataInit()) == false)
	{
		ERR("engine data initialization failed!\n");
	}
    if((b_status = usb3.dataInit()) == false)
    {
        ERR("usb3.0 data initialization failed\n");
    }
    /*
     *create thread
     */
    server.start();
#ifdef USE_SHELL
    //create command thread
    if((b_status = cmd.threadCreate()) == false)
    {
        ERR("can not create thread_shell \n");
    }
#endif
#if __SIZEOF_POINTER__ == 4
    if((b_status = usb3.threadCreate()) == false)
    {
        ERR("can not create thread_usb3.0\n");
    }
    /// start input system scan
    if((b_status = engine.startInputScan()) == false)
    {
        ERR("can not start input scan!\n");
    }
#endif

	/*
	 *the main thread is [engine thread]
	 */
    bool b_run = true;
    engine.thread_started();

    //create eth thread
    if((b_status = eth.start()) == false)
    {
        ERR("can not create thread_eth \n");
    }     
    while((b_run = engine.dealWithMsg()) == true)
    {
    }
	return 0;
}


