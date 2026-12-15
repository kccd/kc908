/******************************************************************************************************************
  TEA加密解密算法
  TEA(Tiny Encryption Algorithm)是一种简单高效的加密算法，以加密解密速度快，实现简单著称。
  算法很简单，TEA算法每一次可以操作64-bit(8-byte)，采用128-bit(16-byte)作为key，算法采用迭代的形式，
  推荐的迭代轮数是64轮，最少32轮。
******************************************************************************************************************/
#include <stdint.h>
#include <stdio.h>
#include "tea.h"

#define MX 			(z>>5^y<<2)+(y>>3^z<<4)^(sum^y)+(k[p&3^e]^z)
#define DELTA 		0x45e193c4//0x9e3779b9
#define S_LOOPTIME  64

static int load_private_key(const char *path, unsigned char *key, size_t size)
{
    FILE *file = fopen(path, "rb");
    if (!file) return 0;
    int ok = fread(key, 1, size, file) == size && fgetc(file) == EOF && !ferror(file);
    fclose(file);
    return ok;
}



static void TEA_Decrpyt( unsigned char* buf, unsigned char* key )
{
	unsigned char n=BLOCK_SIZE/4;
	uint32_t *v=(uint32_t *)buf;
	uint32_t *k=(uint32_t *)key;
	uint32_t z = v[n - 1],y = v[0],sum = 0,e ;
	unsigned char p,q ;

	//Decoding Part...
	q = S_LOOPTIME + 52 / n ;
	sum = q * DELTA ;
	while ( sum != 0 )
	{
		e = sum >> 2 & 3 ;
		for ( p = n - 1 ; p > 0 ; p-- )
			z = v[p - 1],
			y = v[p] -= MX;
		z = v[n - 1] ;
		y = v[0] -= MX;
		sum -= DELTA ;
	}
}
/*
功能:对指定缓存进行解码
*/
int tea_decode(unsigned char *buf, int size)
{
    int i;
    unsigned char tea_key[16] __attribute__((aligned(4)));
    if (!load_private_key("/etc/kc908/upgrade.key", tea_key, sizeof tea_key)) return 0;
    int tea_cnt = size / BLOCK_SIZE;
    int remain_cnt = size % BLOCK_SIZE;

    for(i = 0; i < tea_cnt; i++)
    {
        TEA_Decrpyt(buf + i * BLOCK_SIZE, tea_key);
    }
    buf += tea_cnt * BLOCK_SIZE;
    for(i = 0; i < remain_cnt; i++)
    {
        buf[i] = XOR_CODE ^ buf[i];
    }
    return 1;
}
