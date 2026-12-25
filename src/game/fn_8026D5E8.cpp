#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=6 PPC_RANDDATA=1
#include "math/vec.h"
// Downward line query on the stack.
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
    Mark() { node = 0; prev = 0; next = 0; top = 0; last = -1; }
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
    Result(Pool* p) { pool = p; vt = lbl_80344E50; hits = 0; }
    Result() { pool = 0; vt = lbl_80344E50; hits = 0; }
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
        f30 = 0;
        t0 = 0.0f;
        t1 = 1.0f;
        U32 f = 0;
        f = Bits::Mix(f, lbl_80406FBC, lbl_80406FD4);
        f = Bits::Mix(f, lbl_80406FAC, lbl_80406FD0);
        f = Bits::Mix(f, lbl_80406FC0, lbl_80406FD8);
        flags.v = f;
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
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
};
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void SetVec(Vec3f& v, float x, float y, float z) { v.Set(x, y, z); }
struct QueryXZVt : Query {
    QueryXZVt(const EntityId& i) : Query(i) { vt = lbl_80384B20; }
};
struct QueryXZ : QueryXZVt {
    Ray ray;
    void SetTop(float y) { ray.Start().y = y; SetVec(Self(ray.Dir()), 0.0f, -1.0f, 0.0f); }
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
struct Path {
    char pad[0x18];
    S32 n;
    GP(Vec3f) pts;
    char pad20[8];
    F32 height;
};
// Mean height of the path's points above the ground, stored in the path and returned; the marker above 1e37
// means not measured yet. A point without ground 1 below it gets a second cast from the top.
extern "C" float fn_8026D5E8(Path* p)
{
    if (p->height > 1e37f) {
        int misses = 0;
        float sum = 0.0f;
        for (int i = 0; i < p->n; i++) {
            Vec3f* pt = &p->pts[i];
            PORT_TEMP0(QueryXZ, q);         // handed to guest code by address
            q.f14 = lbl_80405BF4;
            q.Above(*pt, 1.0f);
            lbl_80405750->pool.Rewind();
            int hit = lbl_80405750->Find(&q) != 0;
            if (!hit) {
                q.SetTop(lbl_80405900);
                hit = lbl_80405750->Find(&q) != 0;
            }
            if (!hit) misses++;
            else if (q.ray.hit.y < pt->y) sum += pt->y - q.ray.hit.y;
            fn_80004020(&q, 2);
        }
        if (misses == p->n) p->height = 0.0f;
        else p->height = sum / (float)(p->n - misses);
    }
    return p->height;
}
