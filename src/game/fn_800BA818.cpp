#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=0,a1+0x934=1 --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=1 --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=0,a1+0x870=1,a1+0xac0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=0,a1+0x870=0 PPC_RET=fn_800D43A8=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=1,a1+0x918=0x3f800000,a1+0x838=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=2,a1+0x934=1,a1+0x918=0x3f800000,a1+0x838=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=2,a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=0,a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=0,a1+0x934=1 --sane
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=1 --sane
// ppcdiff-run: PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_8035C138[], lbl_8035C100[];
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800B6A34(char*, int);
void fn_800D34A0(char*);
int fn_800D43A8(char*, float);
void fn_801C0BD0(const char*, char*, char*, float, float);
void fn_801C0E70(char*);
void fn_801E8C54(char*, float);
void fn_8023B8C8(char*, int, int, int, int);   // play animation
void fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);   // in a2=3
}
static inline float Fabs(float x) { union { float f; unsigned u; } v; v.f = x; v.u &= 0x7fffffff; return v.f; }
static inline void Copy3(char* d, char* s)
{
    U32 x = F(U32, s, 0), z = F(U32, s, 8), y = F(U32, s, 4);
    F(U32, d, 0) = x; F(U32, d, 8) = z; F(U32, d, 4) = y;
}
// Variant of fn_800B9FE4 (appear state of another creature kind): phase 0 with mode 4 starts a looping sound
// (volume 1, +0x948 = 1) and calls for help below 5 neighbours; phase 1 only waits for the timer +0x918 to drop
// under +0x838 before the effect / state change.
extern "C" void fn_800BA818(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    S32 m = F(S32, s, 0x898);
    if (m != 0) {
        switch (F(S32, s, 0x934)) {
        case 0:
            if (m != 4) return;
            fn_801C0E70(s + 0x8e8);
            fn_801C0BD0(lbl_8035C138, s, s + 0x8e8, 1.0f, 0.0f);
            F(F32, s, 0x948) = 1.0f;
            if (F(S32, s, 0x870) != 0) {
                PORT_TEMP0(Vec3f, p);
                Copy3((char*)&p, F(GP(char), s + 0xaac, F(S32, s, 0xac0) * 4));
                fn_800B5820(s, &p);
                Copy3(s + 0x34, s + 0x978);
                fn_801E8C54(s, 0.0f);
            }
            if (fn_800D43A8(s, 6.0f) <= 4) fn_800D34A0(s);
            F(S32, s, 0x378) = 0;
            F(S32, s, 0x374) = 0;
            F(S32, s, 0x28) = 0;
            fn_8023B8C8(s, 0x100, 0, 0, 0);
            fn_800B6808(s, 1);
            return;
        case 1:
            if (OGe(F(F32, s, 0x918), F(F32, s, 0x838))) return;
            if (m == 4) {
                PORT_TEMP0(Vec3f, p);
                p.x = F(F32, s, 0x34);
                p.y = F(F32, s, 0x38) + 0.8f;
                p.z = F(F32, s, 0x3c);
                fn_801C0E70(s + 0x8e8);
                fn_800B6A34(s, 0);
                fn_8028D774(lbl_8035C100, &p, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
                fn_800B65C8(s, 0x10);
            } else {
                fn_800B65C8(s, 7);
            }
            return;
        }
    } else {
        switch (F(S32, s, 0x934)) {
        case 0:
            fn_8023B8C8(s, 0x100, 0, 0, 0);
            fn_800B6808(s, 1);
            return;
        case 1:
            if (!OGe(F(F32, s, 0x918), F(F32, s, 0x838))) fn_800B65C8(s, 2);
            return;
        }
    }
}
