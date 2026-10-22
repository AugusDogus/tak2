#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x878=1,a1+0x898=2,a1+0x934=0,a1+0x824=0
// ppcdiff-run: --sane PPC_POKE=a1+0x878=1,a1+0x898=5,a1+0x934=1,a1+0x824=1
// ppcdiff-run: --sane PPC_POKE=a1+0x878=1,a1+0x898=0,a1+0x934=1,a1+0x824=2
// ppcdiff-run: --sane PPC_POKE=a1+0x878=0,a1+0x934=1,a1+0x824=3
// ppcdiff-run: --sane PPC_POKE=a1+0x878=0,a1+0x934=1,a1+0x824=4
// ppcdiff-run: --sane PPC_POKE=a1+0x878=0,a1+0x934=1,a1+0x824=5
// ppcdiff-run: --sane PPC_POKE=a1+0x878=0,a1+0x934=1,a1+0x824=6
// ppcdiff-run: --sane PPC_POKE=a1+0x878=0,a1+0x934=1,a1+0x824=7
// ppcdiff-run: --sane PPC_POKE=a1+0x878=0,a1+0x934=1,a1+0x824=8
// ppcdiff-run: --sane PPC_POKE=a1+0x878=0,a1+0x934=1,a1+0x824=9
// ppcdiff-run: --sane PPC_POKE=a1+0x878=0,a1+0x934=1,a1+0x824=10
// ppcdiff-run: --sane PPC_POKE=a1+0x878=0,a1+0x934=1,a1+0x824=11
// ppcdiff-run: --sane PPC_POKE=a1+0x878=0,a1+0x934=1,a1+0x824=12
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char lbl_803D5340[];              // message hub
void fn_800B5FAC(char*);
void fn_800B6A34(char*, int);
void fn_800C612C(char* o);
void fn_800C64C8(char* p);
void fn_800C6B44(char* o);
void fn_800C6F60(char* o);
void fn_800C730C(char* s);
void fn_800C7568(char* s);
void fn_800C77C4(char* p);
void fn_800C7A70(char* o);
void fn_800C7D7C(char* o);
void fn_800C8128(char* p);
void fn_800C86B0(char* o);
void fn_800C8AA8(char* p);
void fn_801CA8D4(void*, int, void*, void*);   // post a message with a parameter
}
// State 4 (hurt) dispatcher of the creature (s): drops what it carries (+0x878, unless its stage +0x898 is 0 or
// 5), takes the hit, on entry (phase 0) posts message 0xa0153 with +0x858, then runs the hurt routine of the
// stance (+0x824).
extern "C" void fn_800C5FA4(char* s)
{
    if (F(S32, s, 0x878) != 0 && F(S32, s, 0x898) != 0 && F(S32, s, 0x898) != 5) fn_800B6A34(s, 0);
    fn_800B5FAC(s);
    if (F(S32, s, 0x934) == 0) fn_801CA8D4(lbl_803D5340, 0xa0153, s + 0x858, s);
    switch (F(S32, s, 0x824)) {
    case 0: fn_800C8AA8(s); break;
    case 1: fn_800C8128(s); break;
    case 2: fn_800C86B0(s); break;
    case 5: fn_800C7D7C(s); break;
    case 8: fn_800C7A70(s); break;
    case 9: fn_800C7568(s); break;
    case 10: fn_800C730C(s); break;
    case 4: fn_800C77C4(s); break;
    case 6: fn_800C6F60(s); break;
    case 7: fn_800C6B44(s); break;
    case 3: fn_800C612C(s); break;
    case 11: fn_800C64C8(s); break;
    }
}
