#include "port/types.h"
#include "math/vec.h"
// Collision queries on the stack (fn_800034B4, Gator__CheckLeap). needs port/types.h, math/vec.h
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
extern char lbl_80344E50[], lbl_80344E68[], CStageEntity__vtable[], CQuery__vtable[], lbl_80384B20[];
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
extern EntityId kClass_68000000;
extern Bits kLayerNone, kLayerAll, kLayer20000000, kLayerC0000000, kLayer10000000;
extern U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4;
extern U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern F32 lbl_80405908;
struct World;
extern GP(World) gCollision;
struct Entity;
void CCollisionMgr_Cast(World*, Result*, Pool*, Entity*);
void CQuery__dtor(void*, int);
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
        vt = CStageEntity__vtable;
        id = i;
        f10 = kLayerNone.v;
        f14 = kLayerAll.v;
        f18 = kLayerNone.v;
        f1c = kLayerNone.v;
        f20 = kLayerNone.v;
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
    Query(void* table) : Entity(kClass_68000000, CQuery__vtable)
    {
        f10 |= kLayer20000000.v;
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
    void Destroy(int) asm("CQuery__dtor");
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
static inline void RayFrom(Vec3f& s, Vec3f& d, const Vec3f& p, float up) { PutDown(s, d, p.x, p.y + up, p.z, 0.0f, -1.0f, 0.0f); }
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
struct Anim { char pad[0xc]; virtual void Play_pad0(); virtual void Play(const char*); };
struct Model { char p0[0x104]; U32 flags; };
struct Actor {
    char p0[0x34];
    Vec3f pos;
    char p40[0x64 - 0x40];
    Vec3f vel;
    char p70[0x80 - 0x70];
    GP(Model) model;
    char p84[0xa8 - 0x84];
    GP(Anim) anim;
    char pac[0x15c - 0xac];
    GP(Vec3f) center;
    char p160[0x1f8 - 0x160];
    S32 f1f8;
    char p1fc[0x4e0 - 0x1fc];
    Vec3f move;
    char p4ec[0x538 - 0x4ec];
    S32 f538;
    void SetMove(const Vec3f& v) { move.x = v.x; move.z = v.z; }
};
struct Script { char p0[0xc8]; GP(Actor) self; };
struct Game { char p0[0x38fc]; GP(void) splash; };
struct Hit { Vec3f pos, normal; GP(char) surface; };
struct Segment { Vec3f a, b; Segment(const Vec3f& x, const Vec3f& y) : a(x), b(y) {} };
extern "C" {
extern F32 lbl_80406F68;   // pi
extern char gEvents[];
extern GP(void) gWater;
extern GP(void) gSplashes;
extern GP(Game) gWorld;
extern Vec3f lbl_803D613C;              // landing velocity
Actor* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
float atan2f(float, float);
void fn_80205680(void*, float);
void fn_80205600(void*, float);
int CActor_GetBoneMatrix(void*, const char*, unsigned char*);
Vec3f CActor_GetBonePos(void* actor, int node);
void CEventDispatcher_SendTo(void*, int, int, void*, void*);
void CSimple_UpdateCollisionMask(void*);
void fn_8020B4F8(void*);
void fn_802057D4(void*, float, float, float);
int fn_802DD678(void*, Segment*, Hit*, int);
int fn_802FC184(void*, Segment*, Hit*, int);
int fn_80088880(void*, int, Vec3f*);
}
static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline float LenXZ(const Vec3f& d) { return sqrtf(d.x * d.x + d.z * d.z); }
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline float Pitch(const Vec3f& v) { float y = v.y; return -Atan2(y, LenXZ(v)); }

// Script, per frame during a leap at target arg0 (arg1 = height below which to probe for an
// early impact). Returns 0 while flying, 2 on an early impact, 3 on landing.
extern "C" void Gator__CheckLeap(Script* a, void* b) {
    Actor* o = ts_PopInt(a, b);
    float probeBelow = ts_PopFloat(a, b);
    Actor* self = a->self;
    fn_80205680(self, Yaw(self->vel));
    fn_80205600(self, Pitch(self->vel));
    if (!(self->model->flags & 0x40)) {
        // reached the target: tell it, and play the grab animation once
        unsigned char node;
        CActor_GetBoneMatrix(self, "nose", &node);
        Vec3f np = CActor_GetBonePos(self, node);
        Vec3f tp(o->center->x, o->center->y, o->center->z);
        Vec3f d = np - tp;
        if (!((d * d).Ref().Sum() >= 1.0f)) {
            CEventDispatcher_SendTo(gEvents, 0x300ad, 0, self, o);
            self->model->flags |= 0x40;
            self->anim->Play("gator_bite");
        }
    }
    if (!(Y(self->vel) >= 0.0f) && self->f1f8 != -1) {
        self->f1f8 = -1;
        CSimple_UpdateCollisionMask(self);
    }
    int result = 0;
    self->SetMove(self->vel);
    if (!(Y(self->vel) >= 0.0f)) {
        unsigned char node;
        CActor_GetBoneMatrix(self, "nose", &node);
        Vec3f np = CActor_GetBonePos(self, node);
        if (!(self->model->flags & 0x100) && !(np.y >= probeBelow)) {
            Hit hit;
            Segment s(np, np);
            s.a.y = np.y + 5.0f;
            if (fn_802DD678(gWater, &s, &hit, 0) || fn_802FC184(gSplashes, &s, &hit, 0) != -1) {
                self->model->flags ^= 0x80;
                result = 2;
                Vec3f p = self->pos;
                p.y = hit.pos.y;
                fn_80088880(gWorld->splash, 0, &p);
            }
        }
        if (self->model->flags & 0x100) {
            // landing check: ground just below the node
            gCollision->pool.Rewind();
            PORT_TEMP0(QueryXZ, q);
            q.Update();
            q.shape.hi = lbl_80405908;
            q.shape.lo = 0.0f;
            SetBits(q.shape.flags, lbl_80406FBC, lbl_80406FD4);
            SetBits(q.shape.flags, lbl_80406FAC, lbl_80406FD0);
            SetBits(q.shape.flags, lbl_80406FC4, lbl_80406FD8);
            q.f14 = kLayerC0000000.v;
            Vec3f& st = q.shape.start;
            Vec3f& di = q.shape.dir;
            RayFrom(st, di, np, 0.25f);
            if (gCollision->Find(&q)) {
                if (!(np.y - q.shape.point.y >= 0.25f)) {
                    result = 3;
                    self->vel = lbl_803D613C;
                    fn_8020B4F8(self);
                    fn_802057D4(self, 0.0f, 0.1f, 0.0f);
                }
            }
            q.Destroy(2);
        }
    }
    if (result) self->f538 = 0;
    ts_PushInt(a, b, result);
}
