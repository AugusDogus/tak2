#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803D61E8[];
void fn_802844B8(void);
int fn_801BAC74(void* p);
void* memset(void* p, int c, unsigned n);
}
// Resets the state: base cleanup, frees the block (+0x18) and clears it.
extern "C" void fn_8028430C(void)
{
    fn_802844B8();
    char* g = (char*)lbl_803D61E8;
    if (PORT_F(S32, g, 0x18)) fn_801BAC74(PORT_F(char*, g, 0x18));
    memset(g, 0, 0x3c);
}
