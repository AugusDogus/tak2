#include "port/types.h"
extern "C" void fn_8024929C(void* n);
// Visits every node (children first) under the root pointer.
extern "C" void BoneChainSet__SetupAll(char* o)
{
    char* n = PORT_F(char*, o, 0);
    while (n) {
        fn_8024929C(n);
        if (PORT_F(S32, n, 0)) n = PORT_F(char*, n, 0);
        else n = PORT_F(char*, n, 0x17c);
    }
}
