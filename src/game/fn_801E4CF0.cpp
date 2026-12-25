#include "port/types.h"
#include "math/vec.h"
// A local origin and its negation, with the distance from the origin.
struct Origin { Vec3f neg; Vec3f pos; };
struct Offset {
    S32 pad;
    Vec3f neg;
    Vec3f pos;
    F32 len;
    void Set(const Origin& q) { neg = q.neg; pos = q.pos; len = pos.Length(); }
};
// Sets the step-up height (+0x528), moves the origin at +0x148 halfway toward it and lifts the box centre (+0x288) by the same amount.
extern "C" void fn_801E4CF0(char* o, float f)
{
    PORT_F(F32, o, 0x528) = f;
    Origin q;
    Offset* s = &PORT_F(Offset, o, 0x138);
    q.pos = s->pos;
    Vec3f* centre = &PORT_F(Vec3f, o, 0x288);
    float d = (f - (centre->y - q.pos.y)) * 0.5f;
    q.pos.y -= d;
    q.neg = Vec3f(-q.pos.x, -q.pos.y, -q.pos.z);
    s->Set(q);
    Offset unused;   // reserves the retail frame
    centre->y += d;
}
