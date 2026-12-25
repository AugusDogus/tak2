#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
extern char gEvents[];
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopString(void*, void*, S32*);
void Heap_Delete(void*);
void Heap_DeleteArray(void*);

extern GP(char) gCameraMgr;
int ParticleEffect_Spawn(char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
void fn_801CA8D4(void*, int, void*, void*);
void fn_80215348(float, float, float, float, float, void*, Vec3f*);
}
struct BlastMsg {
    S32 a, b;
    Vec3f pos;
    F32 half, radius, power;
    S32 on;
};

// Script (effect, x, y, z, half, radius, power): spawn effect at (x, y, z), post a blast
// (message 0xb0015) there and shake the camera.
extern "C" void Explode(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    int own;
    char* name = ts_PopString(a, b, &own);
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = ts_PopFloat(a, b);
    pp->y = ts_PopFloat(a, b);
    pp->z = ts_PopFloat(a, b);
    float h = ts_PopFloat(a, b);
    float r = ts_PopFloat(a, b);
    float w = ts_PopFloat(a, b);
    ParticleEffect_Spawn(name, pp, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    BlastMsg m;
    BlastMsg* pm = &m;
    m.a = 0;
    pm->b = -1;
    m.pos = p;
    m.on = 1;
    m.half = h;
    m.radius = r;
    m.power = w;
    fn_801CA8D4(gEvents, 0xb0015, pm, self);
    Vec3f q = p;
    fn_80215348(0.6f, 0.25f, 20.0f, 3.0f, 15.0f, gCameraMgr, &q);
    if (own) delete name;
}
