#include "port/types.h"
#include "game/vtab.h"
extern "C" float ts_PopFloat(void* o, int ch);
struct Sub0 { char d[0xa0]; VS8(a) VS5(b) virtual void Set(float v); };   // slot 13
struct Gb { char d[0x40c]; Sub0 s[1]; };
// Passes the channel float to slot 14 of the owner's sub-object (+0x40c).
extern "C" void Floater__SetPathDistanceFromT(char* o, int ch)
{
    Gb* g = PORT_F(Gb*, o, 0xc8);
    float v = ts_PopFloat(o, ch);
    g->s[0].Set(v);
}
