#include "port/types.h"
#include "game/vtab.h"
extern "C" void AXSetVoiceState(void* h, int v);
// Disables the handle (+8 of the record at +0x1c); returns 1.
extern "C" int fn_80262554(char* o)
{
    char* h = PORT_F(char*, PORT_F(char*, o, 0x1c), 8);
    if (h) AXSetVoiceState(h, 0);
    return 1;
}
