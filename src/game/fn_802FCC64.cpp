// ppcdiff-plain: off random pool counts loop past the step limit; steered destructor inputs (four pools with elements, clear flags) below
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1 PPC_POKE=0x81000144=0x82000000,0x81000148=1,0x82000000=0x82000100,0x82000004=2,0x82000008=4,0x82000010=1,0x82000100=0x86000000,0x82000104=0x00000000,0x810000e0=0x83000000,0x810000e4=1,0x83000000=0x83000100,0x83000004=2,0x83000008=4,0x83000010=0,0x83000100=0x87000000,0x83000104=0x87000100,0x81000010=0x84000000,0x81000014=1,0x84000000=0x84000100,0x84000004=1,0x84000008=4,0x84000010=1,0x84000100=0x88000000,0x81000000=0x85000000,0x81000004=1,0x85000000=0x85000100,0x85000004=2,0x85000008=4,0x85000010=0,0x85000100=0x89000000,0x85000104=0x89000100,0x81000294=0x8a000000,0x810002cc=0,0x810002d0=1,0x81000298=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x81000144=0x82000000,0x81000148=0,0x82000000=0x82000100,0x82000004=0,0x82000008=4,0x82000010=0,0x810000e0=0x83000000,0x810000e4=0,0x83000000=0x83000100,0x83000004=0,0x83000008=4,0x83000010=0,0x81000010=0x84000000,0x81000014=0,0x84000000=0x84000100,0x84000004=0,0x84000008=4,0x84000010=0,0x81000000=0x85000000,0x81000004=0,0x85000000=0x85000100,0x85000004=0,0x85000008=4,0x85000010=0,0x81000294=0,0x810002cc=0x8a000000,0x81000298=1,0x810002d0=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_SEEDSTUB=1 PPC_POKE=0x81000144=0x82000000,0x81000148=1,0x82000000=0x82000100,0x82000004=2,0x82000008=4,0x82000010=1,0x82000100=0x86000000,0x82000104=0x00000000,0x810000e0=0x83000000,0x810000e4=1,0x83000000=0x83000100,0x83000004=2,0x83000008=4,0x83000010=1,0x83000100=0x87000000,0x83000104=0x87000100,0x81000010=0x84000000,0x81000014=1,0x84000000=0x84000100,0x84000004=1,0x84000008=4,0x84000010=1,0x84000100=0x88000000,0x81000000=0x85000000,0x81000004=1,0x85000000=0x85000100,0x85000004=2,0x85000008=4,0x85000010=1,0x85000100=0x89000000,0x85000104=0x89000100,0x81000294=0x8a000000,0x810002cc=0
#include "game/vtab.h"
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void* memset(void*, int, unsigned);
extern char lbl_8036E640[];
void fn_803042D4(void*, int);
}
struct PL { GP(GP(char)) data; S32 count, cap, grow, clear, f14; };
struct Mem { GP(PL) pl; S32 n; };
struct NB28 { char pad[0x28]; virtual void D(int); };
struct NB0 { virtual void D(int); };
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
static inline void Tail(Mem* m)
{
    PL* pl = m->pl;
    if (pl->clear) {
        if (pl->data)
            memset(pl->data, 0, pl->cap * 4);
    }
    pl->count = 0;
    pl = m->pl;
    if (pl) {
        if (pl->data)
            delete pl->data;
        delete pl;
    }
}
extern "C" void fn_802FCC64(char* o, unsigned flags)
{
    if (F(GP(char), o, 0x294))
        delete[] F(GP(char), o, 0x294);
    if (F(GP(char), o, 0x2cc))
        delete[] F(GP(char), o, 0x2cc);
    Mem* m1 = (Mem*)(o + 0x144);
    Mem* m2 = (Mem*)(o + 0xe0);
    Mem* m3 = (Mem*)(o + 0x10);
    if (m1->n) {
        unsigned cnt = m1->pl->count;
        for (unsigned k = 0; k < cnt;) {
            unsigned nk = k + 1;
            char* e = At(m1->pl, k);
            if (e) {
                F(GP(char), e, 0x18) = lbl_8036E640;
                delete e;
            }
            k = nk;
        }
    }
    Tail(m1);
    if (m2->n) {
        unsigned cnt = m2->pl->count;
        for (unsigned k = 0; k < cnt;) {
            unsigned nk = k + 1;
            char* e = At(m2->pl, k);
            if (e)
                ((NB28*)e)->D(3);
            k = nk;
        }
    }
    Tail(m2);
    if (m3->n) {
        unsigned cnt = m3->pl->count;
        for (unsigned k = 0; k < cnt;) {
            unsigned nk = k + 1;
            char* e = At(m3->pl, k);
            if (e)
                fn_803042D4(e, 3);
            k = nk;
        }
    }
    Tail(m3);
    Mem* m4 = (Mem*)o;
    if (m4->n) {
        PL* pl = m4->pl;
        unsigned cnt = pl->count;
        for (unsigned k = 0; k < cnt;) {
            unsigned nk = k + 1;
            char* e = At(pl, k);
            if (e)
                ((NB0*)e)->D(3);
            k = nk;
            pl = m4->pl;
        }
    }
    Tail(m4);
    if (flags & 1)
        delete o;
}
