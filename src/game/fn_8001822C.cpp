#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gCameraMgr;              // camera
extern GP(char) gWorld;              // game globals
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
char* CameraList_Find(void*, int);          // camera mode object by id
Vec3f fn_801038F0(void*);
}

// Script: fn_801038F0(camera mode 0xd).
extern "C" void Camera__SmoothGetPosition(char* a, void* b) {
    Vec3f v = fn_801038F0(CameraList_Find(gCameraMgr + 0x70, 0xd));
    Vec3f* pv = &v;
    ts_PushFloat(a, b, pv->x);
    ts_PushFloat(a, b, pv->y);
    ts_PushFloat(a, b, pv->z);
}
