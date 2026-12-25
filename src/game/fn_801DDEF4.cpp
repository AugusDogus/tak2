#include "port/types.h"
extern "C" {
int fn_801FA078(char* t);
void ts_PushInt(void* o, int ch, int v);
}
// Sets the channel to the state fn_801FA078 reports for the owner's target (+0x584).
extern "C" void Mover__Navigate(char* o, int ch)
{
    int r = fn_801FA078(PORT_F(char*, PORT_F(char*, o, 0xc8), 0x584));
    ts_PushInt(o, ch, r);
}
