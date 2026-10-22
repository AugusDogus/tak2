#include "port/types.h"
#include "math/vec.h"
extern "C" {
Vec3f fn_8023BAB8(char* o, int a);
Vec3f fn_8023BB14(void* o, Vec3f* v);   // returns by value (its definition; was declared with an out pointer, 2026-10-07)
}
// Adds the offset to the fetched vector and applies it; returns the result by value (the callers declare Vec3f; on the host a 3-float struct comes back in registers).
extern "C" Vec3f fn_8023BEE0(char* o, int a, Vec3f* off)
{
    Vec3f v = fn_8023BAB8(o, a);
    Vec3f w = v + *off;
    return fn_8023BB14(o, &w);
}
