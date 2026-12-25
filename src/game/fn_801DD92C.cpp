#include "port/types.h"
extern "C" char* ts_PopActor(void* o, int ch, int stop);
// Stores the entry in the owner's block (+0x588).
extern "C" void Mover__SetIgnoreSupport(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    PORT_F(char*, PORT_F(char*, o, 0xc8), 0x588) = e;
}
