#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
// Unpack 0xAABBGGRR.
extern "C" void fn_802B209C(Color* c, unsigned v)
{
    c->r = (unsigned char)(v & 0xff);
    c->g = (unsigned char)((v & 0xff00) >> 8);
    c->b = (unsigned char)((v & 0xff0000) >> 16);
    c->a = (unsigned char)((v & 0xff000000) >> 24);
}
