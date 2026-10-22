#include "port/types.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
int fn_802AB650(void* o, int ch);
void fn_802AB9CC(void* o, int ch, char* name, int v);
}
// Passes the name argument and a channel integer to fn_802AB9CC.
extern "C" void fn_801DF434(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    int v = fn_802AB650(o, ch);
    fn_802AB9CC(o, ch, name, v);
}
