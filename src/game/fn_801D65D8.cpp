#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
int fn_8023B8C8(char* p, int a, int b, int c, int d);
}
// As fn_801D653C with flags 1 / 0.
extern "C" int fn_801D65D8(char* o, int ch)
{
    int a = fn_802AB650(o, ch);
    int b = fn_802AB650(o, ch);
    return fn_8023B8C8(PORT_F(char*, o, 0xc8), b & 0xffff, 1, 0, a);
}
