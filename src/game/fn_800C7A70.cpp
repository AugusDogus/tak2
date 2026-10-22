#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803D527C;                 // game time
extern char lbl_8035C86C[];              // sound name
extern char lbl_80354894[];              // "NMOctoDie"
void fn_800939F8(char*, int);
void fn_800B6808(char*, int);            // set action
void fn_800D0928(char*);
void fn_800D6E78(char*);
float fn_8018CF54(float);                // sqrt
void fn_801C0BFC(char*, Vec3f*, int);    // sound at position
void fn_801C0E70(char*);                 // stop a sound handle
void fn_8023AF58(void*, float);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
int fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
int fn_80294BF0(void*);
}
struct Obj { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void S17(); VS2(d) virtual void S20(); };
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Enemy death blow-back (sibling of fn_800C7D7C): stops its two sounds, is blown away from o+0x90c at 6 (4 up)
// without gravity, drops its attached object (o+0x8dc), and a quarter of a second later bursts (gravity back, sound,
// "NMOctoDie" effect) and is removed.
extern "C" void fn_800C7A70(char* o)
{
    if (F(S32, o, 0x960) != 0)
        return;
    switch (F(S32, o, 0x934)) {
    case 0: {
        fn_800D6E78(o);
        fn_800939F8(o, 0);
        fn_801C0E70(o + 0x8e8);
        fn_801C0E70(o + 0x8ec);
        F(F32, o, 0x890) = lbl_803D527C + 0.25f;
        float dx = F(F32, o, 0x34) - F(F32, o, 0x90c), dz = F(F32, o, 0x3c) - F(F32, o, 0x914), dy = F(F32, o, 0x38) - F(F32, o, 0x910);
        float inv = 1.0f / fn_8018CF54(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz));
        F(F32, o, 0x534) = 0.0f;
        float vx = Mulf(dx, inv) * 6.0f, vz = Mulf(dz, inv) * 6.0f;
        F(F32, o, 0x64) = vx;
        F(F32, o, 0x6c) = vz;
        F(F32, o, 0x68) = 4.0f;
        ((Obj*)o)->S17();
        ((Obj*)o)->S20();
        if (F(GP(void), o, 0x8dc) != 0) {
            fn_80294BF0(F(GP(void), o, 0x8dc));
            F(GP(void), o, 0x8dc) = 0;
        }
        fn_8023B8C8(o, 0x500, 1, 0, 0);
        fn_800B6808(o, 1);
        break;
    }
    case 1:
        if (!OLe(lbl_803D527C, F(F32, o, 0x890))) {
            F(F32, o, 0x534) = -9.8100004196167f;
            fn_8023AF58(o, 0.0f);
            fn_800D0928(o);
            fn_801C0BFC(lbl_8035C86C, (Vec3f*)(o + 0x34), 0);
            fn_8028D774(lbl_80354894, (Vec3f*)(o + 0x34), 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
        }
        break;
    default:
        break;
    }
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x8dc=0x92620000,0x803D527C=0x41200000,a1+0x890=0x41100000,a1+0x34=0xbf86a03d,a1+0x38=0xc0908c60,a1+0x3c=0x404d9d94,a1+0x90c=0xc081e0de,a1+0x910=0x3f53eff3,a1+0x914=0x40831af5
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x8dc=0x92620000,0x803D527C=0x41200000,a1+0x890=0x41100000,a1+0x34=0xc094005b,a1+0x38=0xbf29ddf7,a1+0x3c=0xc089a572,a1+0x90c=0xc082f8ca,a1+0x910=0xbf413b1b,a1+0x914=0x40512f74
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x8dc=0x92620000,0x803D527C=0x41200000,a1+0x890=0x41300000,a1+0x34=0x3fa73380,a1+0x38=0x3f5478da,a1+0x3c=0xc08c3443,a1+0x90c=0x3f5afc6d,a1+0x910=0xc09021a5,a1+0x914=0xc03281f4
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x8dc=0x92620000,0x803D527C=0x41200000,a1+0x890=0x41100000,a1+0x34=0xc006a66a,a1+0x38=0xc063ad3f,a1+0x3c=0xc0749ceb,a1+0x90c=0xbff524ad,a1+0x910=0x404a5225,a1+0x914=0xc04c55ca
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=2,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x890=0x41300000,a1+0x34=0xc080d27d,a1+0x38=0x4007c03a,a1+0x3c=0x3f24c868,a1+0x90c=0x3f985510,a1+0x910=0xbd12dcbe,a1+0x914=0x3ea2685d
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x890=0x41100000,a1+0x34=0x3f5b09d3,a1+0x38=0xbeefb22d,a1+0x3c=0xc000262d,a1+0x90c=0x403c6722,a1+0x910=0x3ffeb67f,a1+0x914=0xc023c73a
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x890=0x41300000,a1+0x34=0x3e810190,a1+0x38=0x40701687,a1+0x3c=0x4012d851,a1+0x90c=0xc007b847,a1+0x910=0x4099a7ec,a1+0x914=0xc074701a
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x890=0x41100000,a1+0x34=0xc0566c9c,a1+0x38=0xbfca2b27,a1+0x3c=0x408aa57f,a1+0x90c=0xbf4873c4,a1+0x910=0x4093d89a,a1+0x914=0xc0872955
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x890=0x41100000,a1+0x34=0x3ff9fa63,a1+0x38=0x3f71963e,a1+0x3c=0x3f4c881f,a1+0x90c=0xbee03a8c,a1+0x910=0x40599452,a1+0x914=0x408e4c46
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x8dc=0x92620000,0x803D527C=0x41200000,a1+0x890=0x41100000,a1+0x34=0xc08c95f6,a1+0x38=0x4000f474,a1+0x3c=0x3fbc532f,a1+0x90c=0x409dca6b,a1+0x910=0x404e0828,a1+0x914=0xc009dbde
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x890=0x41300000,a1+0x34=0x4077b4ae,a1+0x38=0xbfc3d551,a1+0x3c=0x408d01ee,a1+0x90c=0xbfb90185,a1+0x910=0x3f8dfa1e,a1+0x914=0xbd812adf
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=1,a1+0x934=0,a1+0x8dc=0,0x803D527C=0x41200000,a1+0x890=0x41300000,a1+0x34=0xc06d38e6,a1+0x38=0xc02186c9,a1+0x3c=0xbf8b959a,a1+0x90c=0x406db5c7,a1+0x910=0xc08636c8,a1+0x914=0xbf02148b
