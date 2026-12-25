#include "port/types.h"
#include "game/vtab.h"
struct Ov {
    char d[0x10];
    VS7(f0)
    virtual void s7();
};
struct Bq {
    char d[0x10];
    VS4(f0)
    virtual void s4(Ov* a);
};
extern "C" void EzNode__SetParent(Ov* o, Bq* b)
{
    o->s7();
    if (b) b->s4(o);
}
