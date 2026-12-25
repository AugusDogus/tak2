#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gCameraMgr;              // camera
extern GP(char) gWorld;              // game globals
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* CameraList_Find(void*, int);          // camera mode object by id
extern F32 lbl_80346778[];
}

struct Rot {
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};

// Script: the point k units ahead of the global camera (+0x1c50 position, +0x1c5c matrix).
extern "C" void Camera__GetCurrentCamLook(char* a, void* b) {
    char* g = gWorld;
    Vec3f v;
    Vec3f* pv = &v;
    Vec3f f = ((Rot*)(g + 0x1c5c))->Fwd();
    v = F(Vec3f, g, 0x1c50) + f * lbl_80346778[0];
    ts_PushFloat(a, b, pv->x);
    ts_PushFloat(a, b, pv->y);
    ts_PushFloat(a, b, pv->z);
}
