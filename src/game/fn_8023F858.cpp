#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0
// ppcdiff-run: PPC_RANDDATA=1 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0x91410000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0x91410000
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0x91410000
// ppcdiff-run: PPC_RANDDATA=1 PPC_RET=fn_802AD408=1,fn_80240344=1 PPC_POKE=a1+0xc=0x91400000,0x91400034=0x91401000,0x914010d8=0x91402000,a1+8=4,a1+0=0x91410000
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80380840[];
extern const F32 lbl_80380844[];
extern const F32 lbl_80380848[];
int fn_802AD408(void*);
int fn_80240344(char* o, F32* outSum, F32* W, F32* N, F32* Q);  // out a2=1 a3=16 a4=9 a5=16
void fn_80240DCC(char* o, int k, F32* N, F32* L);  // in a3=9 out a4=9
void fn_8000FBA0(F32*, F32*);
void fn_802AD814(void*, F32*);
void fn_802AEC24(void*, F32*);
}
static inline void Mul4(F32* C, const F32* X, const F32* Y, float zero, float one)
{
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            volatile float m = X[r * 4 + 1] * Y[4 + c];
            float t = m;
            t = X[r * 4] * Y[c] + t;
            C[r * 4 + c] = X[r * 4 + 2] * Y[8 + c] + t;
        }
        C[r * 4 + 3] = zero;
    }
    for (int c = 0; c < 3; c++) {
        volatile float m = X[13] * Y[4 + c];
        float t = m;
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
extern "C" void fn_8023F858(char* o)
{
    char* q = F(char*, o, 0xc);
    if (!fn_802AD408(F(char*, q, 0x34)))
        return;
    float S[16];
    float N[9];
    float Q[16];
    if (!fn_80240344(o, (F32*)(o + 0x18), S, N, Q))
        return;
    float L[9];
    fn_80240DCC(o, 1, N, L);
    float zero = lbl_80380840[0];
    float one = lbl_80380844[0];
    float s = F(float, o, 0x18);
    float X1[9];
    for (int i = 0; i < 9; i++)
        X1[i] = L[i] * s;
    float C1[9];
    for (int i = 0; i < 9; i++)
        C1[i] = X1[i];
    float B4[16];
    B4[0] = C1[0]; B4[1] = C1[1]; B4[2] = C1[2]; B4[3] = zero;
    B4[4] = C1[3]; B4[5] = C1[4]; B4[6] = C1[5]; B4[7] = zero;
    B4[8] = C1[6]; B4[9] = C1[7]; B4[10] = C1[8]; B4[11] = zero;
    char* q2 = F(char*, o, 0xc);
    Vec3f V = Xf(Q, F(float, q2, 0x28), F(float, q2, 0x2c), F(float, q2, 0x30));
    B4[12] = V.x; B4[13] = V.y; B4[14] = V.z; B4[15] = one;
    float P4[16];
    Mul4(P4, B4, S, zero, one);
    float D4[16];
    fn_8000FBA0(D4, P4);
    float Y[16];
    for (int i = 0; i < 16; i++)
        Y[i] = D4[i];
    const F32* Rb = F(const F32*, F(char*, q2, 0x34), 0xd8);
    float H[16];
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) {
            volatile float m = Rb[4 + r] * Y[4 + c];
            float t = m;
            t = Rb[r] * Y[c] + t;
            H[r * 4 + c] = Rb[8 + r] * Y[8 + c] + t;
        }
    H[3] = zero; H[7] = zero; H[11] = zero;
    float tx = Rb[13] * Rb[1];
    tx = Rb[12] * Rb[0] + tx;
    tx = Rb[14] * Rb[2] + tx;
    float ty = Rb[13] * Rb[5];
    ty = Rb[12] * Rb[4] + ty;
    ty = Rb[14] * Rb[6] + ty;
    float tz = Rb[13] * Rb[9];
    tz = Rb[12] * Rb[8] + tz;
    tz = Rb[14] * Rb[10] + tz;
    float u;
    u = Y[12] - tx * Y[0]; u = u - ty * Y[4]; H[12] = u - tz * Y[8];
    u = Y[13] - tx * Y[1]; u = u - ty * Y[5]; H[13] = u - tz * Y[9];
    u = Y[14] - tx * Y[2]; u = u - ty * Y[6]; H[14] = u - tz * Y[10];
    H[15] = one;
    float B5[16];
    for (int i = 0; i < 16; i++)
        B5[i] = H[i];
    fn_802AD814(F(char*, F(char*, o, 0xc), 0x34), B5);
    char* obj = F(char*, F(char*, o, 0xc), 0x34);
    float ns = F(float, o, 0x18) * lbl_80380848[0] * (float)F(unsigned char, obj, 0xdc);
    float inv = one / ns;
    F(float, o, 0x18) = ns;
    for (int i = 2; i < F(int, o, 8); i++) {
        float C[9];
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++) {
                volatile float m = L[r * 3 + 1] * N[3 + c];
                float t = m;
                t = L[r * 3] * N[c] + t;
                C[r * 3 + c] = L[r * 3 + 2] * N[6 + c] + t;
            }
        for (int k = 0; k < 9; k++)
            N[k] = C[k];
        fn_80240DCC(o, i, N, L);
        char* qq = F(char*, o, 0xc);
        Vec3f a = F(Vec3f, qq + i * 0x34, -0xc);
        Vec3f b = F(Vec3f, qq + i * 0x34, -0x40);
        Vec3f d(a.x - b.x, a.y - b.y, a.z - b.z);
        Vec3f ds(d.x * inv, d.y * inv, d.z * inv);
        float wx = ds.y * C[1];
        wx = ds.x * C[0] + wx;
        wx = ds.z * C[2] + wx;
        float wy = ds.y * C[4];
        wy = ds.x * C[3] + wy;
        wy = ds.z * C[5] + wy;
        float wz = ds.y * C[7];
        wz = ds.x * C[6] + wz;
        wz = ds.z * C[8] + wz;
        float B6[16];
        B6[0] = L[0]; B6[1] = L[1]; B6[2] = L[2]; B6[3] = zero;
        B6[4] = L[3]; B6[5] = L[4]; B6[6] = L[5]; B6[7] = zero;
        B6[8] = L[6]; B6[9] = L[7]; B6[10] = L[8]; B6[11] = zero;
        B6[12] = wx; B6[13] = wy; B6[14] = wz; B6[15] = one;
        fn_802AEC24(F(char*, F(char*, o, 0xc), i * 0x34), B6);
    }
    if (F(char*, o, 0))
        fn_8023F858(F(char*, o, 0));
}
