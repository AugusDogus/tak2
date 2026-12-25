#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
int CActor_StartAnimation(char* p, int a, int b, int c, int d);
}
// As Actor__StartSecondaryAnimation with flags 1 / 0.
extern "C" int Actor__ForceSecondaryAnimation(char* o, int ch)
{
    int a = ts_PopInt(o, ch);
    int b = ts_PopInt(o, ch);
    return CActor_StartAnimation(PORT_F(char*, o, 0xc8), b & 0xffff, 1, 0, a);
}
