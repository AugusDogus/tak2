#include "port/types.h"
#include "math/vec.h"
extern "C" {
Vec3f fn_8023BA5C(char* o, int a);
Vec3f fn_8023BB14(void* o, const Vec3f& v);   // returns by value
}
// Adds the offset to the fetched vector and applies it; returns the result by value (the callers declare Vec3f; on the host a 3-float struct comes back in registers).
extern "C" Vec3f fn_8023BE1C(char* o, int a, const Vec3f& off)
{
    return fn_8023BB14(o, fn_8023BA5C(o, a) + off);
}
