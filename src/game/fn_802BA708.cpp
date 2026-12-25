#include "port/types.h"
#include "math/vec.h"
static inline float Min(float a, float b) { if (a < b) return a; return b; }
struct Color {
    U8 r, g, b, a;
    Color() {}
};
extern "C" {
extern Vec4f lbl_803A92F0;
void GXSetChanAmbColor(int, Color);
}
extern "C" void fn_802BA708(Vec3f* v)
{
    lbl_803A92F0.x = v->x;
    lbl_803A92F0.y = v->y;
    lbl_803A92F0.z = v->z;
    lbl_803A92F0.w = 1.0f;
    v->x *= 1.2f;
    v->y *= 1.2f;
    v->z *= 1.2f;
    Color c;
    c.r = (int)(Min(v->x, 1.0f) * 255.0f);
    c.g = (int)(Min(v->y, 1.0f) * 255.0f);
    c.b = (int)(Min(v->z, 1.0f) * 255.0f);
    c.a = 0xff;
    GXSetChanAmbColor(4, c);
}
