#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_80267170(int a, int b);
char* fn_802671CC(int a, void* n);
int fn_80267440(int a, void* p, void* q);
}
// Picks the best node of the search by the comparison (and checks it against the limit c when given).
extern "C" char* fn_802673A0(int a, int x, int b, char* c)
{
    char* best = fn_80267170(a, b);
    char* n = fn_802671CC(a, best);
    while (n) {
        if (fn_80267440(a, n, best)) best = n;
        n = fn_802671CC(a, n);
    }
    if (!c || fn_80267440(a, best, c)) return best;
    return 0;
}
