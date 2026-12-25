#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushInt(void* o, int ch, int v);
}
// Sets the channel to 1 when the entry's word at +0x250 is set, else 0.
extern "C" void Simple__IsEnvActive(void* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    if (PORT_F(S32, e, 0x250)) ts_PushInt(o, ch, 1);
    else ts_PushInt(o, ch, 0);
}
