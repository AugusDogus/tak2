#include "port/types.h"
extern "C" void ts_PushInt(void* o, int ch, int v);
// Sets the channel to the high byte (masked 0xff00) of the 16-bit field (+0xa) of the record at +0xf0.
extern "C" void GetActionNoSubAction(char* o, int ch)
{
    ts_PushInt(o, ch, PORT_F(S16, PORT_F(char*, o, 0xf0), 0xa) & 0xff00);
}
