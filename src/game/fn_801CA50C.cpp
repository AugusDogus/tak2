#include "port/types.h"
// Initialise a bucket set: owner a, user b at +0xa0, empty, range 0x20 / -1.
extern "C" void CEventDispatcher_Init(char* o, int a, int b)
{
    PORT_F(S32, o, 0) = 0;
    PORT_F(S32, o, 0x18) = 0;
    PORT_F(S32, o, 0x1c) = 0;
    PORT_F(S32, o, 8) = a;
    PORT_F(S32, o, 0xc) = 0;
    PORT_F(S32, o, 0x10) = 0x20;
    PORT_F(S32, o, 0x14) = -1;
    PORT_F(S32, o, 0xa0) = b;
}
