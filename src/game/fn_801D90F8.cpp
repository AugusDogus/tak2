#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the three floats the entry's vector pointer (+0x15c) points to.
extern "C" void fn_801D90F8(char* o, int ch)
{
    char* p = fn_801D5FBC(o, ch, 0) + 0x138;
    fn_802AB5A4(o, ch, PORT_F(F32, PORT_F(char*, p, 0x24), 0));
    fn_802AB5A4(o, ch, PORT_F(F32, PORT_F(char*, p, 0x24), 4));
    fn_802AB5A4(o, ch, PORT_F(F32, PORT_F(char*, p, 0x24), 8));
}
