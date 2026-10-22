#include "port/types.h"
#include "game/vtab.h"
struct Cv { char d[0x198]; VS3(a) virtual void s3(); };
struct Ch : Cv { char e[0x3a4]; };
struct O { char a[0x19c]; Ch ch[12]; };
extern "C" void fn_802C8ACC(O* o)
{
    unsigned i = 0;
    do {
        o->ch[i].s3();
        i++;
    } while (i <= 11);
}
