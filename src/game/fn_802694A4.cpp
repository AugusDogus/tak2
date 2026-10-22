#include "port/types.h"
#include "game/vtab.h"
extern "C" { void fn_80269568(void* o, int r); int fn_802689F4(int r); void fn_80269144(void* o, int r); void fn_802684E0(int r, int s); }
struct X { virtual int s0(int a, int b, int c); };
struct Q { char d[0x60]; VS8(f0) virtual int s8(); };
struct O { GP(Q) p0; char pad[0x40]; GP(X) p44; S32 c48; };
extern "C" int fn_802694A4(O* o, int a) {
    if (!o->c48) return 0;
    int r = o->p44->s0((int)o->p0, o->c48, a);
    fn_80269568(o, r);
    if (!r) return 0;
    if (fn_802689F4(r)) fn_80269144(o, r);
    else fn_802684E0(r, o->p0->s8());
    return 1;
}
