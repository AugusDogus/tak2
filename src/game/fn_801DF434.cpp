#include "port/types.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
int ts_PopInt(void* o, int ch);
void Script__SetStringVariable(void* o, int ch, char* name, int v);
}
// Passes the name argument and a channel integer to Script__SetStringVariable.
extern "C" void DeRefString(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    int v = ts_PopInt(o, ch);
    Script__SetStringVariable(o, ch, name, v);
}
