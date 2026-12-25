#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void*, void*);
char* ts_PopInt(void*, void*);
void ts_PushFloat(void*, void*, float);
}
struct Path {
    char pad[0x14];
    virtual void Point_pad0();
    virtual Vec3f Point(float);
};

// Script (t, path): point of path at t.
extern "C" void GetPathPointFromDistance(char* a, void* b) {
    float t = ts_PopFloat(a, b);
    Path* p = (Path*)ts_PopInt(a, b);
    Vec3f v = p->Point(t);
    Vec3f* pv = &v;
    float x = pv->x, y = pv->y, z = pv->z;
    ts_PushFloat(a, b, x);
    ts_PushFloat(a, b, y);
    ts_PushFloat(a, b, z);
}
