// ppcdiff-run: PPC_RET=fn_8023DF34=0 PPC_POKE=a1+0x3c=0x81000000,0x81000010=0,0x80405BD0=1,a2+0x10=1
// ppcdiff-run: PPC_RET=fn_8023DF34=0 PPC_POKE=a1+0x3c=0,0x80405BD0=1,a2+0x10=2
// ppcdiff-run: PPC_RET=fn_8023DF34=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
extern "C" {
extern S32 lbl_80405BD0;
int fn_8023DF34(void* n, void* p);
}
// Finds the node (list at +0x3c, linked by +0x10) that accepts the entry, else assigns it to the group chosen by the entry's flags.
extern "C" void fn_80246D68(char* o, char* p)
{
    PORT_F(S32, p, 0x184) = 0;
    char* n = PORT_F(char*, o, 0x3c);
    for (; n; n = PORT_F(char*, n, 0x10)) {
        if (fn_8023DF34(n, p)) return;
    }
    int g = 1;
    if (!(PORT_F(S32, p, 0x10) & lbl_80405BD0)) g = 0;
    if (g) fn_8023DF34(o + 0x30, p);
    else fn_8023DF34(o + 0x24, p);
}
