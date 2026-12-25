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

extern char lbl_803473AC[], lbl_803473BC[], lbl_803473CC[], lbl_803473DC[], lbl_803473E8[], lbl_803473F8[];
void ts_SetVarFloat(void*, int, const char*, float);
void ts_SetVarInt(void*, int, const char*, int);
void fn_800055EC(void*, float, float);
void fn_800055D4(void*, float);
}
struct Cam { char data[0xe0]; char* Modes() { return data + 0x70; } };

// Script (player, object, offset, vel, look, height, xoff, transitions): set the object's
// camera script variables (values of -1000 are left alone) and the player camera's mode 16.
extern "C" void Camera__StickChangePropertiesPlayer(char* a, void* b) {
    char* p = ts_PopActor(a, b, 1);
    char* o = ts_PopActor(a, b, 0);
    float off = ts_PopFloat(a, b);
    float vel = ts_PopFloat(a, b);
    float look = ts_PopFloat(a, b);
    float h = ts_PopFloat(a, b);
    float xoff = ts_PopFloat(a, b);
    int tr = ts_PopInt(a, b);
    if (off != -1000.0f) ts_SetVarFloat(F(void*, o, 0x80), 3, lbl_803473AC, off);
    if (vel != -1000.0f) ts_SetVarFloat(F(void*, o, 0x80), 3, lbl_803473BC, vel);
    if (h != -1000.0f) ts_SetVarFloat(F(void*, o, 0x80), 3, lbl_803473CC, h);
    if (look != -1000.0f) ts_SetVarFloat(F(void*, o, 0x80), 3, lbl_803473DC, look);
    if (xoff != -1000.0f) ts_SetVarFloat(F(void*, o, 0x80), 3, lbl_803473E8, xoff);
    ts_SetVarInt(F(void*, o, 0x80), 3, lbl_803473F8, tr);
    char* m = CameraList_Find(((Cam*)gCameraMgr)[F(int, p, 0x60fc)].Modes(), 0x10);
    fn_800055EC(m, off, look);
    fn_800055D4(m, h);
}
