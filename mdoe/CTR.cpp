#include <stdio.h>
#include <iostream>
#include "aes.h"

#define BLOCK_SIZE 16

using namespace std;

void AES_CTR_encrypt(unsigned char *ct, unsigned char *pmsg, 
                    int len, unsigned char *iv, unsigned char *key) {
    unsigned char ctr[16] = {0};
    unsigned char stream[16];

    unsigned int counter = 2;

    int block = len / 16;
    int remain = len % 16;

    // IV 12바이트 복사
    for(int i = 0; i < 12; i++)
        ctr[i] = iv[i];

    // 16바이트 단위 암호화
    for(int i = 0; i < block; i++)
    {
        // Counter 설정 (Big Endian)
        ctr[12] = (counter >> 24) & 0xff;
        ctr[13] = (counter >> 16) & 0xff;
        ctr[14] = (counter >> 8) & 0xff;
        ctr[15] = counter & 0xff;

        // AES 암호화
        AES_encrypt(stream, ctr, key);

        // 평문과 XOR
        for(int j = 0; j < 16; j++)
            ct[i * 16 + j] =
                pmsg[i * 16 + j] ^ stream[j];

        counter++;
    }

    // 남은 평문 처리
    if(remain > 0)
    {
        ctr[12] = (counter >> 24) & 0xff;
        ctr[13] = (counter >> 16) & 0xff;
        ctr[14] = (counter >> 8) & 0xff;
        ctr[15] = counter & 0xff;

        AES_encrypt(stream, ctr, key);

        for(int j = 0; j < remain; j++)
            ct[block * 16 + j] =
                pmsg[block * 16 + j] ^ stream[j];
    }
}