#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
int CActor_StartAnimation(char* p, int a, int b, int c, int d);
}
// Calls CActor_StartAnimation with the second channel value (16 bits), flags 1 / 1 and the first value.
extern "C" int Actor__StartSecondaryAnimation(char* o, int ch)
{
    int a = ts_PopInt(o, ch);
    int b = ts_PopInt(o, ch);
    return CActor_StartAnimation(PORT_F(char*, o, 0xc8), b & 0xffff, 1, 1, a);
}
