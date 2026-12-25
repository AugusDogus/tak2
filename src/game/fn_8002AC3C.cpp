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

}

// Script (value): the camera's current mode value +0x14.
extern "C" void PathCamera__SetSpeed(char* a, void* b) {
    char* m = F(char*, gCameraMgr, 0x80);
    F(float, m, 0x14) = ts_PopFloat(a, b);
}
