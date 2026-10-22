#include "port/types.h"
// ppcdiff-plain: off the pool global lbl_80405750 is 0 in the DOL image, so unsteered runs put the pool at address 4 where every list pointer aliases it (harness artefact, identical once the pool is a real pointer)
// ppcdiff-coverage: the RelH copies at the loop top, on the early exit and after the loop are unreachable (every iteration that links H releases it before the next test), 169 instructions
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000,0x82000100=0x81000004,0x81000014=-1,0x80407090=0 PPC_VRET=1 PPC_ARGS=a5=0
// ppcdiff-coverage: the RelH copies at the loop top, on the early exit and after the loop are unreachable (every iteration that links H releases it before the next test), about 150 instructions
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_POKE=0x80405750=0x81000000
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000,0x82000100=0x81000004,0x80407090=0 PPC_VRET=0
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000,0x82000100=0x81000004,0x80407090=0,0x80407088=0x10 PPC_VRET=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000,0x82000100=0x81000004,0x80407090=-1
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000,0x82000100=0x81000004,0x81000034=0x81000100,0x80407090=0 PPC_VRET=1
// ppcdiff-plain: off the pool global lbl_80405750 is 0 in the DOL image, so unsteered runs put the pool at address 4 where every list pointer aliases it (harness artefact, identical once the pool is a real pointer)
// ppcdiff-coverage: the RelH copies at the loop top, on the early exit and after the loop are unreachable (every iteration that links H releases it before the next test), about 150 instructions
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000,0x82000100=0x81000004,0x80407090=0,0x80407088=-1 PPC_VRET=0
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
struct L { GP(char) base; char pad[8]; S32 head; S32 tail; };
struct NB { char pad[0x10]; virtual void D(int); };
struct N : NB { };
struct HN { GP(char) node; GP(HN) prev; GP(HN) next; S32 stamp; S32 pos; };
struct Obj { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS6(d)
    virtual int Q30(void* e, void* h, S32* x, S32* y);  // out a4=1 a5=1
    virtual int Q31(void* e, void* h, int z); };
extern "C" {
extern GP(char) lbl_80405750;
extern S32 lbl_80407084, lbl_80407088, lbl_80407090;
char* fn_8021EC98(void*, void*, void*);
void fn_8023E5B8(void*, void*, int);
void fn_80181434(void*, void*);
char* fn_802538AC(void* a, void* c, void* b, void* p);
}
static inline void RelH(HN* H)
{
    if (H->node) {
        char* n = H->node;
        char* S2 = F(GP(char), n, 0);
        if (H == F(GP(HN), S2, 0x30))
            F(GP(HN), S2, 0x30) = H->prev;
        H->prev->next = H->next;
        if (H->next)
            H->next->prev = H->prev;
        ((N*)H->node)->D(2);
        n = H->node;
        L* l = (L*)S2;
        if (F(S32, n, 0xc) == l->head) {
            l->tail = F(S32, n, 4);
            int p = F(S32, n, 4);
            if (p == -1)
                l->head = 0;
            else {
                char* t = l->base + p;
                int h = F(S32, t, 0xc);
                l->head = h;
                F(S32, t, 8) = h;
            }
        } else {
            char* t = l->base + F(S32, n, 8);
            F(S32, t, 4) = F(S32, n, 4);
            if (F(S32, n, 4) != -1)
                F(S32, l->base + F(S32, n, 4), 8) = F(S32, n, 8);
        }
        H->stamp = 0;
        H->pos = -1;
        H->node = 0;
        H->prev = 0;
        H->next = 0;
    }
}
extern "C" int fn_80244D8C(char* unused, GP(char)* a, Obj* b, GP(char)* c, char* d, char* x)
{
    PORT_TEMP0(HN, H);   // linked into the guest list at +0x30: lives in guest memory on the host
    H.node = 0;
    H.pos = -1;
    H.prev = 0;
    H.next = 0;
    H.stamp = 0;
    int res = lbl_80407084;
    if (d)
        d = F(GP(char), d, 0x14);
    else
        d = *(GP(char)*)c;
    while (d) {
        char* e = F(GP(char), d, 0);
        char* nx = F(GP(char), d, 0x14);
        char* h = fn_8021EC98(b, e, lbl_80405750 + 4);
        if (h) {
            char* S = lbl_80405750 + 4;
            RelH(&H);
            int pos = F(S32, S, 0xc);
            char* nd;
            if ((unsigned)(pos + 0x14) < F(U32, S, 0x14)) {
                nd = F(GP(char), S, 0) + pos;
                F(S32, nd, 4) = F(S32, S, 0x10);
                F(S32, S, 0x10) = F(S32, S, 0xc);
                F(S32, S, 0xc) = pos + 0x14;
                F(S32, nd, 8) = pos + 0x14;
                F(S32, nd, 0xc) = F(S32, S, 0xc);
            } else
                nd = 0;
            if (nd) {
                fn_80181434(nd, S);
                H.node = nd;
                H.next = 0;
                H.prev = F(GP(HN), S, 0x30);
                H.stamp = F(S32, S, 0xc);
                H.pos = pos;
                F(GP(HN), S, 0x30)->next = &H;
                F(GP(HN), S, 0x30) = &H;
            }
            PORT_TEMP0(S32, v20); PORT_TEMP0(S32, v24);   // out-parameters of the guest virtuals: guest memory on the host
            if (!b->Q30(e, h, &v20, &v24)) {
                if (!((Obj*)e)->Q30(b, h, &v24, &v20)) {
                    v20 = b->Q31(e, h, 0);
                    v24 = ((Obj*)e)->Q31(b, h, (v20 & lbl_80407088) != 0);
                }
            }
            res |= v20 | (v24 & ~lbl_80407088);
            char* S2 = lbl_80405750 + 4;
            char* t = F(GP(char), S2, 0x30);
            int s8 = F(S32, S2, 8);
            F(S32, S2, 0xc) = F(S32, t, 0xc);
            int t10 = F(S32, t, 0x10);
            F(S32, S2, 0x14) = s8;
            F(S32, S2, 0x10) = t10;
            RelH(&H);
            if (v24 & lbl_80407088)
                fn_8023E5B8(d, x, 0);
            if (res & lbl_80407090) {
                RelH(&H);
                return res;
            }
            char* p = *a;
            F(S32, h, 0x24) = 0;
            F(S32, h, 0x28) = F(S32, p, 0x14);
            F(S32, h, 0x30) = 1;
            F(GP(char), h, 0x20) = p;
            F(GP(char), p, 0x14) = h;
        }
        d = nx;
    }
    RelH(&H);
    return res;
}
