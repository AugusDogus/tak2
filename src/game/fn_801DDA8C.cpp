#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
}
// Sets the entry's float (+0x534) from the channel.
extern "C" void fn_801DDA8C(char* o, int ch)
{
    float f = fn_802AB6B8(o, ch);
    PORT_F(F32, fn_801D5FBC(o, ch, 0), 0x534) = f;
}
