#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_8020B34C(char* e);
}
// Records the flag (channel value != 0) and the pending marker in the entry, then runs fn_8020B34C on it.
extern "C" void fn_801DAC0C(char* o, int ch)
{
    int flag = fn_802AB650(o, ch) != 0;
    char* e = fn_801D5FBC(o, ch, 0);
    PORT_F(S32, e, 0x250) = flag;
    PORT_F(S32, e, 0x24c) = 1;
    fn_8020B34C(e);
}
