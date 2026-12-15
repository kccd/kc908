#ifndef TEA_H
#define TEA_H


class Tea
{
public:
    Tea();
    void encode(char *buf, int size);
    void decode(char *buf, int size);
private:
    void chunk_encrypt(char *buf, const unsigned char *key);
    void chunk_decrypt(char *buf, const unsigned char *key);

    int     blockSize;
    int     xorCode;
    int     delta;
    int     loopTime;
    unsigned char tea_key[16];
};

#endif // TEA_H
