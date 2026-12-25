#include "port/types.h"
#include "game/vtab.h"
struct O {
    char d[0x8];
    VS6(f0)
    virtual void s6();
    VS2(f1)
    virtual int s9();
};
extern "C" void DebugTextPager__RefreshTexture(O* o)
{
    if (o->s9()) o->s6();
}
