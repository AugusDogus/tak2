#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_8011167C(void*, Vec3f, float);
}

// Script (object, Vec3f* p, f): fn_8011167C(object, *p, f).
extern "C" void fn_80019A0C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    Vec3f* v = (Vec3f*)fn_802AB650(a, b);
    float f = fn_802AB6B8(a, b);
    Vec3f p;
    Vec3f* pp = &p;
    p.x = v->x;
    pp->y = v->y;
    pp->z = v->z;
    fn_8011167C(o, p, f);
}
