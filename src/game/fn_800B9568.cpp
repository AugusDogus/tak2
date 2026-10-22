// ppcdiff-run: --sane PPC_POKE=a1+0x824=0
// ppcdiff-run: --sane PPC_POKE=a1+0x824=1
// ppcdiff-run: --sane PPC_POKE=a1+0x824=2
// ppcdiff-run: --sane PPC_POKE=a1+0x824=3
// ppcdiff-run: --sane PPC_POKE=a1+0x824=4
// ppcdiff-run: --sane PPC_POKE=a1+0x824=5
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6
// ppcdiff-run: --sane PPC_POKE=a1+0x824=7
// ppcdiff-run: --sane PPC_POKE=a1+0x824=8
// ppcdiff-run: --sane PPC_POKE=a1+0x824=9
// ppcdiff-run: --sane PPC_POKE=a1+0x824=10
// ppcdiff-run: --sane PPC_POKE=a1+0x824=11
// ppcdiff-run: --sane PPC_POKE=a1+0x824=12,a1+0x828=1
// ppcdiff-run: --sane PPC_POKE=a1+0x824=12,a1+0x828=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x824=12,a1+0x828=0,a1+0x934=1,a1+0x82c=1
// ppcdiff-run: --sane PPC_POKE=a1+0x824=12,a1+0x828=0,a1+0x934=1,a1+0x82c=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x824=12,a1+0x828=0,a1+0x934=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_800B57A8(char* p, int f);
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800B9708(char*);
void fn_800B98A4(char*);
void fn_800B9A40(char* s);
void fn_800B9BF4(char* s);
void fn_800B9DE8(char* s);
void fn_800B9FE4(char* s);
void fn_800BA2A8(char* p);
void fn_800BA818(char* s);
void fn_800BAA84(char*);
void fn_800BAB20(char* s);
void fn_800BAD50(char* s);
void fn_800BAF70(char* p);
}
// State 1 (idle / alert) dispatcher of the creature (s) by stance (+0x824). Unknown stances use the generic
// routine (unless +0x828 is set): phase 0 starts the idle animation and action 1; phase 1 moves to state 2 when
// the target is within +0x838 (distance +0x918), unless +0x82c forbids it.
extern "C" void fn_800B9568(char* s)
{
    switch (F(S32, s, 0x824)) {
    case 2: fn_800BAD50(s); break;
    case 1: fn_800B9DE8(s); break;
    case 6: fn_800BAF70(s); break;
    case 8: fn_800BAB20(s); break;
    case 4: fn_800B9FE4(s); break;
    case 9: fn_800BAA84(s); break;
    case 10: fn_800BA818(s); break;
    case 11: fn_800BA2A8(s); break;
    case 0: fn_800B9708(s); break;
    case 5: fn_800B98A4(s); break;
    case 3: fn_800B9A40(s); break;
    case 7: fn_800B9BF4(s); break;
    default:
        if (F(S32, s, 0x828) == 0) {
            switch (F(S32, s, 0x934)) {
            case 0:
                fn_800B57A8(s, 0);
                fn_800B6808(s, 1);
                break;
            case 1:
                if (F(S32, s, 0x82c) == 0 && F(F32, s, 0x918) < F(F32, s, 0x838)) fn_800B65C8(s, 2);
                break;
            }
        }
        break;
    }
}
