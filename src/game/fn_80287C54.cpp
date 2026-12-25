#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803D6EAC[];
void fn_80287D5C(void);
int MemFree(void* p);
void* memset(void* p, int c, unsigned n);
}
// Resets the state: base cleanup, frees the blocks (+0x18, +0x2c) and clears it.
extern "C" void WindMgr__Shutdown(void)
{
    fn_80287D5C();
    char* g = (char*)lbl_803D6EAC;
    if (PORT_F(S32, g, 0x18)) MemFree(PORT_F(char*, g, 0x18));
    if (PORT_F(S32, g, 0x2c)) MemFree(PORT_F(char*, g, 0x2c));
    memset(g, 0, 0x38);
}
