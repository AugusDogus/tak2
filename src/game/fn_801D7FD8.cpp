#include "port/types.h"
extern "C" int ts_PopInt(void* o, int ch);
// ORs the channel value into the owner's flag word (+0x10 of its block).
extern "C" void Actor__SetActorCategory(char* o, int ch)
{
    int v = ts_PopInt(o, ch);
    char* b = PORT_F(char*, o, 0xc8);
    PORT_F(U32, b, 0x10) = PORT_F(U32, b, 0x10) | v;
}
