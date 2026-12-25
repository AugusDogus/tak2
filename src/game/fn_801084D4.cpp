// ppcdiff-plain: off random trials with a tiny pool and node pointers store the caller's stack address through the pool list head; steered runs use valid pools
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=1.5 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0xc0400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=1.5 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0xc0400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=1.5 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x10,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0xc0400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=1.5 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0x40,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0xc0400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=1.5 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a3+0xc=0x500 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0xc0400000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=1.5 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a3+0xc=0x500 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0x40,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0xc0400000
#include "port/types.h"
#include "math/vec.h"
#include "game/alloc.h"
// Sphere overlap query against the collision manager lbl_80405750. Proved by fn_80092678. Needs port/types.h, math/vec.h, game/alloc.h.
//   SphereQuery q; Sphere& s = q.sphere; s.At(o->pos, 2.0f); q.f14 = lbl_80405BF4; int r = Cast(&q) != 0; fn_80181AE4(&q, 2);
struct Pool;
struct Result;
struct Query;
struct CollMgr;
struct Id16 { S32 w[4]; };
struct Flags {
    U32 v;
    Flags() {}
    Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
};
extern "C" {
extern GP(CollMgr) lbl_80405750;
extern Id16 lbl_803C5CEC;
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BF4;
extern char lbl_80381640[], lbl_8037FC10[], lbl_80373530[], lbl_80344E68[], lbl_80344E50[];
void fn_8021D378(CollMgr*, Result*, Pool*, Query*);   // runs the query: fills the result's hit list
void fn_80181AE4(Query*, int);                        // query destructor
}
// A block taken from the pool; its users have their vtable pointer at +0x10.
struct Chunk { GP(Pool) pool; S32 prev, self, end; };
struct Mark {
    GP(Chunk) node;
    GP(Mark) prev;
    GP(Mark) next;
    S32 top, last;
    Mark() { node = 0; prev = 0; next = 0; top = 0; last = -1; }
};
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
    GP(void) hits;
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
struct CollMgr {
    S32 f0;
    Pool pool;
    Result* Find(Query* q)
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
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Sphere {
    void At(const Vec3f& c, float r) { center = c; radius = r; }

    S32 type;
    Vec3f center;
    F32 radius;
    Sphere() { type = 4; ZeroVec(center); radius = 0.0f; }
    void Set(const Vec3f& c, float r) { center = c; radius = r; }
};
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24, f28;
    GP(void) f2c;
    GP(char) vt;
    StageEntity(const Id16& i, char* table) {
        vt = lbl_80381640;
        id = i;
        f10 = lbl_80405BBC;
        f14 = lbl_80405BEC;
        f18 = lbl_80405BBC;
        f1c = lbl_80405BBC;
        f20 = lbl_80405BBC;
        f24 = 1;
        f28 = 0;
        f2c = 0;
        vt = table;
    }
};
struct Filter {
    GP(char) vt;
    GP(Sphere) shape;
    Filter() { vt = lbl_80344E68; shape = 0; }
    void SetShape(Sphere* s) { shape = s; }
};
struct Targets { char p0[0x18]; S32 count; S32 f1c; GP(S32) ids; };
struct Query : StageEntity {
    S32 f34;
    Filter filter;
    GP(Targets) targets;
    S32 owns;
    Mark mark;
    Query(const Id16& i, char* table) : StageEntity(i, lbl_8037FC10) {
        f10 |= lbl_80405BC8;
        targets = 0;
        owns = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
        vt = table;
    }
    void SetTargets() {
        if (targets == 0) {
            f24 = 0;
            f28 = 0;
            return;
        }
        int n = targets->count;
        if (n > 1) {
            f24 = 1;
        } else {
            f24 = 0;
            if (n == 1) f28 = targets->ids[0];
            else f28 = 0;
        }
    }
};
struct SphereQuery : Query {
    Sphere sphere;
    SphereQuery(const Id16& i = lbl_803C5CEC) : Query(i, lbl_80373530) {
        f34 = 1;
        f2c = &sphere;
        filter.SetShape(&sphere);
        SetTargets();
    }
};
static inline Result* Cast(Query* q) { lbl_80405750->pool.Rewind(); return lbl_80405750->Find(q); }
struct Rail { char p0[0x3c]; Vec3f pos; };
// Sphere query of class lbl_80405BF4 around the point at +0x3c: the result node (hit list at +0x14) or 0.
extern "C" Result* fn_801084D4(Rail* o, float r)
{
    PORT_TEMP0(SphereQuery, q);
    Sphere& s = q.sphere;
    s.At(o->pos, r);
    q.f14 = lbl_80405BF4;
    Result* n = Cast(&q);
    fn_80181AE4(&q, 2);
    return n;
}
