#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gCameraMgr;              // cameras (0xe0 bytes each)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
char* CameraList_Find(void*, int);           // camera mode object by id

extern TypeId kClass_Floater[];
}

// Script (object): 1 if the object is of type kClass_Floater in state 0xc2.
extern "C" void RiftWorld__IsActorRiftKillFloater(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    if ((F(unsigned, o, 0) & kClass_Floater[0].mask) == kClass_Floater[0].value && F(int, o, 0x1fc) == 0xc2)
        ts_PushInt(a, b, 1);
    else
        ts_PushInt(a, b, 0);
}
