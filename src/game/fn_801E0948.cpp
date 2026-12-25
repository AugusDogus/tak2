#include "port/types.h"
extern "C" {
char* ts_PopInt(void* o, int ch);
void ts_PushInt(void* o, int ch, char* v);
}
// Sets the channel to the address 4 bytes into the object the channel points to.
extern "C" void IncDataPtr(char* o, int ch)
{
    ts_PushInt(o, ch, ts_PopInt(o, ch) + 4);
}
