#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(char) gCameraMgr; char* CameraList_Find(void*, int); void ts_PushFloat(void*, void*, float); }
extern "C" void Camera__GetFollowCamFocusHeight(void* a, void* b) { ts_PushFloat(a, b, F(float, CameraList_Find(gCameraMgr + 0x70, 0xa), 0x168)); }
