#include "port/types.h"
// Clears the fields; returns the object.
struct S { S32 a, b, c; S8 d; char pad[11]; S32 e; };
static inline S* Init(S* s)
{
    int z = 0;
    s->e = z;
    s->a = z;
    s->b = z;
    s->c = z;
    s->d = z;
    return s;
}
extern "C" S* fn_80280F04(S* s) { return Init(s); }
