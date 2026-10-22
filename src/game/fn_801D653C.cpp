#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
int fn_8023B8C8(char* p, int a, int b, int c, int d);
}
// Calls fn_8023B8C8 with the second channel value (16 bits), flags 1 / 1 and the first value.
extern "C" int fn_801D653C(char* o, int ch)
{
    int a = fn_802AB650(o, ch);
    int b = fn_802AB650(o, ch);
    return fn_8023B8C8(PORT_F(char*, o, 0xc8), b & 0xffff, 1, 1, a);
}
