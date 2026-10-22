#include "port/types.h"
struct H { S32 a; GP(S32) items; };
extern "C" void fn_802D677C(H* h)
{
    if (h->items) delete[] h->items;
    h->items = 0;
    h->a = 0;
}
