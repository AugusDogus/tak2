#include "port/types.h"
extern "C" {
void AnimScript__SetLabelAddress(void* o, int which, int z);
void ts_Advance(void* o, int which, int z);
}
// Marks the object's state byte (bit 1) and resets channel 3.
extern "C" void AnimScript__RunActorThread(char* o)
{
    PORT_F(U8, PORT_F(char*, o, 0xfc), 4) |= 2;
    AnimScript__SetLabelAddress(o, 3, 0);
    ts_Advance(o, 3, 1);
}
