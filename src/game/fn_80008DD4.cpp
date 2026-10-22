#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" { extern float lbl_8034593C[], lbl_80345940[]; char* fn_802AB650(void*, void*); void fn_8010F39C(void*, Vec3f*, float); }
// Script: place object arg0 at a point in front of the caller.
extern "C" void fn_80008DD4(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    const Mtx33& r = F(Mtx33, F(char*, a, 0xc8), 0x40);
    Vec3f p(r.m[6], r.m[7], r.m[8]);
    p *= lbl_8034593C[0];
    p += F(Vec3f, o, 0x34);
    fn_8010F39C(o, &p, lbl_80345940[0]);
}
