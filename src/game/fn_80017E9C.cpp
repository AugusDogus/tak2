#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gCameraMgr;              // camera
extern GP(char) gWorld;              // game globals
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
char* CameraList_Find(void*, int);          // camera mode object by id

}

// Script (object): store the object in the globals (+0x34d4).
extern "C" void Camera__UserCamSetTargetActor(char* a, void* b) {
    F(char*, gWorld, 0x34d4) = ts_PopActor(a, b, 0);
}
