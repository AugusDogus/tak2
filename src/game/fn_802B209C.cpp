#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
extern "C" void fn_802B209C(Color* c, unsigned v)
{
    unsigned char a = v >> 24, b = v >> 16, g = v >> 8, r = v;
    c->r = r; c->g = g; c->b = b; c->a = a;
}
