#include <stdio.h>
#include <iostream>
#include "aes.h"

#define BLOCK_SIZE 16

using namespace std;

void AES_CBC_encrypt(unsigned char *ct, unsigned char *pmsg, int len, unsigned char *iv, unsigned char *key) {
    unsigned char tmp[BLOCK_SIZE];
    unsigned char prev[BLOCK_SIZE];

    memcpy(prev, iv, BLOCK_SIZE);

    for(int i=0; i<len; i+=BLOCK_SIZE) {
        // 평문 블록과 이전 암호문 블록 XOR
        for(int j=0; j<BLOCK_SIZE; j++)
            tmp[j] = pmsg[i+j] ^ prev[j];

        // AES 암호화
        AES_encrypt(tmp, key, ct+i);

        // 현재 암호문을 다음 블록에 사용
        memcpy(prev, ct+i, BLOCK_SIZE);
    }
}
void AES_CBC_decrypt(unsigned char *pmsg, unsigned char *ct, int len, unsigned char *iv, unsigned char *key) {
    unsigned char tmp[BLOCK_SIZE];
    unsigned char prev[BLOCK_SIZE];

    memcpy(prev, iv, BLOCK_SIZE);

    for(int i=0; i<len; i+=BLOCK_SIZE) {
        // AES 복호화
        AES_decrypt(ct+i, key, tmp);

        // 복호화 결과와 이전 암호문 블록 XOR
        for(int j=0; j<BLOCK_SIZE; j++)
            pmsg[i+j] = tmp[j] ^ prev[j];

        // 현재 암호문을 다음 블록에 사용
        memcpy(prev, ct+i, BLOCK_SIZE);
    }
}


int main() {
    unsigned char msg[] = "Single block msg";

    unsigned char aes_128_key[] = {
        0x06,0xa9,0x21,0x40,0x36,0xb8,0xa1,0x5b,
        0x51,0x2e,0x03,0xd5,0x34,0x12,0x00,0x06
    };

    unsigned char iv[] = {
        0x3d,0xaf,0xba,0x42,0x9d,0x9e,0xb4,0x30,
        0xb4,0x22,0xda,0x80,0x2c,0x9f,0xac,0x41
    };

    unsigned char ct[BLOCK_SIZE];
    unsigned char pmsg[BLOCK_SIZE+1] = {0};


    // Plaintext
    printf("Plaintext: %s\n", msg);


    // Encryption
    AES_CBC_encrypt(ct, msg, BLOCK_SIZE, iv, aes_128_key);

    printf("Ciphertext: ");
    for(int i=0; i<BLOCK_SIZE; i++)
        printf("0x%02X ", ct[i]);
    printf("\n");


    // Decryption
    AES_CBC_decrypt(pmsg, ct, BLOCK_SIZE, iv, aes_128_key);

    printf("Decrypted: %s\n", pmsg);

    return 0;
}