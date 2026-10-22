#include "port/types.h"
extern "C" void fn_80250BD4(void* o, int v);
// Detaches the child at +0x57c and clears the related fields.
extern "C" void fn_801E5CE4(char* o)
{
    char* c = PORT_F(char*, o, 0x57c);
    if (c) {
        int z = 0;
        PORT_F(S32, c, 0x578) = z;
        PORT_F(S32, o, 0x57c) = z;
        fn_80250BD4(o, 0);
PORT_F(S32, o, 0x374) = z;
        PORT_F(S32, o, 0x28) = z;
        PORT_F(S32, o, 0x378) = z;
    }
}
