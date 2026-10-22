#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* a, int b, int c);
void fn_80239CBC(char* w);
}
// Calls fn_80239CBC on the widget at +0xa0 of the looked-up object.
extern "C" void fn_801E160C(char* o, int ch)
{
    char* p = fn_801D5FBC(o, ch, 0);
    char* w = PORT_F(char*, p, 0xa0);
    if (w) fn_80239CBC(w);
}
