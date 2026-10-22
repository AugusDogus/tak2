#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802AB650(void* o, int ch);
}
struct Ent { char pad[0x30]; VS8(a) VS3(b) virtual void SetOn(int v); };   // slot 11
extern "C" Ent* fn_801D5FBC(void* o, int ch, int stop);
// Calls the entry's slot 11 with the channel value as a flag.
extern "C" void fn_801D67B8(char* o, int ch)
{
    int on = fn_802AB650(o, ch) != 0;
    fn_801D5FBC(o, ch, 0)->SetOn(on);
}
