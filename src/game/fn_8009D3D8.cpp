#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"

struct Mtx44 { F32 m[4][4]; };

extern "C" {
extern unsigned lbl_80407058, lbl_8040705C, lbl_80407060, lbl_80407064;   // record flag bits
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
void fn_8000FBA0(Mtx44* dst, const Mtx44* src);   // matrix copy
void fn_8024FA6C(char*, int, Mtx44*);
void fn_80239E38(char*, float);
}

#define AROW(i) \
    c.m[i][0] = a.m[i][0] * b.m[0][0] + a.m[i][1] * b.m[1][0] + a.m[i][2] * b.m[2][0]; \
    c.m[i][1] = a.m[i][0] * b.m[0][1] + a.m[i][1] * b.m[1][1] + a.m[i][2] * b.m[2][1]; \
    c.m[i][2] = a.m[i][0] * b.m[0][2] + a.m[i][1] * b.m[1][2] + a.m[i][2] * b.m[2][2];
static inline void Affine(Mtx44& c, const Mtx44& a, const Mtx44& b) {
    AROW(0) c.m[0][3] = 0.0f;
    AROW(1) c.m[1][3] = 0.0f;
    AROW(2) c.m[2][3] = 0.0f;
    AROW(3)
    c.m[3][0] += b.m[3][0];
    c.m[3][1] += b.m[3][1];
    c.m[3][2] += b.m[3][2];
    c.m[3][3] = 1.0f;
}
#undef AROW

// 3x3 rotation part plus the fixed (0,0,0,1) column/row.
static inline void Set(Mtx44& m, float a, float b, float c, float d, float e, float f, float g, float h, float i) {
    m.m[0][0] = a; m.m[0][1] = b; m.m[0][2] = c; m.m[0][3] = 0.0f;
    m.m[1][0] = d; m.m[1][1] = e; m.m[1][2] = f; m.m[1][3] = 0.0f;
    m.m[2][0] = g; m.m[2][1] = h; m.m[2][2] = i; m.m[2][3] = 0.0f;
    m.m[3][0] = 0.0f; m.m[3][1] = 0.0f; m.m[3][2] = 0.0f; m.m[3][3] = 1.0f;
}

// Pointer to record i of emitter node n, or 0 when out of range (records are 0x6c bytes at n+0x3c, count at n+8).
static inline char* Rec(char* n, int i) {
    if (i >= 0 && i < F(int, n, 8)) return F(char*, n, 0x3c) + i * 0x6c;
    return 0;
}

