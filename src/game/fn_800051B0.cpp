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
extern "C" float lbl_80345314[];
extern "C" void fn_800051B0(char* p) {
    char* cam = F(char*, F(char*, p, 0x10), 0x5bc4);
    Ctl* c = F(Ctl*, cam, 0x80);
    int m;
    if (!c) m = 0;
    else m = c->Mode();
    if (m != 0x10) F(int, p, 0x54) = m;
    if (F(int, F(char*, p, 0x10), 0x32c) != 2) F(int, p, 0x44) = 0;
    CamSwitch(cam, 0x10, lbl_80345314);
}
