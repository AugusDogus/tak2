#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=4,a1+0xa3c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=4,a1+0xa3c=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_803D5278[], lbl_803D5280[], lbl_803D527C[];
void fn_800B5820(char*, Vec3f*);
void fn_80294BF0(char*);
void fn_80287308(char*);
void fn_8023B8C8(char*, int, int, int, int);
void fn_800D0A18(char*, int, char*, char*);
void fn_800B65C8(char*, int);
void fn_800B6808(char*, int);
void fn_801E8AE8(char*, float);
}

// Bouncing-object state machine (p+0x934: 0 start, 3 land, 5 wait); once p+0x960 is set only the slide-out of the
// velocity at p+0x64 (state 3) is run.
extern "C" void fn_800C2C54(char* p) {
    Vec3f v = Vec3f(0.0f, 0.0f, 0.0f);
    F(int, p, 0xa20) = 0;
    if (F(int, p, 0x960) != 0) {
        if (F(int, p, 0x934) != 3) return;
        Vec3f* pv = &F(Vec3f, p, 0x64);
        v = *pv;
        v.y = 0.0f;
        float k = lbl_803D5278[0] * 8.0f;
        v.Normalize();
        Vec3f vk = v * k;
        Vec3f nw = *pv - vk;
        v = nw;
        float dt = F(float, p, 0x68);
        int m = F(int, p, 0x944);
        if (m == 0) v.y = dt - lbl_803D5278[0];
        else if (m == 1) v.y = dt - lbl_803D5278[0] * -2.0f;
        *pv = v;
        return;
    }
    switch (F(int, p, 0x934)) {
    case 0: {
        Vec3f t = F(Vec3f, p, 0xa54);
        fn_800B5820(p, &t);
        if (F(int, p, 0x8dc) != 0) fn_80294BF0(F(char*, p, 0x8dc));
        if (F(int, p, 0x990) != 0) fn_80287308(F(char*, p, 0x990));
        F(float, p, 0xa30) = F(float, p, 0x984);
        F(float, p, 0xa34) = 0.25f;
        F(int, p, 0xa24) = 1;
        F(int, p, 0xa28) = 1;
        fn_8023B8C8(p, 0x300, 1, 0, 0);
        int a = F(int, p, 0xa4c);
        if (a != 0) {
            int b = F(int, p, 0xa3c);
            if (b != 0 && a == 4) {
                F(float, p, 0x830) = 0.0f;
                fn_800D0A18(p, 3, p + 0xa6c, p + 0xa60);
            } else if (b != 0 && F(int, p, 0xa44) != 0 && a == 1) {
                F(float, p, 0x830) = F(float, p, 0x830) - 1.0f;
                fn_800D0A18(p, 2, p + 0xa6c, p + 0xa60);
            } else if (b != 0 && F(int, p, 0xa4c) == 2) {
                F(float, p, 0x830) = F(float, p, 0x830) - 1.0f;
                fn_800D0A18(p, 2, p + 0xa6c, p + 0xa60);
            } else {
                F(float, p, 0x830) = F(float, p, 0x830) - 0.34f;
                fn_800D0A18(p, 1, p + 0xa6c, p + 0xa60);
            }
        }
        if (!(F(float, p, 0x830) > 0.0f)) {
            F(Vec3f, p, 0x64) = v;
            fn_800B65C8(p, 5);
            break;
        }
        Vec3f d = F(Vec3f, p, 0x34) - F(Vec3f, F(char*, p, 0x908), 0x34);
        v = d;
        F(int, p, 0x944) = d.y >= 0.2f;
        v.y = 0.0f;
        v.Normalize();
        v = v * 8.0f;
        int m = F(int, p, 0x944);
        if (m == 0) v.y = 2.0f;
        else if (m == 1) v.y = -3.0f;
        F(Vec3f, p, 0x64) = v;
        fn_800B6808(p, 3);
        F(int, p, 0x960) = 1;
        F(float, p, 0x964) = lbl_803D527C[0];
        break;
    }
    case 3:
        F(Vec3f, p, 0x64) = v;
        F(int, p, 0x24c) = 0;
        fn_801E8AE8(p, 0.0f);
        F(float, p, 0x968) = lbl_803D5280[0] + 1.0f;
        fn_800B6808(p, 5);
        break;
    case 5:
        if (!(F(float, p, 0x968) <= lbl_803D5280[0])) fn_800B65C8(p, 1);
        break;
    default:
        break;
    }
}
