#include <iostream>
#include <vector>

using namespace std;

int powm(int base, int exp, int mod) {
    int r = 1;

    for(int i; i<exp; i++) {
        r *= base;
        r %= mod;
    }
    
    return r;
}
// **요거 return 값 실수 함 중요!!**
bool is_primitive(int base, int mod) {
    int exp = 2;
    int r = base*base;
    r %= mod;

    for (; r!=base; exp++) {
        r *= base;
        r %= mod;
    }

    return exp == mod;
}
vector<int> primitive_root(int mod) {
    int r;
    vector<int> G;

    for(r=2; r<mod; r++) {
        if(is_primitive(r, mod))
            G.push_back(r);
    }

    return G;
}

