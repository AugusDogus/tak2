#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
struct M44 { F32 m[16]; };
struct M33 { F32 m[9]; };
struct V3 { F32 x, y, z; };
struct Fl { F32 v; };
struct Ptr { GP(char) p; };
extern "C" {
extern char lbl_803D55F4[];
extern char lbl_803D53E4[];
extern S32 lbl_80405C00, lbl_80405BF0, lbl_80405BE4, lbl_80405BCC;
extern S32 lbl_80407054;             // chain state flag: pinned
extern char lbl_8035A244[];          // "wood"
extern char lbl_8035A24C[];          // "Trunk"
char* fn_801E1F28(char*);
char* fn_801CBA50(char*, char*, int, int);
int fn_80202138(char*);
void fn_80207D58(char*, const char*, int);
int fn_802AF10C(char* tbl, Ptr* out, char* name);   // out a2=1
void fn_8020F088(M44*, char*, char*, Fl*, Fl*, Fl*, Fl*, Fl*, Fl*);  // in a1=16f out a2=9 a3=3 a4=1 a5=1 a6=1 a7=1 a8=1 a9=1
void fn_8009DB28(M33*, V3*, V3*, float, float, float);   // in a1=9 a2=3 a3=3 out a2=3 a3=3
void fn_8020B34C(void*);
void fn_80252418(char*);
void fn_8024FA6C(char*, char*, M44*);               // in a3=16f
void fn_8000FBA0(M44*, M44*);                        // out a1=16 in a2=16f
float fn_8018CF54(float);                            // sqrtf
float fn_8018D424(float);                            // sinf
float fn_8018D25C(float);                            // cosf
}
static inline unsigned Exp(float f) { return (*(unsigned*)&f >> 23) & 0xff; }
static inline bool Tiny(float a, float b)
{
    unsigned e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
static inline void Ident(M44* m)
{
    for (int k = 0; k < 16; k++)
        m->m[k] = (k % 5 == 0) ? 1.0f : 0.0f;
}
// P = A * X, affine; both operands are read from memory, every term is computed
static inline void Mul(M44* P, const F32* A, const F32* X)
{
    const volatile F32* a = A;
    const volatile F32* x = X;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            float s = a[i * 4 + 1] * x[4 + j] + a[i * 4] * x[j] + a[i * 4 + 2] * x[8 + j];
            if (i == 3)
                s = s + x[12 + j];
            P->m[i * 4 + j] = s;
        }
        P->m[i * 4 + 3] = i == 3 ? 1.0f : 0.0f;
    }
}
// row vector times the 3x3 at m
static inline void VM(F32* r, const F32* mm, float x, float y, float z)
{
    const volatile F32* m = mm;   // the original reloads the matrix: its stored zeros are not folded
    r[0] = x * m[0] + Mulf(y, m[3]) + z * m[6];
    r[1] = x * m[1] + Mulf(y, m[4]) + z * m[7];
    r[2] = x * m[2] + Mulf(y, m[5]) + z * m[8];
}
// Breakable trunk/log object set-up: material, bounds from the "Trunk" model node (or a default box), collision body, and
// the attached chains (rope pieces) placed with the stored Euler offset and given gravity.
extern "C" int fn_8009C65C(char* o)
{
    F(F32, o, 0x444) = 0.0f;
    F(F32, o, 0x43c) = 1.0f;
    F(char*, o, 0x404) = fn_801CBA50(lbl_803D53E4, fn_801E1F28(lbl_803D55F4), 0, 0);
    if (!fn_80202138(o))
        return 0;
    F(S32, o, 0x10) = F(S32, o, 0x10) | lbl_80405C00;
    fn_80207D58(o, lbl_8035A244, 0);
    PORT_TEMP0(Ptr, node);
    PORT_TEMP0(M44, W);
    PORT_TEMP0(M44, P);
    PORT_TEMP0(M44, T);
    if (fn_802AF10C(F(char*, F(char*, o, 0x80), 0xc), &node, lbl_8035A24C) != 0) {
        PORT_TEMP0(Fl, s0);
        PORT_TEMP0(Fl, s1);
        PORT_TEMP0(Fl, s2);
        PORT_TEMP0(Fl, s3);
        PORT_TEMP0(Fl, s4);
        PORT_TEMP0(Fl, s5);
        PORT_TEMP0(M33, S);
        PORT_TEMP0(V3, lo);
        PORT_TEMP0(V3, hi);
        char* nd = node.p;
        Mul(&P, (F32*)F(char*, nd, 0xd8), (F32*)(F(char*, o, 0x80) + 0x10));
        W = P;
        fn_8020F088(&W, o + 0x410, o + 0x27c, &s0, &s1, &s2, &s3, &s4, &s5);
        S.m[0] = s0.v; S.m[1] = 0.0f; S.m[2] = 0.0f;
        S.m[3] = s1.v * s3.v; S.m[4] = s1.v; S.m[5] = 0.0f;
        S.m[6] = s2.v * s4.v; S.m[7] = s2.v * s5.v; S.m[8] = s2.v;
        char* bb = F(char*, node.p, 0xd8);
        float mnx = F(F32, bb, 0xd0), mny = F(F32, bb, 0xd4), mnz = F(F32, bb, 0xd8);
        bb = F(char*, node.p, 0xd8);
        float mxx = F(F32, bb, 0xdc), mxy = F(F32, bb, 0xe0), mxz = F(F32, bb, 0xe4);
        float r[3];
        VM(r, S.m, mnx, mny, mnz);
        lo.x = r[0]; lo.y = r[1]; lo.z = r[2];
        hi.x = r[0]; hi.y = r[1]; hi.z = r[2];
        fn_8009DB28(&S, &lo, &hi, mxx, mny, mnz);
        fn_8009DB28(&S, &lo, &hi, mnx, mxy, mnz);
        fn_8009DB28(&S, &lo, &hi, mxx, mxy, mnz);
        fn_8009DB28(&S, &lo, &hi, mnx, mny, mxz);
        fn_8009DB28(&S, &lo, &hi, mxx, mny, mxz);
        fn_8009DB28(&S, &lo, &hi, mnx, mxy, mxz);
        fn_8009DB28(&S, &lo, &hi, mxx, mxy, mxz);
        float cx = (lo.x + hi.x) * 0.5f, cy = (lo.y + hi.y) * 0.5f, cz = (lo.z + hi.z) * 0.5f;
        float hx = hi.x - cx, hy = hi.y - cy, hz = hi.z - cz;
        F(F32, o, 0x148) = hx;
        F(F32, o, 0x14c) = hy;
        F(F32, o, 0x150) = hz;
        float nx = -F(F32, o, 0x148), ny = -F(F32, o, 0x14c), nz = -F(F32, o, 0x150);
        F(F32, o, 0x13c) = nx;
        F(F32, o, 0x140) = ny;
        F(F32, o, 0x144) = nz;
        VM(r, (F32*)(o + 0x410), cx, cy, cz);
        float px = F(F32, o, 0x27c) + r[0], py = F(F32, o, 0x280) + r[1], pz = F(F32, o, 0x284) + r[2];
        F(F32, o, 0x27c) = px;
        F(F32, o, 0x280) = py;
        F(F32, o, 0x284) = pz;
        F(S32, o, 0x37c) = lbl_80405BCC & (lbl_80405BF0 | lbl_80405BE4);
        fn_8020B34C(o);
        F(S32, o, 0x450) = 1;
        F(char*, o, 0x434) = node.p;
    } else {
        F(S32, o, 0x434) = 0;
        F(S32, o, 0x37c) = lbl_80405BE4 & (lbl_80405BF0 | lbl_80405BE4);
        fn_8020B34C(o);
        F(F32, o, 0x27c) = F(F32, o, 0x34);
        F(F32, o, 0x280) = F(F32, o, 0x38);
        F(F32, o, 0x284) = F(F32, o, 0x3c);
        for (int k = 0; k < 9; k++)
            F(F32, o, 0x410 + k * 4) = (k % 4 == 0) ? 1.0f : 0.0f;
        F(F32, o, 0x148) = 0.2f;
        F(F32, o, 0x14c) = 1.0f;
        F(F32, o, 0x150) = 0.2f;
        F(F32, o, 0x13c) = -F(F32, o, 0x148);
        F(F32, o, 0x140) = -1.0f;
        F(F32, o, 0x144) = -0.2f;
        F(S32, o, 0x450) = 0;
        fn_80252418(o);
    }
    float hx = F(F32, o, 0x148), hy = F(F32, o, 0x14c), hz = F(F32, o, 0x150);
    float rad = fn_8018CF54(Mulf(hx, hx) + Mulf(hy, hy) + Mulf(hz, hz));
    F(char*, o, 0x15c) = o + 0x27c;
    F(F32, o, 0x154) = rad;
    F(char*, o, 0x158) = o + 0x410;
    char* head = F(char*, o, 0xa0);
    if (head != 0) {
        char* c = F(char*, head, 0);
        if (F(S32, o, 0x434) == 0)
            F(S32, o, 0x434) = F(S32, F(char*, c, 0xc), 0);
        while (c != 0) {
            char* e = F(char*, o, 0x40c) + 0xa8;
            M44 RX, RY, RZ;
            float a = F(F32, e, 0);
            float s = fn_8018D424(a), co = fn_8018D25C(a);
            Ident(&RX);
            RX.m[9] = -s; RX.m[10] = co; RX.m[5] = co; RX.m[6] = s;
            a = F(F32, e, 4);
            s = fn_8018D424(a);
            co = fn_8018D25C(a);
            Ident(&RY);
            RY.m[8] = s; RY.m[10] = co; RY.m[2] = -s; RY.m[0] = co;
            a = F(F32, e, 8);
            s = fn_8018D424(a);
            co = fn_8018D25C(a);
            Ident(&RZ);
            RZ.m[1] = s; RZ.m[5] = co; RZ.m[4] = -s; RZ.m[0] = co;
            Mul(&P, RX.m, RY.m);
            fn_8000FBA0(&T, &P);
            Mul(&P, RZ.m, T.m);
            fn_8000FBA0(&W, &P);
            char* k = F(char*, o, 0x40c);
            W.m[12] = F(F32, k, 0x90);
            W.m[13] = F(F32, k, 0x94);
            W.m[14] = F(F32, k, 0x98);
            fn_8024FA6C(c, F(char*, o, 0x434), &W);
            F(F32, c, 0x48) = 0.0f;
            F(F32, c, 0x50) = 0.0f;
            F(F32, c, 0x4c) = -9.81f;
            if (0 < F(S32, c, 8)) {
                volatile float one = 1.0f;
                if (!Tiny(one, one))
                    F(F32, F(char*, c, 0x3c), 0x54) = 1.0f;
            }
            if (0 < F(S32, c, 8))
                F(S32, F(char*, c, 0x3c), 4) = lbl_80407054;
            if (F(char*, c, 0) != 0)
                c = F(char*, c, 0);
            else
                c = F(char*, c, 0x17c);
        }
    }
    F(S32, o, 0x458) = 1;
    F(F32, o, 0x44c) = 0.0f;
    F(S32, o, 0x454) = 0;
    F(S32, o, 0x438) = 0;
    F(S32, o, 0x440) = 0;
    F(S32, o, 0x448) = 0;
    return 1;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=0,0x9261003c=0x92640000,0x92620008=0,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=0,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0x92620000,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0,0x92600000=0,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0x92620000,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=0,0x9262003c=0x92641000,a1+0x434=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=0,0x9261003c=0x92640000,0x92620008=0,0x9262003c=0x92641000,a1+0x434=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0x92620000,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=0,0x9261003c=0x92640000,0x92620008=0,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0,0x92600000=0x92610000,0x92610000=0x92620000,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0x92620000,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=0,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0x92620000,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0x92620000,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=0,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=1,fn_802AF10C=0 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0,0x92600000=0x92610000,0x92610000=0,0x9261017c=0x92620000,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=2,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80202138=0,fn_802AF10C=1 PPC_AFTER=fn_802AF10C:a2+0=0x92660000 PPC_POKE=a1+0x80=0x92680000,0x926600d8=0x92670000,a1+0x40c=0x92650000,a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0x92620000,0x92620000=0,0x9262017c=0,0x9261000c=0x92630000,0x92610008=0,0x9261003c=0x92640000,0x92620008=3,0x9262003c=0x92641000,a1+0x434=7
// ppcdiff-run: PPC_FEWVALS=3
