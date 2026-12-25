#include "port/types.h"
#include "game/vtab.h"
struct Ov {
    char d[0x8];
    VS8(f0)
    VS5(f1)
    virtual int s13();
};
extern "C" int EzString__OperatorNotEquals(Ov* o)
{
    return o->s13() == 0;
}
