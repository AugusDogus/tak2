#include "port/types.h"
#include "math/vec.h"
struct Rot : Mtx33 {
    // forward axis: third row
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Actor {
    char p0[0x34];
    Vec3f pos;
    Rot rot;
};
struct Script { char p0[0xc8]; GP(Actor) self; };
extern "C" { Actor* ts_PopInt(void*, void*); void fn_8010F39C(Actor*, Vec3f*, float); }
// Script: place object arg0 at a point in front of the caller.
extern "C" void Bear__RammedAvatar(Script* a, void* b) {
    Actor* o = ts_PopInt(a, b);
    Vec3f p = a->self->rot.Fwd();
    p *= 5.0f;
    p += o->pos;
    fn_8010F39C(o, &p, 3.0f);
}
