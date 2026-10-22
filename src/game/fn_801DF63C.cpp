#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB564(void* o, int ch, int v);
}
// Sets the channel to the word at +0x104 of the entry's data block.
extern "C" void fn_801DF63C(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    fn_802AB564(o, ch, PORT_F(S32, PORT_F(char*, e, 0x80), 0x104));
}
