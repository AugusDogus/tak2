// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char lbl_8036CE28[];              // vtable of the component
extern char lbl_8036CF38[], lbl_8036CF20[];     // vtables of its state objects (first one, the other six)
extern Pmf lbl_803648B0, lbl_803648B8, lbl_803648C0, lbl_803648C8, lbl_803648D0, lbl_803648D8, lbl_803648E0;   // state methods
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
// Constructor of a player component (s) derived from the fn_8013DBD8 base: a link record at +0x110 (owner and the
// component's hook s+8), seven state objects (s+0x120..s+0x180) and an array of six empty members. Returns s.
extern "C" char* fn_80158F8C(char* s, char* owner, U32 arg)
{
    fn_8013DBD8(s, owner, arg);
    F(GP(char), s, 4) = lbl_8036CE28;
    fn_80154C30(s + 0x110, owner, s + 8);
    State(s, 0x120, lbl_8036CF38, &lbl_803648B0);
    State(s, 0x130, lbl_8036CF20, &lbl_803648B8);
    State(s, 0x140, lbl_8036CF20, &lbl_803648C0);
    State(s, 0x150, lbl_8036CF20, &lbl_803648C8);
    State(s, 0x160, lbl_8036CF20, &lbl_803648D0);
    State(s, 0x170, lbl_8036CF20, &lbl_803648D8);
    State(s, 0x180, lbl_8036CF20, &lbl_803648E0);
    return s;
}