// Per-frame update of a particle/trail emitter chain (p+0xa0 -> node list, parameters at p+0x40c): builds the
// emitter orientation from three Euler angles (+0xa8/+0xac/+0xb0), then spreads the start/end parameter pairs
// (+0x38/+0x40, +0x48/+0x50, +0x58/+0x60, +0x68/+0x70) linearly over the node's records.
extern "C" void fn_8009D3D8(char* p) {
    if (F(char*, p, 0xa0) == 0) return;
    char* n = F(char*, F(char*, p, 0xa0), 0);
    while (n != 0) {
        F(float, n, 0x40) = F(float, F(char*, p, 0x40c), 0x20);
        F(float, n, 0x44) = F(float, F(char*, p, 0x40c), 0x28);
        F(int, n, 0x74) = F(int, F(char*, p, 0x40c), 0x80);
        char* S = F(char*, p, 0x40c);
        float a1 = F(float, S, 0xa8);
        float s1 = fn_8018D424(a1), c1 = fn_8018D25C(a1);
        Mtx44 A;
        Set(A, 1.0f, 0.0f, 0.0f, 0.0f, c1, s1, 0.0f, -s1, c1);
        float a2 = F(float, S, 0xac);
        float s2 = fn_8018D424(a2), c2 = fn_8018D25C(a2);
        Mtx44 B;
        Set(B, c2, 0.0f, -s2, 0.0f, 1.0f, 0.0f, s2, 0.0f, c2);
        float a3 = F(float, S, 0xb0);
        float s3 = fn_8018D424(a3), c3 = fn_8018D25C(a3);
        Mtx44 C;
        Set(C, c3, s3, 0.0f, -s3, c3, 0.0f, 0.0f, 0.0f, 1.0f);
        Mtx44 t, M1, M2;
        Affine(t, A, B);
        fn_8000FBA0(&M1, &t);
        Affine(t, C, M1);
        fn_8000FBA0(&M2, &t);
        M2.m[3][0] = F(float, S, 0x90);
        M2.m[3][1] = F(float, S, 0x94);
        M2.m[3][2] = F(float, S, 0x98);
        fn_8024FA6C(n, F(int, p, 0x434), &M2);
        S = F(char*, p, 0x40c);
        F(int, n, 0xe8) = F(int, S, 0xc0);
        F(int, n, 0xec) = F(int, S, 0xc4);
        F(int, n, 0xf0) = F(int, S, 0xc8);
        S = F(char*, p, 0x40c);
        float step = 1.0f / (float)(F(int, n, 8) - 1);
        float dA = step * (F(float, S, 0x40) - F(float, S, 0x38));
        float dB = step * (F(float, S, 0x50) - F(float, S, 0x48));
        float dC = step * (F(float, S, 0x60) - F(float, S, 0x58));
        float dD = step * (F(float, S, 0x70) - F(float, S, 0x68));
        for (int i = 1; i < F(int, n, 8); i++) {
            float k = (float)(i - 1);
            float v = dA * k + F(float, F(char*, p, 0x40c), 0x38);
            char* r = Rec(n, i);
            if (r != 0 && !IsZero(v, 1.0f)) F(float, r, 0x54) = 1.0f / v;
            float z = dC * k + F(float, F(char*, p, 0x40c), 0x58);
            float y = dB * k + F(float, F(char*, p, 0x40c), 0x48);
            r = Rec(n, i);
            if (r != 0) {
                F(float, r, 0x5c) = y;
                F(float, r, 0x60) = z;
            }
            float w = dD * k + F(float, F(char*, p, 0x40c), 0x68);
            r = Rec(n, i);
            if (r != 0) F(float, r, 0x64) = w;
            char* T = F(char*, p, 0x40c);
            unsigned fl = lbl_80407060 | lbl_80407058;
            if (F(int, T, 0x30) != 0) fl = lbl_80407060 | lbl_8040705C;
            if (F(int, T, 0x78) != 0) fl |= lbl_80407064;
            r = Rec(n, i);
            if (r != 0) F(unsigned, r, 4) = fl;
        }
        n = F(char*, n, 0) != 0 ? F(char*, n, 0) : F(char*, n, 0x17c);
    }
    char* S = F(char*, p, 0x40c);
    float f = F(float, S, 0xd8);
    float t = F(float, p, 0x444);
    if (t > 0.0f) f = f * (1.0f - t / F(float, S, 0xd0));
    fn_80239E38(F(char*, p, 0xa0), f);
}
// ppcdiff-run: PPC_POKE=a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92610008=3,0x9261003c=0x92620000,a1+0x40c=0x92700000,0x92700030=0,0x92700078=0,0x92700038=0x3f800000,0x92700040=0x40000000,0x927000d0=0x40000000,0x927000d8=0x3f800000,a1+0x444=0x3f000000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92610008=3,0x9261003c=0x92620000,a1+0x40c=0x92700000,0x92700030=0,0x92700078=0,0x92700038=0x3f800000,0x92700040=0x40000000,0x927000d0=0x40000000,0x927000d8=0x3f800000,0x92700030=1,0x92700078=1,a1+0x444=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92610008=3,0x9261003c=0x92620000,a1+0x40c=0x92700000,0x92700030=0,0x92700078=0,0x92700038=0x3f800000,0x92700040=0x40000000,0x927000d0=0x40000000,0x927000d8=0x3f800000,0x92610008=1,0x92700038=0,0x92700040=0,a1+0x444=0xbf800000
// ppcdiff-run: PPC_POKE=a1+0xa0=0x92600000,0x92600000=0x92610000,0x92610000=0,0x9261017c=0,0x92610008=3,0x9261003c=0x92620000,a1+0x40c=0x92700000,0x92700030=0,0x92700078=0,0x92700038=0x3f800000,0x92700040=0x40000000,0x927000d0=0x40000000,0x927000d8=0x3f800000,0x92610000=0x92630000,0x92630000=0,0x9263017c=0,0x92630008=2,0x9263003c=0x92640000,a1+0x444=0x3f000000
// ppcdiff-run: PPC_POKE=a1+0xa0=0
