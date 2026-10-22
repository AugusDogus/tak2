#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; char a[0xc]; U16 h10; };
struct O { char a[0x2c]; GP(U16) p2c; char b[8]; GP(N) n38; };
extern "C" void* fn_802B85EC(O* o, N* n, int, int);
extern "C" void* fn_802B86B0(O* o, int i, int pa5, int pa6)
{
    N* n = o->n38;
    if (n) {
        U16* t = o->p2c;
        int off = i + i;
        for (;;) {
            if (n->h10 == *(U16*)((char*)t + off)) break;
            n = n->next;
            if (!n) break;
        }
    }
    void* r = 0;
    if (n) r = fn_802B85EC(o, n, pa5, pa6);   // the found node (r4 is reused for it in the original), not i
    return r;
}
