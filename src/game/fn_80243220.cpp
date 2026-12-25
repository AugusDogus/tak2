// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=1,0x92002328=2,0x92002528=0
// ppcdiff-run: PPC_RET=fn_80243944=1,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0,0x92002328=1,0x92002528=2
// ppcdiff-run: PPC_RET=fn_80243944=3,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=2,0x92002328=0,0x92002528=1
// ppcdiff-run: PPC_RET=fn_80243944=1,fn_802447A4=1,fn_80244D8C=1,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0,0x92002328=0,0x92002528=0
// ppcdiff-run: PPC_RET=fn_80243944=2,fn_802447A4=2,fn_80244D8C=2,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0,0x92002328=2,0x92002528=1
// ppcdiff-run: PPC_RET=fn_80243944=3,fn_802447A4=3,fn_80244D8C=3,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=1,0x92002328=0,0x92002528=2
// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0,0x92002328=0,0x92002528=1
// ppcdiff-run: PPC_RET=fn_80243944=1,fn_802447A4=2,fn_80244D8C=2,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=2,0x92002328=2,0x92002528=0
// ppcdiff-run: PPC_RET=fn_80243944=2,fn_802447A4=1,fn_80244D8C=1,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0,0x92002328=1,0x92002528=0
// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=1
// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=2
// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=1,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=1,fn_802447A4=1,fn_80244D8C=1,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=3,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=4,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=2
// ppcdiff-run: PPC_RET=fn_80243944=2,fn_802447A4=2,fn_80244D8C=2,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=1
// ppcdiff-run: PPC_RET=fn_80243944=4,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=4,fn_80244D8C=4,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=2,fn_802447A4=4,fn_80244D8C=4,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=4,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=1
// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=4,fn_80244D8C=4,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=2
// ppcdiff-run: PPC_RET=fn_80243944=3,fn_802447A4=3,fn_80244D8C=3,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=1,fn_802447A4=2,fn_80244D8C=2,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
#include "port/types.h"
struct Pool;
struct Mark;
struct Hit;
extern "C" { extern char lbl_80344E50[]; }   // vtable of a query result node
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
// Collision manager (+4 the query node pool)
struct World { S32 f0; Pool pool; };
struct Body { char p0[0x128]; U32 flags; };
struct Node { GP(Body) o; char pad[0x10]; GP(Node) next; };
struct Bodies;
extern "C" {
extern GP(World) lbl_80405750;
// Body flags of the lists `last` and `still`, and the result bits of a collision
extern const U32 lbl_8040706C, lbl_80407070, lbl_80407084, lbl_80407088, lbl_8040708C, lbl_80407090;
int fn_8023DEF8(Bodies*, Body*);                // in a1=4
void fn_8023E5B8(Node*, Bodies*, Node* after);   // in a2=4
struct Sim;
unsigned fn_80243944(Sim*, GP(Result)*, Body*, Bodies*, Node*);            // in a4=4
unsigned fn_802447A4(Sim*, GP(Result)*, Body*, Bodies*, Node*);            // in a4=4
unsigned fn_80244D8C(Sim*, GP(Result)*, Body*, Bodies*, Node*, Bodies*);   // in a4=4 a6=4
unsigned fn_802453C8(Sim*, GP(Result)*, Body*, Bodies*, Node*);            // in a4=4
}
// List of bodies; moving a node to another list keeps the body.
struct Bodies {
    GP(Node) head;
    GP(void) owner;
    GP(void) vt;
    Bodies(void* w) asm("fn_8023DE0C");         // out a1=4
    void Destroy(int) asm("fn_8023DE2C");       // destructor; in a1=4
    Node* Next(Node* n) { if (n) return n->next; return head; }
};
struct Sim { GP(Node) head; GP(void) owner; };
#define DESTROY_LISTS() \
    parked.Destroy(2); hit.Destroy(2); done.Destroy(2); moving.Destroy(2); still.Destroy(2); last.Destroy(2)
