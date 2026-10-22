#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_POKE=a1+0x774=0x81000000,a1+0x780=5,0x81000018=5,0x81000014=0x100,0x8100000C=0x10,0x81000000=0x81100000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_POKE=a1+0x774=0x81000000,a1+0x780=5,0x81000018=5,0x81000014=0x100,0x8100000C=0x200,0x81000000=0x81100000
struct O; struct Blk; extern "C" void fn_80232AB4(O*, Blk*);struct Pool { GP(char) base; S32 p4, p8; U32 lo; S32 p10; U32 cur; S32 cap; };
struct Rec { S32 a, b; };
struct Reg { GP(Pool) pool; S32 count; GP(Rec) last; S32 cur; };
struct Blk { S32 p0; S32 p4; S32 ch[8]; };
struct Ch { U16 flags, n; S32 w[1]; };
struct Tmp { S32 n; GP(S32) ptr; S32 w[8]; };
struct O { char pad[0x774]; Reg r; };
extern "C" void fn_80232AB4(O* o, Blk* blk)
{
    int p = blk->p0;
    if (p) {
        Reg* r = &o->r;
        Pool* pool = r->pool;
        int sel = r->cur;
        int z = (int)pool->cap;
        int q = blk->p4;
        char* ptr;
        if (sel != z) {
            ptr = 0;
        } else {
            unsigned t = pool->cur;
            unsigned n = t - 8;
            pool->cur = n;
            if (n < pool->lo) {
                pool->cur = t;
                ptr = 0;
            } else
                ptr = pool->base + n;
        }
        Rec* rec;
        if (ptr == 0)
            rec = 0;
        else {
            int c = r->count;
            rec = (Rec*)ptr;
            r->last = (Rec*)ptr;
            r->count = c + 1;
        }
        if (rec) {
            rec->b = p;
            rec->a = q;
        }
    }
    int i = 0;
    do {
        Ch* c = (Ch*)blk->ch[i];
        int next = i + 1;
        if (c) {
            Tmp t;
            t.n = c->n;
            t.ptr = (S32*)((char*)c + 4);
            unsigned flags = c->flags;
            S32* src = (S32*)((char*)c + (c->n * 4 + 4));
            for (int j = 0; j < 8; j++) {
                /* an unset bit stores 0 (the andi. result), not the previous value */
                int v = flags & 1;
                if (v) {
                    v = *src;
                    src++;
                }
                flags >>= 1;
                t.w[j] = v;
            }
            fn_80232AB4(o, (Blk*)&t);
        }
        i = next;
    } while (i <= 7);
}
