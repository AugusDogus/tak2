// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                 // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
void fn_8013DBD8(char*, char*, U32);      // base component constructor
void fn_8011501C(char*, void (*)(), const char*, char*, int);    // register a named callback on the player
void fn_801826C8(), fn_801826EC(), fn_80182710(), fn_80182734(), fn_80182758();   // sheep script callbacks
extern char lbl_8036DA80[];               // vtable of this component
extern char lbl_8036DB78[];               // vtable of the event handlers
extern Pmf lbl_80362EB0[], lbl_80362EB8[];
extern const char lbl_80362EC0[];         // "MoveSheepToTarget"
extern const char lbl_80362ED4[];         // "MoveSheepFromTarget"
extern const char lbl_80362EE8[];         // "SheepIsOn"
extern const char lbl_80362EF4[];         // "SheepIsOff"
extern const char lbl_80362F00[];         // "SheepWearShrinkDave"
}
struct Handler { GP(char) vt; GP(char) self; Pmf method; };
static inline void Bind(Handler* h, char* vt, char* self, const Pmf* m) { Pmf t = *m; h->vt = vt; h->method = t; h->self = self; }
// Equivalent (handler-bind family): same instruction count, register numbering / scheduling differ.
// Constructor of the sheep component (owner, id): base component, vtable, two event handlers (+0x110, +0x120),
// the five sheep script callbacks registered on the owner, and +0x134 / +0x13c cleared.
extern "C" char* fn_8014100C(char* s, char* owner, U32 id)
{
    fn_8013DBD8(s, owner, id);
    Bind((Handler*)(s + 0x110), lbl_8036DB78, s, lbl_80362EB0);
    F(GP(char), s, 4) = lbl_8036DA80;
    Bind((Handler*)(s + 0x120), lbl_8036DB78, s, lbl_80362EB8);
    F(S32, s, 0x134) = 0;
    fn_8011501C(F(GP(char), s, 0), fn_801826C8, lbl_80362EC0, s, 0);
    fn_8011501C(F(GP(char), s, 0), fn_801826EC, lbl_80362ED4, s, 0);
    fn_8011501C(F(GP(char), s, 0), fn_80182710, lbl_80362EE8, s, 0);
    fn_8011501C(F(GP(char), s, 0), fn_80182734, lbl_80362EF4, s, 0);
    fn_8011501C(F(GP(char), s, 0), fn_80182758, lbl_80362F00, s, 0);
    F(S32, s, 0x13c) = 0;
    return s;
}
