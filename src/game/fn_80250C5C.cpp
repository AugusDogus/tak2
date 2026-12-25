// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=1,fn_8021E898=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=1,fn_8021E898=2455764992 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=1,fn_8021E898=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=1,fn_8021E898=2455764992 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=1,fn_8021E898=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92810000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=1,fn_8021E898=2455764992 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92810000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=1,fn_8021E898=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92810000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=1,fn_8021E898=2455764992 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92810000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=0,fn_8021E898=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=0,fn_8021E898=2455764992 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=0,fn_8021E898=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=0,fn_8021E898=2455764992 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=0,fn_8021E898=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92810000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=0,fn_8021E898=2455764992 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92810000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=0,fn_8021E898=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92810000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=0,fn_8021E898=2455764992 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92810000
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
#ifdef TAK2_HOST
typedef __SIZE_TYPE__ SizeT;
#else
typedef unsigned SizeT;
#endif
struct Pool;
struct Mark;
struct Chunk {
    GP(Pool) pool;
    S32 prev, self, end;
    Chunk() {}
    virtual ~Chunk();
};
extern "C" Chunk* fn_80181434(Chunk*, Pool*);   // constructor of the marker node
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
    void Rewind();
};
struct Mark {
    GP(Chunk) node;
    GP(Mark) prev;
    GP(Mark) next;
    S32 top;
    S32 last;
    void Clear()
    {
        node = 0;
        prev = 0;
        next = 0;
        top = 0;
        last = -1;
    }
    Mark() { Clear(); }
    void Release()
    {
        if (node) {
            Pool* p = node->pool;
            if (this == p->marks) p->marks = prev;
            prev->next = next;
            if (next) next->prev = prev;
            node->~Chunk();
            p->Free(node);
            Clear();
        }
    }
    void Set(Pool* p)
    {
        Release();
        int off = p->top;
        Chunk* n = (Chunk*)p->Alloc(sizeof(Chunk));
        if (n) {
            fn_80181434(n, p);
            node = n;
            prev = p->marks;
            next = 0;
            top = p->top;
            last = off;
            p->marks->next = this;
            p->marks = this;
        }
    }
};
inline void Pool::Rewind()
{
    top = marks->top;
    last = marks->last;
    limit = size;
}
// Collision query classes: CStageEntity <- CQuery <- CQuerySeg (segment). Vtable pointers are plain members here.
struct Obj;
struct Id16 { S32 w[4]; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; } };
struct Ray;
extern "C" {
extern Id16 lbl_803C5CBC;
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BC0;
extern char lbl_80381640[], lbl_8037FC10[], lbl_80368728[], lbl_80344E68[], lbl_80344E50[];
extern GP(Pool) lbl_80405754;                 // shape pool
}
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Obj) f28;
    GP(void) f2c;
    GP(char) vt;
    StageEntity(const Id16& i) {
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
    }
};
struct Filter {
    GP(char) vt;
    GP(Ray) ray;
    Filter() { vt = lbl_80344E68; ray = 0; }
    void SetRay(Ray* r) { ray = r; }
};
struct Targets : Chunk {
    char p14[4];
    S32 count; S32 f1c; GP(GP(Obj)) ids;
};
extern "C" Targets* fn_8021E898(Pool*, ...);     // array of the objects in the list, up to the first 0
struct Query;
struct QueryVt : StageEntity {
    QueryVt(const Id16& i) : StageEntity(i) { vt = lbl_8037FC10; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(Targets) targets;
    S32 owns;
    Mark mark;
    Query(const Id16& i) : QueryVt(i) {
        f10 |= lbl_80405BC8;
        targets = 0;
        owns = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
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
    void FreeTargets() {
        if (owns) {
            mark.Release();
            if (targets) {
                Targets* t = targets;
                if (t->pool) {
                    t->~Targets();
                    t->pool->Free(t);
                } else
                    delete t;
            }
        }
    }
    void SetTarget(Obj* o) {
        FreeTargets();
        if (f34) {
            f28 = o;
            f24 = 0;
        }
        if (!o) {
            targets = 0;
            owns = 0;
        } else {
            targets = fn_8021E898(lbl_80405754, o, 0);
            Pool* p = lbl_80405754;
            owns = 1;
            mark.Set(p);
        }
    }
};
struct BoxShape {
    S32 type;
    Vec3f lo, hi;
    Flags f1c;
    S32 f20;
    Flags f24;
    BoxShape() { type = 3; }
    Vec3f& Lo() { return lo; }
    Vec3f& Hi() { return hi; }
    void Set(const Vec3f& l, const Vec3f& h) { Lo() = l; Hi() = h; }
};
struct BoxQueryVt : Query {
    BoxQueryVt(const Id16& i) : Query(i) { vt = lbl_80368728; }
};
struct BoxQuery : BoxQueryVt {
    BoxShape shape;
    BoxQuery(const Id16& i = lbl_803C5CBC) : BoxQueryVt(i) {
        f34 = 1;
        f2c = &shape;
        filter.SetRay((Ray*)(void*)&shape);
        SetTargets();
    }
    void SetMask(U32 f) { shape.f24.v = f; shape.f1c.v = f; f1c.v = f; }
    void Destroy(int) asm("fn_80183B80");         // destructor
};
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(char) hits;
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, Pool* p) throw() { return p->Alloc(n); }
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

struct Engine;
extern "C" {
extern GP(Engine) lbl_80405750;
void fn_8021D378(Engine*, Result*, Pool*, Query*);
}
struct Engine {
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
struct Touch { char p0[0x18]; GP(Obj) obj; char p1c[0x28 - 0x1c]; GP(Touch) next; };
struct Hit { char p0[0x1c]; GP(Touch) touches; char p20[8]; GP(Hit) next; };
// Fixed list of the objects touched by a query, passed to the chain model.
template <int N> struct Collected {
    S32 f0;
    S32 count, cap;
    GP(GP(Obj)) data;
    GP(Obj) buf[N];
    Collected() { count = 0; cap = N; data = buf; }
    Collected* Self() { return this; }
    void Collect(Result* r)
    {
        if (!r) return;
        for (Hit* h = (Hit*)(void*)r->hits; h; h = h->next)
            for (Touch* t = h->touches; t; t = t->next) {
                if (count >= cap) return;
                data[count++] = t->obj;
            }
    }
};

struct Obj {
    char p0[0x134];
    Flags mask;           // 0x134
};
// Virtuals of an object: vptr at +0x30, slot 36 (+0x128) tells whether it has to be refreshed.
struct Owner { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS4(e) virtual int Need(); };
extern "C" {
void fn_801BCD70(int);                   // profiler begin
void fn_801BCE44(int);                   // profiler end
int fn_8023CF50(Obj*, Vec3f*, Vec3f*);   // object bounds // out a2=3 a3=3
void fn_8023D020(Obj*, void*);           // in a2=4
void fn_8023CA50(Obj*, int, int);
void fn_80251F14(Obj*);
}
// Moves the object: collects what its bounds touch, hands the list to fn_8023D020 and refreshes the object if needed.
extern "C" void fn_80250C5C(Obj* self, int arg)
{
    Vec3f lo, hi;
    fn_801BCD70(0x1b);
    Collected<50> near;
    if (fn_8023CF50(self, &lo, &hi)) {
        lbl_80405750->pool.Rewind();
        BoxQuery q;
        q.shape.Set(lo, hi);
        q.SetMask(lbl_80405BC0.v | self->mask.v);
        q.SetTarget(self);
        near.Collect(lbl_80405750->Find(&q));
        q.Destroy(2);
    }
    fn_8023D020(self, &near);
    fn_801BCE44(0x1b);
    fn_8023CA50(self, arg, 0);
    if (((Owner*)self)->Need()) fn_80251F14(self);
}
