#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Ob { char d[0x14]; VS3(a) virtual void SetPos(Vec3f* p); };   // vptr at +0x14, slot 3
// Moves the object to the point when it differs from the current one (+0x30); returns the value at +0x3c.
extern "C" float SplinePath__GetDistanceAtPoint(char* o, Vec3f* p)
{
    Vec3f* c = (Vec3f*)(o + 0x30);
    int same = 0;
    if (c->x == p->x && c->y == p->y) same = c->z == p->z;
    if (!same) {
        Vec3f t = *p;
        ((Ob*)o)->SetPos(&t);
    }
    return PORT_F(F32, o, 0x3c);
}
