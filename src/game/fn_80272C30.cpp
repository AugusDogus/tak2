#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#include "game/vtab.h"
extern "C" U16* fn_80274F60(int kind, int b, int a, int c);
// Looks up the resource and returns its first halfword (0 when absent).
// kind arrives as a full int and is narrowed here (clrlwi 16)
extern "C" unsigned fn_80272C30(int a, int kind, int b)
{
    U16* p = fn_80274F60((unsigned short)kind, b, a, 0);
    unsigned r;
    if (p) r = *p;
    else r = 0;
    return r;
}
