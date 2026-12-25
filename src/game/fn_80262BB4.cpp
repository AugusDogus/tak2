#include "port/types.h"
#include "game/vtab.h"
extern "C" int SoundChannel__Resume(void* n);
// Applies the step to every node of the list at +0x54 (linked by +0x2c); returns 1.
extern "C" int fn_80262BB4(char* o)
{
    char* n = PORT_F(char*, o, 0x54);
    if (n) do {
        SoundChannel__Resume(n);
        n = PORT_F(char*, n, 0x2c);
    } while (n);
    return 1;
}
