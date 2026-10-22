#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x960=1,a1+0x970=1,a1+0x944=1
// ppcdiff-run: PPC_POKE=a1+0x960=1,a1+0x970=0,a1+0x944=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000b00
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000700
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000700
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000b00
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=3
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
extern char lbl_8035C56C[];              // sound name
extern char lbl_8035BE4C[];              // node name
void fn_800939F8(char*, int);
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B5F04(char* p);
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800D31D8(char*, Vec3f*, float, float);   // in a2=3
void fn_801C0BFC(char*, Vec3f*, int);    // in a2=3   sound at position
int fn_8023B8C8(char*, int, int, int, int);   // play animation
char* fn_8023B9F8(void*, const char*);   // find node
void fn_8023BE98(Vec3f*, char*, int);    // out a1=3   node position
}
static inline int Anim(char* s) { return F(S16, F(GP(char), F(GP(char), s, 0x80), 0xf0), 0xa); }
// Phase step of a creature's pounce attack. While busy (+0x960): the hit test runs when armed (+0x970) and the
// animation event +0x944 plays the attack sound. Otherwise phase 0 starts the jump (animation 0xc00 after 0xb00,
// else 0x800; action 1), phase 1 moves to the landing point +0x90c and plays 0x900 (action 5), phase 5 either
// plays the recover animation 0x700 or, when that has been playing, makes a shock wave 0.25 below the named node
// (radius 2.5, 1.5) and goes to state 0xf. Each step marks the creature busy since now.
extern "C" void fn_800C1974(char* s)
{
    if (F(S32, s, 0x960) != 0) {
        if (F(S32, s, 0x970) != 0) fn_800939F8(s, 1);
        if (F(S32, s, 0x944) == 1) {
            F(S32, s, 0x944) = 0;
            fn_801C0BFC(lbl_8035C56C, (Vec3f*)(s + 0x34), 0);
        }
        return;
    }
    switch (F(S32, s, 0x934)) {
    case 0:
        F(S32, s, 0x970) = 0;
        F(S32, s, 0x944) = 0;
        if (Anim(s) == 0xb00) fn_8023B8C8(s, 0xc00, 1, 0, 0);
        else fn_8023B8C8(s, 0x800, 1, 0, 0);
        fn_800B6808(s, 1);
        F(S32, s, 0x960) = 1;
        break;
    case 1: {
        PORT_TEMP0(Vec3f, p);
        p.x = F(F32, s, 0x90c); p.y = F(F32, s, 0x910); p.z = F(F32, s, 0x914);
        fn_800B5820(s, &p);
        F(S32, s, 0xa28) = 1;
        F(F32, s, 0xa30) = F(F32, s, 0x984);
        F(F32, s, 0xa34) = 0.2f;
        fn_8023B8C8(s, 0x900, 0, 0, 0);
        fn_800B6808(s, 5);
        F(S32, s, 0x960) = 1;
        break;
    }
    case 5:
        if (Anim(s) == 0x700) {
            PORT_TEMP0(Vec3f, q);
            PORT_TEMP0(Vec3f, p);
            char* node = fn_8023B9F8(s, lbl_8035BE4C);
            fn_8023BE98(&q, s, F(U8, node, 0xde));
            p.x = q.x; p.y = q.y - 0.25f; p.z = q.z;
            fn_800B5F04(s);
            fn_800D31D8(s, &p, 2.5f, 1.5f);
            fn_800B65C8(s, 0xf);
            F(S32, s, 0x960) = 1;
        } else {
            fn_8023B8C8(s, 0x700, 0, 0, 0);
            F(F32, s, 0xa30) = F(F32, s, 0x91c);
            F(F32, s, 0xa34) = 0.25f;
            F(S32, s, 0x960) = 1;
            F(S32, s, 0xa28) = 1;
            F(S32, s, 0xa24) = 1;
        }
        break;
    default:
        return;
    }
    F(F32, s, 0x964) = lbl_803D527C[0];
}
