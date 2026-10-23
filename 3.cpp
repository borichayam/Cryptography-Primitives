#include <iostream>
#include <vector>

using namespace std;

int powm(int base, int exp, int mod) {
    int r,n;
    r = 1;

    for(n=0; n<exp; n++) {
        r *= base;
        r %= mod;
    }

    return r;
}

bool is_primitive(int base, int mod) {
    int r=base*base;
    int exp=2;

    for(; r!=base; exp++){
        r *= base;
        r %= mod;
    }

    return exp == mod;
}

vector<int> primitive_root(int mod) {
    int i;
    vector<int> v;

    for (i=2; i<mod; i++) {
        if(is_primitive(i, mod)==1)
            v.push_back(i);
    }
}