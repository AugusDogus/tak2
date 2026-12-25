#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushInt(void* o, int ch, int v);
}
// Sets the channel to a field of the record at +0xf0 of the entry's data block.
extern "C" void GetOtherActorActionNoSubAction(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    char* rec = PORT_F(char*, PORT_F(char*, e, 0x80), 0xf0);
    ts_PushInt(o, ch, PORT_F(S16, rec, 0xa) & 0xff00);
}
