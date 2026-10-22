#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ent {
    S16 delta;
    S16 valid;
    GFN(int, fn, (void*, void*, void*, void*, void*));
};
extern "C" {
extern Ent lbl_803A6C10[];
extern const F32 lbl_8038A7F0[];
extern const F32 lbl_8038A7F4[];
float fn_802FA9B4(void*, float, float);
void fn_802FAD08(void*, Vec3f*, Vec3f*, Vec3f*, Vec3f*, F32*);  // in a1=6 a2=3 a3=3 a4=3 out a5=3 a6=1
}
static inline int Code(F32* B, float x, float z)
{
    int c = 0;
    if (!(x <= B[2])) {
        c = 2;
    } else if (!(x <= B[0])) {
        c = 1;
    }
    if (!(z <= B[3]))
        c += 6;
    else if (!(z <= B[1]))
        c += 3;
    return c;
}
static inline int Clamp(int v, float s)
{
    if (v < 0)
        return 0;
    if ((float)v >= s)
        return (int)(s - lbl_8038A7F0[0]);
    return v;
}
extern "C" int fn_802FB12C(char* o, F32* seg, int unused, Vec3f* out)
{
    F32* B = (F32*)(o + 0x14c);
    int c1 = Code(B, seg[0], seg[2]);
    int c2 = Code(B, seg[3], seg[5]);
    Vec3f t8;
    Vec3f t14;
    Ent* e = &lbl_803A6C10[c1 * 9 + c2];
    int ok;
    if (e->valid == 0)
        return 0;
    if (c1 < c2)
        ok = e->fn((char*)B + e->delta, seg, seg + 3, &t8, &t14);
    else
        ok = e->fn((char*)B + e->delta, seg + 3, seg, &t14, &t8);
    if (!ok)
        return 0;
    float s = (float)(1 << (F(unsigned char, o, 0x135) + 1));
    int x0 = (int)(seg[0] * s);
    int z0 = (int)(seg[2] * s);
    int x1 = (int)(seg[3] * s);
    int z1 = (int)(seg[5] * s);
    float t = lbl_8038A7F0[0];
    float cell = t / s;
    x0 = Clamp(x0, s);
    z0 = Clamp(z0, s);
    x1 = Clamp(x1, s);
    z1 = Clamp(z1, s);
    if (x0 > x1) {
        int tmp = x0;
        x0 = x1;
        x1 = tmp;
    }
    if (z0 > z1) {
        int tmp = z0;
        z0 = z1;
        z1 = tmp;
    }
    float half = cell * lbl_8038A7F4[0];
    float zf = (float)z0 * cell;
    for (int zi = z0; zi <= z1; zi++) {
        float zn = zf + cell;
        float xf = (float)x0 * cell;
        Vec3f A(xf, fn_802FA9B4(o, xf, zf), zf);
        Vec3f Bv(xf, fn_802FA9B4(o, xf, zn), zn);
        for (int xi = x0; xi <= x1; xi++) {
            float cx = xf + half;
            Vec3f C(cx, fn_802FA9B4(o, cx, zf + half), zf + half);
            float xn = xf + cell;
            xf = xn;
            Vec3f A0 = A;
            A = Vec3f(xn, fn_802FA9B4(o, xn, zf), zf);
            Vec3f B0 = Bv;
            Bv = Vec3f(xn, fn_802FA9B4(o, xn, zn), zn);
            fn_802FAD08(seg, &C, &A0, &A, out, &t);
            fn_802FAD08(seg, &C, &A0, &B0, out, &t);
            fn_802FAD08(seg, &C, &Bv, &B0, out, &t);
            fn_802FAD08(seg, &C, &Bv, &A, out, &t);
        }
        zf = zn;
    }
    if (!(t < lbl_8038A7F0[0]))
        return 0;
    F32* M = (F32*)(F(char*, o, 0x44) + 0x10);
    Vec3f v = *out;
    float x = v.y * M[4];
    x = v.x * M[0] + x;
    x = v.z * M[8] + x;
    float y = v.y * M[5];
    y = v.x * M[1] + y;
    y = v.z * M[9] + y;
    float z = v.y * M[6];
    z = v.x * M[2] + z;
    z = v.z * M[10] + z;
    Vec3f w(x + M[12], y + M[13], z + M[14]);
    *out = w;
    return 1;
}
