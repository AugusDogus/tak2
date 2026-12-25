#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_8029AEA0(char* p, int a, int b);
extern "C" void LeafSystem__AttachInstances(int u, char* e, int n)
{
    if (n > 0) {
        char* p = e;
        int cnt = n;
        do {
            fn_8029AEA0(p, 0, 0);
            p += 0x1c0;
        } while (--cnt);
    }
}
