#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff_c: nullish=fn_80171538 zeroish=fn_8017271C,fn_8017277C frange=8
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern S32 lbl_8040513C;
extern F32 lbl_80406F88;      // degrees -> radians
extern float lbl_80365BD8[], lbl_80365BDC[], lbl_80365BE0[], lbl_80365BE4[], lbl_80365BE8[], lbl_80365BEC[];
extern float lbl_80365BF0[], lbl_80365BF4[], lbl_80365BF8[], lbl_80365BFC[], lbl_80365C00[], lbl_80365C04[];
extern float lbl_80365C08[], lbl_80365C0C[], lbl_80365C10[], lbl_80365C14[];
char* fn_80171538(char*, Vec3f*, Vec3f*, char*, F32*, int);   // out a4=18 a5=1
int fn_8017271C(char*, char*);
int fn_8017277C(char*, char*);
void fn_80171310(Vec3f*, char*, int);   // out a1=3
char* fn_80149DD0(int, int, int);
float fn_8018D25C(float);
}
#define K(x) (x)[0]

// Ground-contact update (p+0x954 grounded latch, +0x9e8 ground speed) for the walker p.
extern "C" void fn_80174C48(char* p, float dt) {
    char S[0x48];
    float spa0;
    F(int, S, 4) = 0;
    Vec3f A = Vec3f(K(lbl_80365BD8), K(lbl_80365BDC), K(lbl_80365BD8));
    Vec3f B = F(Vec3f, F(char*, p, 0), 0x34);
    Vec3f C = A;
    char* hit = fn_80171538(p, &B, &C, S, &spa0, 0);
    char* c;
    int g;
    if (hit != 0 && fn_8017271C(p, S) != 0) {
        c = p + 0xa5c;
        g = 0;
        if (F(int, c, 4) == 0) g = 1;
    } else {
        g = 0;
        c = p + 0xa5c;
    }
    F(int, p, 0x964) = g;
    if (F(int, p, 0x968) != 0) F(int, p, 0x964) = 1;
    if (F(int, p, 0x954) != 0) {
        int ok = 1;
        F32* a = (F32*)(p + 0xca0);
        float cac = F(float, p, 0xcac);
        float lim = K(lbl_80365BE0);
        int st = F(int, p, 0xa5c);
        for (int i = 0; i < 3; i++) {
            if (a[i] < lim && a[i] < cac) ok = 0;
        }
        float t = (F(float, p, 0xca4) - cac) * K(lbl_80365BE8) + (F(float, p, 0xca8) - cac) * K(lbl_80365BE4);
        t = (F(float, p, 0xca0) - cac) * K(lbl_80365BEC) + t;
        if (t < F(float, p, 0x9fc) && cac < K(lbl_80365BE4) && F(int, p, 0x95c) != 0) ok = 0;
        float fb = fabsf(F(float, p, 0xbec));
        if (!(fb >= K(lbl_80365BF0))) ok = 0;
        if (!(fb >= K(lbl_80365BF4)) && F(int, p, 0x968) != 0) ok = 0;
        if (spa0 > K(lbl_80365BDC)) ok = 1;
        if (st == 3) ok = 1;
        if (hit != 0) {
            if (fn_8017277C(p, S) == 0 && F(int, c, 4) == 0) ok = 1;
        }
        if (ok != 0 && F(int, c, 4) == 0) F(int, p, 0x954) = 0;
    } else {
        if (F(int, p, 0xa5c) == 1 && F(int, c, 4) != 0) goto tail;
        if (hit != 0) {
            float z = K(lbl_80365BD8);
            if (spa0 < z) {
                fn_80171310(&B, p, 0);
                Vec3f* n = (Vec3f*)(S + 0x14);
                if (!((B * *n).Ref().Sum() > z)) {
                    int r = fn_8017277C(p, S);
                    int ok2 = 1;
                    if (r == 0) ok2 = 0;
                    C.z = z;
                    C.x = z;
                    C.y = K(lbl_80365BDC);
                    if (ok2 != 0) {
                        if (F(int, p, 0x964) != 0) {
                            float d = (*n * C).Ref().Sum();
                            if (!(d > fn_8018D25C(lbl_80406F88 * K(lbl_80365BF8)))) goto after;
                        }
                        F(int, p, 0x954) = 1;
                    }
                }
            }
        }
    after:
        if (F(int, p, 0xa5c) == 2) F(int, p, 0x954) = 1;
    }
tail:
    if (F(int, p, 0x954) != 0 && F(int, p, 0xa5c) != 2 && hit != 0) {
        float old = F(float, p, 0x9e8);
        char* o = fn_80149DD0(lbl_8040513C, F(int, p, 0x958), F(unsigned char, S, 0x22));
        float t = F(float, o, 4);
        F(float, p, 0x9e4) = t;
        float h = F(float, o, 0x14);
        float k = (h * K(lbl_80365C00) - h) * K(lbl_80365C04);
        F(float, p, 0x9cc) = h;
        F(float, p, 0x9e8) = (t - K(lbl_80365BFC)) * k + h;
        if (!(F(float, p, 0x9e8) >= K(lbl_80365BDC))) F(float, p, 0x9e8) = K(lbl_80365BDC);
        float e = F(float, p, 0xa54) * F(float, p, 0x9d8);
        float th = lbl_80406F88 * K(lbl_80365C08);
        if (e > th) {
            float q = (e - th) / (lbl_80406F88 * K(lbl_80365C0C) - th);
            float cur = F(float, p, 0x9e8);
            F(float, p, 0x9e8) = q * (cur * K(lbl_80365C10) - cur) + cur;
        }
        float nv = F(float, p, 0x9e8);
        if (nv > old) {
            float step = dt * K(lbl_80365C14);
            if (nv - old > step) F(float, p, 0x9e8) = old + step;
        }
    }
}
