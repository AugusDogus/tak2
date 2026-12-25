#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
float ts_PopFloat(void* o, int ch);
void fn_80205704(char* e, float v);
void fn_80205680(char* e, float v);
void fn_80205600(char* e, float v);
}
struct Blk { char d[0x30]; VS8(a) VS8(b) VS1(c) virtual int Slot17(); VS2(e) virtual void Slot20(); };
// Sets three entry values from the channel floats and refreshes the entry.
extern "C" void Simple__SetRot(char* o, int ch)
{
    Blk* e = (Blk*)ts_PopActor(o, ch, 0);
    fn_80205704((char*)e, ts_PopFloat(o, ch));
    fn_80205680((char*)e, ts_PopFloat(o, ch));
    fn_80205600((char*)e, ts_PopFloat(o, ch));
    e->Slot20();
    e->Slot17();
}
