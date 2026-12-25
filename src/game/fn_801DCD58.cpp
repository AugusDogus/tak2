#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushInt(void* o, int ch, int v);
}
// Sets the channel to 1 when either of the entry's sub-object words (+0x40c: +0x78, +0x7c) is set.
extern "C" void Floater__PtrIsPathComplete(char* o, int ch)
{
    char* s = ts_PopActor(o, ch, 0) + 0x40c;
    int r = 0;
    if (PORT_F(S32, s, 0x7c) || PORT_F(S32, s, 0x78)) r = 1;
    ts_PushInt(o, ch, r);
}
