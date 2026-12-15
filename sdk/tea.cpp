#include <stdint.h>
#include <stdio.h>
#include "tea.h"
#include <cstdlib>
#include <fstream>
#include <stdexcept>

#define MX 			((z>>5^y<<2)+(y>>3^z<<4)^(sum^y)+(k[p&3^e]^z))

Tea::Tea():blockSize(512),xorCode(0x71),delta(0x45e193c4),loopTime(64)
{
    const char *path = std::getenv("KC908_PACK_KEY_FILE");
    if (!path || !*path)
        throw std::runtime_error("Set KC908_PACK_KEY_FILE to a local 16-byte key file");
    std::ifstream input(path, std::ios::binary);
    if (!input.read(reinterpret_cast<char *>(tea_key), sizeof tea_key) ||
        input.peek() != std::char_traits<char>::eof() || input.bad())
        throw std::runtime_error("Expected a readable 16-byte key file");
}
void Tea::chunk_encrypt(char *buf, const unsigned char *key)
{
    unsigned char  n=blockSize/4;
    uint32_t *v=(uint32_t *)buf;
    uint32_t *k=(uint32_t *)key;
    uint32_t z = v[n - 1],y = v[0],sum = 0,e ;
    unsigned char p,q ;
    // Coding Part

    q = loopTime + 52 / n ;
    while ( q-- > 0 )
    {
        sum += delta ;
        e = sum >> 2 & 3 ;
        for ( p = 0 ; p < n - 1 ; p++ )
            y = v[p + 1],
            z = v[p] += MX;
        y = v[0] ;
        z = v[n - 1] += MX;
    }
}
void Tea::chunk_decrypt(char *buf, const unsigned char *key)
{
    unsigned char n=blockSize/4;
    uint32_t *v=(uint32_t *)buf;
    uint32_t *k=(uint32_t *)key;
    uint32_t z = v[n - 1],y = v[0],sum = 0,e ;
    unsigned char p,q ;

    //Decoding Part...
    q = loopTime + 52 / n ;
    sum = q * delta ;
    while ( sum != 0 )
    {
        e = sum >> 2 & 3 ;
        for ( p = n - 1 ; p > 0 ; p-- )
            z = v[p - 1],
            y = v[p] -= MX;
        z = v[n - 1] ;
        y = v[0] -= MX;
        sum -= delta ;
    }
}
void Tea::encode(char *buf, int size)
{
    int i;
    int tea_cnt = size / blockSize;
    int remain_cnt = size % blockSize;

    printf("tea cnt = %d, remain cnt = %d\n", tea_cnt, remain_cnt);

    for(i = 0; i < tea_cnt; i++)
    {
        chunk_encrypt(buf + i * blockSize, tea_key);
    }
    buf += tea_cnt * blockSize;
    for(i = 0; i < remain_cnt; i++)
    {
        buf[i] = xorCode ^ buf[i];
    }
}
void Tea::decode(char *buf, int size)
{
    int i;
    int tea_cnt = size / blockSize;
    int remain_cnt = size % blockSize;

    for(i = 0; i < tea_cnt; i++)
    {
        chunk_decrypt(buf + i * blockSize, tea_key);
    }
    buf += tea_cnt * blockSize;
    for(i = 0; i < remain_cnt; i++)
    {
        buf[i] = xorCode ^ buf[i];
    }
}
