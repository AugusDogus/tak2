#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x2c]; GP(S16) p2c; };
extern "C" void fn_802E79E0(O* o, int n)
{
    if (o->p2c) delete[] (char*)o->p2c;
    o->p2c = (S16*)new char[n * 2];
    int i = 0;
    if (i < n) {
        short m = -1;
        do {
            o->p2c[i] = m;
            i++;
        } while (i < n);
    }
}
