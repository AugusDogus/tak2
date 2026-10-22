#include "port/types.h"
extern "C" {
int fn_802AF19C(void* p, unsigned char* out, int a);
int fn_802AD9D8(void* p, int v);
}
// Looks up the byte and, when found, queries with it; else 0.
extern "C" int fn_8023B9F8(char* o, int a)
{
    unsigned char t = 0;
    int r;
    if (fn_802AF19C(PORT_F(char*, PORT_F(char*, o, 0x80), 0xc), &t, a)) r = fn_802AD9D8(PORT_F(char*, PORT_F(char*, o, 0x80), 0xc), t);
    else r = 0;
    return r;
}
