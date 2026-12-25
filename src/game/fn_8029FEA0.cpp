#include "port/types.h"
struct G { char pad[0x48]; GP(void) p48; S32 i4c; };
extern "C" {
extern G lbl_803D6F84;
int MemFree(void*);
}
extern "C" void fn_8029FEA0(void)
{
    G* g = &lbl_803D6F84;
    if (g->p48) {
        MemFree(g->p48);
        g->p48 = 0;
    }
    g->i4c = 0;
}
