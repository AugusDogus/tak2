#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=0
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1 PPC_AFTER=fn_8021D378:a2+0x14=0
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1,0x92800028=0x92800100,0x92800128=0 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1,0x92800028=0 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x10,0x92100004=0x92300000,a1+0x364=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a2+0xc=0x500
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a2+4=0x40
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a2+0xc=0x500;fn_8021D378:a2+4=0x40
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a2+0=0
#include "game/vtab.h"
struct Pool;
struct Mark;
struct Entity;
struct World;
struct Result;
extern "C" {
extern F32 lbl_803D5278[];               // frame time
extern GP(World) lbl_80405750;           // collision manager (+4 the query node pool)
extern char lbl_80344E50[];              // vtable of a query result node
void fn_8021D378(World*, Result*, Pool*, Entity*);   // overlap query: fills the result's hit list
}
// A block taken from the pool; its users have their vtable pointer at +0x10.
struct Chunk { GP(Pool) pool; S32 prev, self, end; };
struct Mark { GP(Chunk) node; GP(Mark) prev; GP(Mark) next; S32 top, last; };
// Stack-like pool for query results.
struct Pool {
    GP(char) base;
    S32 f4;
    S32 size;
    S32 top;
    S32 last;
    S32 limit;
    char pad[0x30 - 0x18];
    GP(Mark) marks;
    void* Alloc(unsigned n)
    {
        if ((unsigned)(top + n) >= (unsigned)limit) return 0;
        Chunk* p = (Chunk*)(base + top);
        p->prev = last;
        last = top;
        top = last + n;
        p->self = top;
        p->end = top;
        return p;
    }
    void Free(Chunk* n)
    {
        if (n->end == top) {
            last = n->prev;
            if (last == -1) {
                top = 0;
            } else {
                Chunk* p = (Chunk*)(base + last);
                top = p->end;
                p->self = top;
            }
        } else {
            ((Chunk*)(base + n->self))->prev = n->prev;
            if (n->prev != -1) ((Chunk*)(base + n->prev))->self = n->self;
        }
    }
    void Rewind()
    {
        top = marks->top;
        last = marks->last;
        limit = size;
    }
};
struct Hit {
    char p0[0x18];
    GP(Entity) other;
    char p1c[0x28 - 0x1c];
    GP(Hit) next;
};
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(Hit) hits;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
    void* operator new(size_t n, Pool* p) throw() { return p->Alloc(n); }
#else
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Pool* p) throw() { return p->Alloc(n); }
#endif
    Result(Pool* p) { vt = lbl_80344E50; pool = p; hits = 0; }
};
static inline Result* NewResult(Pool* p) { if (p) return new (p) Result(p); return new Result(p); }
static inline void Dtor(Result* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Result* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free((Chunk*)n);
    } else
        Dtor(n, 3);
}
struct World {
    S32 f0;
    Pool pool;
    Result* Find(Entity* q)
    {
        Pool* p = &pool;
        Result* n = NewResult(p);
        if (!n) return 0;
        fn_8021D378(this, n, p, q);
        if (!n->hits) {
            Delete(n);
            n = 0;
        }
        return n;
    }
};
struct Entity {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS1(d)
    virtual void PreTick();
    virtual void Tick(float dt);
    virtual void PostTick(float dt);
    VS3(e)
    virtual void Touch(Entity* other, Hit* hit, int z);
};
struct Toucher {
    char p0[0x358];
    F32 age;             // 0x358
    S32 f35c;
    S32 f360;
    S32 touching;        // 0x364
};
// Per-frame tick of a touch-sensitive object (p): its age advances, its pre-tick and tick virtuals run,
// the query pool is reset, and with touching enabled an overlap query is made from a pool node; every
// hit is reported to the Touch virtual. A node without hits is returned to the pool. The post-tick virtual
// ends the frame.
extern "C" void fn_800A17F0(Toucher* p, float dt)
{
    p->age += lbl_803D5278[0];
    p->f35c = 0;
    Entity* e = (Entity*)p;
    e->PreTick();
    e->Tick(dt);
    World* w = lbl_80405750;
    w->pool.Rewind();
    if (p->touching) {
        Result* r = w->Find(e);
        if (r) {
            for (Hit* h = r->hits; h; h = h->next) e->Touch(h->other, h, 0);
        }
    }
    e->PostTick(dt);
}
