#include "port/types.h"
#include "game/vtab.h"
struct O {
    char d[0x198];
    VS8(a0) VS8(a1) VS8(a2) VS8(a3) VS8(a4) VS8(a5) VS8(a6) VS8(a7) VS8(a8) VS8(a9) VS8(a10) VS8(a11) VS8(a12) 
    virtual void s103(int v);
    virtual int s104();
};
extern "C" void fn_802C8758(O* o, int v)
{
    o->s103(o->s104() + v);
}
