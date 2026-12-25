#include "port/types.h"
extern "C" int ts_PopInt(void* o, int ch);
// Sets the flag (+0xa0) of the owner's target (+0x584) from the channel value (!= 0).
extern "C" void Mover__SetNavigateCliffCheck(char* o, int ch)
{
    int v = ts_PopInt(o, ch) != 0;
    char* t = PORT_F(char*, PORT_F(char*, o, 0xc8), 0x584);
    if (t) PORT_F(S32, t, 0xa0) = v;
}
