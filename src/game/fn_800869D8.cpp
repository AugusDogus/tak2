#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
struct Item { U32 key; };
struct List { GP(GP(Item)) data; S32 count; };
// Binary search of the registered prototypes (sorted by type, ring-indexed).
extern "C" Item* fn_800869D8(GP(List)* owner, unsigned type)
{
    List* a = *owner;
    int lo = 0;
    int hi = a->count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int i = mid;
        int n = a->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        Item* it = a->data[i];
        if (type < it->key) hi = mid - 1;
        else {
            if (type <= it->key) return it;
            lo = mid + 1;
        }
    }
    return 0;
}
