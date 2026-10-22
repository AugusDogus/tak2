// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
// Entry i of the table at +0x78 when flagged (bit 2 of the halfword at +2); otherwise the value itself for i == 0.
extern "C" int fn_80276090(char* o, int i)
{
    if (PORT_F(U16, o, 2) & 4) return PORT_F(S32*, o, 0x78)[i];
    if (i == 0) return PORT_F(S32, o, 0x78);
    return 0;
}
