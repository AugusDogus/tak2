#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" { char* fn_801D5FBC(void*, void*, int); void fn_802AB5A4(void*, void*, float); }
extern "C" void fn_800283D0(void* a, void* b) {
    Vec3f* v = (Vec3f*)(fn_801D5FBC(a, b, 0) + 0x854);
    fn_802AB5A4(a, b, v->x);
    fn_802AB5A4(a, b, v->y);
    fn_802AB5A4(a, b, v->z);
}
