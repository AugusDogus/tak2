// ppcdiff-run: --sane PPC_ARGS=a4=0
// ppcdiff-run: --sane PPC_ARGS=a4=1 PPC_RET=fn_8009C264=0
// ppcdiff-run: --sane PPC_ARGS=a4=2
// ppcdiff-run: --sane PPC_ARGS=a4=3
// ppcdiff-run: --sane PPC_ARGS=a4=4
// ppcdiff-run: --sane PPC_ARGS=a4=-1 PPC_POKE=0x80404F64=0x92000000,0x920003e4=1,0x920003dc=0x92100000,0x9210021c=0x3dcccccd PPC_RETF=fn_801CDFCC=0.1
// ppcdiff-run: --sane PPC_ARGS=a4=-1 PPC_POKE=0x80404F64=0x92000000,0x920003e4=1,0x920003dc=0x92100000,0x9210021c=0x3dcccccd PPC_RETF=fn_801CDFCC=0.9
// ppcdiff-run: --sane PPC_ARGS=a4=-1 PPC_POKE=0x80404F64=0x92000000,0x920003e4=1,0x920003dc=0x92100000,0x9210021c=0x3ecccccd PPC_RETF=fn_801CDFCC=0.12
// ppcdiff-run: --sane PPC_ARGS=a4=-1 PPC_POKE=0x80404F64=0x92000000,0x920003e4=1,0x920003dc=0x92100000,0x9210021c=0x3f19999a PPC_RETF=fn_801CDFCC=0.05
// ppcdiff-run: --sane PPC_ARGS=a4=-1 PPC_POKE=0x80404F64=0x92000000,0x920003e4=1,0x920003dc=0x92100000,0x9210021c=0x3f800000 PPC_RETF=fn_801CDFCC=0.0
// ppcdiff-run: --sane PPC_ARGS=a4=-1 PPC_POKE=0x80404F64=0x92000000,0x920003e4=1,0x920003dc=0x92100000 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern char* lbl_80404F64;
extern S32 lbl_80405F88;                 // random seed
void fn_8009A874(char*, int);
void fn_8009C0C4(void*, float);
char* fn_8009C264(int kind, void* arg, U32 w);     // spawn a pickup
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in a range
void fn_801E4CF0(void* o, float f);
void fn_8020BE38(char*);
}
// Drops a pickup: kind 0..3 spawns pickup class 3 / 4 / 5 / 1; kind -1 decides by the first player's health
// (+0x21c): a health pickup (kind 0) with a chance of 0.2 below 25%, 0.15 below 50%, 0.1 below 74%, otherwise the
// common kind 1. The new pickup gets the launch velocity (+0x64), its timer f and a 0.1 delay.
extern "C" void fn_8009BF00(void* arg, Vec3f* vel, U32 w, int kind, float f)
{
    char* pl = 0;
    if (F(U32, lbl_80404F64, 0x3e4) != 0) pl = F(GP(char), lbl_80404F64, 0x3dc);
    if (kind == -1) {
        float h = F(F32, pl, 0x21c);
        float chance;
        if (!OGe(h, 0.25f)) chance = 0.2f;
        else if (!OGe(h, 0.5f)) chance = 0.15f;
        else if (!OGe(h, 0.74f)) chance = 0.1f;
        else chance = 0.0f;
        float r = fn_801CDFCC(&lbl_80405F88, 0.0f, 1.0f);
        kind = 1;
        if (!OGe(r, chance)) kind = chance == 0.0f ? 1 : 0;
    }
    int cls;
    switch (kind) {
    case 0: cls = 3; break;
    case 1: cls = 4; break;
    case 2: cls = 5; break;
    case 3: cls = 1; break;
    default: return;
    }
    char* p = fn_8009C264(cls, arg, w);
    if (p == 0) return;
    F(Vec3f, p, 0x64) = *vel;
    fn_8009C0C4(p, f);
    fn_8009A874(p, 0);
    fn_8020BE38(p);
    fn_801E4CF0(p, 0.1f);
}
