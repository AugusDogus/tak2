#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_8011167C(void*, Vec3f, float);
}

// Script (x, y, z, f, object): fn_8011167C(object, (x, y, z), f).
extern "C" void fn_80019AA4(char* a, void* b) {
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = fn_802AB6B8(a, b);
    pp->y = fn_802AB6B8(a, b);
    pp->z = fn_802AB6B8(a, b);
    float f = fn_802AB6B8(a, b);
    char* o = fn_801D5FBC(a, b, 0);
    fn_8011167C(o, *pp, f);
}
