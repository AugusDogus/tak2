#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x38]; GP(char) free; };
extern "C" { extern S lbl_803D6A08; }
extern "C" char* fn_8029B6B0(void)
{
    S* s = &lbl_803D6A08;
    char* p = s->free;
    char* r;
    if (!p) r = 0;
    else {
        s->free = *(GP(char)*)p;
        r = p + 0x98;
    }
    return r;
}
