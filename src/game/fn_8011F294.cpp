// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char lbl_8036BC58[];              // vtable of the component
extern char lbl_8036BD60[], lbl_8036BD48[];     // vtables of its state objects (first seven, the last one)
extern Pmf lbl_80360798, lbl_803607A0, lbl_803607A8, lbl_803607B0, lbl_803607B8, lbl_803607C0, lbl_803607C8, lbl_803607D0;   // state methods
void fn_8012A4C8(char*, char*, U32);     // base component constructor
}
static inline void State(char* s, int off, char* vt, const Pmf* m)
{
    F(GP(char), s, off) = vt;
    F(U32, s, off + 8) = m->w[0];
    F(U32, s, off + 0xc) = m->w[1];
    F(GP(char), s, off + 4) = s;
}
// Constructor of a player component (s) derived from the fn_8012A4C8 base: eight state objects (s+0xf4..s+0x164,
// each a vptr, the component and a member-function pointer). Returns s.
extern "C" char* fn_8011F294(char* s, char* owner, U32 arg)
{
    fn_8012A4C8(s, owner, arg);
    F(GP(char), s, 4) = lbl_8036BC58;
    State(s, 0xf4, lbl_8036BD60, &lbl_80360798);
    State(s, 0x104, lbl_8036BD60, &lbl_803607A0);
    State(s, 0x114, lbl_8036BD60, &lbl_803607A8);
    State(s, 0x124, lbl_8036BD60, &lbl_803607B0);
    State(s, 0x134, lbl_8036BD60, &lbl_803607B8);
    State(s, 0x144, lbl_8036BD60, &lbl_803607C0);
    State(s, 0x154, lbl_8036BD60, &lbl_803607C8);
    State(s, 0x164, lbl_8036BD48, &lbl_803607D0);
    return s;
}
