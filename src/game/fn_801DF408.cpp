#include "port/types.h"
extern "C" void fn_802AB564(void* o, int ch, int v);
// Sets the channel to the high byte (masked 0xff00) of the 16-bit field (+0xa) of the record at +0xf0.
extern "C" void fn_801DF408(char* o, int ch)
{
    fn_802AB564(o, ch, PORT_F(S16, PORT_F(char*, o, 0xf0), 0xa) & 0xff00);
}
