#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
void fn_8023D5A0(char* g, int blk, int v);
}
// Passes the channel value and the owner's data block to fn_8023D5A0.
extern "C" void fn_801D8808(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    int v = fn_802AB650(o, ch);
    fn_8023D5A0(g, PORT_F(S32, g, 0x80), v);
}
