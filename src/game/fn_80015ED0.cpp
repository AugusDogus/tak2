#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char gEvents[];             // message dispatcher
extern F32 lbl_80406F68;              // pi
extern F32 lbl_80406F88;              // degrees -> radians
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void CEventDispatcher_Send(void*, int, void*, void*, void*);
float atan2f(float, float);        // atan2f
int Camera__TryComputeHeadingBetweenXZPoints(void*, float, float, F32*);
}
struct FindMsg2 {
    Vec3f pos;
    F32 e, a, b2, d;
    S32 id;
    GP(char) found;
    F32 f, g;
};
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}

// Script (x, y, z, a, b, id, c): find request 0x200dc from the script context; returns
// (0, 0) if nothing was found, else (1, heading from the point to the found object, adjusted by
// Camera__TryComputeHeadingBetweenXZPoints and scaled by lbl_80406F88).
extern "C" void KungLaoEnemyTargetCheck(char* a, void* b) {
    FindMsg2 m;
    FindMsg2* pm = &m;
    m.pos.x = ts_PopFloat(a, b);
    pm->pos.y = ts_PopFloat(a, b);
    pm->pos.z = ts_PopFloat(a, b);
    m.a = ts_PopFloat(a, b);
    m.b2 = ts_PopFloat(a, b);
    m.id = ts_PopInt(a, b);
    m.d = ts_PopFloat(a, b);
    float zero = 0.0f;
    m.found = 0;
    m.e = zero;
    m.f = zero;
    m.g = zero;
    CEventDispatcher_Send(gEvents, 0x200dc, pm, a, 0);
    if (!m.found) {
        ts_PushInt(a, b, 0);
        ts_PushFloat(a, b, zero);
        return;
    }
    Vec3f d;
    d = F(Vec3f, m.found, 0x34) - pm->pos;
    d.Normalize();
    float ang = Atan2(d.x, d.z);
    Camera__TryComputeHeadingBetweenXZPoints(&m, F(float, m.found, 0x34), F(float, m.found, 0x3c), &ang);
    ang = ang * lbl_80406F88;
    ts_PushInt(a, b, 1);
    ts_PushFloat(a, b, ang);
}
