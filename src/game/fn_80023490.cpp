#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void* Heap_New(int);                 // new
void fn_8002E950(void*, int, float, float);
int fn_803092F0(Vec3f* pos, Vec3f* vel, int, int, float, float, float, float, float, float, float, int, float, void* ctl, Vec4f* c0, Vec4f* c1, Vec4f* c2, float, float, int, float, float);

void Distort__SetEffectTransform(int, Vec3f*, Vec3f*);
}

// Script (system, x, y, z, vx, vy, vz): Distort__SetEffectTransform(system, pos, vel).
extern "C" void DreamCollapse__Move(char* a, void* b) {
    int s = ts_PopInt(a, b);
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    float vx = ts_PopFloat(a, b);
    float vy = ts_PopFloat(a, b);
    float vz = ts_PopFloat(a, b);
    Vec3f p(x, y, z);
    Vec3f v(vx, vy, vz);
    Distort__SetEffectTransform(s, &p, &v);
}
