#include "port/types.h"
extern "C" int lbl_803A93B8[];
extern "C" void fn_802B3F94(int on)
{
    if (on) lbl_803A93B8[0] = 3;
    else lbl_803A93B8[0] = 2;
}
