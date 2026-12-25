#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void MIXReleaseChannel(void* o);
void AXFreeVoice(void* o);
}
// Tears the object down and clears the handle (+8) of its member (+0x14).
extern "C" void fn_80262420(char* o)
{
    char* m = PORT_F(char*, o, 0x14);
    MIXReleaseChannel(o);
    AXFreeVoice(o);
    PORT_F(S32, m, 8) = 0;
}
