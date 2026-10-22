#include "port/types.h"
extern "C" {
void fn_801F8B64(char* g);
int fn_801FC19C(char* t);
void fn_802AB564(void* o, int ch, int v);
}
// Refreshes the owner's block and sets the channel to the state fn_801FC19C reports for its target (+0x584).
extern "C" void fn_801DE128(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    fn_801F8B64(g);
    int r = fn_801FC19C(PORT_F(char*, g, 0x584));
    fn_802AB564(o, ch, r);
}
