#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char LinkCamera__vtable[];
extern F32 lbl_80406F88;        // degrees to radians
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Rad(float d) { return lbl_80406F88 * d; }
struct Node {
    S32 a, b, c;
    GP(char) vt;
};
struct LinkCamera : Node {
    GP(char) target; GP(char) look;
    Vec3f lookPos;
    F32 yaw, pitch, minPitch, maxPitch, height;
    S32 port;
    Vec3f offset;
};
// Constructor: no target, no pad, looking along z.
extern "C" LinkCamera* LinkCamera__ctor(LinkCamera* o)
{
    o->a = 0; o->b = 0; o->c = 0;
    o->vt = LinkCamera__vtable;
    o->target = 0;
    o->look = 0;
    Zero(o->lookPos);
    o->yaw = Rad(180.0f);
    o->pitch = Rad(20.0f);
    o->minPitch = Rad(-10.0f);
    o->maxPitch = Rad(80.0f);
    o->height = 0.0f;
    o->port = -1;
    o->offset.Set(0.0f, 0.0f, 1.0f);
    return o;
}
