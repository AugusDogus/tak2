#include "port/types.h"
// Clears the fields; returns the object.
struct S { S32 a, b, c; S8 d; char pad[11]; S32 e; };
extern "C" S* fn_80280F04(S* s)
{
    s->a = 0;
    s->b = 0;
    s->c = 0;
    s->d = 0;
    s->e = 0;
    return s;
}
