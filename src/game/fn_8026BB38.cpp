#include "port/types.h"
#include "math/vec.h"
extern "C" { extern F32 lbl_80382B8C[]; }
extern "C" float fn_8026BB38(char* o, Vec3f* a, Vec3f* b)
{
    Vec3f d;
    Vec3f* p = &d;
    d.x = b->x - a->x;
    p->z = b->z - a->z;
    p->y = b->y - a->y;
    if (!PORT_F(S32, o, 0x10)) p->y = lbl_80382B8C[0];
    return d.x * d.x + p->y * p->y + p->z * p->z;
}
