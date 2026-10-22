// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct O { U16 h0; char a[6]; U32 fl; S32 v0c; };
extern "C" int fn_802B0228(O* o);
extern "C" { unsigned short fn_802AFE64(int v); }
extern "C" int fn_802B0228(O* o)
{
    int r;
    if (o) if (!o->v0c) goto yes;
    if (!(o->fl & 0x802)) {
        unsigned short v = fn_802AFE64(o->v0c);
        if (o->h0 >= v) goto yes;
    }
    r = 0;
    goto done;
yes:
    r = 1;
done:
    return r;
}
