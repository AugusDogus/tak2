// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_8026725C(int a, int b);
int fn_8030C594(void);
char* fn_80267170(int a, int b);
char* fn_802671CC(int a, void* n);
}
// Picks a random node of the search results.
extern "C" char* fn_80267318(int a, int x, int b)
{
    int c = fn_8026725C(a, b);
    if (c) {
        int r = fn_8030C594() % c;
        char* n = fn_80267170(a, b);
        if (n) do {
            char* cur = n;
            if (r == 0) return cur;
            r--;
            n = fn_802671CC(a, cur);
        } while (n);
    }
    return 0;
}
