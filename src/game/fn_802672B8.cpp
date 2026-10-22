#include "port/types.h"
#include "game/vtab.h"
extern "C" char* fn_80267170(int a, char* n);
// Walks from p (linked by +0x50): returns the first node equal to the search result, 0 when q comes first or the list ends.
extern "C" char* fn_802672B8(int a, int x, char* p, char* q)
{
    char* first = fn_80267170(a, p);
    char* n = p;
    if (n) do {
        if (n == q) return 0;
        if (n == first) return n;
        n = PORT_F(char*, n, 0x50);
    } while (n);
    return 0;
}
