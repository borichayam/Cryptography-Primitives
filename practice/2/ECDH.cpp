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

void EC_add(EC E, Point *R, Point P, Point Q) {
    mpz_class l;

    if (P.x==0 && P.y==0) {
        *R = Q;
    } else if(Q.x==0 && Q.y==0) {
        *R = P;
    } else {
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
void bits_inv(vector<int> *bits, mpz_class r) {
    while(r>0) {
        mpz_class bit = r % 2;
        bits->push_back(bit.get_ui());
        r /= 2;
    }
}
void EC_mult(EC E, Point *R, Point P, mpz_class r) {
    vector<int> bits;
    int n;

    bits_inv(&bits, r);
    n = bits.size();

    *R = P;

    for(; n>1; n--) {
        EC_double(E, R, *R);
        if(bits.at(n-2) == 1)
            EC_add(E, R, *R, P);
    }
}

int main() {
    struct EC secp256k1;
    struct Point R, G,G2,G5,G10;
    mpz_class da, db;
    struct Point Qa, Qb;
    struct Point Ra, Rb;

    secp256k1 = {0, 7, mpz_class{"0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEFFFFFC2F"}};
    
    // A = 1G
    G = {mpz_class{"0x79BE667EF9DCBBAC55A06295CE870B07029BFCDB2DCE28D959F2815B16F81798"}, 
        mpz_class{"0x483ADA7726A3C4655DA4FBFC0E1108A8FD17B448A68554199C47D08FFB10D4B8"}};
    // B = 2G
    G2 = {mpz_class{"0xC6047F9441ED7D6D3045406E95C07CD85C778E4B8CEF3CA7ABAC09B95C709EE5"}, 
        mpz_class{"0x1AE168FEA63DC339A3C58419466CEAEEF7F632653266D0E1236431A950CFE52A"}};
    // C = 5G
    G5 = {mpz_class{"0x2F8BDE4D1A07209355B4A7250A5C5128E88B84BDDC619AB7CBA8D569B240EFE4"},
        mpz_class{"0xD8AC222636E5E3D6D4DBA9DDA6C9C426F788271BAB0D6840DCA87D3AA6AC62D6"}};
    // D = 10G
    G10 = {mpz_class{"0xA0434D9E47F3C86235477C7B1AE6AE5D3442D49B1943C2B752A68E2A47E247C7"},
        mpz_class{"0x893ABA425419BC27A3B6C7E693A24C696F794C2ED877A1593CBEE53B037368D7"}};

    // EC_add(secp256k1, &R, A, B);

    // EC_mult(secp256k1, &R, A, 3);

    // if ((cmp(R.x, C.x)==0) && (cmp(R.y, C.y)==0)) 
    //     cout << "success" << endl;
    // else    
    //     cout << "fail" << endl;

    da = 2;
    db = 5;

    // A의 상황
    EC_mult(secp256k1, &Qa, G, da);
    cout << "A: " << da << "\n" << Qa.x <<"\n"<<Qa.y << endl;

    // B의 상황
    EC_mult(secp256k1, &Qb, G, db);
    cout << "\nB: " << db << "\n" << Qb.x <<"\n"<<Qb.y << endl;

    // Q를 교환을 합니다...
    //A의 상황
    EC_mult(secp256k1, &Ra, Qb, da);
    cout << "\nA: " << "Qb*da" << "\n" << Ra.x <<"\n"<<Ra.y << endl;
    //B의 상황
    EC_mult(secp256k1, &Rb, Qa, db);
    cout << "\nB: " << "Qa*db" << "\n" << Rb.x <<"\n"<<Rb.y << endl;

    // Ra와 Rb는 같나요?
    cout << "\nRa와 Rb는 같나요?" << endl;
    if ((cmp(Ra.x, Rb.x)==0) && (cmp(Ra.y, Rb.y)==0)) 
        cout << "success" << endl;
    else    
        cout << "fail" << endl;
    // Ra와 10G는 같나요?
    cout << "\nRa와 10G는 같나요?" << endl;
    if ((cmp(Ra.x, G10.x)==0) && (cmp(Ra.y, G10.y)==0)) 
        cout << "success" << endl;
    else    
        cout << "fail" << endl;
}