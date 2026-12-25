#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gCameraMgr;              // cameras (0xe0 bytes each)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
char* CameraList_Find(void*, int);           // camera mode object by id

}

// Script: push the camera's current mode value +0x14.
extern "C" void PathCamera__GetSpeed(char* a, void* b) {
    ts_PushFloat(a, b, F(float, F(char*, gCameraMgr, 0x80), 0x14));
}
