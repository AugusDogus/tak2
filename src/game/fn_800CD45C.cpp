#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x824=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x824=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x500=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x500=1,a1+0x824=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x500=1,a1+0x824=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x500=1,a1+0x824=2
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=4
// ppcdiff-run: PPC_POKE=a1+0x960=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
extern char lbl_803D613C[];              // zero vector
extern char lbl_80405F88[4];             // RNG
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
char* fn_80118788(Vec3f*);               // in a1=3   nearest player
void fn_801B6534(void* a, float f, void* b, void* c, void* d, int e, int g);   // in a2=3 a4=3 (integer args only: b and d)
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_8023B8C8(char*, int, int, int, int);   // play animation
}
static inline float Fabs(float x) { union { F32 f; U32 u; } v; v.f = x; v.u &= 0x7fffffff; return v.f; }
static inline void Copy3(char* d, char* s)
{
    U32 x = F(U32, s, 0), z = F(U32, s, 8), y = F(U32, s, 4);
    F(U32, d, 0) = x; F(U32, d, 8) = z; F(U32, d, 4) = y;
}
// Phase step of a creature's leap attack (not while busy). Phase 0 (kind 0 plays 0x1600) jumps: vertical speed
// 4..6, the landing point predicted into +0x954 (fn_801B6534) and faced, turn values set, phase 1. Phase 1, once
// landed (+0x500): velocity zeroed, the nearest player faced, the strike animation of its kind played (0x400 /
// 0x600, busy since now, turn time |+0x988| / 9 or / 8), action 5. Phase 5 clears +0x96c and returns to state 1.
extern "C" void fn_800CD45C(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0: {
        if (F(S32, s, 0x824) == 0) fn_8023B8C8(s, 0x1600, 0, 0, 0);
        float up = fn_801CDFCC((S32*)lbl_80405F88, 4.0f, 6.0f);
        F(F32, s, 0x64) = 0.0f;
        F(F32, s, 0x6c) = 0.0f;
        F(F32, s, 0x68) = up;
        fn_801B6534(s + 0x538, F(F32, s, 0x534), s + 0x34, s + 0x954, s + 0x64, 0, 0);
        PORT_TEMP0(Vec3f, p);
        Copy3((char*)&p, s + 0x954);
        fn_800B5820(s, &p);
        F(S32, s, 0x934) = 1;
        F(F32, s, 0xa30) = F(F32, s, 0x984);
        F(F32, s, 0xa34) = 0.25f;
        F(S32, s, 0xa28) = 1;
        F(S32, s, 0xa24) = 1;
        break;
    }
    case 1: {
        if (F(S32, s, 0x500) == 0) return;
        Copy3(s + 0x64, lbl_803D613C);
        PORT_TEMP0(Vec3f, p);
        Copy3((char*)&p, s + 0x34);
        char* t = fn_80118788(&p);
        Copy3((char*)&p, t + 0x34);
        fn_800B5820(s, &p);
        S32 k = F(S32, s, 0x824);
        F(S32, s, 0xa28) = 1;
        F(F32, s, 0xa30) = F(F32, s, 0x984);
        F(S32, s, 0xa24) = 1;
        if (k == 0) {
            fn_8023B8C8(s, 0x400, 1, 0, 0);
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
            F(F32, s, 0xa34) = Fabs(F(F32, s, 0x988)) * 0.1111111119389534f;
        } else if (k == 1) {
            fn_8023B8C8(s, 0x600, 1, 0, 0);
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
            F(F32, s, 0xa34) = Fabs(F(F32, s, 0x988)) * 0.125f;
        }
        fn_800B6808(s, 5);
        break;
    }
    case 5:
        F(S32, s, 0x96c) = 0;
        fn_800B65C8(s, 1);
        break;
    }
}
