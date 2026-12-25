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

void fn_80005608(void*, float);
}
struct Cam { char data[0xe0]; char* Modes() { return data + 0x70; } };

// Script (player, v): fn_80005608(player camera mode 16, v).
extern "C" void Camera__StickCamSetFocusAboveActor(char* a, void* b) {
    char* p = ts_PopActor(a, b, 0);
    float v = ts_PopFloat(a, b);
    fn_80005608(CameraList_Find(((Cam*)gCameraMgr)[F(int, p, 0x60fc)].Modes(), 0x10), v);
}
