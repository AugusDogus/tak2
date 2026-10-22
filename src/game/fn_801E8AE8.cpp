#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037CC50[];
float fn_8018D424(float x);
float fn_8018D25C(float x);
}
// Sets the vector at +0x64: rotated (0, 0, f) when active and not above the limit, else from the angle at +0x2a4; stores f at +0x4dc.
extern "C" void fn_801E8AE8(char* o, float f)
{
    char* q0 = o + 0x64;
    if (PORT_F(S32, o, 0x500) && !(PORT_F(F32, q0, 4) > lbl_8037CC50[0])) {
        Vec3f t(lbl_8037CC50[0], lbl_8037CC50[0], f);
        Mtx33* m = (Mtx33*)(o + 0x40);
        Vec3f r(t.x * m->m[0] + t.z * m->m[6], t.x * m->m[1] + t.z * m->m[7], t.x * m->m[2] + t.z * m->m[8]);
        t = r;
        PORT_F(Vec3f, q0, 0) = t;
    } else {
        char* p = o + 0x2a0;
        char* q = o + 0x64;
        PORT_F(F32, o, 0x64) = fn_8018D424(PORT_F(F32, p, 4)) * f;
        PORT_F(F32, q, 8) = fn_8018D25C(PORT_F(F32, p, 4)) * f;
    }
    PORT_F(F32, o, 0x4dc) = f;
}
