#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
void CSimple_UpdateCollisionMask(char* g);
}
// Stores the channel value in the owner's block (+0x1f8) and runs CSimple_UpdateCollisionMask on it.
extern "C" void Simple__SetCollisionParticipating(char* o, int ch)
{
    int v = ts_PopInt(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    PORT_F(S32, g, 0x1f8) = v;
    CSimple_UpdateCollisionMask(g);
}
