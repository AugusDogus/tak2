#include "port/types.h"
extern "C" void* memset(void*, int, unsigned);
struct Rgba { U8 r, g, b, a; };
// Debug colour index -> RGBA bytes: 0-7 red, green, blue, cyan, magenta, yellow, white, black;
// 8-15 the same at alpha 0x40; 16 fully transparent.
extern "C" void fn_801BF34C(int c, Rgba* o)
{
    memset(o, 0, 4);
    o->a = 0xff;
    switch (c) {
    case 0: o->r = 0xff; break;
    case 1: o->g = 0xff; break;
    case 2: o->b = 0xff; break;
    case 3: o->b = 0xff; o->g = 0xff; break;
    case 4: o->b = 0xff; o->r = 0xff; break;
    case 5: o->g = 0xff; o->r = 0xff; break;
    case 6: o->r = 0xff; o->g = 0xff; o->b = 0xff; break;
    case 7: o->r = 0; o->g = 0; o->b = 0; break;
    case 8: o->r = 0xff; o->a = 0x40; break;
    case 9: o->g = 0xff; o->a = 0x40; break;
    case 10: o->b = 0xff; o->a = 0x40; break;
    case 11: o->b = 0xff; o->g = 0xff; o->a = 0x40; break;
    case 12: o->b = 0xff; o->r = 0xff; o->a = 0x40; break;
    case 13: o->g = 0xff; o->r = 0xff; o->a = 0x40; break;
    case 14: o->r = 0xff; o->g = 0xff; o->b = 0xff; o->a = 0x40; break;
    case 15: o->r = 0; o->g = 0; o->b = 0; o->a = 0x40; break;
    case 16: o->r = 0; o->g = 0; o->b = 0; o->a = 0; break;
    }
}
