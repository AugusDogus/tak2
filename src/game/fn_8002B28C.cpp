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

void fn_800DF0F4(char*, char*);
}

// Script (object, -): fn_800DF0F4(object, caller).
extern "C" void Planetarium__GunkFuseRegisterHit(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    ts_PopInt(a, b);
    fn_800DF0F4(o, F(char*, a, 0xc8));
}
