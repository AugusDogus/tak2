#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
extern GP(char) gCameraMgr;              // camera
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_80066AC8(void*, int);
extern F32 lbl_80346788[];
char* CameraList_Find(void*, int);
float fn_800FA5F0(void*);
}
static inline char* Player0() {
    char* g = gWorld;
    return 0u < F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}
struct CamMode {
    char pad[0xc];
    virtual void Id_pad0();
    virtual void Id_pad1();
    virtual void Id_pad2();
    virtual void Id_pad3();
    virtual int Id();                    // vtable +0x28
};
static inline int ModeId(CamMode* m) {
    int id;
    if (!m) id = 0;
    else id = m->Id();
    return id;
}

// Script: fn_800FA5F0(camera mode 0xa) if that mode is current, else a default.
extern "C" void Camera__GetFollowCamHeading(char* a, void* b) {
    float f = lbl_80346788[0];
    char* ctl = gCameraMgr + 0x70;
    char* c = CameraList_Find(ctl, 0xa);
    if (ModeId(F(CamMode*, ctl, 0x10)) == 0xa) f = fn_800FA5F0(c);
    ts_PushFloat(a, b, f);
}
