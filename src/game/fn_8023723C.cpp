#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=1
// ppcdiff-run: PPC_ARGS=a1=2
struct Pair { S32 a, b; };
struct Pool { GP(char) base; S32 p4, p8; U32 cur; S32 p10; U32 lim; };
struct L { GP(Pool) pool; char pad[4]; U32 p8; U32 pc; char pad2[4]; S32 grow; S32 count; S32 cap; GP(Pair) arr; };
struct O { char pad[0x14]; GP(L) l; };
extern "C" void* __builtin_vec_new(unsigned);
extern "C" int fn_8023723C(O* o, int a, int b)
{
    if (a >= 0 && b >= 0 && a != b) {
        int lo;
        int hi;
        if (a < b) {
            lo = a;
            hi = b;
        } else {
            lo = b;
            hi = a;
        }
        L* l = o->l;
        int n = l->count;
        int i = 0;
        Pair* p = l->arr;
        while (i < n) {
            if (lo == p->a && hi == p->b)
                return i;
            i++;
            p++;
        }
        int d = l->count + 1 - l->cap;
        int ok = 1;
        if (d > 0) {
            Pool* pool = l->pool;
            if (pool == 0) {
                int g = l->grow;
                int cap = l->cap;
                if (g < d) {
                    int t = g;
                    do {
                        g += t;
                    } while (g < d);
                }
                int newcap = cap + g;
                Pair* np = (Pair*)__builtin_vec_new(newcap * 8);
                ok = 0;
                if (np) {
                    int k = 0;
                    Pair* q = np;
                    int off = 0;
                    while (k < l->cap) {
                        Pair* s = (Pair*)((char*)l->arr + off);
                        k++;
                        off += 8;
                        *q = *s;
                        q++;
                    }
                    if (l->arr)
                        delete[] l->arr;
                    l->arr = np;
                    ok = 1;
                    l->cap = newcap;
                }
            } else {
                unsigned start = pool->cur;
                unsigned lim = pool->lim;
                char* ptr;
                if (start + d * 8 < lim) {
                    pool->cur = start + d * 8;
                    l->p8 = start + d * 8;
                    l->pc = pool->cur;
                    ptr = pool->base + start;
                } else
                    ptr = 0;
                if (ptr == 0)
                    ok = 0;
                else {
                    l->cap += d;
                    ok = 1;
                }
            }
        }
        if (ok) {
            Pair* e = l->arr + l->count;
            l->count++;
            e->b = hi;
            e->a = lo;
            return n;
        }
    }
    return -1;
}
