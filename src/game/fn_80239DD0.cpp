#include "port/types.h"
// Sets +0x180 on every node under the root.
extern "C" void BoneChainSet__SetTimeScale(char* o, float f)
{
    char* n = PORT_F(char*, o, 0);
    if (n) do {
        PORT_F(F32, n, 0x180) = f;
        if (PORT_F(S32, n, 0)) n = PORT_F(char*, n, 0);
        else n = PORT_F(char*, n, 0x17c);
    } while (n);
}
