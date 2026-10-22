#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_8040572C;              // camera
extern GP(char) lbl_80404F64;              // game globals
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
char* fn_8021467C(void*, int);          // camera mode object by id
Vec3f fn_801038F0(void*);
}

// Script: fn_801038F0(camera mode 0xd).
extern "C" void fn_8001822C(char* a, void* b) {
    Vec3f v = fn_801038F0(fn_8021467C(lbl_8040572C + 0x70, 0xd));
    Vec3f* pv = &v;
    fn_802AB5A4(a, b, pv->x);
    fn_802AB5A4(a, b, pv->y);
    fn_802AB5A4(a, b, pv->z);
}
