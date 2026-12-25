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

void fn_800055D4(void*, float);
}
struct Cam { char data[0xe0]; char* Modes() { return data + 0x70; } };

// Script (player, v): fn_800055D4(player camera mode 16, v).
extern "C" void Camera__StickCamSetXModelOffsetPlayer(char* a, void* b) {
    char* p = ts_PopActor(a, b, 0);
    float v = ts_PopFloat(a, b);
    fn_800055D4(CameraList_Find(((Cam*)gCameraMgr)[F(int, p, 0x60fc)].Modes(), 0x10), v);
}
