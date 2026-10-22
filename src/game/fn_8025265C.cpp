// ppcdiff-coverage: the uncovered instructions are the walk quirk (n ? n->next : head) fallback, dead inside the loop where n != 0
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern GP(char) lbl_80405778; }
// True when the id is in the list at +0x2c of the global (walk quirk kept).
extern "C" int fn_8025265C(int id)
{
    char* g = lbl_80405778;
    char* n = PORT_F(char*, g, 0x2c);
    while (n) {
        if (id == PORT_F(S32, n, 0)) return 1;
        if (n) n = PORT_F(char*, n, 0x14);
        else n = PORT_F(char*, g, 0x2c);
    }
    return 0;
}
