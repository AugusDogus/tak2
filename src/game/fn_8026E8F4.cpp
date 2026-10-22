#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80382D80[], lbl_80382D84[], lbl_80382D88[], lbl_80382D8C[];
float fn_8018CF54(float);
}
static inline float Len2(const Vec3f& w)
{
    Vec3f sq(w.x * w.x, w.y * w.y, w.z * w.z);
    return sq.x + sq.y + sq.z;
}
extern "C" void fn_8026E8F4(char* o)
{
    F(float, o, 8) = lbl_80382D80[0];
    for (int i = 0; i < F(int, o, 0x20); i++) {
        int so = i * 0x1c;
        F(float, F(char*, o, 0x24) + so, 0x14) = lbl_80382D80[0];
        char* pts = F(char*, o, 0x1c);
        Vec3f* P0 = (Vec3f*)(pts + i * 0xc);
        char* cp = F(char*, o, 0x58);
        Vec3f* P1 = (Vec3f*)(cp + i * 0x18);
        Vec3f* P2 = (Vec3f*)(cp + i * 0x18 + 0xc);
        Vec3f* P3 = (Vec3f*)(pts + i * 0xc + 0xc);
        if (!(i + 1 < F(int, o, 0x18)))
            P3 = (Vec3f*)pts;
        Vec3f prev = *P0;
        float t = lbl_80382D84[0];
        float k3 = lbl_80382D8C[0];
        for (int k = 0; k < 9; k++) {
            float b = lbl_80382D88[0] - t;
            float t2 = t * t;
            float t3 = t * t2;
            float b2 = b * b;
            float b3 = b * b2;
            Vec3f c0(P0->x * b3, P0->y * b3, P0->z * b3);
            float w1 = t * (b2 * k3);
            Vec3f c1(P1->x * w1, P1->y * w1, P1->z * w1);
            Vec3f s1(c0.x + c1.x, c0.y + c1.y, c0.z + c1.z);
            float w2 = t2 * (b * k3);
            Vec3f c2(P2->x * w2, P2->y * w2, P2->z * w2);
            Vec3f s2(s1.x + c2.x, s1.y + c2.y, s1.z + c2.z);
            Vec3f c3(P3->x * t3, P3->y * t3, P3->z * t3);
            Vec3f pt(s2.x + c3.x, s2.y + c3.y, s2.z + c3.z);
            Vec3f d(pt.x - prev.x, pt.y - prev.y, pt.z - prev.z);
            float len = fn_8018CF54(Len2(d));
            F(float, F(char*, o, 0x24) + so, 0x14) = F(float, F(char*, o, 0x24) + so, 0x14) + len;
            t = t + lbl_80382D84[0];
            prev = pt;
        }
        Vec3f d(P3->x - prev.x, P3->y - prev.y, P3->z - prev.z);
        float len = fn_8018CF54(Len2(d));
        F(float, F(char*, o, 0x24) + so, 0x14) = F(float, F(char*, o, 0x24) + so, 0x14) + len;
        F(float, F(char*, o, 0x24) + so, 0x18) = F(float, o, 8);
        F(float, o, 8) = F(float, o, 8) + F(float, F(char*, o, 0x24) + so, 0x14);
    }
}
