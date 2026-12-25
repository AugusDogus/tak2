#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
extern GP(char) gCameraMgr;              // camera
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
char* ts_PopActor(void*, void*, int);   // script object argument
extern float lbl_80406F68, lbl_80406F6C;  // pi, 2pi
float atan2f(float, float);        // atan2f
char* CameraList_Find(void*, int);          // camera mode object by id
}
static inline char* Player0() {
    char* g = gWorld;
    return 0u < F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Sane(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    return a;
}
static inline float WrapPi(float a) {
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

// Script (t): turn player 0's yaw (+0x36c) towards camera mode 0xa's point by fraction t.
extern "C" void Avatar__TurnTowardCamera(char* a, void* b) {
    float t = ts_PopFloat(a, b);
    char* c = CameraList_Find(gCameraMgr + 0x70, 0xa);
    Vec3f v = F(Vec3f, c, 0x30);
    Vec3f* pv = &v;
    char* p = Player0();
    float ang = WrapPi(Sane(Atan2(v.x - F(float, p, 0x34), pv->z - F(float, p, 0x3c))));
    float yaw = F(float, p, 0x36c);
    F(float, p, 0x36c) = (ang - yaw) * t + yaw;
}
