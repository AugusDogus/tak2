// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
// True when there is no node at +0x184 or it has neither the flag (+0x1c) nor a child (+0x28).
extern "C" int fn_80250C20(char* o)
{
    char* n = PORT_F(char*, o, 0x184);
    if (n) {
        int b = 0;
        if (!PORT_F(S32, n, 0x1c)) b = PORT_F(S32, n, 0x28) == 0;
        if (!b) return 0;
    }
    return 1;
}
