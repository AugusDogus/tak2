// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char lbl_8036D160[];              // vtable of the component
extern char lbl_8036D290[], lbl_8036D278[];     // vtables of its state objects (first one, the other nine)
extern char lbl_8036D610[], lbl_8036D258[];     // vtables of the timer sub-object (base, final)
extern Pmf lbl_80364CD8, lbl_80364CE0, lbl_80364CE8, lbl_80364CF0, lbl_80364CF8, lbl_80364D00, lbl_80364D08,
    lbl_80364D10, lbl_80364D18, lbl_80364D20;   // state methods
void fn_8013DBD8(char*, char*, U32);     // base component constructor
char* fn_80154C30(char* p, char* a, char* b);
}
static inline void State(char* s, int off, char* vt, const Pmf* m)
{
    F(GP(char), s, off) = vt;
    F(U32, s, off + 8) = m->w[0];
    F(U32, s, off + 0xc) = m->w[1];
    F(GP(char), s, off + 4) = s;
}
// Constructor of a player component (s) derived from the fn_8013DBD8 base: a link record at +0x110 (owner and
// the component's hook s+8), ten state objects (s+0x120..s+0x1b0, each a vptr, the component and a member-function
// pointer) and a cleared timer sub-object at +0x1c0. Returns s.
extern "C" char* fn_80160770(char* s, char* owner, U32 arg)
{
    fn_8013DBD8(s, owner, arg);
    F(GP(char), s, 4) = lbl_8036D160;
    fn_80154C30(s + 0x110, owner, s + 8);
    State(s, 0x120, lbl_8036D290, &lbl_80364CD8);
    State(s, 0x130, lbl_8036D278, &lbl_80364CE0);
    State(s, 0x140, lbl_8036D278, &lbl_80364CE8);
    State(s, 0x150, lbl_8036D278, &lbl_80364CF0);
    State(s, 0x160, lbl_8036D278, &lbl_80364CF8);
    State(s, 0x170, lbl_8036D278, &lbl_80364D00);
    State(s, 0x180, lbl_8036D278, &lbl_80364D08);
    State(s, 0x190, lbl_8036D278, &lbl_80364D10);
    State(s, 0x1a0, lbl_8036D278, &lbl_80364D18);
    State(s, 0x1b0, lbl_8036D278, &lbl_80364D20);
    F(GP(char), s, 0x1c4) = lbl_8036D610;
    F(S32, s, 0x1c0) = 0;
    F(S32, s, 0x1cc) = 0;
    F(S32, s, 0x1d0) = 0;
    F(GP(char), s, 0x1c4) = lbl_8036D258;
    F(S32, s, 0x1c8) = 0;
    return s;
}
