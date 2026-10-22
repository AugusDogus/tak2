#include "port/types.h"
// ppcdiff-plain: off random pointers are unaligned so overlapping partial-word stores differ in order; steered runs use aligned chains
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_80240344=1,fn_802AE24C=0x91409000 PPC_POKE=a1+8=4,a1+0xc=0x91400000,0x91400000=0x91401000,0x914010d8=0x91402000,0x91400034=0x91403000,0x914030d8=0x91404000,a1+0x10=0x91405000,0x91400068=0x91406000,0x9140009c=0x91407000,0x914060d8=0x91408000,0x914070d8=0x91408000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_80240344=1,fn_802AE24C=0x91409000 PPC_POKE=a1+8=4,a1+0xc=0x91400000,0x91400000=0x91401000,0x914010d8=0x91402000,0x91400034=0x91403000,0x914030d8=0x91404000,a1+0x10=0x91405000,0x91400068=0x91406000,0x9140009c=0x91407000,0x914060d8=0x91408000,0x914070d8=0x91408000
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_80240344=1,fn_802AE24C=0x91409000 PPC_POKE=a1+8=4,a1+0xc=0x91400000,0x91400000=0x91401000,0x914010d8=0x91402000,0x91400034=0x91403000,0x914030d8=0x91404000,a1+0x10=0x91405000,0x91400068=0x91406000,0x9140009c=0x91407000,0x914060d8=0x91408000,0x914070d8=0x91408000
// ppcdiff-run: PPC_RANDDATA=1 PPC_RET=fn_80240344=1,fn_802AE24C=0x91409000 PPC_POKE=a1+8=4,a1+0xc=0x91400000,0x91400000=0x91401000,0x914010d8=0x91402000,0x91400034=0x91403000,0x914030d8=0x91404000,a1+0x10=0x91405000,0x91400068=0x91406000,0x9140009c=0x91407000,0x914060d8=0x91408000,0x914070d8=0x91408000
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038082C[];
extern const F32 lbl_80380830[];
extern const F32 lbl_80380834[];
int fn_80240344(char* o, void* a, F32* S, F32* t8, F32* t70);  // out a3=16 out a4=16 out a5=16
void fn_8000FBA0(F32*, F32*);
void fn_802AD814(void*, F32*);
F32* fn_802AE24C(void*);
void fn_802AD470(void*, float);
void fn_802AD8FC(void*);
}
static inline void Mul4(F32* C, const F32* X, const F32* Y, float zero, float one)
{
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            float t = X[r * 4 + 1] * Y[4 + c];
            t = X[r * 4] * Y[c] + t;
            C[r * 4 + c] = X[r * 4 + 2] * Y[8 + c] + t;
        }
        C[r * 4 + 3] = zero;
    }
    for (int c = 0; c < 3; c++) {
        float t = X[13] * Y[4 + c];
        t = X[12] * Y[c] + t;
        t = X[14] * Y[8 + c] + t;
        C[12 + c] = t + Y[12 + c];
    }
    C[15] = one;
}
static inline Vec3f Xf(const F32* M, float vx, float vy, float vz)
{
    volatile float mx = vy * M[4];
    float x = mx;
    x = vx * M[0] + x;
    x = vz * M[8] + x;
    volatile float my = vy * M[5];
    float y = my;
    y = vx * M[1] + y;
    y = vz * M[9] + y;
    volatile float mz = vy * M[6];
    float z = mz;
    z = vx * M[2] + z;
    z = vz * M[10] + z;
    return Vec3f(x + M[12], y + M[13], z + M[14]);
}
static inline void Bounds(char* o, const Vec3f& p)
{
    F32* lo = (F32*)(o + 0x1c);
    F32* hi = (F32*)(o + 0x28);
    float x = lo[0];
    if (!(p.x >= x)) x = p.x;
    float y = lo[1];
    if (!(p.y >= y)) y = p.y;
    float z = lo[2];
    if (!(p.z >= z)) z = p.z;
    Vec3f a(x, y, z);
    *(Vec3f*)lo = a;
    x = hi[0];
    if (!(p.x <= x)) x = p.x;
    y = hi[1];
    if (!(p.y <= y)) y = p.y;
    z = hi[2];
    if (!(p.z <= z)) z = p.z;
    Vec3f b(x, y, z);
    *(Vec3f*)hi = b;
}
extern "C" void fn_8023ED30(char* o)
{
    float S[16];
    float t8[16];
    float t70[16];
    if (!fn_80240344(o, o + 0x18, S, t8, t70))
        return;
    float zero = lbl_8038082C[0];
    float one = lbl_80380830[0];
    float s = F(float, o, 0x18);
    char* q = F(char*, o, 0xc);
    const F32* R = F(const F32*, F(char*, q, 0), 0xd8);
    float A[16];
    A[0] = s * R[0]; A[1] = s * R[4]; A[2] = s * R[8]; A[3] = zero;
    A[4] = s * R[1]; A[5] = s * R[5]; A[6] = s * R[9]; A[7] = zero;
    A[8] = s * R[2]; A[9] = s * R[6]; A[10] = s * R[10]; A[11] = zero;
    float nx = -R[12], ny = -R[13], nz = -R[14];
    float tx = ny * R[1];
    tx = nx * R[0] + tx;
    tx = nz * R[2] + tx;
    float ty = ny * R[5];
    ty = nx * R[4] + ty;
    ty = nz * R[6] + ty;
    float tz = ny * R[9];
    tz = nx * R[8] + tz;
    tz = nz * R[10] + tz;
    A[12] = tx; A[13] = ty; A[14] = tz; A[15] = one;
    float B[16];
    Mul4(B, A, S, zero, one);
    fn_8000FBA0(A, B);
    char* obj = F(char*, q, 0x34);
    fn_802AD814(obj, A);
    const F32* m = fn_802AE24C(F(char*, q, 0x34));
    const F32* G = F(const F32*, o, 0x10);
    float C2[16];
    Mul4(C2, m, G, zero, one);
    float D2[16];
    fn_8000FBA0(D2, C2);
    float E[16];
    for (int i = 0; i < 16; i++)
        E[i] = D2[i];
    float Fm[16];
    for (int i = 0; i < 16; i++)
        Fm[i] = E[i];
    F(float, o, 0x18) = F(float, o, 0x18) * lbl_80380834[0] * (float)F(unsigned char, F(char*, q, 0x34), 0xdc);
    const F32* R2 = F(const F32*, F(char*, q, 0x34), 0xd8);
    Vec3f p1 = Xf(Fm, R2[0x94 / 4], R2[0x98 / 4], R2[0x9c / 4]);
    F(Vec3f, q, 0x28) = p1;
    F(Vec3f, o, 0x1c) = F(Vec3f, q, 0x28);
    F(Vec3f, o, 0x28) = F(Vec3f, q, 0x28);
    const F32* R3 = F(const F32*, F(char*, q, 0x34), 0xd8);
    Vec3f p2 = Xf(Fm, R3[0xa0 / 4], R3[0xa4 / 4], R3[0xa8 / 4]);
    F(Vec3f, q, 0x5c) = p2;
    Bounds(o, F(Vec3f, q, 0x5c));
    for (int i = 2; i < F(int, o, 8); i++) {
        char* qq = F(char*, o, 0xc);
        char* ob = F(char*, qq, i * 0x34);
        fn_802AD470(ob, lbl_80380830[0]);
        fn_802AD8FC(F(char*, F(char*, o, 0xc), i * 0x34));
        char* qb = F(char*, o, 0xc);
        const F32* R4 = F(const F32*, F(char*, qb, i * 0x34), 0xd8);
        Vec3f p = Xf(Fm, R4[0xa0 / 4], R4[0xa4 / 4], R4[0xa8 / 4]);
        F(Vec3f, F(char*, o, 0xc) + i * 0x34, 0x28) = p;
        Bounds(o, F(Vec3f, F(char*, o, 0xc) + i * 0x34, 0x28));
    }
}
