#include "port/types.h"
extern "C" int fn_80236D7C(unsigned char i);
// Releases the callback slot held at +0x10.
extern "C" int fn_80235DD4(char* o)
{
    return fn_80236D7C(PORT_F(unsigned char, o, 0x10));
}
