// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern float lbl_803D527C[];
extern char lbl_8035C3C8[];
float fn_8018CF54(float);
void fn_800B65C8(char*, int);
void fn_800B6808(char*, int);
void fn_801E8AE8(char*, float);
void fn_80205B5C(char*, float, float, float);
void fn_8023B8C8(char*, int, int, int, int);
void fn_80294BF0(char*);
char* fn_80293088(const char*, Vec3f*, int, Vec3f*, int, int, int, int, int);
}

// Companion flying toward the target at p+0x90c (+2 up): state 0 chases at speed 10, 1 follows until the timer
// +0x968 runs out at speed 8 with y = 0.7 and a gentle approach (half speed) when closer than sqrt(0.1), 5 -> state 3;
// far away (> 1e6) -> state 1; when the owner (p+0x908)->0x6364 is set -> state 2.
extern "C" void fn_800BDEAC(char* p) {
    if (F(float, p, 0x918) > 1000000.0f) {
        fn_800B65C8(p, 1);
        return;
    }
    float zero = 0.0f;
    Vec3f z = Vec3f(zero, zero, zero);
    F(Vec3f, p, 0x64) = z;
    F(int, p, 0xa20) = 0;
    fn_801E8AE8(p, zero);
    Vec3f hover = Vec3f(zero, zero, zero);
    hover.y = -0.5f;
    if (F(int, p, 0x960) != 0) return;
    int owner = F(int, F(char*, p, 0x908), 0x6364);
    if (owner != 0) {
        fn_800B65C8(p, 2);
        return;
    }
    switch (F(int, p, 0x934)) {
    case 0: {
        Vec3f d = F(Vec3f, p, 0x90c);
        d.y = d.y + 2.0f;
        Vec3f e = d - F(Vec3f, p, 0x34);
        if (F(int, p, 0x210) == 0) fn_80205B5C(p, F(float, p, 0x91c), zero, zero);
        float l2 = (e * e).Ref().Sum();
        if (l2 > 0.1f) {
            float l = fn_8018CF54(l2);
            Vec3f n = e * (1.0f / l);
            e = n;
            Vec3f s = e * 10.0f;
            e = s;
            F(Vec3f, p, 0x64) = e;
        } else {
            F(int, p, 0xa20) = owner;
            fn_801E8AE8(p, zero);
            Vec3f v = Vec3f(zero, zero, zero);
            F(Vec3f, p, 0x64) = v;
            F(int, p, 0x210) = owner;
            fn_800B6808(p, 1);
            fn_8023B8C8(p, 0x700, 0, 0, 0);
            F(float, p, 0x968) = lbl_803D527C[0] + 1.0f;
            if (F(int, p, 0x8dc) != 0) fn_80294BF0(F(char*, p, 0x8dc));
            F(char*, p, 0x8dc) = fn_80293088(lbl_8035C3C8, &F(Vec3f, p, 0x34), 0, &hover, 0, 0, 0, 0, -1);
        }
        break;
    }
    case 1:
        if (!(lbl_803D527C[0] >= F(float, p, 0x968))) {
            Vec3f d = F(Vec3f, p, 0x90c);
            d.y = d.y + 2.0f;
            Vec3f e = d - F(Vec3f, p, 0x34);
            float l2 = (e * e).Ref().Sum();
            if (l2 > 0.1f) {
                float l = fn_8018CF54(l2);
                Vec3f n = e * (1.0f / l);
                e = n;
                Vec3f s = e * 8.0f;
                e = s;
                e.y = 0.7f;
                F(Vec3f, p, 0x64) = e;
            } else {
                Vec3f s = e * (1.0f / 2.0f);
                e = s;
                e.y = 0.7f;
                F(Vec3f, p, 0x64) = e;
            }
        } else {
            if (F(int, p, 0x8dc) != 0) fn_80294BF0(F(char*, p, 0x8dc));
            F(int, p, 0xa20) = owner;
            fn_801E8AE8(p, zero);
            Vec3f v = Vec3f(zero, zero, zero);
            F(Vec3f, p, 0x64) = v;
            fn_800B6808(p, 5);
        }
        break;
    case 5:
        fn_800B65C8(p, 3);
        break;
    default:
        break;
    }
}
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=0,a1+0x38=0x40000000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=0,a1+0x38=0x41200000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=1,a1+0x38=0x40000000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=1,a1+0x38=0x41200000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=5,a1+0x38=0x40000000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=5,a1+0x38=0x41200000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=7,a1+0x38=0x40000000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=7,a1+0x38=0x41200000,a1+0x210=0,a1+0x8dc=0x92700000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=1,a1+0x38=0x40000000,0x803D527C=0x41a00000,a1+0x8dc=0
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,a1+0x934=0,a1+0x38=0x40000000,a1+0x8dc=0,a1+0x210=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x960=0,a1+0x908=0x92600000,0x92606364=0,a1+0x90c=0,a1+0x910=0,a1+0x914=0,a1+0x34=0,a1+0x3c=0,a1+0x968=0x41200000,0x803D527C=0x40a00000,0x92606364=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x4a000000
