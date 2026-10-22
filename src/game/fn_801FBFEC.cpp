#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037CE68[], lbl_8037CE6C[], lbl_8037CE70[];
float fn_8018D424(float x);
float fn_8018D25C(float x);
}
// Places the point at distance f2 along the heading f1 from the owner's position (+0x34 of the object at +0), raised by the constant; sets the two flags.
extern "C" void fn_801FBFEC(char* o, float yaw, float dist)
{
    Mtx33 m;
    float s = fn_8018D424(yaw);
    float c = fn_8018D25C(yaw);
    float z = lbl_8037CE68[0];
    m.m[0] = c;
    m.m[1] = z;
    m.m[2] = -s;
    m.m[3] = z;
    m.m[4] = lbl_8037CE6C[0];
    m.m[5] = z;
    m.m[6] = s;
    m.m[7] = z;
    m.m[8] = c;
    Vec3f v(z, z, dist);
    Vec3f r = v * m;
    v = r;
    Vec3f* p = (Vec3f*)(o + 0x10);
    *p = PORT_F(Vec3f, PORT_F(char*, o, 0), 0x34);
    p->y = p->y + lbl_8037CE70[0];
    Vec3f t = *p + v;
    *p = t;
    PORT_F(S32, o, 0x98) = 1;
    PORT_F(S32, o, 0x90) = 1;
}
