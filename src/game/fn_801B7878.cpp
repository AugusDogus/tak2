#include "port/types.h"
struct S { S32 a, b, c, d; };
extern "C" void fn_801B7878(S* s, int x, int y) {
    s->a = 0; s->b = 0; s->c = x; s->d = y;
}
