#include "port/types.h"
#include "game/vtab.h"
struct Ent { S32 a; U16 id; U16 b; };
struct Ring { GP(Ent) data; S32 cnt; char p[8]; S32 clr; };
extern "C" {
void* memmove(void* d, const void* s, unsigned n);
void* memset(void* p, int c, unsigned n);
}
// Removes every entry whose id (+4) equals the key from the ring, walking from the last entry down.
extern "C" void fn_8028CFCC(int key, Ring* r)
{
    int i = r->cnt - 1;
    while (i >= 0) {
        int n = r->cnt;
        Ent* d = r->data;
        int next = i - 1;
        int k = i;
        if (k < 0) { do k += n; while (k < 0); }
        while (k >= n) k -= n;
        if (d[k].id == key) {
            int j = i;
            if (i < 0) j = n - 1;
            else if (i >= n) { i = next; continue; }
            int rest = r->cnt - (j + 1);
            if (rest > 0) memmove(d + j, d + j + 1, rest * 8);
            int c = r->cnt - 1;
            r->cnt = c;
            if (r->clr) memset(r->data + c, 0, 8);
        }
        i = next;
    }
}
