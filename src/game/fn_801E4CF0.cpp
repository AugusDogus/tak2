#include "port/types.h"
#include "math/vec.h"
extern "C" { extern F32 lbl_8037CBBC[]; }
struct St { S32 pad; Vec3f nv; Vec3f pos; F32 len; };
// Relaxes the position at +0x148 toward the target height (+0x28c) with gain lbl_8037CBBC, stores the negated vector at +0x13c and the length at +0x154.
extern "C" void fn_801E4CF0(char* o, float f)
{
    PORT_F(F32, o, 0x528) = f;
    Vec3f t;
    St* s = (St*)(o + 0x138);
    Vec3f p = s->pos;
    Vec3f* b = &PORT_F(Vec3f, o, 0x288);
    float d = (f - (b->y - p.y)) * lbl_8037CBBC[0];
    p.y = p.y - d;
    Vec3f n = Vec3f(-p.x, -p.y, -p.z);
    t = n;
    s->nv = t;
    s->pos = p;
    s->len = s->pos.Length();
    b->y = b->y + d;
}
