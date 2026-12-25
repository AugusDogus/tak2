#include "port/types.h"
#include "math/vec.h"
extern "C" {
Vec3f fn_8023BA5C(char* o, int a);
Vec3f fn_8023BB14(void* o, Vec3f* v);   // returns by value (its definition; was declared with an out pointer, 2026-10-07)
}
// Applies the fetched vector; returns the result by value (the callers declare Vec3f; on the host a 3-float struct comes back in registers).
extern "C" Vec3f CActor_GetBonePos(char* o, int a)
{
    Vec3f v = fn_8023BA5C(o, a);
    return fn_8023BB14(o, &v);
}
