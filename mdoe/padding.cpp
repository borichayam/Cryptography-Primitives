#include <stdio.h>
#include <iostream>
#define BLOCK_SIZE 16

using namespace std;

int main() {
    unsigned char msg[] = "Hello this is a test";
    int len, pad; //pmsg 길이, 패딩값

    cout << msg << endl;

    /* padding on */
    len = ((sizeof(msg)/16)+1)*BLOCK_SIZE;
    unsigned char pmsg[len];
    pad = len - sizeof(msg);
    
    for(int i=0; i<sizeof(msg); i++)
        pmsg[i]=msg[i];
    
    for(int i=sizeof(msg); i<len; i++)
        pmsg[i]=pad;

    for(int i=0; i<len; i++)
        printf("%d ", pmsg[i]);
    printf("\n");

    /* padding off */
    int num = pmsg[len-1];
    for(int i = 0; i < (len-num); i++)
        printf("%d ", pmsg[i]);
    printf("\n");

    return 0;
}