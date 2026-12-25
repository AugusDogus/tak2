#include "port/types.h"
#include "math/vec.h"
struct Obj { char pad[0x34]; Vec3f pos; char pad40[0x64 - 0x40]; Vec3f vel; };
static inline void Copy(Vec3f& d, const Vec3f& s) { d.x = s.x; d.y = s.y; d.z = s.z; }
// Turns the target point into a velocity of the given speed towards it and sets it on the object.
extern "C" void fn_801E2A88(Obj* o, Vec3f* v, float speed)
{
    *v = o->pos - *v;
    v->Normalize();
    *v *= speed;
    Copy(o->vel, *v);
}
