#include "port/types.h"
#include "game/vtab.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
}
struct Sub0 { char d[0xa0]; VS8(a) VS8(b) virtual void SetValue(float v); };   // slot 16
struct Gb { char d[0x40c]; Sub0 s[1]; };
// Passes the channel float to slot 16 of the entry's sub-object (+0x40c).
extern "C" void Floater__SetPathCurrentSpeedActor(char* o, int ch)
{
    float v = ts_PopFloat(o, ch);
    Gb* e = (Gb*)ts_PopActor(o, ch, 0);
    e->s[0].SetValue(v);
}
