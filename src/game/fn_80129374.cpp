// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char lbl_8036D3D0[];              // vtable of the component
extern char lbl_8036D4C8[];              // vtable of its event handlers
extern Pmf lbl_80360B9C, lbl_80360BB4, lbl_80360BCC, lbl_80360BE4;   // event methods
extern char lbl_80360BA4[], lbl_80360BBC[], lbl_80360BD4[], lbl_80360BEC[];   // event names
void fn_80115048(void*, void*, const char*, int);           // in a2=4   register a named member handler on the player
void fn_8013DBD8(char*, char*, U32);     // base component constructor
}
static inline void Handler(char* s, int off, const Pmf* m, const char* name)
{
    F(GP(char), s, off + 4) = s;
    F(U32, s, off + 8) = m->w[0];
    F(U32, s, off + 0xc) = m->w[1];
    fn_80115048(F(GP(char), s, 0), s + off, name, 0);
}
// Constructor of a player component (s) derived from the fn_8013DBD8 base with four event handlers
// (s+0x110..s+0x140) registered on the player under their names. Returns s.
extern "C" char* fn_80129374(char* s, char* owner, U32 arg)
{
    fn_8013DBD8(s, owner, arg);
    F(GP(char), s, 4) = lbl_8036D3D0;
    for (int off = 0x110; off <= 0x140; off += 0x10) {
        F(GP(char), s, off) = lbl_8036D4C8;
        F(S32, s, off + 4) = 0;
        F(S32, s, off + 8) = 0;
        F(S32, s, off + 0xc) = 0;
    }
    Handler(s, 0x110, &lbl_80360B9C, lbl_80360BA4);
    Handler(s, 0x120, &lbl_80360BB4, lbl_80360BBC);
    Handler(s, 0x130, &lbl_80360BCC, lbl_80360BD4);
    Handler(s, 0x140, &lbl_80360BE4, lbl_80360BEC);
    return s;
}
