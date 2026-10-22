#include "port/types.h"
extern "C" void fn_802AB564(void* o, int ch, char* v);
// Sets the channel to the address of the owner's position (+0x34 of its block).
extern "C" void fn_801DF158(char* o, int ch)
{
    fn_802AB564(o, ch, PORT_F(char*, o, 0xc8) + 0x34);
}
