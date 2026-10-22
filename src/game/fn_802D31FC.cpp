#include "port/types.h"
#include "game/vtab.h"
struct Cv {
    char d0[0x24]; F32 f24; F32 f28; char d[0x16c];
    VS8(a) VS8(b) VS3(c)
    virtual void s19(float x, float y);
};
extern "C" void fn_802D31FC(Cv* o, float a, float b)
{
    o->s19(o->f24 + a, o->f28 + b);
}
