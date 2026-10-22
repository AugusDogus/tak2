#include "port/types.h"
struct L { S32 a, b, c; };
extern "C" void fn_801BBAB8(L* l, int v) {
    l->a = 0;
    l->c = 0;
    l->b = v;
}
