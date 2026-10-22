#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Src { char pad[0x30]; VS8(a) VS2(b) virtual Vec3f* Get(); };
extern "C" {
extern const F32 lbl_8037EFB0[];
extern const F32 lbl_8037EFB4[];
extern const F32 lbl_8037EFB8[];
extern float lbl_80405720, lbl_80405724, lbl_80405728;
extern char lbl_803D525C[];
}
extern "C" Vec3f fn_80211FB8(char* o, Vec3f* a)
{
    Vec3f* g = F(Src*, o, 0x10)->Get();
    Vec3f c = *g;
    float k720 = lbl_80405720;
    Vec3f d = F(Vec3f, F(char*, o, 0x10), 0x58);
    Vec3f e(d.x * k720, d.y * k720, d.z * k720);
    float zero = lbl_8037EFB4[0];
    Vec3f T(c.x + e.x, c.y + e.y, c.z + e.z);
    float one = lbl_8037EFB0[0];
    float dot = one;
    if (k720 != zero) {
        Vec3f u(c.x - F(float, o, 0x2c), c.y - F(float, o, 0x30), c.z - F(float, o, 0x34));
        u.y = zero;
        float len = u.Length();
        float inv = one / len;
        Vec3f n1(u.x * inv, u.y * inv, u.z * inv);
        Vec3f u2(T.x - c.x, T.y - c.y, T.z - c.z);
        u2.y = zero;
        float l2 = u2.Length();
        if (!IsZero(l2, one)) {
            float i2 = one / l2;
            Vec3f nv(u2.x * i2, u2.y * i2, u2.z * i2);
            u2 = nv;
        }
        Vec3f pr(n1.x * u2.x, n1.y * u2.y, n1.z * u2.z);
        dot = pr.x + pr.y + pr.z;
    }
    T.y = lbl_80405724 * dot + T.y;
    Vec3f v3(T.x - F(float, o, 0x50), T.y - F(float, o, 0x54), T.z - F(float, o, 0x58));
    float len3 = v3.Length();
    float s = (lbl_80405728 * len3) * F(float, lbl_803D525C, 0x1c);
    float ty = T.y;
    if (len3 > zero) {
        float inv3 = one / len3;
        Vec3f nv3(v3.x * inv3, v3.y * inv3, v3.z * inv3);
        v3 = nv3;
        Vec3f sv(v3.x * s, v3.y * s, v3.z * s);
        v3 = sv;
    }
    Vec3f T2(F(float, o, 0x50) + v3.x + a->x, F(float, o, 0x54) + v3.y + a->y, F(float, o, 0x58) + v3.z + a->z);
    float oy = F(float, o, 0x54);
    float ny = (ty - oy) * F(float, lbl_803D525C, 0x1c) * lbl_8037EFB8[0] + oy;
    return Vec3f(T2.x, ny, T2.z);
}
