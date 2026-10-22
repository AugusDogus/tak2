#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_80405F88;
float fn_801CDFCC(S32*, float, float);
extern F32 lbl_803D5280[];
}
static inline void Scale(Vec3f& v, const Mtx33& m)
{
    v *= 6.0f;
}
// Launch velocity: random upward direction, normalised, times 6, rotated into the owner's frame;
// restart the timer (owns its literals).
extern "C" void fn_8007A6EC(char* o)
{
    Vec3f v(0.0f, 0.0f, 0.0f);
    Vec3f* p = &v;
    p->x = fn_801CDFCC(&lbl_80405F88, -5.0f, 5.0f);
    p->y = fn_801CDFCC(&lbl_80405F88, 1.0f, 5.0f);
    p->z = fn_801CDFCC(&lbl_80405F88, 1.0f, 5.0f);
    p->Normalize();
    Scale(v, F(Mtx33, F(char*, o, 0x374), 0x40));
    F(Vec3f, o, 0x350) = v = v * F(Mtx33, F(char*, o, 0x374), 0x40);
    F(float, o, 0x364) = lbl_803D5280[0];
    F(float, o, 0x35c) = 0.0f;
}
