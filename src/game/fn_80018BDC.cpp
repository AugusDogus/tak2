#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
char* ts_PopActor(void*, void*, int);   // script object argument
extern F32 lbl_80406F88;              // degrees -> radians
void fn_80111894(void*, Vec3f*, float);
}

// Script (object, x, y, z, deg): fn_80111894(object, &(x, y, z), deg in radians).
extern "C" void Avatar__PlaceInWorldXYZ(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    float d = ts_PopFloat(a, b);
    PORT_TEMP0(Vec3f, p);   // passed by address to fn_80111894: guest memory
    Vec3f* pp = &p;
    p.x = x;
    pp->y = y;
    pp->z = z;
    fn_80111894(o, pp, d * lbl_80406F88);
}
