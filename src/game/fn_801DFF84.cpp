#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_8023B8C8(char* e, int v, int a, int b, int c);
}
// Calls fn_8023B8C8 on the entry (stop = 1) with the channel value (16 bits) and flag 1.
extern "C" void fn_801DFF84(char* o, int ch)
{
    int v = fn_802AB650(o, ch);
    char* e = fn_801D5FBC(o, ch, 1);
    if (e) fn_8023B8C8(e, v & 0xffff, 1, 0, 0);
}
