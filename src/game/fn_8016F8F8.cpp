#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct M44 { F32 m[16]; };
struct Ptr { GP(char) p; };
extern "C" {
extern char lbl_8034BA74[];          // "main"
extern char lbl_80365A8C[];          // "jujujuniorsnowb"
int fn_802AF10C(char* tbl, Ptr* out, char* name);   // out a2=1
void fn_802AF940(char*, int);
void fn_802AD2A8(char* node);        // node transform changed
void fn_8000FBA0(M44*, M44*);        // out a1=16 in a2=16
float fn_8018D424(float);            // sinf
float fn_8018D25C(float);            // cosf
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
// L = X * L (affine). Rows 1..3 of X are read back from memory in the original (all three terms); row 0 is folded: it is
// c0 * L[0] plus at most one other term (k = 1 or 2 with coefficient ck, k = 0 for none).
static inline void Pre(char* L, const M44* X, float c0, int k, float ck)
{
    PORT_TEMP0(M44, P);
    PORT_TEMP0(M44, R);
    const volatile F32* x = X->m;
    for (int j = 0; j < 3; j++) {
        if (k == 0)
            P.m[j] = c0 * F(F32, L, j * 4);
        else
            P.m[j] = c0 * F(F32, L, j * 4) + Mulf(ck, F(F32, L, (k * 4 + j) * 4));
    }
    P.m[3] = 0.0f;
    for (int i = 1; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            float s = x[i * 4] * F(F32, L, j * 4) + Mulf(x[i * 4 + 1], F(F32, L, (4 + j) * 4));
            s = x[i * 4 + 2] * F(F32, L, (8 + j) * 4) + s;
            if (i == 3)
                s = s + F(F32, L, (12 + j) * 4);
            P.m[i * 4 + j] = s;
        }
        P.m[i * 4 + 3] = i == 3 ? 1.0f : 0.0f;
    }
    fn_8000FBA0(&R, &P);
    for (int n = 0; n < 16; n++)
        F(F32, L, n * 4) = R.m[n];
}
// Board/sled model: rebuild the local matrix of its main node as T(-pivot) * RotY(a1) * RotZ(a2) * RotX(a0) * T(pivot), pivot =
// the node's rest offset at half a unit height; mirrored (and flagged) when the rider is goofy-footed (+0xa08).
extern "C" void fn_8016F8F8(char* o, F32* ang)
{
    PORT_TEMP0(Ptr, node);
    char* tbl = F(char*, F(char*, F(char*, o, 0), 0x80), 0xc);
    if (fn_802AF10C(tbl, &node, lbl_8034BA74) == 0)
        fn_802AF10C(F(char*, F(char*, F(char*, o, 0), 0x80), 0xc), &node, lbl_80365A8C);
    fn_802AF940(node.p, 0);
    char* n = node.p;
    char* A = F(char*, n, 0xd8);
    float tx = F(F32, A, 0x30), tz = F(F32, A, 0x38);
    char* L = n + 0x40;
    for (int k = 0; k < 16; k++)
        F(F32, L, k * 4) = (k % 5 == 0) ? 1.0f : 0.0f;
    F(F32, L, 0x30) = tx;
    F(F32, L, 0x34) = 0.5f;
    F(F32, L, 0x38) = tz;
    M44 X;
    volatile float one = 1.0f;
    {
        float a = ang[0];
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        Ident(&X);
        X.m[9] = -s; X.m[5] = c; X.m[10] = c; X.m[6] = s;
        Pre(L, &X, one, 0, 0.0f);
    }
    {
        float a = ang[2];
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        Ident(&X);
        X.m[4] = -s; X.m[5] = c; X.m[0] = c; X.m[1] = s;
        volatile float c0 = c;
        Pre(L, &X, c0, 1, s);
    }
    {
        float a = ang[1];
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        Ident(&X);
        X.m[10] = c; X.m[8] = s; X.m[0] = c; X.m[2] = -s;
        volatile float c0 = c;
        Pre(L, &X, c0, 2, -s);
    }
    if (F(S32, o, 0xa08) != 0) {
        float x = -F(F32, L, 0x20), y = -F(F32, L, 0x24), z = -F(F32, L, 0x28);
        F(F32, L, 0x20) = x;
        F(F32, L, 0x24) = y;
        F(F32, L, 0x28) = z;
        char* nd = F(char*, F(char*, o, 0), 0x80);
        F(U16, nd, 2) = F(U16, nd, 2) | 2;
    } else {
        char* nd = F(char*, F(char*, o, 0), 0x80);
        F(U16, nd, 2) = F(U16, nd, 2) & 0xfffd;
    }
    Ident(&X);
    X.m[12] = -tx;
    X.m[13] = -0.5f;
    X.m[14] = -tz;
    Pre(L, &X, one, 0, 0.0f);
    fn_802AD2A8(node.p);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_AFTER=fn_802AF10C:a2+0=0x92600000 PPC_POKE=a1+0=0x92610000,0x92610080=0x92620000,0x926000d8=0x92630000,a1+0xa08=1 PPC_RET=fn_802AF10C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_AFTER=fn_802AF10C:a2+0=0x92600000 PPC_POKE=a1+0=0x92610000,0x92610080=0x92620000,0x926000d8=0x92630000,a1+0xa08=0 PPC_RET=fn_802AF10C=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_AFTER=fn_802AF10C:a2+0=0x92600000 PPC_POKE=a1+0=0x92610000,0x92610080=0x92620000,0x926000d8=0x92630000,a1+0xa08=1,a2+0=0x7fc00000 PPC_RET=fn_802AF10C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_AFTER=fn_802AF10C:a2+0=0x92600000 PPC_POKE=a1+0=0x92610000,0x92610080=0x92620000,0x926000d8=0x92630000,a1+0xa08=0,a2+4=0x7f800000 PPC_RET=fn_802AF10C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_AFTER=fn_802AF10C:a2+0=0x92600000 PPC_POKE=a1+0=0x92610000,0x92610080=0x92620000,0x926000d8=0x92630000,a1+0xa08=0,a2+8=0xff800000,0x92630030=0x7f800000 PPC_RET=fn_802AF10C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_AFTER=fn_802AF10C:a2+0=0x92600000 PPC_POKE=a1+0=0x92610000,0x92610080=0x92620000,0x926000d8=0x92630000,a1+0xa08=1,a2+0=0x7f800000,a2+4=0x7fc00000,a2+8=0x7fc00000,0x92630038=0x7fc00000 PPC_RET=fn_802AF10C=0
// ppcdiff-run: PPC_FEWVALS=3
