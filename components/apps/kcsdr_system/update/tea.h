#ifndef __TEA_H__
#define __TEA_H__
#define BLOCK_SIZE  512   //PAGE_SIZE,根据你所要加密的数据包长度修改此参数(单位:字节)
#define XOR_CODE    (0x71)
extern void tea_encode(unsigned char *buf, int size);
extern int tea_decode(unsigned char *buf, int size);
#endif