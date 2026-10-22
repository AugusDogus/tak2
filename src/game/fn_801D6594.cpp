#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
int fn_8023B8C8(char* p, int a, int b, int c, int d);
}
// As fn_801D64F8 with flag b = 1.
extern "C" int fn_801D6594(char* o, int ch)
{
    int v = fn_802AB650(o, ch) & 0xffff;
    return fn_8023B8C8(PORT_F(char*, o, 0xc8), v, 1, 0, 0);
}
