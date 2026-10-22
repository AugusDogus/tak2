// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                 // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char lbl_8036E278[];               // vtable of this component
extern char lbl_8036E380[], lbl_8036E368[];   // vtables of the two event handler kinds
extern Pmf lbl_803631F8[], lbl_80363200[], lbl_80363208[], lbl_80363210[], lbl_80363218[], lbl_80363220[], lbl_80363228[];
void fn_80119EA8(char*);                  // state block constructor
}
struct Handler { GP(char) vt; GP(char) self; Pmf method; };
static inline void Bind(Handler* h, char* vt, char* self, const Pmf* m) { Pmf t = *m; h->vt = vt; h->method = t; h->self = self; }
// Constructor of a component (owner at +0, id at +0xc): sets its vtable, constructs the state block at +0x10 and
// binds the seven event handlers at +0xf8..+0x158 (16 bytes each: vtable, self, method) to this; +0x170 cleared.
extern "C" char* fn_801458FC(char* s, char* owner, S32 id)
{
    F(GP(char), s, 0) = owner;
    F(GP(char), s, 4) = lbl_8036E278;
    F(S32, s, 0xc) = id;
    fn_80119EA8(s + 0x10);
    Bind((Handler*)(s + 0xf8), lbl_8036E380, s, lbl_803631F8);
    Bind((Handler*)(s + 0x108), lbl_8036E380, s, lbl_80363200);
    Bind((Handler*)(s + 0x118), lbl_8036E380, s, lbl_80363208);
    Bind((Handler*)(s + 0x128), lbl_8036E380, s, lbl_80363210);
    Bind((Handler*)(s + 0x138), lbl_8036E368, s, lbl_80363218);
    Bind((Handler*)(s + 0x148), lbl_8036E380, s, lbl_80363220);
    Bind((Handler*)(s + 0x158), lbl_8036E380, s, lbl_80363228);
    F(S32, s, 0x170) = 0;
    return s;
}
