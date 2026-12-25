#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8037A210[];       // end point size
void fn_801BDA74(void*, void*, void*);   // debug line
void fn_801BDB48(void*, void*, float);   // debug point
}
// Debug arrow: line from p along d * s, with a point at the end.
extern "C" void DebugDraw__Vector(Vec3f* p, const Vec3f* d, void* col, float s)
{
    Vec3f e = *p + *d * s;
    fn_801BDA74(p, &e, col);
    fn_801BDB48(&e, col, lbl_8037A210[0]);
}
