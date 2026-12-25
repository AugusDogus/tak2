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
extern int lbl_80404DFC;
}

// Script (n): add n to a global counter (n == 0 resets it); returns the counter.
extern "C" void Camera__InFollowCamAttribVolume(char* a, void* b) {
    int n = ts_PopInt(a, b);
    if (!n) lbl_80404DFC = 0;
    else lbl_80404DFC += n;
    ts_PushInt(a, b, lbl_80404DFC);
}
