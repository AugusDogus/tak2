#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
}
struct ScriptPos {                       // at script +0x10
    char pad[0x30]; F32 x, y, z;
    Vec3f Pos() const { return Vec3f(x, y, z); }
};
struct Zone { char pad[8]; Vec3f c; F32 inner, outer; };

// Script (zone): the zone centre, then 2 / 1 / 0 for the script position inside the inner /
// outer radius / neither.
extern "C" void GetGrenadeDist(char* a, void* b) {
    Zone* z = (Zone*)ts_PopInt(a, b);
    Vec3f p;
    p = ((ScriptPos*)(a + 0x10))->Pos();
    float len = (z->c - p).Length();
    int r = 0;
    if (len < z->inner) r = 2;
    else if (len < z->outer) r = 1;
    Vec3f* c = &z->c;
    ts_PushFloat(a, b, c->x);
    ts_PushFloat(a, b, c->y);
    ts_PushFloat(a, b, c->z);
    ts_PushInt(a, b, r);
}
