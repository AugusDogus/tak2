#include "port/types.h"
struct V3 { S32 x, y, z; };
// Copies the vector at +0xf4 to +0xe8 and sets the flag at +0x100.
extern "C" void fn_8023C9FC(char* o)
{
    PORT_F(V3, o, 0xe8) = PORT_F(V3, o, 0xf4);
    PORT_F(S32, o, 0x100) = 1;
}
