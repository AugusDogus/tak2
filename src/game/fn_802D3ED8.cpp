#include "port/types.h"
struct W { char pad[0x118]; S32 v; unsigned char a, b, c; };
extern "C" void fn_802D3ED8(W* w, int v, unsigned char a, unsigned char b, unsigned char c)
{
    w->v = v;
    w->a = a;
    w->b = b;
    w->c = c;
}
