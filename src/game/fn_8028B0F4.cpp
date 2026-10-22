#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
extern "C" { extern V lbl_803D6254[2]; }
extern "C" void fn_8028B0F4(void)
{
    lbl_803D6254[1] = lbl_803D6254[0];
}
