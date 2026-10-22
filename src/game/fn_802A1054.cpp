#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8028D180=0 PPC_FEWVALS=2
// ppcdiff-coverage: the pool-size-0 creation path is not compared: the original then links the block through first/last registers (r21/r22) it never set (undefined behaviour, garbage free-list head); ours uses 0. See docs/for_port.md
// ppcdiff-run: PPC_RET=fn_8028D180=1 PPC_POKE=0x803D70A0=0x81000000,0x81000010=0,0x81000018=0,0x81000014=3,0x81000000=0
// ppcdiff-run: PPC_RET=fn_8028D180=1,fn_8028D180=1,fn_802A1768=0x83000000 PPC_POKE=0x803D70A0=0x81000000,0x81000010=0,0x81000018=0,0x81000014=2,0x81000000=0x82000000,0x81000004=0x82000000
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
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
extern "C" char* lbl_803D70A0;
extern "C" int fn_8028D180(void*, S32*, S32*);  // out a2=1 a3=1
extern "C" char* fn_802A1768(void*);
extern "C" int fn_8028E894(int, int);
extern "C" void fn_802A1900(void*, int, int, int, int);
struct Pool { GP(char) freeh; S32 n; GP(PList) l; S32 z; };

static inline int Grow(Pool* P, int n)
{
    char* blk = (char*)__builtin_vec_new(n * 0x9c);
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
        char* nx = c + 0x9c;
        *(GP(char)*)c = nx;
        c = nx;
    }
    *(GP(char)*)last = P->freeh;
    P->freeh = first;
    return 1;
}
extern "C" char* fn_802A1054(void* a1, int a2, int a3)
{
    int A;
    int B;
    if (!fn_8028D180(a1, &A, &B))
        return 0;
    char* G = lbl_803D70A0;
    Pool* P = (Pool*)(G + 0x10);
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
            p->data = (GP(char)*)__builtin_vec_new(0x20);   // 8 entries of 4 bytes (was 0x9c, the element size: wrong)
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
    char* n = 0;
    if (r)
        n = fn_802A1768(r);
    if (n) {
        if (F(int, G, 0) == 0) {
            F(char*, G, 4) = n;
            F(char*, G, 0) = n;
            F(int, n, 0) = 0;
            F(int, n, 4) = 0;
        } else {
            F(int, n, 4) = 0;
            F(char*, n, 0) = F(char*, G, 4);
            F(char*, F(char*, G, 4), 4) = n;
            F(char*, G, 4) = n;
        }
        F(int, G, 0xc) = F(int, G, 0xc) + 1;
    }
    if (!n)
        return 0;
    fn_802A1900(n, fn_8028E894(A, B), A, a2, a3);
    return n;
}
