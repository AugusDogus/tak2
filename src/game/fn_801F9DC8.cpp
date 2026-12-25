#include "port/types.h"
#include "math/vec.h"
struct Obj { char pad[0x148]; Vec3f ext; char pad154[0x288 - 0x154]; Vec3f local; Vec3f Local() { return local; } };
struct Target { GP(Obj) owner; S32 f4, f8, fc; char pad10[0x3c - 0x10]; S32 slots[2]; char pad44[0x70 - 0x44]; Vec3f ofs; };
extern "C" {
void* memset(void* p, int c, unsigned n);
void Mover__CompactStateList(Target* t);
}
static inline float LengthXZ(const Vec3f& d) { return sqrtf(d.x * d.x + d.z * d.z); }
// Constructor: stores the owner, clears the slots and computes the initial offset from the owner's extents.
extern "C" Target* fn_801F9DC8(Target* t, Obj* owner)
{
    t->owner = owner;
    t->f8 = 0;
    t->fc = 0;
    memset(t->slots, 0, sizeof(t->slots));
    Mover__CompactStateList(t);
    t->ofs.Set(0.0f, 0.0f, LengthXZ(t->owner->ext) + owner->Local().z + 0.5f);
    return t;
}
