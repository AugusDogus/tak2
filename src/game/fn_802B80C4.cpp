// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xc]; S32 n; };
extern "C" void fn_802B80C4(O* o)
{
    int n = o->n;
    if (n <= 0) return;
    do {} while (--n);
}
