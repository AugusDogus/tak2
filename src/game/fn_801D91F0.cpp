#include "port/types.h"
#include "game/vtab.h"
extern "C" float ts_PopFloat(void* o, int ch);
struct Blk {
    char d[0x30]; VS8(a) VS8(b) VS1(c) virtual int Slot17(); VS2(e) virtual void Slot20();
};
// Sets the owner's block position (+0x34) from three channel floats (z first) and refreshes it.
extern "C" void Simple__SetPos(char* o, int ch)
{
    Blk* g = PORT_F(Blk*, o, 0xc8);
    char* gc = (char*)g;
    F32* pv = (F32*)(gc + 0x34);
    pv[2] = ts_PopFloat(o, ch);
    pv[1] = ts_PopFloat(o, ch);
    PORT_F(F32, gc, 0x34) = ts_PopFloat(o, ch);
    g->Slot20();
    g->Slot17();
}
