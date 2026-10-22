#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802AB650(void* o, int ch);
void fn_8020B5C8(void* g, int flag);
void fn_80252418(void* g);
void fn_802523D0(void* g);
}
struct Blk { char d[0x30]; VS8(a) VS3(b) virtual void SetOn(int v); };   // slot 11
// Switches the owner's block on or off (channel value as flag).
extern "C" void fn_801D916C(char* o, int ch)
{
    int flag = 1;
    if (fn_802AB650(o, ch) == 0) flag = 0;
    Blk* g = PORT_F(Blk*, o, 0xc8);
    g->SetOn(flag);
    fn_8020B5C8(g, flag);
    if (flag) fn_80252418(g);
    else fn_802523D0(g);
}
