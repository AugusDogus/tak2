#include "port/types.h"
struct O { char pad[0xaacc]; S32 a; unsigned char b, c, d; };
extern "C" void fn_802CED24(O* o, int a, int b, int c, int d)
{
    o->a = a;
    o->b = b;
    o->c = c;
    o->d = d;
}
