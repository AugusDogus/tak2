// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
// Sets the flag (+0x28) once; returns whether it was newly set.
struct S { S32 a[10]; S32 f; };
extern "C" int fn_80264B68(S* s)
{
    if (!s->f) { s->f = 1; return 1; }
    return 0;
}
