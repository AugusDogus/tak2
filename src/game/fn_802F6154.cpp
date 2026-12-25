#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_80406398;
struct Ribbon { char pad[0x24]; F32 halfWidth; };
// The two edge points of a ribbon at p: half the width to either side of the heading dir, slightly above the ground.
extern "C" void fn_802F6154(Ribbon* o, Vec3f* p, Vec3f* dir, Vec3f* left, Vec3f* right) {
    float x = p->x;
    left->Set(x + dir->z * o->halfWidth, p->y + lbl_80406398, p->z - dir->x * o->halfWidth);
    float dx = dir->x * o->halfWidth;
    float dz = dir->z * o->halfWidth;
    right->Set(p->x - dz, p->y + lbl_80406398, p->z + dx);
}
