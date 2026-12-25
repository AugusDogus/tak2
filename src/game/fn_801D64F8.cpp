#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
int CActor_StartAnimation(char* p, int a, int b, int c, int d);
}
// Calls CActor_StartAnimation with the channel value (16 bits) and zeros.
extern "C" int Actor__StartAnimation(char* o, int ch)
{
    int v = ts_PopInt(o, ch) & 0xffff;
    return CActor_StartAnimation(PORT_F(char*, o, 0xc8), v, 0, 0, 0);
}
