#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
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
extern GP(char) lbl_8040572C;              // camera
extern GP(char) lbl_80404F64;              // game globals
extern S32 lbl_80405B5C;                // camera mode saved before the follow camera
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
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
extern "C" void fn_800175A0(char* a, void* b) {
    char* self = F(GP(char), a, 0xc8);
    int on = fn_802AB650(a, b);
    int v = fn_802AB650(a, b);
    char* cam = lbl_8040572C;
    if (on && lbl_80405B5C != 4) {
        lbl_80405B5C = Ctl(cam)->ModeId();
        CamCtl* ctl = Ctl(cam);
        fn_80215158(cam, 1.0f);
        if (fn_80214620(ctl, 4)) Snap(cam);
        char* m = F(GP(char), ctl, 0x10);
        fn_80217520(m, self + 0x34);
        fn_80217548(m, v);
        fn_80066AC8(lbl_80404F64, 0);
    } else {
        fn_80215158(cam, 1.0f);
        if (fn_80214620(cam + 0x70, lbl_80405B5C)) Snap(cam);
        fn_80066AC8(lbl_80404F64, 1);
    }
    fn_802AB564(a, b, on);
}
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000,0x80404F64=0x92400000,0x80405B5C=2,0x92700084=1 PPC_RETSEQ=fn_802AB650=1/7 PPC_RET=fn_80214620=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000,0x80404F64=0x92400000,0x80405B5C=2,0x92700084=0 PPC_RETSEQ=fn_802AB650=1/7 PPC_RET=fn_80214620=0 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000,0x80404F64=0x92400000,0x80405B5C=4,0x92700084=1 PPC_RETSEQ=fn_802AB650=1/7 PPC_RET=fn_80214620=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000,0x80404F64=0x92400000,0x80405B5C=2,0x92700084=1 PPC_RETSEQ=fn_802AB650=0/7 PPC_RET=fn_80214620=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000,0x80404F64=0x92400000,0x80405B5C=2,0x92700084=0 PPC_RETSEQ=fn_802AB650=0/7 PPC_RET=fn_80214620=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x8040572C=0x92700000,0x92700080=0x92710000,0x80404F64=0x92400000,0x80405B5C=2,0x92700080=0 PPC_RETSEQ=fn_802AB650=1/7 PPC_RET=fn_80214620=1
