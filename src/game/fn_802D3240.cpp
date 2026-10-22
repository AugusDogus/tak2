#include "port/types.h"
#include "game/vtab.h"
struct Cv {
    char d0[0x34]; F32 f34; F32 f38; char d[0x15c];
    VS8(a) VS8(b) VS7(c)
    virtual void s23(float x, float y);
};
extern "C" void fn_802D3240(Cv* o, float a, float b)
{
    o->s23(o->f34 * a, o->f38 * b);
}
