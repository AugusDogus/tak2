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

}

// Script (on): camera +0x84 = (on != 0).
extern "C" void Camera__EnableTransitions(char* a, void* b) {
    int on = ts_PopInt(a, b) ? 1 : 0;
    F(int, gCameraMgr, 0x84) = on;
}
