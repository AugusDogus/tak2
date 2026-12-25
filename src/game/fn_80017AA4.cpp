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
void fn_800FA600(void*, Vec3f*, float, int);
}

// Script (x, y, z): set camera mode 0xa's point (+0x30) and call fn_800FA600(mode, &out, 1, k).
extern "C" void fn_80017AA4(char* a, void* b) {
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = fn_802AB6B8(a, b);
    pp->y = fn_802AB6B8(a, b);
    pp->z = fn_802AB6B8(a, b);
    char* c = fn_8021467C(lbl_8040572C + 0x70, 0xa);
    F(Vec3f, c, 0x30) = *pp;
    Vec3f out;
    fn_800FA600(c, &out, 0.0f, 1);
}
