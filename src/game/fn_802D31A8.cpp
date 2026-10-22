#include "port/types.h"
#include "game/vtab.h"
struct Cv {
    char d0[0x2c]; F32 f2c; F32 f30; char d[0x164];
    VS8(a) VS7(b)
    virtual void s15(float x, float y);
};
extern "C" void fn_802D31A8(Cv* o, float a, float b)
{
    o->s15(o->f2c + a, o->f30 + b);
}
