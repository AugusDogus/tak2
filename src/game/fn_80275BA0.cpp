#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803D53F4[];
extern char lbl_803831D4[];
U16* fn_80274F60(int kind, const char* s, int a, int b);
}
// Size of the table (entries * 4) rounded up to 16.
extern "C" int fn_80275BA0(void)
{
    int n = 0; U16* r = fn_80274F60(0x60, lbl_803831D4, lbl_803D53F4[0], 0);
    
    if (r) n = *r << 2;
    return n + (((n ^ 15) + 1) & 15);
}
