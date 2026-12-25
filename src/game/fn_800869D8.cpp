#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
struct Item { U32 key; };
struct List {
    GP(GP(Item)) data; S32 count;
    int Wrap(int k) const { int n = count; while (k < 0) k += n; while (k >= n) k -= n; return k; }
    GP(Item)& operator[](int k) { return data[k]; }
    GP(Item)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct Owner { GP(List) list; };
// Binary search of the registered prototypes (sorted by type, ring-indexed).
extern "C" Item* fn_800869D8(Owner* o, unsigned type)
{
    int lo = 0;
    int hi = o->list->count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        Item* it = o->list->At(mid);
        if (type < it->key) hi = mid - 1; else {
            if (type <= it->key) return it;
            lo = mid + 1;
        }
    }
    return 0;
}
