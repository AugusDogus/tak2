#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_80405F88;
float fn_801CDFCC(S32*, float, float);
extern F32 lbl_803D5280[];
}
static inline void Lift(Vec3f& v, const Mtx33& m)
{
    v.y = v.y + 1.0f;
    v.z = v.z + 1.0f;
    v *= 3.0f;
}
// Launch velocity: random direction, normalised, lifted (y, z + 1), times 3, rotated into the
// owner's frame; restart the timer (owns its literals).
extern "C" void fn_8007A47C(char* o)
{
    Vec3f v(0.0f, 0.0f, 0.0f);
    Vec3f* p = &v;
    p->x = fn_801CDFCC(&lbl_80405F88, -5.0f, 5.0f);
    p->y = fn_801CDFCC(&lbl_80405F88, -5.0f, 5.0f);
    p->z = fn_801CDFCC(&lbl_80405F88, -5.0f, 5.0f);
    p->Normalize();
    Lift(v, F(Mtx33, F(char*, o, 0x374), 0x40));
    F(Vec3f, o, 0x350) = v = v * F(Mtx33, F(char*, o, 0x374), 0x40);
    F(float, o, 0x364) = lbl_803D5280[0];
    F(float, o, 0x368) = 0.0f;
}
