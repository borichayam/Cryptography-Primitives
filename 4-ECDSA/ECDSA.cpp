#include <iostream>
#include <vector>
#include <gmpxx.h>
#include <random>
#include <algorithm> // max 사용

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
struct ECDSA_PK {
    EC E;
    Point G;
    mpz_class n;
    Point Q;
};
struct ECDSA_SK {
    EC E;
    Point G;
    mpz_class n;
    Point Q;
    mpz_class d;
};
struct ECDSA_SIG {
    mpz_class S1;
    mpz_class S2;
};


mpz_class mod_inv(mpz_class x, mpz_class mod) {
    mpz_class r;
    if (mpz_invert(r.get_mpz_t(), x.get_mpz_t(), mod.get_mpz_t()) == 0)
        cout <<"error: an inverse doesn't exist"<<endl;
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
mpz_class urandomm(gmp_randstate_t state, mpz_class n) {
    mpz_class r;
    mpz_urandomm(r.get_mpz_t(), state, n.get_mpz_t());
    return r;
}

void EC_add(EC E, Point *R, Point P, Point Q) {
    mpz_class l;

    if (P.x==0 && P.y==0) {
        *R = Q;
    }else if(Q.x==0 && Q.y==0) {
        *R = P;
    }else if(P.x==Q.x) {
        R->x = 0;
        R->y = 0;
    }else if(P.x==Q.x&&P.y==Q.y) {
        EC_double(E,R,P);
    }else {
        mpz_class xtemp, ytemp;
        mpz_class Rx, Ry;
        
        // 기울기
        xtemp = Q.x - P.x;
        xtemp = mod(xtemp, E.p);
        xtemp = mod_inv(xtemp, E.p);
        ytemp = Q.y - P.y;
        ytemp = mod(ytemp, E.p);
        l = xtemp * ytemp;
        l = mod(l, E.p);

        // x
        Rx = l*l - P.x - Q.x;
        Rx = mod(Rx, E.p);

        // y
        Ry = l*(P.x-Rx) - P.y;
        Ry = mod(Ry, E.p);
        
        *R = {Rx, Ry};
    }
}
void EC_double(EC E, Point *R, Point P) {
    mpz_class l;
    mpz_class tempx, tempy;
    mpz_class Rx, Ry;

    if ((P.x==0&&P.y==0) || mod(P.y, E.p)==0) {
        R->x = 0;
        R->y = 0;
        return;
    }

    tempy = mod(2*P.y, E.p);
    tempy = mod_inv(tempy, E.p);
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
void bits_inv(vector<bool> *bits, mpz_class r) {
    (*bits).clear();
    for(;r>0; r/=2) {
        (*bits).push_back(r%2==1);
    }
}
void EC_mult(EC E, Point *R, Point P, mpz_class r) {
    vector<bool> bits;
    int n;

    if(r==0) { // 0∙P = O
        R->x=0; 
        R->y=0;
        return;
    }if(r<0) { // rP = ‐(|r|P)
        EC_mult(E,R,P,-r);
        if(!(R->x==0&&R->y==0))
        R->y=mod(-R->y,E.p);
        // ‐(x, y) = (x, ‐y mod p), ‐O = O
        return;
    }

    bits_inv(&bits, r);
    n = bits.size();

    *R = P;

    for(; n>1; n--) {
        EC_double(E, R, *R);
        if(bits.at(n-2) == 1)
            EC_add(E, R, *R, P);
    }
}

void ECDSA_keygen(ECDSA_PK *pk, ECDSA_SK *sk) {
    unsigned long seed;
    random_device rd;
    gmp_randstate_t state;

    pk->E={2,2,17}; //타원곡선
    sk->E=pk->E;
    pk->G={5,1};
    sk->G=pk->G;
    pk->n=19;
    sk->n=pk->n;

    //seed = time(NULL);
    seed=rd();
    gmp_randinit_mt(state);
    gmp_randseed_ui(state, seed);

    sk->d = urandomm(state,sk->n-1) + 1;
    EC_mult(sk->E,&sk->Q,sk->G,sk->d);
    
    pk->Q = sk->Q;
    gmp_randclear(state);
}

ECDSA_SIG ECDSA_sign(ECDSA_SK sk, mpz_class msg) {
    unsigned long seed;
    random_device rd;
    gmp_randstate_t state;

    mpz_class k, inv_k;
    mpz_class h_m;
    Point R;
    int nBit, mBit;
    ECDSA_SIG sig;

    nBit = mpz_sizeinbase(sk.n.get_mpz_t(), 2);
    mBit = mpz_sizeinbase(msg.get_mpz_t(), 2);
    h_m = msg >> max(mBit - nBit, 0);

    seed = rd();
    gmp_randinit_mt(state);
    gmp_randseed_ui(state, seed);

    while (true) {
        // 1. 1 <= k <= n-1
        mpz_class n_minus_1 = sk.n - 1;

        mpz_urandomm(k.get_mpz_t(),
                    state, n_minus_1.get_mpz_t());
        k += 1;

        // 2. R = k * G
        EC_mult(sk.E, &R, sk.G, k);

        // 3. S1 = R.x mod n
        sig.S1 = R.x % sk.n;

        if (sig.S1 == 0)
            continue;

        // 4. k의 모듈러 역원
        if (mpz_invert(inv_k.get_mpz_t(),
                       k.get_mpz_t(),
                       sk.n.get_mpz_t()) == 0)
            continue;

        // 5. S2 = k^-1 * (h(m) + S1*d) mod n
        sig.S2 = (inv_k * (h_m + sig.S1 * sk.d)) % sk.n;

        if (sig.S2 == 0)
            continue;

        break;
    }

    gmp_randclear(state);
    return sig;
}


bool ECDSA_verify(ECDSA_PK pk, ECDSA_SIG sig, mpz_class msg) {
    mpz_class c, u1, u2, h_m;
    Point R1, R2, R;
    int nBit, mBit;

    // 1. 서명값 범위 검사
    if (sig.S1 < 1 || sig.S1 >= pk.n || sig.S2 < 1 || sig.S2>= pk.n) {
        return false;
    }

    // 2. c = S2^(-1) mod n
    if (mpz_invert(c.get_mpz_t(),
                   sig.S2.get_mpz_t(),
                   pk.n.get_mpz_t()) == 0) {
        return false;
    }

    // 3. 메시지 상위 nBit 추출
    nBit = mpz_sizeinbase(pk.n.get_mpz_t(), 2);
    mBit = mpz_sizeinbase(msg.get_mpz_t(), 2);
    h_m = msg >> max(mBit - nBit, 0);

    // 4. u1 = h(m) * c mod n
    u1 = (h_m * c) % pk.n;

    // 5. u2 = S1 * c mod n
    u2 = (sig.S1 * c) % pk.n;

    // 6. R1 = u1 * G
    EC_mult(pk.E, &R1, pk.G, u1);

    // 7. R2 = u2 * Q
    EC_mult(pk.E, &R2, pk.Q, u2);

    // 8. R = R1 + R2
    EC_add(pk.E, &R, R1, R2);

    // 9. 무한원점 검사
    if (R.x == 0 && R.y == 0) {
        cout << "Point of infinity" << endl;
        return false;
    }

    // 10. S1 == R.x mod n 검사
    if (sig.S1 == R.x % pk.n)
        return true;
    else
        return false;
}



int main() {
    struct ECDSA_PK pk;
    struct ECDSA_SK sk;
    struct ECDSA_SIG sig;
    mpz_class msg("0x10");
    bool rop;

    ECDSA_keygen(&pk, &sk);
    sig = ECDSA_sign(sk, msg);

    // 정상 메시지
    rop = ECDSA_verify(pk, sig, msg);
    cout << "Original Message: "
         << (rop ? "Success" : "Failed") << endl;

    // 변조된 메시지
    rop = ECDSA_verify(pk, sig, msg + 1);
    cout << "Modified Message: "
         << (rop ? "Success" : "Failed") << endl;

    return 0;
}

