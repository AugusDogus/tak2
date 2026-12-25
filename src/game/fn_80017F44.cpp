#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gCameraMgr;              // camera
extern char* gWorld;              // game globals
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
char* CameraList_Find(void*, int);          // camera mode object by id
void fn_80103850(void*, Vec3f, float);
}

// Script (x, y, z, t): fn_80103850(camera mode 0xd, (x, y, z), t).
extern "C" void Camera__SmoothToPosition(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    float t = ts_PopFloat(a, b);
    char* c = CameraList_Find(gCameraMgr + 0x70, 0xd);
    Vec3f p(x, y, z);
    fn_80103850(c, p, t);
}
