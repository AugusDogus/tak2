#include "port/types.h"
// Sets +0x184 on every node under the root.
extern "C" void BoneChainSet__SetUpdateMode(char* o, int v)
{
    char* n = PORT_F(char*, o, 0);
    if (n) do {
        PORT_F(S32, n, 0x184) = v;
        if (PORT_F(S32, n, 0)) n = PORT_F(char*, n, 0);
        else n = PORT_F(char*, n, 0x17c);
    } while (n);
}
