#include "port/types.h"
#include "game/vtab.h"
struct C { char a[0xc]; U32 v0c; };
struct O { char a[0xc]; U16 h0c; char b[2]; GP(C) c; };
extern "C" void fn_802B742C(O* o, unsigned v)
{
    C* c = o->c;
    if (c) {
        if (v >= c->v0c) {
            do {
                v = (unsigned short)(v - (unsigned short)c->v0c);
            } while (v >= c->v0c);
        }
    }
    o->h0c = v;
}
