#include "port/types.h"
extern "C" void ts_PushInt(void* o, int ch, int v);
// Sets the channel to the byte (+0xb) of the record at +0xf0.
extern "C" void GetSubAction(char* o, int ch)
{
    ts_PushInt(o, ch, PORT_F(U8, PORT_F(char*, o, 0xf0), 0xb));
}
