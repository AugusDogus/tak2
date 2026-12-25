#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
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
extern "C" {
extern GP(char) gCameraMgr;              // camera
void ts_PushInt(void*, void*, int);
}

// Script: the current camera mode's +0x2c word when that mode is 0xb, else 0.
extern "C" void Camera__PathActive(char* a, void* b) {
    char* cam = gCameraMgr;
    int r = 0;
    if (ModeId(F(CamMode*, cam, 0x80)) == 0xb) r = F(int, F(char*, cam, 0x80), 0x2c);
    ts_PushInt(a, b, r);
}
