#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* fn_802AB650(void*, void*);
void fn_802AB5A4(void*, void*, float);
extern F32 lbl_803472A0[], lbl_803472A4[];
}

// Script (object): push the point half a second ahead of the object along its heading at its
// current speed.
extern "C" void fn_80027208(char* a, void* b) {
    char* o = (char*)fn_802AB650(a, b);
    Vec3f v(lbl_803472A0[0], lbl_803472A0[0], lbl_803472A4[0]);
    Vec3f* pv = &v;
    v = *pv * F(Vec3f, o, 0x64).Length();
    v = *pv * F(Mtx33, o, 0x40);
    v = *pv + F(Vec3f, o, 0x34);
    fn_802AB5A4(a, b, v.x);
    fn_802AB5A4(a, b, pv->y);
    fn_802AB5A4(a, b, pv->z);
}
