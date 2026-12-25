#include "port/types.h"
#include "math/vec.h"
struct Trigger {
    char p0[0x410];
    char segment[0x4ac - 0x410];
    Vec3f end;
};
extern "C" Vec3f* fn_800AFE88(void* s, Vec3f* p);     // closest point of the segment to p (static result)
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }
// Is p within `radius` of the trigger's segment and at least one unit away from the trigger's end point?
extern "C" int fn_800AE304(Trigger* o, Vec3f* p, float radius)
{
    Vec3f c = *fn_800AFE88(o->segment, p);
    if (LenSq(c - *p) > radius * radius)
        return 0;
    return LenSq(c - o->end) >= 1.0f;
}
