#include "port/types.h"
#include "math/vec.h"
struct Actor {
    char p0[0x34];
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(void) model;
};
struct Script { char p0[0xc8]; GP(Actor) self; };
extern "C" {
Actor* ts_PopInt(void*, void*);
Actor* ts_GetVarInt(void*, int, const char*);
void ts_PushFloat(void*, void*, float);
}
// Script: point at a fixed distance from object arg0, away from its attachment (or from the
// caller), in the horizontal plane; returns x and z.
extern "C" void Bear__GetBeehiveTarget(Script* a, void* b) {
    Actor* o = ts_PopInt(a, b);
    Actor* self = a->self;
    Actor* att = ts_GetVarInt(o->model, 3, "pDeadTree");
    Vec3f dir;
    if (att) dir = o->pos - att->pos;
    else dir = self->pos - o->pos;
    Vec3f& v = dir;
    v.y = 0.0f;
    v.Normalize();
    dir *= 1.5f;
    dir += o->pos;
    ts_PushFloat(a, b, dir.x);
    ts_PushFloat(a, b, v.z);
}
