#include "port/types.h"
// Sets +0x178 on every node under the root.
extern "C" int BoneChainSet__SetExternalForceScale(char* o, float f)
{
    char* n = PORT_F(char*, o, 0);
    if (n) do {
        PORT_F(F32, n, 0x178) = f;
        if (PORT_F(S32, n, 0)) n = PORT_F(char*, n, 0);
        else n = PORT_F(char*, n, 0x17c);
    } while (n);
}
