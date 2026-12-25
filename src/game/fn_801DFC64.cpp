#include "port/types.h"
extern "C" {
char* ts_PopInt(void* o, int ch);
char* fn_801D5A28(const char* name);
void ts_PushInt(void* o, int ch, char* v);
}
// Sets the channel to the global object named by the object (in the channel)'s name (+0x94, +0x20); 0 when there is none.
extern "C" void GetEnvActorFromInstanceIfExists(char* o, int ch)
{
    char* p = ts_PopInt(o, ch);
    char* r = 0;
    if (p) r = fn_801D5A28(PORT_F(char*, p, 0x94) + 0x20);
    ts_PushInt(o, ch, r);
}
