#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
float ts_PopFloat(void* o, int ch);
}
struct Blk { char d[0x30]; VS8(a) VS8(b) VS1(c) virtual int Slot17(); VS2(e) virtual void Slot20(); };
// Sets the entry's position (+0x34) from three channel floats (x first) and refreshes it.
extern "C" void Actor__SetPos(char* o, int ch)
{
    Blk* e = (Blk*)ts_PopActor(o, ch, 0);
    float x = ts_PopFloat(o, ch);
    float y = ts_PopFloat(o, ch);
    float z = ts_PopFloat(o, ch);
    char* ec = (char*)e;
    PORT_F(F32, ec, 0x34) = x;
    F32* pv = (F32*)(ec + 0x34);
    pv[1] = y;
    pv[2] = z;
    e->Slot20();
    e->Slot17();
}
