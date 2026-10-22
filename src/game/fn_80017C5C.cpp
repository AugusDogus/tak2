#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_8040572C;              // camera
extern GP(char) lbl_80404F64;              // game globals
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_8021467C(void*, int);          // camera mode object by id

}

// Script: the global camera position (+0x1c50).
extern "C" void fn_80017C5C(char* a, void* b) {
    Vec3f v = F(Vec3f, lbl_80404F64, 0x1c50);
    Vec3f* pv = &v;
    fn_802AB5A4(a, b, pv->x);
    fn_802AB5A4(a, b, pv->y);
    fn_802AB5A4(a, b, pv->z);
}
