#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gCameraMgr;              // cameras (0xe0 bytes each)
int ts_PopInt(void*, void*);
char* ts_PopActor(void*, void*, int);
void* CameraList_Find(void*, int);          // camera mode object by id

void fn_80103000(void*, int);
}
struct Cam { char data[0xe0]; char* Modes() { return data + 0x70; } };

// Script (player, v): fn_80103000(that player's camera mode 13, v).
extern "C" void Camera__UserCamStartPlayer(char* a, void* b) {
    char* p = ts_PopActor(a, b, 0);
    int v = ts_PopInt(a, b);
    fn_80103000(CameraList_Find(((Cam*)gCameraMgr)[F(int, p, 0x60fc)].Modes(), 0xd), v);
}
