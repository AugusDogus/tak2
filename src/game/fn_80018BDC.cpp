#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);   // script object argument
extern F32 lbl_80406F88;              // degrees -> radians
void fn_80111894(void*, Vec3f*, float);
}

// Script (object, x, y, z, deg): fn_80111894(object, &(x, y, z), deg in radians).
extern "C" void fn_80018BDC(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    float d = fn_802AB6B8(a, b);
    PORT_TEMP0(Vec3f, p);   // passed by address to fn_80111894: guest memory
    Vec3f* pp = &p;
    p.x = x;
    pp->y = y;
    pp->z = z;
    fn_80111894(o, pp, d * lbl_80406F88);
}
