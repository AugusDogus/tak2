#include "port/types.h"
extern "C" {
void fn_802A5998(void* o, int which, int z);
void fn_802A5A0C(void* o, int which, int z);
}
// Marks the object's state byte (bit 1) and resets channel 3.
extern "C" void fn_801D59D4(char* o)
{
    PORT_F(U8, PORT_F(char*, o, 0xfc), 4) |= 2;
    fn_802A5998(o, 3, 0);
    fn_802A5A0C(o, 3, 1);
}
