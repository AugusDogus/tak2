#include "port/types.h"
#include "game/vtab.h"
extern "C" float ts_PopFloat(void* o, int ch);
struct Sub0 { char d[0xa0]; VS8(a) VS8(b) virtual void SetValue(float v); };   // slot 16
struct Gb { char d[0x40c]; Sub0 s[1]; };
// Passes the channel float to slot 16 of the owner's sub-object (+0x40c).
extern "C" void Floater__SetPathCurrentSpeed(char* o, int ch)
{
    float v = ts_PopFloat(o, ch);
    PORT_F(Gb*, o, 0xc8)->s[0].SetValue(v);
}
