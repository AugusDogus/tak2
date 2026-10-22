#include "port/types.h"
extern "C" void fn_802AB564(void* o, int ch, int v);
// Sets the channel to the byte (+0xb) of the record at +0xf0.
extern "C" void fn_801DF3E0(char* o, int ch)
{
    fn_802AB564(o, ch, PORT_F(U8, PORT_F(char*, o, 0xf0), 0xb));
}
