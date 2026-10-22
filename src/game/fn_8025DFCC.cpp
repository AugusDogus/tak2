#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_803D5280[];
extern const float lbl_80381978[], lbl_8038197C[], lbl_80381980[], lbl_80381984[], lbl_80381988[], lbl_8038198C[];
float fn_8018CF54(float);
}
static inline float Len2(const Vec3f& w)
{
    Vec3f sq(w.x * w.x, w.y * w.y, w.z * w.z);
    return sq.x + sq.y + sq.z;
}
extern "C" void fn_8025DFCC(char* o)
{
    char* b = F(char*, o, 0);
    Vec3f p = F(Vec3f, b, 0x30);
    Vec3f v = p;
    F32* R = (F32*)b;
    Vec3f q(v.x * R[0] + v.y * R[1] + v.z * R[2],
            v.x * R[4] + v.y * R[5] + v.z * R[6],
            v.x * R[8] + v.y * R[9] + v.z * R[10]);
    p = q;
    Vec3f n(-p.x, -p.y, -p.z);
    p = n;
    Vec3f d0(p.x - F(float, o, 4), p.y - F(float, o, 8), p.z - F(float, o, 0xc));
    Vec3f d = d0;
    float t = lbl_803D5280[0];
    float len2 = Len2(d);
    if (len2 > lbl_80381978[0]) {
        float z = lbl_8038197C[0];
        F(float, o, 0x14) = z;
        F(float, o, 0x18) = z;
        F(float, o, 0x1c) = z;
        F(float, o, 0x20) = z;
    } else {
        float dt = t - F(float, o, 0x10);
        if (!(__builtin_fabs(dt) < lbl_80381980[0])) {
            float u = lbl_80381984[0] / dt;
            Vec3f vel(d.x * u, d.y * u, d.z * u);
            Vec3f vv = vel;
            float w1 = lbl_80381988[0];
            float w2 = lbl_8038198C[0];
            Vec3f a(vv.x * w1, vv.y * w1, vv.z * w1);
            Vec3f bb(F(float, o, 0x14) * w2, F(float, o, 0x18) * w2, F(float, o, 0x1c) * w2);
            Vec3f s(a.x + bb.x, a.y + bb.y, a.z + bb.z);
            F(Vec3f, o, 0x14) = s;
            Vec3f sv = F(Vec3f, o, 0x14);
            F(float, o, 0x20) = fn_8018CF54(Len2(sv));
        }
    }
    F(Vec3f, o, 4) = p;
    F(float, o, 0x10) = t;
}
