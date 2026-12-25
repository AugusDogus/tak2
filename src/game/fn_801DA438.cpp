#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
}
// Sets the entry's float (+0x3d4) from the channel.
extern "C" void Simple__ActorAlignToCarrier(char* o, int ch)
{
    float f = ts_PopFloat(o, ch);
    PORT_F(F32, ts_PopActor(o, ch, 0), 0x3d4) = f;
}
