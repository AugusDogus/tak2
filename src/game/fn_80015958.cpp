#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
}
struct ScriptPos {                       // at script +0x10
    char pad[0x30]; F32 x, y, z;
    Vec3f Pos() const { return Vec3f(x, y, z); }
};
struct Zone { char pad[8]; Vec3f c; F32 inner, outer; };

// Script (zone): the zone centre, then 2 / 1 / 0 for the script position inside the inner /
// outer radius / neither.
extern "C" void fn_80015958(char* a, void* b) {
    Zone* z = (Zone*)fn_802AB650(a, b);
    Vec3f p;
    p = ((ScriptPos*)(a + 0x10))->Pos();
    float len = (z->c - p).Length();
    int r = 0;
    if (len < z->inner) r = 2;
    else if (len < z->outer) r = 1;
    Vec3f* c = &z->c;
    fn_802AB5A4(a, b, c->x);
    fn_802AB5A4(a, b, c->y);
    fn_802AB5A4(a, b, c->z);
    fn_802AB564(a, b, r);
}
