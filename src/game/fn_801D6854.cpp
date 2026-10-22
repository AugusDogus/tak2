#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB564(void* o, int ch, int v);
}
// Sets channel ch to bit 0 of the flags word of the entry's data block.
extern "C" void fn_801D6854(char* o, int ch)
{
    char* p = fn_801D5FBC(o, ch, 0);
    char* b = PORT_F(char*, p, 0x80);
    fn_802AB564(o, ch, PORT_F(U16, b, 2) & 1);
}
