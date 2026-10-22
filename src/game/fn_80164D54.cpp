#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=7
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=8,0x920001a0=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=8,0x920001a0=0,0x92000150=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=8,0x920001a0=0,0x92000150=1 PPC_RET=fn_8010F1DC=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=8,0x920001a0=0,0x92000150=1 PPC_RET=fn_8010F1DC=1 PPC_RETF=fn_80182684=399.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=8,0x920001a0=0,0x92000150=0 PPC_RET=fn_8010F1DC=1 PPC_RETF=fn_80182684=400.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106524=9,0x920001a0=0,0x92000150=1 PPC_RET=fn_8010F1DC=1 PPC_RETF=fn_80182684=1000.0
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_80364F30[], lbl_80364F40[];     // effect names (burst, attached)
extern char lbl_803541F0[];              // sound name
int fn_8010F1DC(char* p);
void fn_8011B0F8(char*, float, int);     // spend meter energy
float fn_80182684(char*, int);           // meter energy
void fn_801C0BD0(char*, char*, char*, float, float);   // sound on an object
Vec3f fn_8023BF5C(char*, int);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)    // out a1=3   node position
void fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);   // in a2=3   spawn effect
void* fn_80293088(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);   // in a2=3
}
// Charge effect of a player ability (s; owner at +0), available from 8 charges on: while the attached effect
// (+0x1a0) exists its anchor position (+0x1a8) follows node +0x1a4 of the model +0x154. A new one starts in
// stages 0 / 1 (+0x150) when the owner allows it and the meter holds 400: the energy is spent, a burst effect is
// spawned at the node, the attached effect is created (moving with the model's velocity, +0x64) and a sound plays.
extern "C" void fn_80164D54(char* s)
{
    if (F(S32, F(GP(char), s, 0), 0x6524) <= 7) return;
    if (F(GP(void), s, 0x1a0) != 0) {
        PORT_TEMP0(Vec3f, p);
        p = fn_8023BF5C(F(GP(char), s, 0x154), F(U8, s, 0x1a4));
        F(Vec3f, s, 0x1a8) = p;
    }
    if (F(S32, s, 0x150) > 1) return;
    if (F(GP(void), s, 0x1a0) != 0) return;
    if (fn_8010F1DC(F(GP(char), s, 0)) == 0) return;
    if (OLt(fn_80182684(F(GP(char), F(GP(char), s, 0), 0x5bf8), 0x14), 400.0f)) return;
    fn_8011B0F8(F(GP(char), F(GP(char), s, 0), 0x5bf8), 400.0f, 0);
    PORT_TEMP0(Vec3f, p);
    p = fn_8023BF5C(F(GP(char), s, 0x154), F(U8, s, 0x1a4));
    F(Vec3f, s, 0x1a8) = p;
    fn_8028D774(lbl_80364F30, (Vec3f*)(s + 0x1a8), 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    F(GP(void), s, 0x1a0) = fn_80293088(lbl_80364F40, (Vec3f*)(s + 0x1a8), F(GP(char), s, 0x154) + 0x64, 0, 0, 0, 0, 0, -1);
    fn_801C0BD0(lbl_803541F0, F(GP(char), s, 0x154), 0, 0.5f, 20.0f);
}
