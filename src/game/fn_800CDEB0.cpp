// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=0,a1+0x8e8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=1,a1+0x8e8=5
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=2
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=3
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=4
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=5
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=6
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=7
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=8
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=9
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=10
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=11
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x824=12
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern float lbl_8035CC88[], lbl_8035CC8C[];     // 1, 0
extern char lbl_8035CC6C[], lbl_8035CC7C[];     // sound names
void fn_800CE054(char* o);
void fn_800CE3F8(char* o);
void fn_800CE818(char* o);
void fn_800CEBE0(char* o);
void fn_800CEFC0(char* o);
void fn_800CF3F0(char* o);
void fn_800CF808(char* p);
void fn_800CFCC8(char*);
void fn_800CFCCC(char*);
void fn_800CFCD0(char* o);
void fn_800D0100(char* o);
void fn_800D0530(void* a);
int fn_801C0BD0(const char*, char*, char*, float, float);   // sound on an object (returns int)
void fn_801C0E70(char*);                 // stop a sound handle
void fn_8020B34C(char*);
}
// State 5 (dying) dispatcher of another creature class (s): on entry (phase 0) the body is made active and
// reset, the looping sound (+0x8e8) is replaced by the death loop and the death cry plays; then the death routine
// of the stance (+0x824) runs.
extern "C" void fn_800CDEB0(char* s)
{
    if (F(S32, s, 0x934) == 0) {
        F(S32, s, 0x250) = 1;
        F(S32, s, 0x24c) = 1;
        fn_8020B34C(s);
        if (F(S32, s, 0x8e8) != 0) fn_801C0E70(s + 0x8e8);
        fn_801C0BD0(lbl_8035CC6C, s, s + 0x8e8, lbl_8035CC88[0], lbl_8035CC8C[0]);
        fn_801C0BD0(lbl_8035CC7C, s, 0, lbl_8035CC88[0], lbl_8035CC8C[0]);
    }
    switch (F(S32, s, 0x824)) {
    case 0: fn_800CE054(s); break;
    case 1: fn_800CE3F8(s); break;
    case 2: fn_800CE818(s); break;
    case 3: fn_800CEBE0(s); break;
    case 4: fn_800CEFC0(s); break;
    case 5: fn_800CF3F0(s); break;
    case 6: fn_800CF808(s); break;
    case 7: fn_800CFCC8(s); break;
    case 8: fn_800CFCCC(s); break;
    case 9: fn_800CFCD0(s); break;
    case 10: fn_800D0100(s); break;
    case 11: fn_800D0530(s); break;
    }
}
