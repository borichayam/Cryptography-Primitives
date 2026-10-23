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

// 모듈러 역원
int mod_inv(int x, int mod) {
    int r;

    if (mod<=0) {
        return -1; //error
    }else if(x==0){
        return 0; //무한원점
    }else {
        x = ((x%mod)+mod)%mod;
        for (r=0; r<mod; r++) {
            if(((x*r) % mod) ==1)
                return r;
        }
    }
    return -1;
}
// 점 덧셈
void EC_add(EC E, Point *R, Point P, Point Q) {
    int l;

    if(P.x==0 && P.y==0) {
        *R = Q;
    }else if(Q.x==0 && Q.y==0) {
        *R = P;
    }else {
        l = mod_inv(Q.x-P.x, E.p);

        if(l < 0) {
            cout << "error" << endl;
        }else if(l == 0) {
            *R = {0,0};
        }else {
            l = (Q.y-P.y)*l;
            l = ((l%E.p)+E.p)%E.p;
            // mod 까먹으면 미친 거다

            R->x = l*l - P.x - Q.x;
            R->x = ((R->x%E.p)+E.p)%E.p;
            R->y = l*(P.x - R->x) - P.y;
            R->y = ((R->y%E.p)+E.p)%E.p;
        }
    }
}
// 점 두배
void EC_double(EC E, Point *R, Point P) {
    int l;

    l = mod_inv(2*P.y, E.p);

    if (l<0) {
        cout << "error" << endl;
    }else if (l==0) {
        *R = {0,0};
    }else {
        l = (3*P.x*P.x + E.a)*l;
        l = ((l%E.p)+E.p)%E.p;

        R->x = l*l - 2*P.x;
        R->x = ((R->x%E.p)+E.p)%E.p;

        R->y = l*(P.x-R->x) - P.y;
        R->y = ((R->y%E.p)+E.p)%E.p;
    }
}
// **이진수 역순 저장**
void bits_inverse(int r, vector<int> *bits) {
    while(r>0) {
        bits->push_back(r%2);
        r/=2;
    }
}
// **스칼라 곱셈**
void EC_mult(EC E, Point *R, Point P, int r) {
    vector<int> bits;
    int n;
    
    // if 예외처리 매우 중요!!
    if (P.x==0 && P.y==0) {
        *R = {0,0};
    } else if (r<=0) {
        cout << "error" << endl;
    }else {
        bits_inverse(r, &bits);
        n = bits.size();

        *R = P;

        for (;n>1 ;n--) {
            EC_double(E, R, *R);
            if(bits.at(n-2)==1) {
                EC_add(E,R,*R,P);
            }
        }
    }
}


