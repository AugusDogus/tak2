#include "port/types.h"
extern "C" {
void* fn_801BB8D8(unsigned n);   // operator new
char* fn_801F9DC8(void* mem, void* owner);
}
// Creates the helper object at +0x584 on first use; returns whether it exists.
extern "C" int fn_801F8B64(char* o)
{
    if (!PORT_F(S32, o, 0x584)) PORT_F(char*, o, 0x584) = fn_801F9DC8(fn_801BB8D8(0xa4), o);
    int r = 1;
    if (!PORT_F(S32, o, 0x584)) r = 0;
    return r;
}
