#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_802AB650(void* o, int ch);
struct Blk { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS5(e) virtual void SetFlag(int v); };   // slot 37
// Calls slot 37 of the owner's block with the channel value as a flag.
extern "C" void fn_801D8C98(char* o, int ch)
{
    int flag = fn_802AB650(o, ch) != 0;
    PORT_F(Blk*, o, 0xc8)->SetFlag(flag);
}
