#include "port/types.h"
extern "C" void ts_PushInt(void* o, int ch, int v);
// Sets channel ch to the default value at +0xc8.
extern "C" void Actor__GetPointer(char* o, int ch)
{
    ts_PushInt(o, ch, PORT_F(S32, o, 0xc8));
}
