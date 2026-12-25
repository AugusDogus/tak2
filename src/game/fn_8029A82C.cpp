#include "port/types.h"
#include "game/vtab.h"
struct Obj { char a[4]; S32 v4; };
extern "C" {
extern char lbl_803D6A18[], lbl_803D6A0C[];
Obj* fn_8029ABE0(unsigned h);
void fn_8029C638(void* o);
void SList__Remove(void* l, void* p);
void SList__PushFront(void* l, void* p);
}
extern "C" void fn_8029A82C(unsigned h)
{
    Obj* o = fn_8029ABE0(h);
    if (o) {
        fn_8029C638(o);
        o->v4 = 0;
        SList__Remove(lbl_803D6A18, o);
        SList__PushFront(lbl_803D6A0C, o);
    }
}
