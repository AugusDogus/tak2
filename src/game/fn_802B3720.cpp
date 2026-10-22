#include "port/types.h"
struct G { char pad[0x54]; S32 a, b; };
extern "C" G lbl_803A9380;
// Set the two words at lbl_803A9380 + 0x54 / + 0x58.
extern "C" void fn_802B3720(int a, int b)
{
    lbl_803A9380.a = a;
    lbl_803A9380.b = b;
}
