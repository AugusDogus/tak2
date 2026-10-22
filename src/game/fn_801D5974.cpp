#include "port/types.h"
extern "C" int fn_802A5348(void* o, int which, int a, int kind, int z);
// Starts the entry a on channel 3; when that succeeds and flag is set, marks the object's state byte (bit 0).
extern "C" int fn_801D5974(char* o, int a, int flag)
{
    int r = fn_802A5348(o, 3, a, 0x25, 1);
    if (r && flag) PORT_F(U8, PORT_F(char*, o, 0xfc), 4) |= 1;
    return r;
}
