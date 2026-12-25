#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803DAF40[];
void SList__Remove(void* l, void* p);
void fn_802B7224(void* p, int a);
}
extern "C" void fn_802B807C(void* o)
{
    if (o) {
        SList__Remove(lbl_803DAF40, o);
        fn_802B7224(o, 3);
    }
}
