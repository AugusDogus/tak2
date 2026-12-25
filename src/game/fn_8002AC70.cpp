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

void fn_80104B84(void*, void*);
}

// Script (object): fn_80104B84(camera 0 mode 13, object).
extern "C" void Camera__UserCamFrontCamSetCActor(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    fn_80104B84(CameraList_Find(gCameraMgr + 0x70, 0xd), o);
}
