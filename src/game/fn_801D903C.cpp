#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
int fn_802AB650(void* o, int ch);
void fn_80284458(char* e, int flag);
}
// Calls fn_80284458 on the entry with the channel value as a flag.
extern "C" void fn_801D903C(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 1);
    int flag = fn_802AB650(o, ch) != 0;
    fn_80284458(e, flag);
}
