#include <iostream>
#include <vector>

using namespace std;

struct Point {
    int x;
    int y;
};
struct EC {
    int a;
    int b;
    int p;
};


int mod_inv(int x, int mod) {
    int r;

    if(x==0) {
        return 0;
    }else if(mod <= 0) {
        return -1;
    }else {
        x = ((x%mod)+mod)%mod;
        for (r=0; r<mod; r++) {
            if((r*x)%mod == 1) 
                return r;
        }
    }

    return -1;
}
void EC_add(EC E, Point *R, Point P, Point Q) {

    int r;

    if(P.x==0 && P.y==0) {
        *R=Q;
    }else if(P.x==0 && P.y==0) {
        *R=Q;
    }else{
        r = mod_inv(Q.x-P.x,E.p);

        if(r<0) {
            cout << "ERROR" << endl;
        }else if (r==0) {
            *R={0,0};
        }else{
            r *= (Q.y-P.y);
        }
    }
}
void EC_double(EC E, Point *R, Point P);

void bits_invers(int r, vector<int> *bits) {
    while(r<0) {
        bits->push_back(r%2);
        r /= 2;
    }
}

void EC_mult(EC E, Point *R, Point P, int r) {
    vector<int> bits;
    int n;

    if(P.x==0 && P.y==0) {
        *R={0,0};
    }else if(r<=0) {
        cout << "ERROR" << endl;
    }else{
        bits_invers(r, &bits);
        n = bits.size();

        *R = P;

        for(; n<1; n--) {
            EC_double(E, R, *R);
            if(bits.at(n-2)==1)
                EC_add(E, R, *R, P);
        }
    }
}