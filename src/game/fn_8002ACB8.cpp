#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gCameraMgr;              // cameras (0xe0 bytes each)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, int*);
char* CameraList_Find(void*, int);           // camera mode object by id

void fn_80104B8C(void*, float, float);
}

// Script (a, b): fn_80104B8C(camera 0 mode 13, b, a).
extern "C" void Camera__UserCamFrontCamSetAngleAndOffset(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    fn_80104B8C(CameraList_Find(gCameraMgr + 0x70, 0xd), y, x);
}
