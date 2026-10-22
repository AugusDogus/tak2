#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
float fn_8018C24C(float, float);        // atan2f
extern F32 lbl_80406F68;              // pi
}
struct ScriptPos {                       // at script +0x10
    char pad[0x30]; F32 x, y, z;
    Vec3f Pos() const { return Vec3f(x, y, z); }
};
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
struct Zone { char pad[8]; Vec3f c; F32 inner, outer; };

// Script (zone): heading from the script position to the zone centre, then 2 / 1 / 0 for inside
// the inner / outer radius / neither.
extern "C" void fn_80015AA0(char* a, void* b) {
    Zone* z = (Zone*)fn_802AB650(a, b);
    Vec3f p;
    Vec3f* pp = &p;
    p = ((ScriptPos*)(a + 0x10))->Pos();
    float len = (z->c - p).Length();
    int r = 0;
    if (len < z->inner) r = 2;
    else if (len < z->outer) r = 1;
    fn_802AB5A4(a, b, Atan2(z->c.x - p.x, z->c.z - pp->z));
    fn_802AB564(a, b, r);
}
