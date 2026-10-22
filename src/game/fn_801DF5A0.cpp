#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB564(void* o, int ch, int v);
}
// Sets the channel to a field of the record at +0xf0 of the entry's data block.
extern "C" void fn_801DF5A0(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    char* rec = PORT_F(char*, PORT_F(char*, e, 0x80), 0xf0);
    fn_802AB564(o, ch, PORT_F(S16, rec, 0xa) & 0xff00);
}
