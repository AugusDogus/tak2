#include "port/types.h"
#include "math/vec.h"
struct O { char pad[0xd8]; GP(Vec3f) base; char pad1[0xe8 - 0xdc]; Vec3f scale; };
// Returns the component-wise product of the vector pointed to at +0xd8 and the scale vector at +0xe8.

extern "C" Vec3f fn_8023C7B0(O* o)
{
const Vec3f& b = *o->base; Vec3f r; r.x = b.x * o->scale.x; r.y = b.y * o->scale.y; r.z = b.z * o->scale.z; return r;
}
