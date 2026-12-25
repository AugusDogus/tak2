#include "port/types.h"
extern "C" float ts_PopFloat(void* o, int ch);
// Sets the owner's float (+0x43c) from the channel.
extern "C" void Floater__SetPathAccelerationMaximum(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    PORT_F(F32, g, 0x43c) = ts_PopFloat(o, ch);
}
