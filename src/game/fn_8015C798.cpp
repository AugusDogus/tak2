// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char lbl_8036C968[];              // vtable of the component
extern char lbl_8036CA98[], lbl_8036CA80[];     // vtables of its state objects (first one, the other six)
extern char lbl_8036D610[], lbl_8036CA60[];     // vtables of the timer sub-object (base, final)
extern Pmf lbl_80364B14, lbl_80364B1C, lbl_80364B24, lbl_80364B2C, lbl_80364B34, lbl_80364B3C, lbl_80364B44;   // state methods
void fn_8013DBD8(char*, char*, U32);     // base component constructor
}
static inline void State(char* s, int off, char* vt, const Pmf* m)
{
    F(GP(char), s, off) = vt;
    F(U32, s, off + 8) = m->w[0];
    F(U32, s, off + 0xc) = m->w[1];
    F(GP(char), s, off + 4) = s;
}
// Constructor of a player component (s) derived from the fn_8013DBD8 base: seven state objects (s+0x110..s+0x170,
// each a vptr, the component and a member-function pointer) and a cleared timer sub-object at +0x180. Returns s.
extern "C" char* fn_8015C798(char* s, char* owner, U32 arg)
{
    fn_8013DBD8(s, owner, arg);
    F(GP(char), s, 4) = lbl_8036C968;
    State(s, 0x110, lbl_8036CA98, &lbl_80364B14);
    State(s, 0x120, lbl_8036CA80, &lbl_80364B1C);
    State(s, 0x130, lbl_8036CA80, &lbl_80364B24);
    State(s, 0x140, lbl_8036CA80, &lbl_80364B2C);
    State(s, 0x150, lbl_8036CA80, &lbl_80364B34);
    State(s, 0x160, lbl_8036CA80, &lbl_80364B3C);
    State(s, 0x170, lbl_8036CA80, &lbl_80364B44);
    F(GP(char), s, 0x184) = lbl_8036D610;
    F(S32, s, 0x180) = 0;
    F(GP(char), s, 0x184) = lbl_8036CA60;
    F(S32, s, 0x188) = 0;
    F(S32, s, 0x18c) = 0;
    F(S32, s, 0x190) = 0;
    return s;
}
