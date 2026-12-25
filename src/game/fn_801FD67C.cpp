// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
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
struct Mat { char p0[8]; Vec3f nrm; Vec3f Nrm() const { return nrm; } };
struct Contact { GP(Mat) mat; Vec3f pos; };
// What the ray hit: kind 0 is a triangle of a mesh, 1 a shape, 4 a plane.
struct Part {
    char p0[0x14];
    S32 kind;
    char p18[0x34 - 0x18];
    Contact tri;                        // 0x34
    char p44[0x64 - 0x44];
    Vec3f planePos, planeNrm;           // 0x64, 0x70
    Vec3f shapePos, shapeNrm;           // 0x7c, 0x88
    const Contact* Tri() const { const Contact* c = &tri; if (!tri.mat) c = 0; return c; }
};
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
    void Set(U32 x, U32 mask) { v = (v & ~mask) | (x & mask); }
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
        t0 = a;
        t1 = b;
        flags.v = (flags.v & ~lbl_80406FD4) | (lbl_80406FBC & lbl_80406FD4);
        flags.v = (flags.v & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
        flags.v = (flags.v & ~lbl_80406FD8) | (c & lbl_80406FD8);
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
        case 0: out = p->Tri()->mat->Nrm(); break;
        case 1: out = p->shapeNrm; break;
        case 4: out = p->planeNrm; break;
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
struct Def { char p0[0xc]; S32 id; };
struct Model { char p0[0x94]; GP(Def) def; };
struct Actor { char p0[0x80]; GP(Model) model; };
struct Curve;
struct Mover {
    GP(Actor) actor;
    GP(Curve) curve;
    char pad8[0x44 - 8];
    Vec3f pos;
    char pad50[0x8c - 0x50];
    S32 constant, ground, probe;
};
extern "C" {
extern S32 lbl_803D6A94[];
float fn_8026D5E8(Curve*);
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float Y(const Vec3f& v) { return v.y; }
// Keeps the follower on the ground: height of the hit below it, or the curve's own drop. Returns the ground normal.
extern "C" Vec3f fn_801FD67C(Mover* o)
{
    Vec3f up(0.0f, 1.0f, 0.0f);
    if (!o->constant && o->ground) {
        if (o->probe && o->actor && o->actor->model->def->id == lbl_803D6A94[0]) {
            QueryXZ q;
            q.f14 = lbl_80405BF4;
            const Ray* ray = &q.ray;
            q.Above(o->pos, 1.0f);
            if (Cast(&q)) {
                SetY(o->pos, q.ray.hit.y);
                ray->GetNormal(up);
            } else {
                float y = Y(o->pos);
                SetY(o->pos, y - fn_8026D5E8(o->curve));
            }
            fn_80004020(&q, 2);
        } else {
            float y = Y(o->pos);
            SetY(o->pos, y - fn_8026D5E8(o->curve));
        }
    }
    return up;
}
