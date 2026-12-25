#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=2 PPC_AFTER=fn_8021D378:a2+0x14=0x91B00000;fn_8021D378:a4+0x88=0x91A00000 PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=1,0x91A00014=0,0x91A00034=0,0x91B0001c=0,0x91B00028=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_AFTER=fn_8021D378:a2+0x14=0x91B00000;fn_8021D378:a4+0x88=0x91A00000 PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=3,0x91A00014=4,0x91A00034=0,0x91B0001c=0,0x91B00028=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_AFTER=fn_8021D378:a2+0x14=0x91B00000;fn_8021D378:a4+0x88=0x91A00000 PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=1,0x91A00014=1,0x91A00034=0,0x91B0001c=0,0x91B00028=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_AFTER=fn_8021D378:a2+0x14=0x91B00000;fn_8021D378:a4+0x88=0x91A00000 PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=3,0x91A00014=1,0x91A00034=0,0x91B0001c=0,0x91B00028=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_AFTER=fn_8021D378:a2+0x14=0x91B00000;fn_8021D378:a4+0x88=0x91A00000 PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=3,0x91A00014=0,0x91A00034=0,0x91B0001c=0,0x91B00028=0
// ppcdiff-run: PPC_SEEDSTUB=1  PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=1,0x91A00014=0,0x91A00034=0,0x91B0001c=0,0x91B00028=0
// ppcdiff-run: PPC_SEEDSTUB=1  PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=3,0x91A00014=0,0x91A00034=0,0x91B0001c=0,0x91B00028=0
#include "math/vec.h"
// Collision queries on the stack; needs port/types.h, math/vec.h. CStageEntity (Entity) <- CQuery (Query) <- vertical
// line query (QueryXZ). Vtable pointers are plain members here.
struct Pool;
struct Mark;
// Header of a block of the stack-like pool.
struct Chunk {
    GP(Pool) pool;
    S32 prev, self, end;
};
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
};
inline void Pool::Rewind()
{
    top = marks->top;
    last = marks->last;
    limit = size;
}
extern "C" {
extern char lbl_80344E50[], lbl_80344E68[], lbl_80381640[], lbl_8037FC10[], lbl_80384B20[];
}
struct Result : Chunk {
    GP(void) vt;
    GP(char) hits;
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Pool* p) throw() { return p->Alloc(n); }
    Result(Pool* p) { hits = 0; vt = lbl_80344E50; pool = p; }
    Result() { pool = 0; hits = 0; vt = lbl_80344E50; }
};
static inline Result* NewResult(Pool* p) { if (p) return new (p) Result(p); return new Result; }
static inline void Dtor(Result* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Result* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free(n);
    } else
        Dtor(n, 3);
}
// Set of layer bits.
struct Flags {
    U32 v;
    Flags() {}
    Flags(const Flags& o) { v = o.v; }
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
};
struct EntityId { S32 w[4]; };
struct World;
struct Entity;
struct Ray;
struct Part;
extern "C" {
extern EntityId lbl_803C5CAC;
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BF4, lbl_80405BCC;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FC8;
extern const U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern F32 lbl_80405900, lbl_80405908;
extern GP(World) lbl_80405750;
void fn_8021D378(World*, Result*, Pool*, Entity*);
void fn_80004020(void*, int);
}
struct ShapeList { char pad[0x18]; S32 count; S32 f1c; GP(S32) ids; };
struct Entity {
    EntityId id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24;
    S32 f28;
    GP(Ray) f2c;
    GP(char) vt;
    Entity(const EntityId& i)
    {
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
    void Set(Ray* r) { ray = r; }
};
struct QueryVt : Entity {
    QueryVt(const EntityId& i) : Entity(i) { vt = lbl_8037FC10; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(ShapeList) list;
    S32 owned;
    Mark mark;
    Query(const EntityId& i) : QueryVt(i)
    {
        f10 |= lbl_80405BC8;
        list = 0;
        owned = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
    }
    void Update()
    {
        if (!list) {
            f24 = 0;
            f28 = 0;
        } else {
            int n = list->count;
            if (n > 1) {
                f24 = 1;
            } else {
                f24 = 0;
                if (n == 1) f28 = list->ids[0];
                else f28 = 0;
            }
        }
    }
};
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Bits {
    U32 v;
    Bits() {}
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
struct Ray {
    S32 kind;
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    GP(Part) prim;
    S32 f30;
    Vec3f hit;
    Ray() {
        kind = 1;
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
    void Init(U32 c, float a, float b) {
        U32 f = flags.v;
        f = Bits::Mix(f, lbl_80406FBC, lbl_80406FD4);
        f = Bits::Mix(f, lbl_80406FAC, lbl_80406FD0);
        f = Bits::Mix(f, c, lbl_80406FD8);
        flags.v = f;
        t1 = b;
        t0 = a;
    }
    int IsSolid() const
    {
        U32 k = flags.v & lbl_80406FD8;
        return k == lbl_80406FC4 || k == lbl_80406FC8;
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
};
struct QueryXZVt : Query {
    QueryXZVt(const EntityId& i) : Query(i) { vt = lbl_80384B20; }
};
struct QueryXZ : QueryXZVt {
    Ray ray;
    void SetTop(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, -1.0f, 0.0f); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    QueryXZ(const EntityId& i = lbl_803C5CAC) : QueryXZVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.Set(&ray);
        Update();
        ray.Init(lbl_80406FC4, 0.0f, lbl_80405908);
        SetTop(lbl_80405900);
        SetXZ(0.0f, 0.0f);
    }
};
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
static inline Result* Cast(Entity* q) { lbl_80405750->pool.Rewind(); return lbl_80405750->Find(q); }
struct Mat { char p0[4]; U16 id; };
struct MatRef { GP(Mat) mat; };
struct Tri { char p0[0x58]; U16 f58; };
struct Part {
    char p0[0x14]; S32 kind; char p18[4]; GP(Tri) tri; char p20[0x34 - 0x20]; MatRef ref;
    const MatRef* Mtl() const { const MatRef* m = &ref; if (!ref.mat) m = 0; return m; }
};
struct Link { char p0[0x1c]; GP(Part) part; char p20[8]; GP(Link) next; };
struct Hit { char p0[0x18]; GP(U32) owner; GP(Link) parts; char p20[8]; GP(Hit) next; };
struct Mdl { char p0[0x8c]; F32 scale; };
struct Slots {
    char p0[0x18];
    virtual void Q0();
    virtual void Q1(int, int, void*);
};
struct Obj {
    char p0[0x34];
    Vec3f pos;                      // 0x34
    char p40[0x70 - 0x40];
    Vec3f spin;                     // 0x70
    char p7c[0x80 - 0x7c];
    GP(Mdl) mdl;                    // 0x80
    char p84[0xb0 - 0x84];
    S32 ground;                     // 0xb0
    char pb4[0x204 - 0xb4];
    S32 slot;                       // 0x204
    char p208[4];
    S32 turnX, turnY, turnZ;        // 0x20c
    S32 f218;
    char p21c[0x224 - 0x21c];
    S32 f224, f228;
    S32 snapX, snapY, snapZ, snapS; // 0x22c
    char p23c[0x250 - 0x23c];
    S32 f250;
    char p254[0x2a0 - 0x254];
    Vec3f ang, angTo;               // 0x2a0, 0x2ac
    Vec3f v2b8;
    Vec3f scale;                    // 0x2c4
    char p2d0[0x2dc - 0x2d0];
    Vec3f scaleTo;                  // 0x2dc
    Vec3f v2e8, v2f4;
    F32 f300, f304;
};
extern "C" {
void fn_80208090(Obj*);
void fn_8023AF58(Obj*, float);
void fn_8023C578(Obj*, U16);
void fn_8023C384(Obj*, int);
void fn_8023BFA4(Obj*);
}
static inline int NonZero(const Vec3f& v)
{
    int nz = 0;
    if (v.x != 0.0f || v.y != 0.0f || v.z != 0.0f) nz = 1;
    return nz;
}
static inline const Hit* FindHit(const Hit* h, const Ray* s)
{
    for (; h; h = h->next)
        for (const Link* x = h->parts; x; x = x->next)
            if (x->part == s->prim) return h;
    return 0;
}
struct TypeId { U32 value, mask; };
extern "C" TypeId lbl_803C5C6C[];
static inline int IsType(const U32* o, const TypeId* t) { return (*o & t->mask) == t->value; }
static inline U16 Material(const Ray* s, Result* r)
{
    if (s->IsSolid()) {
        const Part* p = s->prim;
        switch (p->kind) {
        case 0:
            return p->Mtl()->mat->id;
        case 1:
            if (IsType(FindHit((Hit*)(void*)r->hits, s)->owner, lbl_803C5C6C)) return p->tri->f58;
            break;
        }
    }
    return 0xffff;
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
// Ends finished turns and scalings, then samples the colour of the ground below the object.
extern "C" void fn_80209BA4(Obj* o)
{
    if (!o->f250) return;
    if (o->turnX && __builtin_fabsf(o->ang.x - o->angTo.x) < 0.0001f) {
        o->turnX = 0;
        o->spin.x = 0.0f;
    }
    if (o->turnY && __builtin_fabsf(o->ang.y - o->angTo.y) < 0.0001f) {
        o->turnY = 0;
        o->spin.y = 0.0f;
    }
    if (o->turnZ && __builtin_fabsf(o->ang.z - o->angTo.z) < 0.0001f) {
        o->turnZ = 0;
        o->spin.z = 0.0f;
    }
    if (o->f218) o->f218 = NonZero(o->v2b8);
    if (o->f224) {
        fn_80208090(o);
        if (o->v2e8.x != 0.0f && __builtin_fabsf(o->scale.x - o->scaleTo.x) < 0.0001f) {
            o->v2e8.x = 0.0f;
            if (o->snapX) fn_8023AF58(o, 0.0f);
        }
        if (Y(o->v2e8) != 0.0f && __builtin_fabsf(o->scale.y - o->scaleTo.y) < 0.0001f) {
            SetY(o->v2e8, 0.0f);
            if (o->snapY) fn_8023AF58(o, 0.0f);
        }
        if (Z(o->v2e8) != 0.0f && __builtin_fabsf(o->scale.z - o->scaleTo.z) < 0.0001f) {
            SetZ(o->v2e8, 0.0f);
            if (o->snapZ) fn_8023AF58(o, 0.0f);
        }
        S32 a = 0;
        if (o->v2e8.x != 0.0f || Y(o->v2e8) != 0.0f || Z(o->v2e8) != 0.0f) a = 1;
        o->f224 = a;
        S32 b = 0;
        const Vec3f& v = o->v2f4;
        if (v.x != 0.0f || v.y != 0.0f || v.z != 0.0f) b = 1;
        o->f228 = b;
    }
    if (o->f304 != 0.0f && __builtin_fabsf(o->mdl->scale - o->f300) < 0.0001f) {
        o->f304 = 0.0f;
        if (o->snapS) fn_8023AF58(o, 0.0f);
    }
    if (o->ground == 1 || o->ground == 3) {
        PORT_TEMP0(QueryXZ, q);         // handed to guest code by address
        q.f14 = lbl_80405BF4;
        const Ray* ray = &q.ray;
        q.Above(o->pos, 1.0f);
        Result* r = Cast(&q);
        if (r) {
            fn_8023C578(o, Material(ray, r));
            if (o->ground == 3) fn_8023C384(o, 4);
        } else {
            fn_8023C578(o, 0xffff);
        }
        fn_80004020(&q, 2);
    }
    fn_8023BFA4(o);
    if (o->slot >= 0) ((Slots*)((char*)o + 0x194))->Q1(o->slot, 0, o);
}
