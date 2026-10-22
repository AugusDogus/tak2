#include "port/types.h"
#include "game/vtab.h"
struct Ob {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS8(f5)
    VS8(f6)
    VS8(f7)
    VS2(f8)
    virtual void s66(void* out);
};
struct Big { S32 d[16]; };
extern "C" Big* fn_802D462C(Big* out, Ob* x) {
    Big t;
    x->s66(&t);
    *out = t;
    return out;
}
