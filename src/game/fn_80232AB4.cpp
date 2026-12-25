#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_POKE=a1+0x774=0x81000000,a1+0x780=5,0x81000018=5,0x81000014=0x100,0x8100000C=0x10,0x81000000=0x81100000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_POKE=a1+0x774=0x81000000,a1+0x780=5,0x81000018=5,0x81000014=0x100,0x8100000C=0x200,0x81000000=0x81100000
struct Rec {
    S32 a, b;
    void Set(int q, int p) { a = q; b = p; }
};
struct Pool {
    GP(char) base;
    S32 p4, p8;
    U32 lo;
    S32 p10;
    U32 cur;
    S32 cap;
    void* AllocTop(int id, unsigned size)
    {
        if (id != cap) return 0;
        unsigned t = cur;
        cur = t - size;
        if (cur < lo) {
            cur = t;
            return 0;
        }
        return base + cur;
    }
};
struct Reg {
    GP(Pool) pool;
    S32 count;
    GP(Rec) last;
    S32 cur;
    Rec* Alloc()
    {
        Rec* p = (Rec*)pool->AllocTop(cur, sizeof(Rec));
        if (!p) return 0;
        count++;
        last = p;
        return p;
    }
};
struct Ch { U16 flags, n; S32 w[1]; };
struct Blk {
    S32 p0;
    S32 p4;
    S32 ch[8];
    void Unpack(Ch* c)
    {
        p0 = c->n;
        p4 = (S32)((char*)c + 4);
        unsigned flags = c->flags;
        S32* src = (S32*)((char*)c + (c->n * 4 + 4));
        for (int j = 0; j < 8; j++) {
            if (flags & 1) ch[j] = *src++;
            else ch[j] = 0;
            flags >>= 1;
        }
    }
};
struct O { char pad[0x774]; Reg r; };
extern "C" void fn_80232AB4(O* o, Blk* blk)
{
    int p = blk->p0;
    if (p) {
        int q = blk->p4;
        Rec* rec = o->r.Alloc();
        if (rec) rec->Set(q, p);
    }
    for (int i = 0; i < 8; i++) {
        Ch* c = (Ch*)blk->ch[i];
        if (c) {
            Blk t;
            t.Unpack(c);
            fn_80232AB4(o, &t);
        }
    }
}
