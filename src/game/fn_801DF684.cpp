#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
int fn_802AFFB4(char* p);
void ts_PushInt(void* o, int ch, int v);
}
// Sets the channel to the result of fn_802AFFB4 for the table at +0x108 of the entry's data block.
extern "C" void GetOtherActorFrame(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    ts_PushInt(o, ch, fn_802AFFB4(PORT_F(char*, e, 0x80) + 0x108));
}
