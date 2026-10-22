#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803D6EAC[];
void fn_80287D5C(void);
int fn_801BAC74(void* p);
void* memset(void* p, int c, unsigned n);
}
// Resets the state: base cleanup, frees the blocks (+0x18, +0x2c) and clears it.
extern "C" void fn_80287C54(void)
{
    fn_80287D5C();
    char* g = (char*)lbl_803D6EAC;
    if (PORT_F(S32, g, 0x18)) fn_801BAC74(PORT_F(char*, g, 0x18));
    if (PORT_F(S32, g, 0x2c)) fn_801BAC74(PORT_F(char*, g, 0x2c));
    memset(g, 0, 0x38);
}
