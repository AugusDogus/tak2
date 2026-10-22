// ppcdiff-run: PPC_ARGS=a2=-1
// ppcdiff-run: PPC_ARGS=a2=0
// ppcdiff-run: PPC_ARGS=a2=1
// ppcdiff-run: PPC_ARGS=a2=2
// ppcdiff-run: PPC_ARGS=a2=3
// ppcdiff-run: PPC_ARGS=a2=4
// ppcdiff-run: PPC_ARGS=a2=5
// ppcdiff-run: PPC_ARGS=a2=6
// ppcdiff-run: PPC_ARGS=a2=7
// ppcdiff-run: PPC_ARGS=a2=8
// ppcdiff-run: PPC_ARGS=a2=9
// ppcdiff-run: PPC_ARGS=a2=10
// ppcdiff-run: PPC_ARGS=a2=11
// ppcdiff-run: PPC_ARGS=a2=12
// ppcdiff-run: PPC_ARGS=a2=13
// ppcdiff-run: PPC_ARGS=a2=14
// ppcdiff-run: PPC_ARGS=a2=15
// ppcdiff-run: PPC_ARGS=a2=16
// ppcdiff-run: PPC_ARGS=a2=17
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_80130734(void*);
void fn_80130740(char*);
void fn_8013079C(char*);
void fn_80130B38(char*);
}
struct State { char pad[4]; VS6(a) virtual void Leave(); };
static inline void Leave(char* s) { F(GP(State), s, 0x638)->Leave(); }
static inline void Enter(char* s, int off)
{
    Leave(s);
    char* st = s + off;
    F(GP(char), s, 0x63c) = st;
    F(GP(char), s, 0x638) = st;
}
// State change of a player controller (s; current state s+0x638, last entered state s+0x63c): ids 3..5, 7..13 and 15
// leave the current state and select the state object embedded at a fixed offset; 0 and 6 are handled by their own
// routines; 1 and 2 leave, run a routine and fall back to the last entered state.
extern "C" void fn_8013D374(char* s, int id)
{
    switch (id) {
    case 0:
        fn_80130734(s);
        break;
    case 1:
        Leave(s);
        fn_80130740(s);
        F(U32, s, 0x638) = F(U32, s, 0x63c);
        break;
    case 2:
        Leave(s);
        fn_8013079C(s);
        F(U32, s, 0x638) = F(U32, s, 0x63c);
        break;
    case 3:
        Enter(s, 0xf9c);
        break;
    case 4:
        Enter(s, 0x10d4);
        break;
    case 5:
        Enter(s, 0x1204);
        break;
    case 6:
        fn_80130B38(s);
        break;
    case 7:
        Enter(s, 0x1608);
        break;
    case 12:
        Enter(s, 0x1de4);
        break;
    case 8:
        Enter(s, 0x183c);
        break;
    case 9:
        Enter(s, 0x1a58);
        break;
    case 10:
        Enter(s, 0x1be4);
        break;
    case 11:
        Enter(s, 0x14d0);
        break;
    case 13:
        Enter(s, 0x1fb8);
        break;
    case 15:
        Enter(s, 0x2634);
        break;
    default:
        break;
    }
}
