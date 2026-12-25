#include "port/types.h"
#include "math/vec.h"
struct Obj { char pad[0x34]; Vec3f pos; char pad40[0x64 - 0x40]; Vec3f vel; };
// Turns the target point into a velocity of the given speed towards it and sets its horizontal part on the object.
extern "C" void fn_801E28D0(Obj* o, Vec3f* v, float speed)
{
    *v = o->pos - *v;
    v->Normalize();
    *v *= speed;
    o->vel.x = v->x;
    o->vel.z = v->z;
}
