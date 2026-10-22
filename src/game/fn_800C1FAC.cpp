// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=0
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=7
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=8
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=2
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=3
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=4
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=5
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=6
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=9
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=10
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=11
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=12
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern float lbl_8035C5A8[];             // 0
void fn_800B65C8(char*, int);            // set state
void fn_800C2154(char* o);
void fn_800C29E4(char* s);
void fn_800C2C54(char* p);
void fn_800C32EC(char* s);
void fn_800C34F0(char* o);
void fn_800C38E0(char* o);
void fn_800C3D40(char* o);
void fn_800C4118(char* o);
void fn_800C4998(char* o);
void fn_800C520C(char* o);
void fn_800C563C(char* o);
void fn_801E8AE8(char*, float);
void fn_8020B34C(char*);
}
// State 5 (dying) dispatcher of the creature (s): on entry (phase 0) every stance except 7 / 8 stops dead; the
// body is made active (+0x24c, +0x250) and reset, then the death routine of the stance (+0x824) runs (stance 11
// just re-enters state 5).
extern "C" void fn_800C1FAC(char* s)
{
    if (F(S32, s, 0x934) == 0) {
        switch (F(S32, s, 0x824)) {
        case 7:
        case 8:
            break;
        default:
            fn_801E8AE8(s, lbl_8035C5A8[0]);
            F(Vec3f, s, 0x64) = Vec3f(lbl_8035C5A8[0], lbl_8035C5A8[0], lbl_8035C5A8[0]);
            break;
        }
    }
    F(S32, s, 0x250) = 1;
    F(S32, s, 0x24c) = 1;
    fn_8020B34C(s);
    switch (F(S32, s, 0x824)) {
    case 0: fn_800C563C(s); break;
    case 2: fn_800C520C(s); break;
    case 1: fn_800C38E0(s); break;
    case 5: fn_800C4998(s); break;
    case 3: fn_800C4118(s); break;
    case 4: fn_800C34F0(s); break;
    case 10: fn_800C3D40(s); break;
    case 6: fn_800C2C54(s); break;
    case 9: fn_800C2154(s); break;
    case 11: fn_800B65C8(s, 5); break;
    case 8: fn_800C29E4(s); break;
    case 7: fn_800C32EC(s); break;
    }
}
