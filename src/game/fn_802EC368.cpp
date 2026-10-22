#include "port/types.h"
struct E { S32 a, b; };
struct R { GP(E) a; S32 n; };
extern "C" E* fn_802EC368(R* r, int k) {
    if (k < 0 || k >= r->n) return 0;
    E* a = r->a;
    int n = r->n;
    while (k < 0) k += n;
    while (k >= n) k -= n;
    return a + k;
}
