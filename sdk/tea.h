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
    const unsigned char tea_key[16] =
    {
     161,35,98,33,60,112,252,158,
     21,77,129,177,151,222,55,164
    };
};

#endif // TEA_H
