#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
void CActor__SelectModelSlot(char* g, int blk, int v);
}
// Passes the channel value and the owner's data block to CActor__SelectModelSlot.
extern "C" void Actor__SwitchModelGeometry(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    int v = ts_PopInt(o, ch);
    CActor__SelectModelSlot(g, PORT_F(S32, g, 0x80), v);
}
