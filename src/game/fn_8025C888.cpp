#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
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
extern "C" int fn_8025D950(void*, int, int);
extern "C" int fn_8025D7B4(void*, int);
extern "C" char* fn_80268CEC(void*, int, int);
static inline int Grow(Pool* P, int n)
{
    char* blk = (char*)__builtin_vec_new(n * 0x44);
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
        char* nx = c + 0x44;
        *(GP(char)*)c = nx;
        c = nx;
    }
    *(GP(char)*)last = P->freeh;
    P->freeh = first;
    return 1;
}
extern "C" int fn_8025C888(char* o, int a, int b)
{
    if (fn_8025D950(o, a, b))
        return 1;
    int x = fn_8025D7B4(o, b);
    if (!x)
        return 0;
    Pool* P = (Pool*)(o + 0x1b8);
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
        return 0;
    char* res = fn_80268CEC(r, a, x);
    F(PList*, o, 0x190)->Add(res);
    return 1;
}
