#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ctl {
    char pad[0xc];
    virtual void Mode_pad0();
    virtual void Mode_pad1();
    virtual void Mode_pad2();
    virtual void Mode_pad3();
    virtual int Mode();
};
struct V3 { F32 x, y, z; };
static inline void Copy9(F32* d, const F32* s) {
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4];
    d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; d[8] = s[8];
}
extern "C" int fn_80214620(void*, int);
// Switch camera mode; on success reset the blend, and snap to the stored pose if requested.
static inline void CamSwitch(char* cam, int mode, const F32* blend) {
    if (fn_80214620(cam + 0x70, mode)) {
        F(float, cam, 0x8c) = *blend;
        if (F(int, cam, 0x84)) {
            F(float, cam, 0x8c) = F(float, cam, 0x88);
            F(V3, cam, 0x94) = F(V3, cam, 0x40);
            Copy9(&F(float, cam, 0xa0), &F(float, cam, 0x4c));
        }
    }
}
extern "C" { extern float lbl_80345318[], lbl_8034531C[]; void fn_80215158(void*, float); char* CameraList_Find(void*, int); }
extern "C" void fn_800052D4(char* p) {
    F(int, p, 0x44) = 0;
    char* cam = F(char*, F(char*, p, 0x10), 0x5bc4);
    Ctl* c = F(Ctl*, cam, 0x80);
    int m;
    if (!c) m = 0;
    else m = c->Mode();
    if (m == 0x10) {
        fn_80215158(cam, lbl_80345318[0]);
        F(int, cam, 0x84) = 0;
        CamSwitch(cam, F(int, p, 0x54), lbl_8034531C);
        if (F(int, p, 0x54) == 0xa) {
            char* v = CameraList_Find(cam + 0x70, 0xa);
            F(V3, v, 0x30) = F(V3, p, 0x24);
            F(V3, v, 0x3c) = F(V3, p, 0x18);
            F(V3, v, 0x7c) = F(V3, p, 0x18);
            F(V3, v, 0x70) = F(V3, p, 0x18);
        }
    }
}
