// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char lbl_8036C0A0[];              // vtable of the component
extern char lbl_8036C1C0[], lbl_8036C1A8[];     // vtables of its state objects (first one, the other five)
extern char lbl_8036C190[];              // vtable of its event handlers
extern Pmf lbl_80363654, lbl_8036365C, lbl_80363664, lbl_8036366C, lbl_80363674, lbl_8036367C;   // state methods
extern Pmf lbl_80363684, lbl_803636A4;   // event methods
extern char lbl_8036368C[], lbl_803636AC[];     // event names
void fn_80115048(void*, void*, const char*, int);           // in a2=4   register a named member handler on the player
char* fn_80150AD4(char* s, char* owner, U32 arg);           // base component constructor
char* fn_80154C30(char* p, char* a, char* b);
}
static inline void State(char* s, int off, char* vt, const Pmf* m)
{
    F(GP(char), s, off) = vt;
    F(U32, s, off + 8) = m->w[0];
    F(U32, s, off + 0xc) = m->w[1];
    F(GP(char), s, off + 4) = s;
}
static inline void Handler(char* s, int off, const Pmf* m, const char* name)
{
    F(GP(char), s, off + 4) = s;
    F(U32, s, off + 8) = m->w[0];
    F(U32, s, off + 0xc) = m->w[1];
    fn_80115048(F(GP(char), s, 0), s + off, name, 0);
}
// Constructor of a player component (s) derived from the fn_80150AD4 base: a link record at +0xf4 (owner and the
// component's hook s+8), six state objects (s+0x10c..s+0x15c), two event handlers (s+0x16c, s+0x17c) registered
// on the player under their names, and the data pointer +0x18c (-> s+0x190). Returns s.
extern "C" char* fn_8014A984(char* s, char* owner, U32 arg)
{
    fn_80150AD4(s, owner, arg);
    F(GP(char), s, 4) = lbl_8036C0A0;
    fn_80154C30(s + 0xf4, owner, s + 8);
    State(s, 0x10c, lbl_8036C1C0, &lbl_80363654);
    State(s, 0x11c, lbl_8036C1A8, &lbl_8036365C);
    State(s, 0x12c, lbl_8036C1A8, &lbl_80363664);
    State(s, 0x13c, lbl_8036C1A8, &lbl_8036366C);
    State(s, 0x14c, lbl_8036C1A8, &lbl_80363674);
    State(s, 0x15c, lbl_8036C1A8, &lbl_8036367C);
    for (int off = 0x16c; off <= 0x17c; off += 0x10) {
        F(GP(char), s, off) = lbl_8036C190;
        F(S32, s, off + 4) = 0;
        F(S32, s, off + 8) = 0;
        F(S32, s, off + 0xc) = 0;
    }
    F(GP(char), s, 0x18c) = s + 0x190;
    Handler(s, 0x16c, &lbl_80363684, lbl_8036368C);
    Handler(s, 0x17c, &lbl_803636A4, lbl_803636AC);
    return s;
}
