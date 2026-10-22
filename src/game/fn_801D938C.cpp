#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
float fn_802AB6B8(void* o, int ch);
void fn_80205704(char* e, float v);
void fn_80205680(char* e, float v);
void fn_80205600(char* e, float v);
}
struct Blk { char d[0x30]; VS8(a) VS8(b) VS1(c) virtual int Slot17(); VS2(e) virtual void Slot20(); };
// Sets three entry values from the channel floats and refreshes the entry.
extern "C" void fn_801D938C(char* o, int ch)
{
    Blk* e = (Blk*)fn_801D5FBC(o, ch, 0);
    fn_80205704((char*)e, fn_802AB6B8(o, ch));
    fn_80205680((char*)e, fn_802AB6B8(o, ch));
    fn_80205600((char*)e, fn_802AB6B8(o, ch));
    e->Slot20();
    e->Slot17();
}
