#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_801C0D14=0
// ppcdiff-run: PPC_POKE=a1+0xa5c=2
// ppcdiff-run: PPC_POKE=a1+0xa5c=2 PPC_FEWVALS=3
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1
#include "game/fcmp.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
float fn_8018CF54(float);   // sqrtf
struct Ret3 { F32 x, y, z; };   // 3-float result returned by value (the callee's definition)
Ret3 fn_80171170(char* p);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3
Ret3 fn_801711D0(char* p);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3
void fn_80171310(F32* out, char* p, int);   // out a1=3
void fn_801C0BA4(const char*, char*, int);
int fn_801C0D14(int);
void fn_801C0BD0(const char*, char*, char*, float, float);
char* fn_8021467C(char*, int);
void fn_80106A60(char* p);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
extern char lbl_80365D0C[], lbl_80365D14[], lbl_80365D20[], lbl_80365D2C[];
extern F32 lbl_80365D34[], lbl_80365D38[], lbl_80365D3C[], lbl_80365D40[], lbl_80365D44[];
extern F32 lbl_80365D48[], lbl_80365D4C[], lbl_80365D50[];
}
struct V3 { F32 x, y, z; };

static inline float Dot(const V3& a, const V3& b) {
    V3 m;
    m.x = a.x * b.x; m.y = a.y * b.y; m.z = a.z * b.z;
    return m.x + m.y + m.z;
}
static inline void Cross(V3& o, const V3& a, const V3& b) {
    o.x = a.y * b.z - a.z * b.y;
    o.y = a.z * b.x - a.x * b.z;
    o.z = a.x * b.y - a.y * b.x;
}

// Glider steering: derives the bank/steer targets (p+0xbec, p+0xbf4) from the player frame vectors, then restarts the landing
// animation set. Returns early (to the animation restart) when the frame mode (+0xa5c) is 2 or the input is not negative.
extern "C" void fn_80176A30(char* p) {
    if (F(unsigned char, F(char*, F(char*, F(char*, p, 0), 0x80), 0xf0), 0xb) != 6) {
        PORT_TEMP0(V3, t);
        V3 v18;
        V3 v48;
        V3 v38;
        V3 v28;
        V3 v8;
        *(Ret3*)(&t.x) = fn_80171170(p);
        v18 = t;
        *(Ret3*)(&t.x) = fn_801711D0(p);
        v48 = t;
        fn_80171310(&t.x, p, 0);
        v38 = t;
        {
            PORT_TEMP0(V3, sq);
            sq.x = v38.x * v38.x; sq.y = v38.y * v38.y; sq.z = v38.z * v38.z;
            float d2 = sq.x + sq.y + sq.z;
            if (!OGe(d2, lbl_80365D34[0])) {
                v38 = v18;
            } else {
                PORT_TEMP0(V3, sq2);
                sq2.z = sq.z; sq2.y = sq.y; sq2.x = sq.x;
                float len = fn_8018CF54(sq2.x + sq2.y + sq2.z);
                float inv = lbl_80365D38[0] / len;
                V3 n;
                n.x = v38.x * inv; n.z = v38.z * inv; n.y = v38.y * inv;
                v38 = n;
            }
        }
        float zero = lbl_80365D3C[0];
        if (!OGe(F(float, p, 0xbf0), zero)) {
            v8.x = zero; v8.y = lbl_80365D38[0]; v8.z = zero;
            if (F(int, p, 0xa5c) == 2) {
                float a = F(float, p, 0xbec);
                float b = F(float, p, 0xbf0);
                float ab = b < 0 ? -b : b;
                if (!OLt(a, zero)) F(float, p, 0xbec) = ab * lbl_80365D40[0] + a;
                else F(float, p, 0xbec) = a - ab * lbl_80365D40[0];
            } else {
                V3 w = F(V3, p, 0xc1c);
                float f4;
                PORT_TEMP0(V3, pr);
                pr.x = w.x * v8.x; pr.y = w.y; pr.z = zero;
                float dd = pr.x + pr.y + pr.z;
                if (!OLe(dd, lbl_80365D44[0])) {
                    if (!OLt(F(float, p, 0xbec), zero)) {
                        v28 = v18;
                    } else {
                        V3 ng;
                        ng.x = -v18.x; ng.y = -v18.y; ng.z = -v18.z;
                        v28 = ng;
                    }
                    f4 = lbl_80365D40[0];
                } else {
                    V3 c1, c2;
                    Cross(c1, v8, w);
                    Cross(c2, c1, w);
                    v28 = c2;
                    f4 = Dot(v38, v28);
                }
                float d18 = Dot(v18, v28);
                float d48 = Dot(v48, v28);
                float a18 = d18 < 0 ? -d18 : d18;
                float a48 = d48 < 0 ? -d48 : d48;
                float bb = F(float, p, 0xbf0);
                float s = a18 + a48;
                bb = bb < 0 ? -bb : bb;
                f4 = f4 * bb;
                if (!OLe(s, lbl_80365D34[0])) {
                    float r = lbl_80365D38[0] / s;
                    float f9 = a48 * r;
                    float f11 = a18 * r;
                    f9 = f9 * f4;
                    f11 = f11 * f4;
                    float zz = lbl_80365D3C[0];
                    if (!OLe(f11, zz)) {
                        if (!OGe(Dot(v18, v28), zz)) f11 = -f11;
                    } else {
                        if (!OLe(Dot(v18, v28), zz)) f11 = -f11;
                    }
                    float a = F(float, p, 0xbec) + f11;
                    F(float, p, 0xbec) = a;
                    float lim = F(float, p, 0x9e8);
                    if (OGt(a, lim)) F(float, p, 0xbec) = lim;
                    else if (!OGe(a, -lim)) F(float, p, 0xbec) = -lim;
                    float z2 = lbl_80365D3C[0];
                    if (!OLe(f9, z2)) {
                        if (!OGe(Dot(v48, v28), z2)) f9 = -f9;
                    } else {
                        if (!OLe(Dot(v48, v28), z2)) f9 = -f9;
                    }
                    if (!OLe(f9, lbl_80365D48[0])) f9 = lbl_80365D48[0];
                    if (!OGe(f9, lbl_80365D4C[0])) f9 = lbl_80365D4C[0];
                    F(float, p, 0xbf4) = F(float, p, 0xbf4) + f9;
                }
            }
        }
    }
    float z = lbl_80365D3C[0];
    F(float, p, 0x9e0) = z;
    fn_801C0BA4(lbl_80365D0C, F(char*, p, 0), 0);
    if (fn_801C0D14(F(int, p, 0x978)) == 0) fn_801C0BD0(lbl_80365D14, F(char*, p, 0), p + 0x978, lbl_80365D50[0], z);
    if (fn_801C0D14(F(int, p, 0x97c)) == 0) fn_801C0BD0(lbl_80365D20, F(char*, p, 0), p + 0x97c, lbl_80365D50[0], z);
    if (fn_801C0D14(F(int, p, 0x980)) == 0) fn_801C0BD0(lbl_80365D2C, F(char*, p, 0), p + 0x980, z, z);
    fn_80106A60(fn_8021467C(F(char*, F(char*, p, 0), 0x5bc4) + 0x70, 0xe));
}
