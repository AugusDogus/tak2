#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8018D424(float x);
float fn_8018D25C(float x);
}
struct Obj { char pad[0x40]; Mtx33 rot; Vec3f vel; char pad70[0x2a0 - 0x70]; Vec3f ang; char pad2ac[0x4dc - 0x2ac]; F32 speed; char pad4e0[0x500 - 0x4e0]; S32 active; };
// Sets the vector at +0x64: rotated (0, 0, f) when active and not above the limit, else from the angle at +0x2a4; stores f at +0x4dc.
extern "C" void fn_801E8AE8(Obj* o, float f)
{
    if (o->active && !(o->vel.Ref().y > 0.0f)) {
        Vec3f t(0.0f, 0.0f, f);
        t = t * o->rot;
        o->vel = t;
    } else {
        Vec3f& a = o->ang;
        Vec3f& v = o->vel;
        v.x = fn_8018D424(a.y) * f;
        v.z = fn_8018D25C(a.y) * f;
    }
    o->speed = f;
}
