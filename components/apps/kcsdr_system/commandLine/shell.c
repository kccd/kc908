#include "shell.h"
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>
#include "../debug.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);
#define READ_BUF_LEN        (200)
#define CMD_PAR_NUM         (10)
#define NAME_LEN            (40)
#define DESC_LEN            (200)

#define CMD_MAXIMUM_NUM     (50)
#define LOG_OUT             ("kc_sdr_shell> ")
#define LIST_CMD            ("?")

struct shellFuncStr shell;
static pthread_t   str_threadShell;
static char         pi8_readBuf[READ_BUF_LEN];
static char         pi8_historyBuf[READ_BUF_LEN];
//static int          input_tty;
//static struct termios str_newTty, str_oldTty;

struct cmdListStr
{
    char    pi8_name[NAME_LEN];
    char    pi8_desc[DESC_LEN];
    shellCmd  p_func;
};
static struct
{
    bool    b_isHistory;
    uint8_t u8_parNum;
    char    *pi8_parList[CMD_PAR_NUM];
    shellCmd p_func;
}str_histCmd;
static struct
{
    uint8_t  u8_cmdNum;
    struct cmdListStr pstr_cmd[CMD_MAXIMUM_NUM];
}str_cmdList;
static struct
{
    uint8_t     u8_num;
    char        *pi8_index[CMD_PAR_NUM];
}str_cmdContent;

static bool shell_dataInit(void)
{
    bool b_return = true;

    str_cmdList.u8_cmdNum = 0;
    //input_tty = open("/dev/pts/19", O_RDWR);
    //tcgetattr(input_tty, &str_oldTty);
    //str_newTty = str_oldTty;
    //str_newTty.c_cflag &= ~(ICANON | ECHO);
    //tcsetattr(input_tty, TCSANOW, &str_newTty);

    return b_return;
}
static void shell_refreshHistoryCmd(uint8_t u8_cmd, shellCmd p_func)
{
    str_histCmd.b_isHistory = true;
    str_histCmd.u8_parNum = u8_cmd;
    str_histCmd.p_func = p_func;
    memcpy(pi8_historyBuf, pi8_readBuf, READ_BUF_LEN);
    //INFO("\ncopy cmd num = %d\n", u8_cmd);
    uint16_t i = 0;
    uint8_t u8_parIndex = 0;
    uint8_t u8_status = 0;
    while(i < READ_BUF_LEN)
    {
        if(u8_status == 0)
        {
            if((pi8_historyBuf[i] != '\0') && (pi8_historyBuf[i] != ' '))
            {
                str_histCmd.pi8_parList[u8_parIndex] = &pi8_historyBuf[i];
                //PRINT("%s,", str_histCmd.pi8_parList[u8_parIndex]);
                u8_status = 1;
                if(++u8_parIndex >= u8_cmd)
                {
                    break;
                }
            }
        }
        else
        {
            if((pi8_historyBuf[i] == '\0') || (pi8_historyBuf[i] == ' '))
            {
                u8_status = 0;
            }
        }
        i++;
    }
    //PRINT("\n");
}
// static void shell_runHistoryCmd(void)
// {
//     if(str_histCmd.b_isHistory == true)
//     {
//         for(uint8_t i = 0; i < str_histCmd.u8_parNum; i++)
//         {
//             PRINT("%s ", str_histCmd.pi8_parList[i]);
//         }
//         PRINT("\n");
//         str_histCmd.p_func(str_histCmd.u8_parNum, str_histCmd.pi8_parList);
//         SHELL_OUT(LOG_OUT);
//     }
// }
static void shell_listCmd(void)
{
    for(uint8_t i = 0; i < str_cmdList.u8_cmdNum; i++)
    {
        SHELL_OUT("%-*s  -- %-*s\n",NAME_LEN, str_cmdList.pstr_cmd[i].pi8_name, DESC_LEN, str_cmdList.pstr_cmd[i].pi8_desc);
    }
    //SHELL_OUT(LOG_OUT);
}
static bool shell_runCmd(void)
{
    bool b_return = true;

    if(strcmp(LIST_CMD, str_cmdContent.pi8_index[0]) == 0)
    {
        shell_listCmd();
        goto out;
    }

    for(uint8_t i = 0; i < str_cmdList.u8_cmdNum; i++)
    {
        if(strcmp(str_cmdList.pstr_cmd[i].pi8_name, str_cmdContent.pi8_index[0]) == 0)
        {
            int execVal = str_cmdList.pstr_cmd[i].p_func(str_cmdContent.u8_num, str_cmdContent.pi8_index);
            shell_refreshHistoryCmd(str_cmdContent.u8_num, str_cmdList.pstr_cmd[i].p_func);
            SHELL_OUT("--[execute]--[%2d]\n", execVal);
            goto out;
        }
    }
    b_return = false;
    SHELL_OUT("unknown command!\n");
out:
    SHELL_OUT(LOG_OUT);
    return b_return;
}
static bool shell_addCmd(shellCmd p_func, char * pi8_name, char * pi8_desc)
{
    bool b_return = true;
    if(str_cmdList.u8_cmdNum < CMD_MAXIMUM_NUM)
    {
        str_cmdList.pstr_cmd[str_cmdList.u8_cmdNum].p_func = p_func;
        str_cmdList.pstr_cmd[str_cmdList.u8_cmdNum].pi8_name[NAME_LEN - 1] = '\0';
        str_cmdList.pstr_cmd[str_cmdList.u8_cmdNum].pi8_desc[DESC_LEN - 1] = '\0';
        strncpy(str_cmdList.pstr_cmd[str_cmdList.u8_cmdNum].pi8_name, pi8_name, NAME_LEN - 1);
        strncpy(str_cmdList.pstr_cmd[str_cmdList.u8_cmdNum].pi8_desc, pi8_desc, DESC_LEN - 1);
        //INFO("add func:%p, name = %s, desc = %s\n", str_cmdList.pstr_cmd[str_cmdList.u8_cmdNum].p_func,
                //str_cmdList.pstr_cmd[str_cmdList.u8_cmdNum].pi8_name,str_cmdList.pstr_cmd[str_cmdList.u8_cmdNum].pi8_desc);
        str_cmdList.u8_cmdNum++;
    }
    else
    {
        b_return = false;
    }

    return b_return;
}

