// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
struct O { char a[0xc]; S32 n; };
extern "C" void fn_802B80C4(O* o)
{
    for (int i = 0; i < o->n; i++) {}
}
