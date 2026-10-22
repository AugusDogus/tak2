#include "port/types.h"
#include "game/vtab.h"
struct Cv {
    char d0[0x4c]; F32 f4c; char d[0x148];
    VS8(a) VS8(b) VS8(c) VS1(e)
    virtual void s25(float x);
};
extern "C" void fn_802D3284(Cv* o, float a)
{
    o->s25(o->f4c + a);
}
