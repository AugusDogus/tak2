#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
struct P8 { S32 a, b; };                      // g++ 2.95 member-function pointer (delta/index, pfn)
extern "C" {
extern char lbl_8036AF20[], lbl_8036B048[], lbl_8036B030[];   // vtables
extern P8 lbl_80360A84;
extern P8 lbl_80360A8C;
extern P8 lbl_80360A94;
extern P8 lbl_80360A9C;
extern char lbl_80360AA4[], lbl_80360AB4[];   // event names
void fn_80119EA8(char*);
void fn_8011501C(char*, void (*)(), char*, char*, int);   // subscribe owner to a named event
void fn_80182A84();
void fn_80182AA8();
}
#define CB(off, vt, pmf) F(GP(char), p, off) = vt; s = p + (off); F(P8, s, 8) = pmf; F(GP(char), s, 4) = p;

// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=7
// Constructor: owner a, vptr, member at +0x54, four state callbacks (vptr, owner, member-function pointer), id b, and two
// event subscriptions on the owner.
extern "C" char* fn_8012447C(char* p, char* a, int b) {
    char* s;
    F(GP(char), p, 0) = a;
    F(GP(char), p, 4) = lbl_8036AF20;
    fn_80119EA8(p + 0x54);
    CB(0x13c, lbl_8036B048, lbl_80360A84)
    CB(0x14c, lbl_8036B030, lbl_80360A8C)
    CB(0x15c, lbl_8036B030, lbl_80360A94)
    CB(0x16c, lbl_8036B030, lbl_80360A9C)
    F(S32, p, 0x17c) = b;
    fn_8011501C(F(GP(char), p, 0), fn_80182A84, lbl_80360AA4, p, 0);
    fn_8011501C(F(GP(char), p, 0), fn_80182AA8, lbl_80360AB4, p, 0);
    return p;
}
