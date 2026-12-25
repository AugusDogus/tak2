// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-plain: off the original's bounds update reads/writes through self[0x80], which random trials point at a few bytes above 0; the node pool stubs then store stack addresses into that region and the two sides differ by their stack layout. Steered runs give it a valid object.
// ppcdiff-run:  PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500080=0x92600000,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_RANDDATA=1 PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500080=0x92600000,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_FEWVALS=3 PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500080=0x92600000,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run:  PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500080=0x92600000,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_RANDDATA=1 PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500080=0x92600000,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_FEWVALS=3 PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_RET=fn_8023CF50=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500080=0x92600000,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run:  PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500080=0x92600000,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_RANDDATA=1 PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500080=0x92600000,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_FEWVALS=3 PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500080=0x92600000,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run:  PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500080=0x92600000,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_RANDDATA=1 PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500080=0x92600000,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_FEWVALS=3 PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000 PPC_RET=fn_8023CF50=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500080=0x92600000,0x92800028=0x92880000,0x9280001c=0x92810000,0x92810018=7,0x92810028=0x92820000,0x92820018=9,0x92820028=0,0x92880028=0,0x9288001c=0x92830000,0x92830018=5,0x92830028=0
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
typedef unsigned SizeT;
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
struct Prim;
struct Ray;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 lbl_803C5C9C;
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BD8, lbl_80405BDC;
extern const U32 lbl_80406FAC, lbl_80406FB4, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char lbl_80381640[], lbl_8037FC10[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
extern GP(Pool) lbl_80405754;                 // shape pool
extern F32 lbl_80406F68, lbl_80406F6C, lbl_80406F8C;   // pi, 2 pi, radians to degrees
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
struct Bits {
    U32 v;
    Bits() {}
    void Set(U32 x, U32 mask) { v = (v & ~mask) | (x & mask); }
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
struct Ray {
    S32 type;
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    GP(Prim) prim;
    S32 f30;
    Ray() {
        type = 1;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        t0 = 0.0f;
        t1 = 1.0f;
        U32 f = 0;
        f = Bits::Mix(f, lbl_80406FBC, lbl_80406FD4);
        f = Bits::Mix(f, lbl_80406FAC, lbl_80406FD0);
        f = Bits::Mix(f, lbl_80406FC0, lbl_80406FD8);
        flags.v = f;
        f30 = 0;
    }
    void SetSeg(const Vec3f& a, const Vec3f& b) { start = a; dir = b - a; }
    void SetKind(U32 k) { flags.v = (flags.v & ~lbl_80406FD4) | (k & lbl_80406FD4); }
    void SetMode(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
    Vec3f& Start() { return start; }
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

struct Touch { char p0[0x18]; GP(Obj) obj; char p1c[0xc]; GP(Touch) next; };
struct Hit { char p0[0x18]; GP(Obj) obj; GP(Touch) touches; char p20[8]; GP(Hit) next; };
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
struct M4 {
    F32 m[4][4];
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }
struct Inst;
struct Sphere { S32 pad; Vec3f c; F32 r; };
struct LodSet { GP(Sphere) s0; GP(Sphere) s1; union { GP(Sphere) s2; F32 d0; }; F32 d1; };
struct Bounder { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Update(Inst* i); };
struct Inst {
    U8 b0, flags; U16 h2; char pad4[0xc]; M4 m; Vec3f center; F32 radius; Vec3f lo; Vec3f hi;
    union { GP(Bounder) bounder; GP(Sphere) sphere; GP(LodSet) lods; };
    Sphere* Lod(float d)
    {
        if (!(h2 & 4)) return sphere;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
    void Bounds()
    {
        if (flags & 0x20) {
            bounder->Update(this);
        } else {
            Sphere* s = Lod(0.0f);
            if (s) {
                center = m.Transform(s->c);
                lo = Sub(center, radius);
                hi = Add(center, radius);
            }
        }
    }
};
// Fixed list of the objects touched by a query, passed to the model.
template <int N> struct Collected {
    S32 f0;
    S32 count, cap;
    GP(GP(Obj)) data;
    GP(Obj) buf[N];
    Collected() { count = 0; cap = N; data = buf; }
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
struct Mover { char pad[4]; VS8(a) VS5(b) virtual void Go(); };
struct Screen { char pad[0x54a0]; GP(char) game; };
struct OwnerVt {
    char pad[0x30];
    VS8(a) VS8(b) VS4(c) virtual void Hook(); VS8(d) VS7(e) virtual int Need();
};
struct Owner : OwnerVt {
    char p34[0x80 - 0x34];
    GP(Inst) inst;
    char p84[0x32c - 0x84];
    S32 state;
    char p330[0x364 - 0x330];
    S32 moved;
    char p368[0x408 - 0x368];
    GP(Mover) mover;
    char p40c[0x5bfc - 0x40c];
    char trail[0x6370 - 0x5bfc];
    F32 f6370;
};
extern "C" {
extern Id16 lbl_803C5CBC;
extern char lbl_80368728[];
extern Flags lbl_80405BC0, lbl_80405BFC, lbl_80405C00;
extern GP(Screen) lbl_80404EDC;
struct Clock { char p0[0x24]; F32 now; };
extern Clock lbl_803D525C;
int fn_8023CF50(Owner*, Vec3f*, Vec3f*);  // object bounds // out a2=3 a3=3
void fn_8023D020(Owner*, void*);          // in a2=4 ign a2=0
void fn_8023CA50(Owner*, int, int);
void fn_8011512C(Owner*, const char*, int, float);
void fn_8011E3FC(void*);
void fn_80251F14(Owner*);
}
struct BoxShape {
    S32 type;
    Vec3f lo, hi;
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
    void Destroy(int) asm("fn_80183B80");         // destructor
};

extern "C" void fn_801133F0(Owner* self)
{
    PORT_TEMP0(Vec3f, lo);
    PORT_TEMP0(Vec3f, hi);
    self->mover->Go();
    PORT_TEMP0(Collected<50>, near);
    if (fn_8023CF50(self, &lo, &hi)) {
        lbl_80405750->pool.Rewind();
        PORT_TEMP0(BoxQuery, q);
        q.SetTarget((Obj*)(void*)self);
        q.f1c = lbl_80405BFC | lbl_80405C00 | lbl_80405BD8 | lbl_80405BC0;
        q.shape.Set(lo, hi);
        near.Collect(lbl_80405750->Find(&q));
        q.Destroy(2);
    }
    fn_8023D020(self, &near);
    if (self->state != 7) fn_8011512C(self, "currentTime", 0, lbl_803D525C.now);
    if (!(self->f6370 <= 0.0f)) self->moved = 1;
    fn_8023CA50(self, self->moved, 0);
    self->moved = 0;
    self->Hook();
    self->inst->Bounds();
    if (!(PORT_F(U32, lbl_80404EDC->game, 0x4c) & 0x800)) fn_8011E3FC(self->trail);
    if (self->Need()) fn_80251F14(self);
}
