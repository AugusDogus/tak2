#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802B2548(int i, int j);
int fn_802B2174(void);
}
extern "C" void fn_802B256C(void)
{
    int i = 0;
    while (i < fn_802B2174()) {
        int j = 0;
        int next = i + 1;
        do {
            fn_802B2548(i, j);
            j++;
        } while (j <= 6);
        i = next;
    }
}
