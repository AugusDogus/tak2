#include "port/types.h"
extern "C" {
int fn_801F8B64(char* g);
int fn_801FC19C(char* t);
void ts_PushInt(void* o, int ch, int v);
}
// Refreshes the owner's block and sets the channel to the state fn_801FC19C reports for its target (+0x584).
extern "C" void Mover__CheckForCliff(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    fn_801F8B64(g);
    int r = fn_801FC19C(PORT_F(char*, g, 0x584));
    ts_PushInt(o, ch, r);
}
