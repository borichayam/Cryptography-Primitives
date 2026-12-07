#include <iostream>
#include <gmpxx.h>

using namespace std;

struct RSA_PK {
    mpz_class e;
    mpz_class N;
};
struct RSA_SK {
    mpz_class e;
    mpz_class d;
    mpz_class N;
    mpz_class p;
    mpz_class q;
};

mpz_class lcm(mpz_class a, mpz_class b) {
    mpz_class r;
    mpz_lcm(r.get_mpz_t(), a.get_mpz_t(), b.get_mpz_t());
    return r;
}
mpz_class nextprime(mpz_class n) {
    mpz_class r;
    mpz_nextprime(r.get_mpz_t(), n.get_mpz_t());
    return r;
}
mpz_class mod_inv(mpz_class x, mpz_class mod) {
    mpz_class r;
    mpz_invert(r.get_mpz_t(), x.get_mpz_t(), mod.get_mpz_t());
    return r;
}
mpz_class powm(mpz_class base, mpz_class exp, mpz_class mod) {
    mpz_class r;
    mpz_powm(r.get_mpz_t(), base.get_mpz_t(), exp.get_mpz_t(), mod.get_mpz_t());
    return r;
}
bool cmp(mpz_class A, mpz_class B) {
    bool r;
    r = mpz_cmp(A.get_mpz_t(),B.get_mpz_t());
    return r;
}
mpz_class urandomb(gmp_randstate_t state, mp_bitcnt_t n) {
    mpz_class r;
    mpz_urandomb(r.get_mpz_t(), state, n);
    return r;
}
size_t sizeinbase (mpz_class a, int base) {
    size_t r;
    r = mpz_sizeinbase(a.get_mpz_t(), base);
    return r;
}
mpz_class random_prime(unsigned int bit) {
    mpz_class r, p;
    size_t rsize;
    unsigned long seed;
    gmp_randstate_t state;

    // 우리 랜덤한 값 좀 받아보자
    seed = time(NULL);
    gmp_randinit_mt(state);
    gmp_randseed_ui(state, seed);

    r = urandomb(state, bit);
    p = nextprime(r);
    rsize = sizeinbase(p, 2);

    if(rsize > bit) {
        return random_prime(bit);
    } else 
        return p;
}


void RSA_keygen(RSA_PK *pk, RSA_SK *sk, int key_size) {
    mpz_class p,q;
    mpz_class ell;
    mpz_class r;
    pk->e = 0x10001; // 2^16 + 1, 연산을 효율적으로 하기 위해...

    sk->p = random_prime(key_size/2);
    sk->q = random_prime(key_size/2);
    // 이것도 검사 필수
    while(cmp(sk->p, sk->q) == 0) 
        sk->q = random_prime(key_size/2);

    pk->N = sk->p * sk->q;
    sk->N = pk->N;

    ell = lcm(sk->p -1, sk->q -1);
    mpz_gcd(r.get_mpz_t(), pk->e.get_mpz_t(), ell.get_mpz_t());
    if (r != 1) {
        // 여러가지 방안이 있음. 이건 과격한 방안
        pk->e = nextprime(pk->e);
    }

    sk->e = pk->e;
    sk->d = mod_inv(pk->e, ell);
}
mpz_class RSA_encrypt(RSA_PK pk, mpz_class msg) {
    mpz_class ct;
    ct = powm(msg, pk.e, pk.N);
    return ct;
}
mpz_class RSA_decrypt(RSA_SK sk, mpz_class ct) {
    mpz_class msg;
    msg = powm(ct, sk.d, sk.N);
    return msg;
}
mpz_class RSA_sign(RSA_SK sk, mpz_class msg) {
    mpz_class sig;
    sig = powm(msg, sk.d, sk.N);
    return sig;
}
mpz_class RSA_verify(RSA_PK pk, mpz_class sig, mpz_class msg) {
    mpz_class r;
    r = powm(sig, pk.e, pk.N);
    
    if(cmp(r, msg) == 0)
        return true;
    else
        return false;
}

int main() {
    // // random_prime 테스트
    // mpz_class x;

    // x = random_prime(8);
    // cout << x << endl;

    // cout << mpz_probab_prime_p(x.get_mpz_t(), 50) << endl;
    // // 확실하게 소수면 2
    // // 아마도 소수일 것 같아는 1
    // // 소수가 아니야!는 0

    // return 0;

    int N = 2048;
    mpz_class M = 0x23423423;
    mpz_class CT, Md;
    RSA_SK sk;
    RSA_PK pk;

    RSA_keygen(&pk, &sk, N);
    cout << "M: " << M << endl;
    CT = RSA_encrypt(pk, M);
    cout << "CT: " << CT << endl;
    Md = RSA_decrypt(sk, CT);
    cout << "Md: " << Md << endl;

    // 아몰라 메인 나중에 할래
}