static bool shell_getCmd(void)
{
    bool b_return = true;
    str_cmdContent.u8_num = 0;

    uint16_t i = 0;
    uint8_t u8_status = 0;
    if(pi8_readBuf[0] == '\n')
    {
        SHELL_OUT(LOG_OUT);
        b_return = false;
        // shell_runHistoryCmd();
    }
    else
    {
        while(i < READ_BUF_LEN)
        {
            if(u8_status == 0)
            {
                if(pi8_readBuf[i] != ' ')
                {
                    str_cmdContent.pi8_index[str_cmdContent.u8_num] = &pi8_readBuf[i];
                    str_cmdContent.u8_num++;
                    u8_status = 1;
                }
            }
            else
            {
                if(pi8_readBuf[i] == ' ')
                {
                    pi8_readBuf[i] = '\0';
                    u8_status = 0;
                }
            }

            i++;
            if(pi8_readBuf[i] == '\n')
            {
                pi8_readBuf[i] = '\0';
                break;
            }
        }
    }

    return b_return;
}

static bool shell_readBuf(void)
{
    bool b_return = true;

    if(fgets(pi8_readBuf, READ_BUF_LEN, stdin) != NULL)
    //if(read(input_tty,pi8_readBuf, READ_BUF_LEN))
    {
        //INFO(": %s", pi8_readBuf);
        b_return = shell_getCmd();
    }
    else
    {
        ERR("read buffer error!\n");
        b_return = false;
    }
    return b_return;
}
static void * thread_shell(void *parameter)
{
    while(1)
    {
        if(shell_readBuf() == true)
        {
            shell_runCmd();
        }
    }
    DEBUG("free\n");
    return ((void *)0);
}
static bool shell_threadCreate(void)
{
    bool b_return = true;
    int  err = 0;

    if((err = pthread_create(&str_threadShell,NULL,thread_shell,NULL)) != 0)
    {
        ERR("%s", errorGet(err));
        b_return = false;

    }
    return b_return;
}
static void shell_restore(void)
{
    //tcsetattr(input_tty, TCSANOW, &str_oldTty);
}

void shell_strInit(void)
{
    shell.dataInit = shell_dataInit;
    shell.threadCreate = shell_threadCreate;
    shell.addCmd = shell_addCmd;
    shell.restore = shell_restore;
}
