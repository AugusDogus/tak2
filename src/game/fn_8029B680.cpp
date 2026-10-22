#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x10]; GP(S32) f10; char b[0x24]; GP(S32) f38; };
extern "C" {
extern S lbl_803D6A08;
char* fn_8029B6B0(void);
}
extern "C" char* fn_8029B680(void)
{
    S* s = &lbl_803D6A08;
    s->f38 = s->f10;
    return fn_8029B6B0();
}
