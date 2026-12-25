#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char gEvents[];             // message dispatcher
extern GP(char) gCameraMgr;
float ts_PopFloat(void*, void*);
void fn_801CA8D4(void*, int, void*, void*);
void fn_80215348(float, float, float, float, float, void*, Vec3f*);
}
struct BlastMsg {
    S32 a, b;
    Vec3f pos;
    F32 half, radius, power;
    S32 on;
};

// Script (x, y, z, radius, power): post a blast (message 0xb0015) at (x, y, z) and trigger the
// matching camera/world shake at that point.
extern "C" void TriggerGrenadeBlast(char* a, void* b) {
    BlastMsg m;
    BlastMsg* pm = &m;
    m.a = 0;
    pm->b = -1;
    m.pos.x = ts_PopFloat(a, b);
    m.pos.y = ts_PopFloat(a, b);
    m.pos.z = ts_PopFloat(a, b);
    float r = ts_PopFloat(a, b);
    m.radius = r;
    m.half = r * 0.5f;
    m.power = ts_PopFloat(a, b);
    m.on = 1;
    fn_801CA8D4(gEvents, 0xb0015, pm, F(void*, a, 0xc8));
    Vec3f p = m.pos;
    fn_80215348(0.75f, 0.2f, 20.0f, 3.0f, 15.0f, gCameraMgr, &p);
}
