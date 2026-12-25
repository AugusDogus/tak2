#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
extern GP(char) gDinkMeters;   // meters HUD
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

extern S32 lbl_80405F88;
float RandRange(S32* seed, float lo, float hi);
}

static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void Norm(Vec3f& v) {
    float l = v.Length();
    v *= 1.0f / l;
}

// Script (x, -, z, -, -, -): push a random-length (2..8) horizontal offset from the caller
// toward (x, z).
extern "C" void SpawnGenerator__GetRandomVelocity(char* a, void* b) {
    Vec3f p = F(Vec3f, F(char*, a, 0xc8), 0x34);
    Vec3f* pp = &p;
    float x = ts_PopFloat(a, b);
    ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    ts_PopFloat(a, b);
    ts_PopFloat(a, b);
    ts_PopFloat(a, b);
    Vec3f t;
    Zero(t);
    t.Set(x, pp->y, z);
    Vec3f d;
    Zero(d);
    d = t - *pp;
    Norm(d);
    d = d * RandRange(&lbl_80405F88, 2.0f, 8.0f);
    float rx = d.x, ry = d.y, rz = d.z;
    ts_PushFloat(a, b, rx);
    ts_PushFloat(a, b, ry);
    ts_PushFloat(a, b, rz);
}
