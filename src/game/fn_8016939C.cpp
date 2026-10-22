// ppcdiff-run: --sane PPC_VRET=0xf
// ppcdiff-run: --sane PPC_VRET=3 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_VRET=3 PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0,0x920000f0=0x92300000,0x9230034c=0x92400000,0x92400004=0 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bc4=0x92200000,0x92200080=0,0x920000f0=0x92300000,0x9230034c=0x92400000,0x92400004=1 PPC_RET=fn_80214620=1
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8036556C[], lbl_80365580[], lbl_80365594[];   // sound names
void fn_8010F210(char*, float*, float*);   // out a2=1 a3=1   stick
void fn_80167D8C(char*, char*, float, int);   // start an animation on the float
void fn_80168114(char* a);
void fn_80169D38(char* s, float sx, float sy);
void fn_8016AA94(char*, const char*, char*);
int fn_80214620(void*, int);             // camera mode switch
void fn_80215158(void*, float);         // set blend time
}
struct CamMode { char pad[0xc]; VS4(a) virtual S32 Id(); };
// Start of the float-riding state (s; owner at +0, float at +0xf0): links the ride data, loads its three sounds,
// applies the current stick once, zeroes the float's push (+0x118) and takes the lean / speed limits from the
// float's config (+0x34c: +0x38, +0x3c, +0xa4), starts animation 0x4900 when the config asks for it, remembers
// the camera mode (+0x1a0) and, unless it is already 0xf, switches the camera to 0xf over 0.5 s.
extern "C" void fn_8016939C(char* s)
{
    fn_80168114(s);
    fn_8016AA94(s + 0xf4, lbl_8036556C, F(GP(char), s, 0));
    fn_8016AA94(s + 0xfc, lbl_80365580, F(GP(char), s, 0));
    fn_8016AA94(s + 0x104, lbl_80365594, F(GP(char), s, 0));
    PORT_TEMP0(F32, sx);
    PORT_TEMP0(F32, sy);
    fn_8010F210(F(GP(char), s, 0), &sx, &sy);
    fn_80169D38(s, sx, sy);
    char* b = F(GP(char), s, 0xf0);
    F(F32, b, 0x118) = 0.0f;
    F(F32, b, 0x120) = 0.0f;
    F(F32, b, 0x11c) = 0.0f;
    b = F(GP(char), s, 0xf0);
    F(S32, s, 0x17c) = 0;
    F(F32, s, 0x180) = F(F32, F(GP(char), b, 0x34c), 0x38);
    F(S32, s, 0x184) = 0;
    F(F32, s, 0x188) = F(F32, F(GP(char), b, 0x34c), 0x3c);
    F(F32, s, 0x18c) = F(F32, F(GP(char), b, 0x34c), 0xa4);
    if (F(S32, F(GP(char), b, 0x34c), 4) != 0) fn_80167D8C(b, 0, 0.0f, 0x4900);
    char* cam = F(GP(char), F(GP(char), s, 0), 0x5bc4);
    CamMode* m = F(GP(CamMode), cam, 0x80);
    S32 mode = m == 0 ? 0 : m->Id();
    F(S32, s, 0x1a0) = mode;
    if (mode != 0xf) {
        fn_80215158(cam, 0.5f);
        if (fn_80214620(cam + 0x70, 0xf) != 0) {
            F(F32, cam, 0x8c) = F(F32, cam, 0x88);
            F(Vec3f, cam, 0x94) = F(Vec3f, cam, 0x40);
            for (int i = 0; i < 9; i++) F(F32, cam, 0xa0 + i * 4) = F(F32, cam, 0x4c + i * 4);
        }
    }
}
