#include "port/types.h"
#include "math/vec.h"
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
extern char lbl_80344E50[], lbl_80344E68[], CStageEntity__vtable[], CQuery__vtable[], lbl_80384B20[];
}
#ifdef TAK2_HOST
typedef __SIZE_TYPE__ SizeT;
#else
typedef unsigned SizeT;
#endif
struct Result : Chunk {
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
extern EntityId kClass_68000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, lbl_80405BC0;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FC8;
extern const U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern F32 lbl_80405900, lbl_80405908;
extern GP(World) gCollision;
void CCollisionMgr_Cast(World*, Result*, Pool*, Entity*);
void CQuery__dtor(void*, int);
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
        vt = CStageEntity__vtable;
        id = i;
        f10 = kLayerNone;
        f14 = kLayerAll;
        f18 = kLayerNone;
        f1c = kLayerNone;
        f20 = kLayerNone;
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
    QueryVt(const EntityId& i) : Entity(i) { vt = CQuery__vtable; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(ShapeList) list;
    S32 owned;
    Mark mark;
    Query(const EntityId& i) : QueryVt(i)
    {
        f10 |= kLayer20000000;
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
struct Tri { char p0[0x58]; U16 material; };
struct Face { char p0[4]; U16 material; Vec3f normal; Vec3f Normal() const { return normal; } };
struct FaceHit { GP(Face) face; Vec3f pos; };
struct Part {
    char p0[0x14];
    S32 kind;
    char p18[4];
    GP(Tri) mesh;
    char p20[0x34 - 0x20];
    FaceHit tri;
    char p44[0x70 - 0x44];
    Vec3f nrm4;             // 0x70
    char p7c[0x88 - 0x7c];
    Vec3f nrm1;             // 0x88
    const FaceHit* Tri() const { const FaceHit* r = &tri; if (!tri.face) r = 0; return r; }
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
    int GetNormal(Vec3f& out) const
    {
        if (!IsSolid()) return 0;
        const Part* p = prim;
        switch (p->kind) {
        case 0: out = p->Tri()->face->Normal(); break;
        case 1: out = p->nrm1; break;
        case 4: out = p->nrm4; break;
        default: return 0;
        }
        return 1;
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
    void Destroy(int) asm("CQuery__dtor");
    QueryXZ* Self() { return this; }
    Ray& GetRay() { return ray; }
    QueryXZ(const EntityId& i = kClass_68000000) : QueryXZVt(i) {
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
        CCollisionMgr_Cast(this, n, p, q);
        if (!n->hits) {
            Delete(n);
            n = 0;
        }
        return n;
    }
};
static inline Result* Cast(Entity* q) { gCollision->pool.Rewind(); return gCollision->Find(q); }
struct Link { char p0[0x1c]; GP(Part) part; char p20[8]; GP(Link) next; };
struct Hit { char p0[0x18]; GP(U32) owner; GP(Link) parts; char p20[8]; GP(Hit) next; };
struct TypeId { U32 value, mask; };
extern "C" TypeId kClass_40000000[];
extern "C" Vec3f lbl_803D6148;           // up
static inline int IsType(const U32* o, const TypeId* t) { return (*o & t->mask) == t->value; }
static inline const Hit* FindHit(const Hit* h, const Ray* s)
{
    for (; h; h = h->next)
        for (const Link* x = h->parts; x; x = x->next)
            if (x->part == s->prim) return h;
    return 0;
}
// Surface material of the primitive that was hit, 0xffff if it has none.
static inline U16 Material(const Ray* s, const Result* r)
{
    if (r && s->IsSolid()) {
        const Part* p = s->prim;
        switch (p->kind) {
        case 0:
            return p->Tri()->face->material;
        case 1:
            if (IsType(FindHit((const Hit*)(const void*)r->hits, s)->owner, kClass_40000000)) return p->mesh->material;
            break;
        }
    }
    return 0xffff;
}
// Height of the ground below (x, y + up, z), its normal and its material; y itself when there is none.
extern "C" float fn_802F149C(float x, float z, float y, float up, Vec3f* normal, U16* material)
{
    gCollision->pool.Rewind();
    PORT_TEMP0(QueryXZ, q);         // handed to guest code by address
    q.f14 = lbl_80405BC0;
    q.Set(x, y + up, z);
    const Ray* ray = &q.ray;
    // Two variables on purpose: with one, both null tests share a compare in cr7.
    const Result* found = gCollision->Find(&q);
    const Result* r = found;
    if (!found) {
        *normal = lbl_803D6148;
        *material = 0xffff;
        q.Destroy(2);
        return y;
    }
    ray->GetNormal(*normal);
    *material = Material(ray, r);
    float h = q.ray.hit.Ref().y;
    q.Self()->Destroy(2);
    return h;
}
