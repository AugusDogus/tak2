// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Target {
    char pad[0x34];
    VS6(a)
    virtual void Update();
};
struct Box {
    GP(Target) target;
    char pad[0x10];
    F32 scale, radius;
    Vec3f min;
    Vec3f max;
};
static inline Vec3f operator-(const Vec3f& a, float s) { return Vec3f(a.x - s, a.y - s, a.z - s); }
static inline Vec3f operator+(const Vec3f& a, float s) { return Vec3f(a.x + s, a.y + s, a.z + s); }
static inline Vec3f operator-=(Vec3f& a, float s) { a = a - s; return a; }   // by value, as operator*= in math/vec.h
static inline Vec3f operator+=(Vec3f& a, float s) { a = a + s; return a; }
extern "C" void BoneChain__ApplyRootTransform(Box* o)
{
    o->min -= o->scale * o->radius;
    o->max += o->scale * o->radius;
    if (o->target) o->target->Update();
}
