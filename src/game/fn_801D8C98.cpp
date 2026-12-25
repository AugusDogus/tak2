#include "port/types.h"
#include "game/vtab.h"
extern "C" int ts_PopInt(void* o, int ch);
struct Blk { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS5(e) virtual void SetFlag(int v); };   // slot 37
// Calls slot 37 of the owner's block with the channel value as a flag.
extern "C" void Protagonist__EnableOBBChildList(char* o, int ch)
{
    int flag = ts_PopInt(o, ch) != 0;
    PORT_F(Blk*, o, 0xc8)->SetFlag(flag);
}
