#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_80267170(int a, int b);
char* fn_802671CC(int a, void* n);
}
// Counts the nodes found by the search.
extern "C" int fn_8026725C(int a, int b)
{
    int c = 0;
    char* n = fn_80267170(a, b);
    if (n) do {
        c++;
        n = fn_802671CC(a, n);
    } while (n);
    return c;
}
