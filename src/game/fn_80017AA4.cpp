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
void fn_800FA600(void*, Vec3f*, float, int);
}

// Script (x, y, z): set camera mode 0xa's point (+0x30) and call fn_800FA600(mode, &out, 1, k).
extern "C" void Camera__SetFollowCamPos(char* a, void* b) {
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = ts_PopFloat(a, b);
    pp->y = ts_PopFloat(a, b);
    pp->z = ts_PopFloat(a, b);
    char* c = CameraList_Find(gCameraMgr + 0x70, 0xa);
    F(Vec3f, c, 0x30) = *pp;
    Vec3f out;
    fn_800FA600(c, &out, 0.0f, 1);
}
