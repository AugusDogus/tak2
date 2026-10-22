#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
void fn_8020B34C(char* g);
}
// Stores the channel value in the owner's block (+0x1f8) and runs fn_8020B34C on it.
extern "C" void fn_801DB110(char* o, int ch)
{
    int v = fn_802AB650(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    PORT_F(S32, g, 0x1f8) = v;
    fn_8020B34C(g);
}
