#include "port/types.h"
#include "game/vtab.h"
struct Ov {
    char d[0x8];
    VS8(f0)
    VS6(f1)
    virtual int s14();
};
extern "C" int EzString__OperatorNotEqualsEzString(Ov* o)
{
    return o->s14() == 0;
}
