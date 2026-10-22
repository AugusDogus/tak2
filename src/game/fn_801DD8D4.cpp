#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
int fn_802AB650(void* o, int ch);
}
// Sets the entry's flag (+0x504) from the channel value (!= 0).
extern "C" void fn_801DD8D4(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    int v = fn_802AB650(o, ch) != 0;
    PORT_F(S32, e, 0x504) = v;
}
