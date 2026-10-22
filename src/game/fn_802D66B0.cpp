#include "port/types.h"
#include "game/vtab.h"
struct O { S32 n; GP(char) s; };
extern "C" void fn_802D63E4(char* d, char* s, int n);
extern "C" void fn_802D66B0(O* o, int n)
{
    char* p = new char[n + 1];
    if (p) {
        p[n] = 0;
        fn_802D63E4(p, o->s, n);
        if (o->s) delete[] o->s;
        o->n = n;
        o->s = p;
    }
}
