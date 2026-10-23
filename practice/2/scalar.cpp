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

    // 순서를 mod > 역원 순서로 바꿈. mod가 말이 안 되는 경우부터 검사하는게 맞는 것 같어서...
    // 모듈러스가 0 또는 음수인 경우
    if(mod <= 0)
        return -1;
    // 역원이 존재하지 않는 경우
    else if(x == 0) 
        return 0; // 나중에 다른 함수에서 무한원점 처리하려구!
    else {
        x = ((x%mod)+mod)%mod; // x가 음수일 때랑 너무 클 때 등등!

        for (r=0; r<mod; r++) { // 맞다..... mod보다 r은 무조건 작다....
            if ((r*x)%mod == 1)
                return r;
        }
    }

    // 역원이 존재하지 않는 경우
    return -1; // 답이 없음;;
}

void EC_add(EC E, Point *R, Point P, Point Q) {
    int l;

    if (P.x==0 && P.y==0) {
        //R->x = Q.x;
        //R->y = Q.y;
        *R = Q;
    } else if (Q.x==0 && Q.y==0) {
        //R->x = P.x;
        //R->y = P.y;
        *R = P;
    } else {
        // 역원 계산
        l = mod_inv(Q.x-P.x, E.p);

        // 결과값에 따라
        if (l==0) { // 무한원점
            R->x = 0;
            R->y = 0;
        }else if (l<0) {
            cout << "error" << endl;
        }else {
            // 기울기 계산
            l = ((Q.y-P.y)*l);
            l = ((l%E.p) + E.p) % E.p;

            // x 구하기
            R->x = l*l - P.x - Q.x;
            R->x = ((R->x % E.p) + E.p) % E.p;

            //y 구하기
            R->y = l*(P.x-R->x) - P.y;
            R->y = ((R->y % E.p) + E.p) % E.p;
        }
    }
}

void EC_double(EC E, Point *R, Point P) {
    int l;

    l = mod_inv(2*P.y, E.p);

    if (l == 0) {
        R->x = 0;
        R->y = 0;
    }else if (l < 0){
        cout << "error" << endl;
    }else {
        // 기울기 계산
        l = l*(3*P.x*P.x + E.a);
        l = ((l%E.p)+E.p)%E.p;

        // x 계산
        R->x = l*l - 2*P.x;
        R->x = ((R->x % E.p)+E.p)%E.p;

        // y 계산
        R->y = l*(P.x - R->x) - P.y;
        R->y = ((R->y % E.p)+E.p)%E.p;
    }
}

void bits_inv(vector<int> *bits, int r) {
    while (r > 0) {
        (*bits).push_back(r%2);
        // bits->push_back(r%2); // 이것도 가능
        r /= 2;
    }
} // r를 비트 단위로 변환 후 역순으로 저장]

void EC_mult(EC E, Point *R, Point P, int r) { // R = r*P
    vector<int> bits;
    int n;

    // 둘 다 0일 때...
    if (P.x == 0 && P.y == 0){
        R->x = 0;
        R->y = 0;
        cout << "Point of infinity" << endl;
    } else if (r <= 0) {
        cout << "error" << endl;
    } else {
        bits_inv(&bits, r);
        n = bits.size();

        *R = P; // 최상위 비트는 항상 1일 수 밖에 없음!
        //R->x = P.x;
        //R->y = P.x;

        for (; n>1; n--) {
            EC_double(E, R, *R);
            if (bits.at(n-2) == 1) {
                EC_add(E, R, *R, P);
            }
        }
    }
}

int main() {
    EC E = {2, 3, 5};
    Point A = {1, 1};
    Point R1, R2;

    cout << "A = (" << A.x << ", " << A.y << ")" << endl;
    EC_mult(E, &R1, A, 9);
    cout << "6A = (" << R1.x << ", " << R1.y << ")\n" << endl;
    EC_mult(E, &R2, A, 7);
    cout << "7A = (" << R2.x << ", " << R2.y << ")" << endl;
}