#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_802684C0(void* n);
// Counts the active nodes of the list at +0x48 (linked by +0x50).
extern "C" int SoundGroup__CountActiveChannels(char* o)
{
    char* n = PORT_F(char*, o, 0x48);
    int c = 0;
    if (n) do {
        if (fn_802684C0(n)) c++;
        n = PORT_F(char*, n, 0x50);
    } while (n);
    return c;
}
