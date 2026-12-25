#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
void fn_802A4DD8(int v, char* p);
}
// Calls fn_802A4DD8 with the channel value and the table at +0x8c of the owner's data block.
extern "C" void Actor__ControlSwooshConstantAlpha(char* o, int ch)
{
    int v = ts_PopInt(o, ch);
    fn_802A4DD8(v, PORT_F(char*, PORT_F(char*, o, 0xc8), 0x80) + 0x8c);
}
