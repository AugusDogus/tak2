#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
}
struct ScriptPos {                       // at script +0x10
    char pad[0x30]; F32 x, y, z;
    Vec3f Pos() const { return Vec3f(x, y, z); }
};
struct Zone { char pad[8]; Vec3f c; F32 inner, outer; };

// Script (zone): 2 if the script position is inside the zone's inner radius, 1 if inside the
// outer radius, else 0.
extern "C" void GetGrenadeInRange(char* a, void* b) {
    Zone* z = (Zone*)ts_PopInt(a, b);
    Vec3f p;
    p = ((ScriptPos*)(a + 0x10))->Pos();
    float len = (z->c - p).Length();
    int r = 0;
    if (len < z->inner) r = 2;
    else if (len < z->outer) r = 1;
    ts_PushInt(a, b, r);
}
