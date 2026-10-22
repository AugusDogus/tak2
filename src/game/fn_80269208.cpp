#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_80268964(void* n);
// Applies the step to every node of the list at +0x48 (linked by +0x50).
extern "C" void fn_80269208(char* o)
{
    char* n = PORT_F(char*, o, 0x48);
    if (n) do {
        fn_80268964(n);
        n = PORT_F(char*, n, 0x50);
    } while (n);
}
