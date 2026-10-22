#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Anim { VS3(a) virtual void Go(void*); };
extern "C" {
extern const F32 lbl_80383978[];
extern const F32 lbl_8038397C[];
char* fn_8028435C(void*);
Vec3f fn_8023BF5C(void*, int);
Vec3f fn_8023BE98(void*, int);
void fn_8000FBA0(F32*, F32*);
int fn_8020E6CC(F32*, F32*);  // in a1=16 out a2=16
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
static inline Vec3f Xf(const F32* M, const Vec3f& v)
{
    volatile float tx = v.y * M[4];
    float x = v.x * M[0] + tx;
    x = v.z * M[8] + x;
    volatile float ty = v.y * M[5];
    float y = v.x * M[1] + ty;
    y = v.z * M[9] + y;
    volatile float tz = v.y * M[6];
    float z = v.x * M[2] + tz;
    z = v.z * M[10] + z;
    return Vec3f(x + M[12], y + M[13], z + M[14]);
}
extern "C" int fn_8028646C(char* o, char* obj, char* b, int flag, float f23, float t)
{
    if (!o)
        return 0;
    char* n = fn_8028435C(o);
    if (!n)
        return 0;
    Vec3f p0 = fn_8023BF5C(obj, F(unsigned char, b, 0xde));
    Vec3f p1 = fn_8023BE98(obj, F(unsigned char, b, 0xde));
    Vec3f d(p1.x - p0.x, p1.y - p0.y, p1.z - p0.z);
    Vec3f s(d.x * t, d.y * t, d.z * t);
    Vec3f L(p0.x + s.x, p0.y + s.y, p0.z + s.z);
    F(Vec3f, n, 0x10) = L;
    F(char*, n, 0x34) = b;
    const F32* M = (const F32*)(F(char*, obj, 0x80) + 0x10);
    float zero = lbl_80383978[0];
    float one = lbl_8038397C[0];
    float E[16];
    float D[16];
    Mul4(E, (const F32*)b, M, zero, one);
    fn_8000FBA0(D, E);
    if (fn_8020E6CC(D, E)) {
        for (int i = 0; i < 16; i++)
            D[i] = E[i];
    }
    Vec3f v = F(Vec3f, n, 0x10);
    Vec3f W = Xf(D, v);
    F(Vec3f, n, 0x1c) = W;
    F(char*, n, 0x4c) = o;
    F(Vec3f, o, 0x34) = F(Vec3f, n, 0x10);
    char* S = F(char*, F(char*, n, 0x4c), 0x80);
    if (F(unsigned char, S, 1) & 0x20) {
        F(Anim*, S, 0x78)->Go(S);
    } else {
        float K = zero;
        char* tt;
        if (!(F(unsigned short, S, 2) & 4))
            tt = F(char*, S, 0x78);
        else {
            char* mm = F(char*, S, 0x78);
            if (!(K >= F(float, mm, 8)))
                tt = F(char*, mm, 0);
            else if (!(zero >= F(float, mm, 0xc)))
                tt = F(char*, mm, 4);
            else
                tt = F(char*, mm, 8);
        }
        if (tt) {
            Vec3f vv(F(float, tt, 4), F(float, tt, 8), F(float, tt, 0xc));
            Vec3f c = Xf((const F32*)(S + 0x10), vv);
            F(Vec3f, S, 0x50) = c;
            float rad = F(float, S, 0x5c);
            Vec3f cc = F(Vec3f, S, 0x50);
            Vec3f lo(cc.x - rad, cc.y - rad, cc.z - rad);
            F(Vec3f, S, 0x60) = lo;
            float rad2 = F(float, S, 0x5c);
            Vec3f c2 = F(Vec3f, S, 0x50);
            Vec3f hi(c2.x + rad2, c2.y + rad2, c2.z + rad2);
            F(Vec3f, S, 0x6c) = hi;
        }
    }
    F(unsigned short, n, 0x38) = 8;
    if (flag)
        F(unsigned short, n, 0x38) = 0x48;
    F(char*, n, 8) = obj;
    F(float, n, 0xc) = f23;
    return F(int, n, 0);
}
