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

}

// Script: the global camera position (+0x1c50).
extern "C" void Camera__GetCurrentCamPos(char* a, void* b) {
    Vec3f v = F(Vec3f, gWorld, 0x1c50);
    Vec3f* pv = &v;
    ts_PushFloat(a, b, pv->x);
    ts_PushFloat(a, b, pv->y);
    ts_PushFloat(a, b, pv->z);
}
