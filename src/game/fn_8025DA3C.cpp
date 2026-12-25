#include "port/types.h"
#include "game/vtab.h"
struct X { GP(X) next; char d[0x60]; virtual int s0(); virtual void v1(); virtual void v2(); virtual void s3(int a); };
struct O { char pad[0x198]; GP(X) a198; char pad2[0xc]; GP(X) a1a8; };
extern "C" void Audio__RecycleSoundGroup(O* o, X* x) {
    if (x) {
        if (x->s0() == 0) {
            x->s3(2);
            x->next = o->a198;
            o->a198 = x;
        } else {
            x->s3(2);
            x->next = o->a1a8;
            o->a1a8 = x;
        }
    }
}
