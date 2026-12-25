#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
struct CamMode {
    char pad[0xc];
    virtual void Id_pad0();
    virtual void Id_pad1();
    virtual void Id_pad2();
    virtual void Id_pad3();
    virtual int Id();                    // vtable +0x28
};
struct CamCtl {                          // camera +0x70
    char pad[0x10];
    GP(CamMode) mode;
    int ModeId() {
        int id;
        if (!mode) id = 0;
        else id = mode->Id();
        return id;
    }
};
static inline CamCtl* Ctl(char* cam) { return (CamCtl*)(cam + 0x70); }
extern "C" {
extern GP(char) gCameraMgr;              // camera
extern GP(char) gWorld;              // game globals
extern S32 lbl_80405B5C;                // camera mode saved before the follow camera
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
int fn_80214620(void*, int);            // switch camera mode
void fn_80215158(void*, float);         // set blend time
void fn_80217520(void*, void*);
void fn_80217548(void*, int);
void fn_80066AC8(void*, int);
}
struct V3 { F32 x, y, z; };
static inline void Copy9(F32* d, const F32* s) {
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4];
    d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; d[8] = s[8];
}
static inline void Snap(char* cam) {
    F(F32, cam, 0x8c) = F(F32, cam, 0x88);
    F(V3, cam, 0x94) = F(V3, cam, 0x40);
    Copy9(&F(F32, cam, 0xa0), &F(F32, cam, 0x4c));
}

// Script (on, v): on switches to camera mode 4 targeting the caller's position with v (saving
// the previous mode); otherwise restores the saved mode. Returns on.
extern "C" void Camera__Cut(char* a, void* b) {
    char* self = F(GP(char), a, 0xc8);
    int on = ts_PopInt(a, b);
    int v = ts_PopInt(a, b);
    char* cam = gCameraMgr;
    if (on && lbl_80405B5C != 4) {
        lbl_80405B5C = Ctl(cam)->ModeId();
        CamCtl* ctl = Ctl(cam);
        fn_80215158(cam, 1.0f);
        if (fn_80214620(ctl, 4)) Snap(cam);
        char* m = F(GP(char), ctl, 0x10);
        fn_80217520(m, self + 0x34);
        fn_80217548(m, v);
        fn_80066AC8(gWorld, 0);
    } else {
        fn_80215158(cam, 1.0f);
        if (fn_80214620(cam + 0x70, lbl_80405B5C)) Snap(cam);
        fn_80066AC8(gWorld, 1);
    }
    ts_PushInt(a, b, on);
}
