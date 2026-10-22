// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                 // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
void fn_8013DBD8(char*, char*, U32);      // base component constructor
char* fn_80154C30(char* p, char* a, char* b);   // bound box constructor
extern char lbl_8036CD00[];               // vtable of this component
extern char lbl_8036CE10[], lbl_8036CDF8[];   // vtables of the two event handler kinds
extern Pmf lbl_803649CC[], lbl_803649D4[], lbl_803649DC[], lbl_803649E4[], lbl_803649EC[], lbl_803649F4[];
}
struct Handler { GP(char) vt; GP(char) self; Pmf method; };
static inline void Bind(Handler* h, char* vt, char* self, const Pmf* m) { Pmf t = *m; h->vt = vt; h->method = t; h->self = self; }
// Equivalent (handler-bind family, as fn_801458FC): same instruction count, register numbering / address hoisting differ.
// Constructor of the animal ride component (owner, id): base component, vtable, the bound box at +0x110 named
// after the owner, and six event handlers at +0x120..+0x170 (16 bytes each: vtable, self, method) bound to this.
extern "C" char* fn_8015A8D4(char* s, char* owner, U32 id)
{
    fn_8013DBD8(s, owner, id);
    F(GP(char), s, 4) = lbl_8036CD00;
    fn_80154C30(s + 0x110, owner, s + 8);
    Bind((Handler*)(s + 0x120), lbl_8036CE10, s, lbl_803649CC);
    Bind((Handler*)(s + 0x130), lbl_8036CDF8, s, lbl_803649D4);
    Bind((Handler*)(s + 0x140), lbl_8036CDF8, s, lbl_803649DC);
    Bind((Handler*)(s + 0x150), lbl_8036CDF8, s, lbl_803649E4);
    Bind((Handler*)(s + 0x160), lbl_8036CDF8, s, lbl_803649EC);
    Bind((Handler*)(s + 0x170), lbl_8036CDF8, s, lbl_803649F4);
    return s;
}
