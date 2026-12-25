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

int AnimScript__LoadActorThread(void*, const char*, int);
}

// Script (object, name): AnimScript__LoadActorThread(object model, name, 0).
extern "C" void Simple__AttachAIScript(char* a, void* b) {
    int own = 0;
    char* o = ts_PopActor(a, b, 0);
    char* name = ts_PopString(a, b, &own);
    AnimScript__LoadActorThread(F(void*, o, 0x80), name, 0);
}
