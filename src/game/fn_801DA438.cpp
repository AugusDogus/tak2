#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
}
// Sets the entry's float (+0x3d4) from the channel.
extern "C" void fn_801DA438(char* o, int ch)
{
    float f = fn_802AB6B8(o, ch);
    PORT_F(F32, fn_801D5FBC(o, ch, 0), 0x3d4) = f;
}
