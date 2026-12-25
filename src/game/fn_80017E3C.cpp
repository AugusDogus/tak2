#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gCameraMgr;              // camera
extern char* gWorld;              // game globals
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* CameraList_Find(void*, int);          // camera mode object by id
void fn_80215158(void*, float);         // set blend time
}

// Script (t): set the camera blend time.
extern "C" void Camera__SetTransitionTime(char* a, void* b) {
    float t = ts_PopFloat(a, b);
    fn_80215158(gCameraMgr, t);
}
