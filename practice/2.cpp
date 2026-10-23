#include <iostream>
#include <vector>
#include <gmpxx.h>

using namespace std;

struct Point {
    mpz_class x;
    mpz_class y;
};
struct EC {
    mpz_class a;
    mpz_class b;
    mpz_class p;
};

// 래퍼 함수
mpz_class mod_inv(mpz_class x, mpz_class mod) {
    mpz_class r;
    if(mpz_invert(r.get_mpz_t(), x.get_mpz_t(), mod.get_mpz_t())==0)
        cout << "역원 없어!!" << endl;
    return r;
}
int cmp(mpz_class x, mpz_class y) {
    int r;
    r = mpz_cmp(x.get_mpz_t(), y.get_mpz_t());
    return r;
}
mpz_class mod(mpz_class n, mpz_class p) {
    mpz_class r;
    mpz_mod(r.get_mpz_t(), n.get_mpz_t(), p.get_mpz_t());
    return r;
}

// 점 덧셈
void EC_add(EC E, Point *R, Point P, Point Q) {
    mpz_class l;

    if (P.x==0 && P.y==0) {
        *R = Q;
    } else if (Q.x==0 && Q.y==0) {
        *R = P;
    } else {
        mpz_class tempx, tempy;
        mpz_class Rx, Ry;

        tempx = Q.x - P.x;
        tempx = mod(tempx, E.p);
        tempx = mod_inv(tempx, E.p);
        tempx = mod(tempx, E.p);
        if(tempx < 0) 
            cout << "Error" << endl;
        else if(tempx == 0) 
            *R = {0,0};
        else {
            tempy = Q.y - P.y;
            tempy = mod(tempy, E.p);
            l = tempx*tempy;
            l = mod(l, E.p);

            Rx = l*l - P.x - Q.x;
            Rx = mod(Rx, E.p);
            R->x = Rx;

            Ry = l*(P.x - Rx) - P.y;
            Ry = mod(Ry, E.p);
            R->y = Ry;
        }
    }
}
// 점 두배
void EC_double(EC E, Point *R, Point P) {
    mpz_class l;
    mpz_class tempx, tempy;
    mpz_class Rx, Ry;

    tempy = mod(2*P.y, E.p);
    tempy = mod_inv(tempy, E.p);

    if(tempy < 0) {
        cout << "ERROR" << endl;
    } else if(tempy == 0) {
        *R = {0,0};
    } else {
        tempx = 3*P.x*P.x + E.a;
        tempx = mod(tempx, E.p);
        l = tempx * tempy;
        l = mod(l, E.p);

        Rx = l*l - 2*P.x;
        Rx = mod(Rx, E.p);
        R->x = Rx;

        Ry = l*(P.x-Rx) - P.y;
        Ry = mod(Ry, E.p);
        R->y = Ry;
    }
}
// **이진수 역순 저장**
void bits_inv(vector<int> *bits, mpz_class r) {
    while(r>0) {
        mpz_class n = r%2;
        bits->push_back(n.get_ui());
        r /= 2;
    }
}
// **스칼라 곱셈**
void EC_mult(EC E, Point *R, Point P, mpz_class r) {
    vector<int> bits;
    int n;

    if (P.x==0 && P.y==0) {
        *R = {0,0};
    }else if (r <= 0) {
        cout << "ERROR" << endl;
    }else {
        bits_inv(&bits, r);
        n = bits.size();

        *R = P;

        for(; n>1; n--) {
            EC_double(E, R, *R);
            if((bits.at(n-2))==1) 
                EC_add(E, R, *R, P);
        }
    }
}



