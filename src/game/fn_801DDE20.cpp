#include "port/types.h"
extern "C" int fn_802AB650(void* o, int ch);
// Sets the flag (+0xa0) of the owner's target (+0x584) from the channel value (!= 0).
extern "C" void fn_801DDE20(char* o, int ch)
{
    int v = fn_802AB650(o, ch) != 0;
    char* t = PORT_F(char*, PORT_F(char*, o, 0xc8), 0x584);
    if (t) PORT_F(S32, t, 0xa0) = v;
}
