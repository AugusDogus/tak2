#include "port/types.h"
extern "C" int AnimScript__LoadThread(void* o, int which, int a, int kind, int z);
// Starts the entry a on channel 3; when that succeeds and flag is set, marks the object's state byte (bit 0).
extern "C" int AnimScript__LoadActorThread(char* o, int a, int flag)
{
    int r = AnimScript__LoadThread(o, 3, a, 0x25, 1);
    if (r && flag) PORT_F(U8, PORT_F(char*, o, 0xfc), 4) |= 1;
    return r;
}
