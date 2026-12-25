#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
void ts_StartScript(void* o, int ch, int v, int flag);
}
// Passes the channel value shifted into the high half-word (<< 8 of its low byte) and a flag to ts_StartScript.
extern "C" void JumpToEntryPoint(char* o, int ch)
{
    int flag = ts_PopInt(o, ch) != 0;
    int v = ts_PopInt(o, ch);
    ts_StartScript(o, ch, (v & 0xff) << 8, flag);
}
