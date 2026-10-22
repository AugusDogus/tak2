#include "port/types.h"
#include "game/vtab.h"
struct P;
struct P {
        VS5(f0)
    virtual int s5();
    VS8(f1)
    VS2(f2)
    virtual P* s16();
    VS1(f3)
    virtual P* s18();
};
struct O { char pad[0x98]; GP(P) p98; };
extern "C" P* fn_8023D758(O* o, int a) {
    P* p = o->p98;
    if (p) {
        P* q = p->s18();
        if (q) { if (a == q->s5()) return 0; }
        else {}
    } else return 0;
    P* p2 = o->p98;
    P* r = p2->s16();
    P* res = p2;
    if (r) res = r;
    return res;
}
