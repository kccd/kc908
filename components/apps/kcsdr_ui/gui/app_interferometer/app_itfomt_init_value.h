#ifndef APP_ITFOMT_INIT_VALUE_H
#define APP_ITFOMT_INIT_VALUE_H
#include "app_interferometer.h"

extern void itfomtBootReadParam(void);
extern void itfomtShutdownWriteParam(FILE *tp);
extern void itfomtItfInitSigMode(void);
#endif
