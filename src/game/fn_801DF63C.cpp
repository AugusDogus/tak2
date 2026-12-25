#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushInt(void* o, int ch, int v);
}
// Sets the channel to the word at +0x104 of the entry's data block.
extern "C" void GetOtherActorActionFlags(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    ts_PushInt(o, ch, PORT_F(S32, PORT_F(char*, e, 0x80), 0x104));
}
