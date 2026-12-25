#include "port/types.h"
#include "game/vtab.h"
struct N { char a[0xcc]; GP(char) vcc; char b[0x2e4]; GP(N) v3b4; };
struct L { char a[4]; GP(N) head; };
extern "C" int strcasecmp(char* a, char* b);
extern "C" N* Water__FindSurfaceByName(L* l, char* name)
{
    N* n = l->head;
    if (n) {
        do {
            if (strcasecmp(name, n->vcc + 0x20) == 0) return n;
            n = n->v3b4;
        } while (n);
    }
    return 0;
}
