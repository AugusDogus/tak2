#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x4c=0,a1+0x50=0,a1+0x54=0x92000000
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x50=4
// ppcdiff-plain-note: with a block count of 0 the original threads an uninitialised pointer (Grow: first) into the pool and constructs on it; n is never 0 in the game
// ppcdiff-run: PPC_FEWVALS=2 PPC_POKE=a1+0x50=4
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
}
extern "C" void* __builtin_new(unsigned);
extern "C" void* __builtin_vec_new(unsigned);
struct PList {
    GP(GP(char)) data;
    S32 count, cap, grow, clearOnFree, f14;
    int Add(char* const& v)
    {
        int i = count;
        if (count == cap) {
            int oldSize = count * 4 /* guest pointer size */;
            int newSize = (count + grow) * 4 /* guest pointer size */;
            GP(char)* nd = (GP(char)*)new char[newSize];
            if (!nd)
                return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data)
                    delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree)
                memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        GP(char)* d = data;
        GP(char)* at = d + i;
        int tail = count - i;
        if (tail)
            memmove(at + 1, at, tail * 4 /* guest pointer size */);
        d[i] = v;
        count++;
        return 1;
    }
};
struct Pool { GP(char) freeh; S32 n; GP(PList) l; S32 z; };
extern "C" char* fn_80242E24(void*, void*);
extern "C" int lbl_803D525C;
static inline int Grow(Pool* P, int n)
{
    char* blk = (char*)__builtin_vec_new(n * 0x18);
    if (!blk)
        return 0;
    if (!P->l->Add(blk))
        return 0;
    char* first = 0;
    char* last = 0;
    char* c = blk;
    for (unsigned k = 0; k < (unsigned)n; k++) {
        if (k == 0)
            first = c;
        if ((int)k == n - 1)
            last = c;
        char* nx = c + 0x18;
        *(GP(char)*)c = nx;
        c = nx;
    }
    *(GP(char)*)last = P->freeh;
    P->freeh = first;
    return 1;
}
extern "C" char* fn_802474DC(char* o)
{
    Pool* P = (Pool*)(o + 0x4c);
    if (P->l == 0) {
        int n = P->n;
        PList* p;
        if (n == 0) {
            p = (PList*)__builtin_new(0x18);
            int one = 1;
            p->data = (GP(char)*)__builtin_vec_new(4);
            p->cap = one;
            p->count = n;
            p->grow = n;
            p->clearOnFree = n;
            p->f14 = n;
        } else {
            p = (PList*)__builtin_new(0x18);
            int eight = 8;
            p->data = (GP(char)*)__builtin_vec_new(0x20);
            int four = 4;
            p->cap = eight;
            p->grow = four;
            p->f14 = 0;
            p->count = 0;
            p->clearOnFree = 0;
        }
        P->l = p;
        Grow(P, n);
    }
    char* r;
    if (P->freeh == 0) {
        int n = P->n;
        if (n == 0)
            r = 0;
        else if (!Grow(P, n))
            r = 0;
        else {
            r = P->freeh;
            P->freeh = *(GP(char)*)r;
        }
    } else {
        r = P->freeh;
        P->freeh = *(GP(char)*)r;
    }
    if (!r)
        return 0;                     // no node (pool exhausted): the original skips the constructor call
    char* n = fn_80242E24(r, o);
    if (!n)
        return n;
    char* L = o + 0x3c;
    if (F(int, L, 0) == 0) {
        F(char*, L, 4) = n;
        F(char*, L, 0) = n;
        F(int, n, 0xc) = 0;
        F(int, n, 0x10) = 0;
    } else {
        F(int, n, 0x10) = 0;
        F(char*, n, 0xc) = F(char*, L, 4);
        F(char*, F(char*, L, 4), 0x10) = n;
        F(char*, L, 4) = n;
    }
    F(int, L, 0xc) = F(int, L, 0xc) + 1;
    F(int, n, 0x14) = lbl_803D525C;
    return n;
}
