#include "port/types.h"
#include "game/vtab.h"
extern "C" float fn_802AB6B8(void* o, int ch);
struct Blk {
    char d[0x30]; VS8(a) VS8(b) VS1(c) virtual int Slot17(); VS2(e) virtual void Slot20();
};
// Sets the owner's block position (+0x34) from three channel floats (z first) and refreshes it.
extern "C" void fn_801D91F0(char* o, int ch)
{
    Blk* g = PORT_F(Blk*, o, 0xc8);
    char* gc = (char*)g;
    F32* pv = (F32*)(gc + 0x34);
    pv[2] = fn_802AB6B8(o, ch);
    pv[1] = fn_802AB6B8(o, ch);
    PORT_F(F32, gc, 0x34) = fn_802AB6B8(o, ch);
    g->Slot20();
    g->Slot17();
}
