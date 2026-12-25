#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x9250032c=0,0x9250040c=0x92600000,0x92600008=7,0x80405B40=0
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x9250032c=0,0x9250040c=0x92600000,0x92600008=7,0x80405B40=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x9250032c=0,0x9250040c=0x92600000,0x92600008=7,0x80405B40=1 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x9250032c=0,0x9250040c=0x92600000,0x92600008=1,0x92500008=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
// Collision queries on the stack (fn_800034B4, fn_8000AF5C). needs port/types.h, math/vec.h
struct Pool;
struct Mark;
struct Chunk { GP(Pool) pool; S32 prev, self, end; };   // block header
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
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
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
        n->pool->Free((Chunk*)n);
    } else
        Dtor(n, 3);
}
struct Flags {
    U32 v;
    Flags() { v = 0; }
    Flags(U32 x) { v = x; }
    void Insert(U32 val, U32 mask) { v = (v & ~mask) | (val & mask); }
};
struct Bits { S32 v; };   // collision layers
struct EntityId { S32 w[4]; };
extern "C" {
extern EntityId lbl_803C5CAC;
extern Bits lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BF4, lbl_80405BCC;
extern U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4;
extern U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern F32 lbl_80405900, lbl_80405908;
struct World;
extern GP(World) lbl_80405750;
struct Entity;
void fn_8021D378(World*, Result*, Pool*, Entity*);
void fn_80004020(void*, int);
}
struct Shape;
struct ShapeList { char pad[0x18]; S32 count; S32 f1c; GP(GP(Shape)) items; };
struct Entity {
    EntityId id;
    S32 f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Shape) f28;
    GP(Shape) f2c;
    GP(void) vt;
    Entity(const EntityId& i, void* table)
    {
        vt = lbl_80381640;
        id = i;
        f10 = lbl_80405BBC.v;
        f14 = lbl_80405BEC.v;
        f18 = lbl_80405BBC.v;
        f1c = lbl_80405BBC.v;
        f20 = lbl_80405BBC.v;
        f24 = 1;
        f28 = 0;
        f2c = 0;
        vt = table;
    }
};
struct Filter {
    GP(void) vt;
    GP(Shape) shape;
    Filter() { vt = lbl_80344E68; shape = 0; }
    void Set(Shape* s) { shape = s; }
};
struct Query : Entity {
    S32 f34;
    Filter filter;
    GP(ShapeList) list;
    S32 owned;
    Mark mark;
    Query(void* table) : Entity(lbl_803C5CAC, lbl_8037FC10)
    {
        f10 |= lbl_80405BC8.v;
        list = 0;
        owned = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
        vt = table;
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
                if (n == 1) f28 = list->items[0];
                else f28 = 0;
            }
        }
    }
    void SetShape(Shape* s)
    {
        f24 = 0;
        f34 = 1;
        f2c = s;
        filter.Set(s);
    }
    void Destroy(int) asm("fn_80004020");
};
static inline void SetBits(U32& f, U32 v, U32 m) { f = (f & ~m) | (v & m); }
static inline U32 Ins(U32 f, U32 v, U32 m) { return (f & ~m) | (v & m); }
static inline U32 DefaultFlags()
{
    U32 v = Ins(0, lbl_80406FBC, lbl_80406FD4);
    v = Ins(v, lbl_80406FAC, lbl_80406FD0);
    return Ins(v, lbl_80406FC0, lbl_80406FD8);
}
struct Shape {
    S32 kind;
    Vec3f start, dir;
    U32 flags;
    F32 lo, hi;
    char pad[8];
    S32 hit;
    Vec3f point;
    Shape(U32 f)
    {
        kind = 1;
        start.Set(0.0f, 0.0f, 0.0f);
        dir.Set(1.0f, 0.0f, 0.0f);
        lo = 0.0f;
        hi = 1.0f;
        flags = f;
        hit = 0;
    }
};
struct QueryXZ : Query {
    Shape shape;
    QueryXZ() : Query(lbl_80384B20), shape(DefaultFlags())
    {
        SetShape(&shape);
    }
};
// start and direction of the ray; `s` and `d` are the shape's own vectors, bound once by the caller
static inline void PutDown(Vec3f& s, Vec3f& d, float x, float y, float z, float a, float b, float c)
{
    s.y = y;
    d.Set(a, b, c);
    s.x = x;
    s.z = z;
}
static inline void DefaultRay(Vec3f& s, Vec3f& d) { PutDown(s, d, 0.0f, lbl_80405900, 0.0f, 0.0f, -1.0f, 0.0f); }
static inline void RayFrom(Vec3f& s, Vec3f& d, const Vec3f& p) { PutDown(s, d, p.x, p.y + 0.25f, p.z, 0.0f, -1.0f, 0.0f); }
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
struct State { S32 f0, f4, id; };
struct StateList { GP(State) s[1]; State* operator[](int i) { return s[i]; } };
struct Hook { char p0[0xa]; S16 fa; };
struct Model { char p0[0xf0]; GP(Hook) hook; };
struct Actor {
    char p0[0x34];
    Vec3f pos;
    char p40[0x64 - 0x40];
    Vec3f vel;
    char p70[0x80 - 0x70];
    GP(Model) model;
    char p84[0x2d4 - 0x84];
    F32 gravity;
    char p2d8[0x32c - 0x2d8];
    S32 cur;
    char p330[0x374 - 0x330];
    Vec3f prev;
    char p380[0x3a8 - 0x380];
    F32 vy;
    char p3ac[0x40c - 0x3ac];
    StateList states;
};
struct Self { GP(Actor) actor; S32 f4; S32 landed; F32 time; };
extern "C" {
extern S32 lbl_80405B40;            // static velocity initialised
extern Vec3f lbl_803BE9A0;          // static velocity
extern F32 lbl_803D527C[];
}
extern "C" void fn_800034B4(Self* self, float dt) {
    Actor* o = self->actor;
    if (o->states[o->cur]->id == 7) {
        if (!lbl_80405B40) {
            lbl_803BE9A0.Set(0.0f, -0.1f, 0.0f);
            lbl_80405B40 = 1;
        }
        self->actor->pos = self->actor->prev + lbl_803BE9A0 * dt;
        return;
    }
    if (self->landed == 0) {
        PORT_TEMP0(QueryXZ, q);
        q.Update();
        Vec3f& st = q.shape.start;
        Vec3f& di = q.shape.dir;
        q.shape.hi = lbl_80405908;
        DefaultRay(st, di);
        q.shape.lo = 0.0f;
        SetBits(q.shape.flags, lbl_80406FBC, lbl_80406FD4);
        SetBits(q.shape.flags, lbl_80406FAC, lbl_80406FD0);
        SetBits(q.shape.flags, lbl_80406FC4, lbl_80406FD8);
        q.f14 = lbl_80405BF4.v;
        RayFrom(st, di, self->actor->pos);
        if (Cast(&q)) {
            Vec3f& p = self->actor->pos;
            float y = q.shape.point.y;
            if (!(p.y - 0.1f >= y)) {
                p.y = y;
                self->landed = 1;
            }
        }
        if (self->landed == 0) {
            self->actor->vel.y = -self->actor->gravity * dt + self->actor->vy;
            self->actor->pos = self->actor->prev + self->actor->vel * dt;
        }
        q.Destroy(2);
    }
    if (!(lbl_803D527C[0] <= self->time)) {
        self->actor->model->hook->fa = 1;
        self->time = 3.39e+38f;
    }
}
