// ppcdiff-plain: off random list/array counts and pointers loop past the step limit (or form cycles); steered objects below
// ppcdiff-coverage: dead for any input: the list loop's non-owning branch (the loop only runs when owns != 0) and the index wraps of At() (k < count always)
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1 PPC_POKE=0x810001c8=0x82000000,0x810001cc=0x82000000,0x810001d0=1,0x810001d4=1,0x82000038=0,0x82000034=0,0x810001c0=0x83000000,0x83000000=0x83000100,0x83000004=2,0x83000100=0x84000000,0x83000104=0,0x810001b0=0,0x810001a0=0,0x81000190=0x85000000,0x81000194=1,0x85000000=0x85000100,0x85000004=2,0x85000008=4,0x85000010=1,0x85000100=0x88000000,0x85000104=0,0x81000188=0x86000000,0x8100018c=1,0x86000000=0x86000100,0x86000004=1,0x86000008=4,0x86000010=0,0x86000100=0x87000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x810001c8=0x82000000,0x810001cc=0x82000100,0x810001d0=1,0x810001d4=2,0x82000038=0x82000100,0x82000034=0,0x82000138=0,0x82000134=0x82000000,0x810001c0=0,0x810001b0=0x83000000,0x83000000=0x83000100,0x83000004=1,0x83000100=0x84000000,0x810001a0=0x89000000,0x89000000=0x89000100,0x89000004=2,0x89000100=0x8a000000,0x89000104=0x8a000100,0x81000190=0x85000000,0x81000194=0,0x85000000=0,0x85000010=1,0x81000188=0x86000000,0x8100018c=0,0x86000000=0x86000100,0x86000010=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x810001c8=0x82000000,0x810001cc=0x82000100,0x810001d0=1,0x810001d4=2,0x82000038=0x82000100,0x82000034=0,0x82000138=0,0x82000134=0x82000000,0x810001c0=0,0x810001b0=0x83000000,0x83000000=0x83000100,0x83000004=1,0x83000100=0x84000000,0x810001a0=0,0x81000190=0x85000000,0x81000194=0,0x85000000=0,0x85000010=1,0x81000188=0x86000000,0x8100018c=0,0x86000000=0x86000100,0x86000010=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x810001c8=0x82000000,0x810001cc=0x82000000,0x810001d0=0,0x810001d4=1,0x82000038=0,0x82000034=0,0x810001c0=0x83000000,0x83000000=0x83000100,0x83000004=2,0x83000100=0x84000000,0x83000104=0,0x810001b0=0,0x810001a0=0,0x81000190=0x85000000,0x81000194=1,0x85000000=0x85000100,0x85000004=2,0x85000008=4,0x85000010=1,0x85000100=0x88000000,0x85000104=0,0x81000188=0x86000000,0x8100018c=1,0x86000000=0x86000100,0x86000004=1,0x86000008=4,0x86000010=0,0x86000100=0x87000000,0x85000004=3,0x85000108=0x88000100,0x86000004=2,0x86000104=0
#include "port/types.h"
// ppcdiff-plain: off random list/array counts and pointers loop past the step limit (or form cycles); steered objects below
// ppcdiff-coverage: dead for any input: the list loop's non-owning branch (the loop only runs when owns != 0) and the index wraps of At() (k < count always)
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void* memset(void*, int, unsigned);
extern char lbl_803821D0[];
void fn_8025B4A0(void*);
void fn_80260044(void*, int);
void fn_8025DB50(void*, int);
}
struct PL { GP(GP(char)) data; S32 count, cap, grow, clear, f14; };
struct Mem { GP(PL) pl; S32 n; GP(PL) arr; };
struct Ls { GP(char) head; GP(char) tail; S32 owns; S32 count; };
struct V3C { char pad[0x3c]; VS4(a) virtual void D(int); };
struct V64 { char pad[0x64]; VS3(a) virtual void D(int); };
static inline char* At(PL* pl, int k)
{
    int n = pl->count;
    if (k < 0) {
        do {
            k += n;
        } while (k < 0);
    }
    if (k >= n) {
        do {
            k -= n;
        } while (k >= n);
    }
    return pl->data[k];
}
static inline void Tail(GP(PL)* mp)
{
    PL* pl = *mp;
    if (pl->clear) {
        if (pl->data)
            memset(pl->data, 0, pl->cap * 4);
    }
    pl->count = 0;
    pl = *mp;
    if (pl) {
        if (pl->data)
            delete pl->data;
        delete pl;
    }
}
static inline void FreeArrs(char* m)
{
    PL* w = F(GP(PL), m, 8);
    if (w) {
        int n = w->count;
        if (n > 0) {
            int i = 0;
            do {
                char* p = F(GP(PL), m, 8)->data[i];
                if (p)
                    delete[] p;
                i++;
            } while (--n);
        }
        PL* w2 = F(GP(PL), m, 8);
        if (w2) {
            if (w2->data)
                delete w2->data;
            delete w2;
        }
        F(GP(PL), m, 8) = 0;
    }
}
extern "C" void fn_8025B014(char* o, unsigned flags)
{
    char* L = o + 0x1c8;
    fn_8025B4A0(o);
    Ls* ls = (Ls*)L;
    if (ls->owns && F(S32, o, 0x1c8)) {
        do {
            char* n = ls->head;
            char* nx = F(GP(char), n, 0x38);
            ls->head = nx;
            if (ls->tail == n)
                ls->tail = F(GP(char), n, 0x34);
            else
                F(GP(char), F(GP(char), n, 0x38), 0x34) = F(GP(char), n, 0x34);
            if (ls->owns) {
                if (n)
                    ((V3C*)n)->D(3);
            } else {
                F(S32, n, 0x38) = 0;
                F(S32, n, 0x34) = 0;
            }
            ls->count--;
        } while (ls->head);
    }
    char* m1 = o + 0x1b8;
    char* m2 = o + 0x1a8;
    char* m3 = o + 0x198;
    Mem* m4 = (Mem*)(o + 0x190);
    Mem* m5 = (Mem*)(o + 0x188);
    FreeArrs(m1);
    FreeArrs(m2);
    FreeArrs(m3);
    if (F(S32, m4, 4)) {
        unsigned cnt = F(GP(PL), o, 0x190)->count;
        for (unsigned k = 0; k < cnt;) {
            unsigned nk = k + 1;
            char* e = At(m4->pl, k);
            if (e)
                delete e;
            k = nk;
        }
    }
    Tail(&m4->pl);
    if (F(S32, m5, 4)) {
        unsigned cnt = F(GP(PL), o, 0x188)->count;
        for (unsigned k = 0; k < cnt;) {
            unsigned nk = k + 1;
            char* e = At(m5->pl, k);
            if (e)
                ((V64*)e)->D(3);
            k = nk;
        }
    }
    Tail(&m5->pl);
    char* c = o + 0xcc;
    F(GP(char), c, 0xb0) = lbl_803821D0;
    fn_80260044(c, 2);
    fn_8025DB50(o, 2);
    if (flags & 1)
        delete o;
}
