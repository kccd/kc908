#ifndef APP_ITFOMT_RW_TXT_H
#define APP_ITFOMT_RW_TXT_H
#include <stdio.h>
#include <stdbool.h>
extern int itfomt_set_save_config(void (*write_fun)( FILE *fp_Write_tp));
extern int itfomt_fopen_fil(char * path);
extern void itfomt_fclose_fil(void);
extern bool itfomt_set_read_itfomt(char *head);
#endif
