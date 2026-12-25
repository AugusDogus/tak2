#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gCameraMgr;              // camera
extern char* gWorld;              // game globals
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
char* CameraList_Find(void*, int);          // camera mode object by id
void fn_8010329C(void*);
}

// Script: stop camera mode 0xd and clear camera +0x84.
extern "C" void Camera__SmoothEnd(void) {
    fn_8010329C(CameraList_Find(gCameraMgr + 0x70, 0xd));
    F(int, gCameraMgr, 0x84) = 0;
}
