#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int ts_PopInt(void* o, int ch);
}
struct Ent { char pad[0x30]; VS8(a) VS3(b) virtual void SetOn(int v); };   // slot 11
extern "C" Ent* ts_PopActor(void* o, int ch, int stop);
// Calls the entry's slot 11 with the channel value as a flag.
extern "C" void Actor__Hide(char* o, int ch)
{
    int on = ts_PopInt(o, ch) != 0;
    ts_PopActor(o, ch, 0)->SetOn(on);
}
