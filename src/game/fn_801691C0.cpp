// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char lbl_8036B190[];              // vtable of the component
extern char lbl_8036B298[], lbl_8036B280[];     // vtables of its state objects (first one, the other six)
extern Pmf lbl_8036552C, lbl_80365534, lbl_8036553C, lbl_80365544, lbl_8036554C, lbl_80365554, lbl_8036555C;   // state methods
char* fn_801680C8(char* p, int a, int b);   // base component constructor
char* fn_8016A9F8(char* p);              // sound handle constructor
}
static inline void State(char* s, int off, char* vt, const Pmf* m)
{
    F(GP(char), s, off) = vt;
    F(U32, s, off + 8) = m->w[0];
    F(U32, s, off + 0xc) = m->w[1];
    F(GP(char), s, off + 4) = s;
}
// Constructor of the float-riding player component (s) derived from the fn_801680C8 base: three sound handles
// (+0xf4, +0xfc, +0x104), seven state objects (s+0x10c..s+0x16c) and the lean / speed limits cleared (+0x17c..
// +0x188, with +0x18c = 1000) and +0x1a4 = 0. Returns s.
extern "C" char* fn_801691C0(char* s, int a, int b)
{
    fn_801680C8(s, a, b);
    F(GP(char), s, 4) = lbl_8036B190;
    fn_8016A9F8(s + 0xf4);
    fn_8016A9F8(s + 0xfc);
    fn_8016A9F8(s + 0x104);
    State(s, 0x10c, lbl_8036B298, &lbl_8036552C);
    State(s, 0x11c, lbl_8036B280, &lbl_80365534);
    State(s, 0x12c, lbl_8036B280, &lbl_8036553C);
    State(s, 0x13c, lbl_8036B280, &lbl_80365544);
    State(s, 0x14c, lbl_8036B280, &lbl_8036554C);
    State(s, 0x15c, lbl_8036B280, &lbl_80365554);
    State(s, 0x16c, lbl_8036B280, &lbl_8036555C);
    F(F32, s, 0x188) = 0.0f;
    F(F32, s, 0x180) = 0.0f;
    F(S32, s, 0x17c) = 0;
    F(S32, s, 0x184) = 0;
    F(F32, s, 0x18c) = 1000.0f;
    F(S32, s, 0x1a4) = 0;
    return s;
}
