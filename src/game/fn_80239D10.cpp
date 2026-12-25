#include "port/types.h"
// Sets +0x188 to 1 on every node under the root (children first).
extern "C" void BoneChainSet__ActivateAll(char* o)
{
    char* n = PORT_F(char*, o, 0);
    if (n) do {
        PORT_F(S32, n, 0x188) = 1;
        if (PORT_F(S32, n, 0)) n = PORT_F(char*, n, 0);
        else n = PORT_F(char*, n, 0x17c);
    } while (n);
}
