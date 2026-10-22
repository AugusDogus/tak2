#include "port/types.h"
#include "game/vtab.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
}
struct Sub0 { char d[0xa0]; VS8(a) VS8(b) virtual void SetValue(float v); };   // slot 16
struct Gb { char d[0x40c]; Sub0 s[1]; };
// Passes the channel float to slot 16 of the entry's sub-object (+0x40c).
extern "C" void fn_801DC3E0(char* o, int ch)
{
    float v = fn_802AB6B8(o, ch);
    Gb* e = (Gb*)fn_801D5FBC(o, ch, 0);
    e->s[0].SetValue(v);
}
