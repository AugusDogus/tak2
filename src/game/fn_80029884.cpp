#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void fn_801BBA44(void*);

}

// Script (object, x, y, z): push (x, y, z) rotated into the object's frame.
extern "C" void fn_80029884(char* a, void* b) {
    Vec3f v;
    Vec3f* pv = &v;
    char* o = fn_801D5FBC(a, b, 0);
    v.x = fn_802AB6B8(a, b);
    pv->y = fn_802AB6B8(a, b);
    pv->z = fn_802AB6B8(a, b);
    v = *pv * F(Mtx33, o, 0x40);
    fn_802AB5A4(a, b, v.x);
    fn_802AB5A4(a, b, pv->y);
    fn_802AB5A4(a, b, pv->z);
}
