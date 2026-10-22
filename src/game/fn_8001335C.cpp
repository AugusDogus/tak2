#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void*, void*);
char* fn_802AB650(void*, void*);
void fn_802AB5A4(void*, void*, float);
}
struct Path {
    char pad[0x14];
    virtual void Point_pad0();
    virtual Vec3f Point(float);
};

// Script (t, path): point of path at t.
extern "C" void fn_8001335C(char* a, void* b) {
    float t = fn_802AB6B8(a, b);
    Path* p = (Path*)fn_802AB650(a, b);
    Vec3f v = p->Point(t);
    Vec3f* pv = &v;
    float x = pv->x, y = pv->y, z = pv->z;
    fn_802AB5A4(a, b, x);
    fn_802AB5A4(a, b, y);
    fn_802AB5A4(a, b, z);
}
