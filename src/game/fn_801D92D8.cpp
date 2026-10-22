#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
float fn_802AB6B8(void* o, int ch);
}
struct Blk { char d[0x30]; VS8(a) VS8(b) VS1(c) virtual int Slot17(); VS2(e) virtual void Slot20(); };
// Sets the entry's position (+0x34) from three channel floats (x first) and refreshes it.
extern "C" void fn_801D92D8(char* o, int ch)
{
    Blk* e = (Blk*)fn_801D5FBC(o, ch, 0);
    float x = fn_802AB6B8(o, ch);
    float y = fn_802AB6B8(o, ch);
    float z = fn_802AB6B8(o, ch);
    char* ec = (char*)e;
    PORT_F(F32, ec, 0x34) = x;
    F32* pv = (F32*)(ec + 0x34);
    pv[1] = y;
    pv[2] = z;
    e->Slot20();
    e->Slot17();
}
