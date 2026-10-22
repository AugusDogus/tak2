#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80384124[];
extern const float lbl_80384128[];
extern float lbl_80406F68[];
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
Vec3f* fn_801B6B30(void*, float);
void fn_802A3DD8(void*, float, Vec3f*);
}
extern "C" void fn_802A470C(char* o, float dt)
{
    F(int, o, 0x3c) = 0;
    Vec3f* src = &F(Vec3f, F(char*, o, 0x28), 0x18);
    Vec3f c0 = *src;
    float ang;
    if (c0.z == lbl_80384124[0]) {
        if (c0.x == lbl_80384124[0])
            ang = lbl_80384124[0];
        else if (c0.x > lbl_80384124[0])
            ang = lbl_80406F68[0] * lbl_80384128[0];
        else
            ang = -lbl_80406F68[0] * lbl_80384128[0];
    } else
        ang = fn_8018C24C(c0.x, c0.z);
    float s = fn_8018D424(ang);
    float c = fn_8018D25C(ang);
    float r = F(float, o, 0x2c);
    Vec3f a(c * r, lbl_80384124[0], s * -r);
    float t = lbl_80384124[0];
    while (F(int, o, 0x3c) < F(int, o, 0x38) - 1) {
        Vec3f v = *fn_801B6B30(F(void*, o, 0x28), t);
        Vec3f d = v - a;
        fn_802A3DD8(o, dt, &d);
        t += F(float, o, 0x30);
    }
}
