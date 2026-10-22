#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern GP(char) lbl_803D6EE0[]; }
extern "C" char* fn_8028A884(void)
{
    char* r = lbl_803D6EE0[0];
    if (r) return r + 0x18;
    return 0;
}
