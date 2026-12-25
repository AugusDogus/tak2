#include "port/types.h"
#include "math/vec.h"
struct Out { Vec3f rot; Vec3f pos; F32 q[4]; };
struct X { char pad[0xdf]; signed char b; };
extern "C" {
int AnimationTrack__Sample(Out*, int, int, int); // out a1=10
void fn_802ACB30(X*, int, Out*);
}
static inline float Y(const Vec3f& v) { return v.y; }
extern "C" int fn_802AD030(int in, X* x, int y, int a, int flip, Vec3f* out)
{
    PORT_TEMP0(Out, o);
    int r = AnimationTrack__Sample(&o, in, a, flip);
    if (x->b != 0 && Y(o.rot) != 0.0f)
        o.rot *= (float)x->b * 0.0078125f;
    if (out)
        *out = o.pos;
    PORT_TEMP(Out, c)(o);
    fn_802ACB30(x, y, &c);
    return r;
}
