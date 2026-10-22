#include "port/types.h"
#include "game/vtab.h"
struct Ent { GP(const char) name; U16 id; U16 b; };
struct Ring { GP(Ent) data; S32 cnt; };
extern "C" { int fn_80190C20(const char* a, const char* b); }
// Binary search of the name in the ring (sorted around the wrap); returns 1 and the entry's two halfwords.
extern "C" int fn_8028D1B0(const char* name, S32* o1, S32* o2, Ring* r, int n)
{
    if (r->cnt == 0) return 0;
    int step = n >> 1;
    int mid = n / 2 - 1;
    if (step <= 0) return 0;
    do {
        int c;
        if (mid >= r->cnt) c = -1;
        else {
            int k = mid;
            Ent* d = r->data;
            if (k < 0) { do k += r->cnt; while (k < 0); }
            while (k >= r->cnt) k -= r->cnt;
            c = fn_80190C20(name, d[k].name);
        }
        if (c == 0) {
            int k = mid;
            if (k < 0) { do k += r->cnt; while (k < 0); }
            while (k >= r->cnt) k -= r->cnt;
            *o1 = r->data[k].id;
            int m = mid;
            if (m < 0) { do m += r->cnt; while (m < 0); }
            while (m >= r->cnt) m -= r->cnt;
            *o2 = r->data[m].b;
            return 1;
        }
        step >>= 1;
        if (c < 0) mid -= step;
        else mid += step;
    } while (step > 0);
    return 0;
}
