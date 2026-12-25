#include "port/types.h"
struct G { char pad[0x54]; S32 a, b; };
extern "C" G gScreenWidth;
// Set the two words at gScreenWidth + 0x54 / + 0x58.
extern "C" void fn_802B3720(int a, int b)
{
    gScreenWidth.a = a;
    gScreenWidth.b = b;
}
