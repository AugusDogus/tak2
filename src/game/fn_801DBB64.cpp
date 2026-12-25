#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_8037C9A4[]; }
struct Sub0 { char d[0xa0]; VS8(a) VS8(b) VS5(c) virtual void Set(float v); };   // slot 21
struct Gb { char d[0x40c]; Sub0 s[1]; };
// Calls slot 21 of the owner's sub-object (+0x40c) with the default value.
extern "C" void Floater__PathReverse(char* o)
{
    PORT_F(Gb*, o, 0xc8)->s[0].Set(lbl_8037C9A4[0]);
}