static inline int Has(unsigned a, unsigned b) { int f = 1; if (!(a & b)) f = 0; return f; }
// Collides the bodies of a simulation island. The bodies are sorted by their flags into last/still/moving; moving bodies
// are tested until none of them touches another one (at most five passes). The hits go into the new record list *out.
// Returns 2 as soon as a result has the bit lbl_80407090, else 1 if one has lbl_8040708C, else 0; *out is 0 without hits.
extern "C" int fn_80243220(Sim* self, GP(Result)* out)
{
    lbl_80405750->pool.Rewind();
    *out = NewResult(&lbl_80405750->pool);
    if (!*out) return 0;
    PORT_TEMP(Bodies, last)(self->owner);
    PORT_TEMP(Bodies, still)(self->owner);
    PORT_TEMP(Bodies, moving)(self->owner);
    PORT_TEMP(Bodies, done)(self->owner);
    PORT_TEMP(Bodies, hit)(self->owner);
    PORT_TEMP(Bodies, parked)(self->owner);
    Node* n;
    for (n = self->head; n; n = n->next) {
        Body* b = n->o;
        if (b->flags & lbl_8040706C) fn_8023DEF8(&last, b);
        else if (b->flags & lbl_80407070) fn_8023DEF8(&still, b);
        else fn_8023DEF8(&moving, b);
    }
    unsigned flags = lbl_80407084;
    n = 0;
    while ((n = still.Next(n)) != 0) {
        flags |= fn_80243944(self, out, n->o, &still, n);
        if (flags & lbl_80407090) goto fail;
    }
    int pass;
    for (pass = 0; pass <= 4; pass++) {
        for (n = moving.head; n;) {
            Body* b = n->o;
            flags &= ~lbl_80407088;
            flags |= fn_80243944(self, out, b, &still, 0);
            if (flags & lbl_80407090) goto fail;
            flags |= fn_802447A4(self, out, b, &hit, 0);
            if (flags & lbl_80407090) goto fail;
            flags |= fn_80244D8C(self, out, b, &parked, 0, &hit);
            if (flags & lbl_80407090) goto fail;
            flags |= fn_80244D8C(self, out, b, &moving, n, &hit);
            if (flags & lbl_80407090) goto fail;
            if (flags & lbl_80407088) {
                n = n->next;
            } else {
                Node* next = n->next;
                fn_8023E5B8(n, &done, 0);
                n = next;
            }
        }
        for (n = hit.head; n; n = hit.head) {
            Body* b = n->o;
            flags |= fn_80243944(self, out, b, &still, 0);
            if (flags & lbl_80407090) goto fail;
            flags |= fn_802447A4(self, out, b, &hit, n);
            if (flags & lbl_80407090) goto fail;
            flags |= fn_80244D8C(self, out, b, &parked, 0, &hit);
            if (flags & lbl_80407090) goto fail;
            fn_8023E5B8(n, &moving, 0);
        }
        if (!moving.head) break;
        for (n = done.head; n; n = done.head) fn_8023E5B8(n, &parked, 0);
    }
    if (pass > 4) {
        n = 0;
        while ((n = moving.Next(n)) != 0) {
            flags |= fn_80243944(self, out, n->o, &still, 0);
            if (flags & lbl_80407090) goto fail;
        }
    }
    while ((n = done.head) != 0) fn_8023E5B8(n, &still, 0);
    while ((n = moving.head) != 0) fn_8023E5B8(n, &still, 0);
    while ((n = parked.head) != 0) fn_8023E5B8(n, &still, 0);
    n = 0;
    while ((n = last.Next(n)) != 0) {
        Body* b = n->o;
        for (pass = 0; pass <= 4; pass++) {
            flags &= ~lbl_80407088;
            flags |= fn_80243944(self, out, b, &still, 0);
            if (flags & lbl_80407090) goto fail;
            if (!(flags & lbl_80407088)) break;
        }
    }
    while ((n = last.Next(n)) != 0) {
        flags |= fn_802453C8(self, out, n->o, &last, n);
        if (flags & lbl_80407090) goto fail;
    }
    if (!(*out)->hits) {
        if (*out) Delete(*out);
        *out = 0;
        DESTROY_LISTS();
        return 0;
    fail:
        DESTROY_LISTS();
        return 2;
    }
    int r = Has(flags, lbl_8040708C);
    DESTROY_LISTS();
    return r;
}
