#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_80246434(void* n, int);
// Forwards the node at +0x184, or 2 when there is none.
extern "C" int fn_80250BD4(char* o, int pa4)
{
    char* n = PORT_F(char*, o, 0x184);
    int r;
    if (n) r = fn_80246434(n, pa4);
    else r = 2;
    return r;
}
