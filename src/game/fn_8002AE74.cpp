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
struct Cam { char data[0xe0]; char* Modes() { return data + 0x70; } };

// Script (player, object): set the player camera's mode-16 target (+0x14) to the object.
extern "C" void Camera__StickCamSetCActorPlayer(char* a, void* b) {
    char* p = ts_PopActor(a, b, 0);
    char* o = ts_PopActor(a, b, 0);
    F(char*, CameraList_Find(((Cam*)gCameraMgr)[F(int, p, 0x60fc)].Modes(), 0x10), 0x14) = o;
}
