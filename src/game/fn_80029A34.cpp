#include "port/types.h"
#include "math/vec.h"
struct Seg {
    Vec3f a, b;
    Seg(const Vec3f& c, float h) : a(c), b(c) { a.y = c.y + h; b.y = c.y - h; }
};
struct Hit { Vec3f pos; Vec3f normal; S32 surface; };
struct LevelInfo { char pad[0x30]; S32 ground; };
struct Actor { char pad[0x34]; Vec3f pos; Mtx33 rot; const Vec3f& Pos() const { return pos; } const Mtx33& Rot() const { return rot; } };
struct Script { char pad[0xc8]; GP(Actor) self; };
struct World { S32 f0; S32 level; };
struct Game { char pad[0x3a0]; GP(World) world; char pad3a4[0x38fc - 0x3a4]; GP(void) marks; };
extern "C" {
extern GP(Game) gWorld;
extern GP(void) gWater;              // static collision
extern GP(void) gSplashes;              // terrain
extern LevelInfo gLevels[];
int ts_PopInt(Script*, void*);
float ts_PopFloat(Script*, void*);
int fn_802DD678(void*, Seg*, Hit*, int);
int fn_802FC184(void*, Seg*, Hit*, int);
int fn_80088880(void*, int, Hit*);
}

static inline void ReadVec(Script* a, void* b, Vec3f& v)
{
    v.x = ts_PopFloat(a, b);
    v.y = ts_PopFloat(a, b);
    v.z = ts_PopFloat(a, b);
}

// Script (x, y, z, kind): drop a marker of the given kind (0..3) onto the ground below the point
// (x, y, z) in the caller's frame (probe from 5 above to 5 below).
extern "C" void Simple__CreateSplash(Script* a, void* b)
{
    Vec3f off;
    ReadVec(a, b, off);
    int kind;
    switch (ts_PopInt(a, b)) {
    case 0:
    default: kind = 0; break;
    case 1: kind = 1; break;
    case 2: kind = 2; break;
    case 3: kind = 3; break;
    }
    Actor* self = a->self;
    Vec3f p = self->Pos() + off * self->Rot();
    Seg s(p, 5.0f);
    Hit hit;
    if (fn_802DD678(gWater, &s, &hit, 0) || fn_802FC184(gSplashes, &s, &hit, 0) != -1) {
        if (gLevels[gWorld->world->level].ground == 2) hit.pos.y += 0.1f;
        fn_80088880(gWorld->marks, kind, &hit);
    }
}
