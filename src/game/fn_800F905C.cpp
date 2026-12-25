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
struct Sphere;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 lbl_803C5CEC;
extern Flags kLayerNone, kLayerAll, kLayer20000000, lbl_80405C0C, lbl_80405C14;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80373530[], lbl_80344E68[], lbl_80344E50[];
extern GP(Pool) gCollisionInner;                 // shape pool
}
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Obj) f28;
    GP(void) f2c;
    GP(char) vt;
    StageEntity(const Id16& i) {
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
    GP(Sphere) shape;
    Filter() { vt = lbl_80344E68; shape = 0; }
    void SetShape(Sphere* s) { shape = s; }
};
struct Targets : Chunk {
    char p14[4];
    S32 count; S32 f1c; GP(GP(Obj)) ids;
};
extern "C" Targets* fn_8021E898(Pool*, ...);     // array of the objects in the list, up to the first 0
struct Query;
struct QueryVt : StageEntity {
    QueryVt(const Id16& i) : StageEntity(i) { vt = CQuery__vtable; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(Targets) targets;
    S32 owns;
    Mark mark;
    Query(const Id16& i) : QueryVt(i) {
        f10 |= kLayer20000000;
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
            targets = fn_8021E898(gCollisionInner, o, 0);
            Pool* p = gCollisionInner;
            owns = 1;
            mark.Set(p);
        }
    }
};
struct Hit;
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(Hit) hits;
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
extern GP(Engine) gCollision;
void CCollisionMgr_Cast(Engine*, Result*, Pool*, Query*);
}
struct Engine {
    S32 f0;
    Pool pool;
    Result* Find(Query* q)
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
struct Sphere {
    S32 type;
    Vec3f center;
    F32 radius;
    Sphere() { type = 4; ZeroVec(center); radius = 0.0f; }
    void At(const Vec3f& c, float r) { center = c; radius = r; }
};
struct SphereQueryVt : Query {
    SphereQueryVt(const Id16& i) : Query(i) { vt = lbl_80373530; }
};
struct SphereQuery : SphereQueryVt {
    Sphere sphere;
    SphereQuery(const Id16& i = lbl_803C5CEC) : SphereQueryVt(i) {
        f34 = 1;
        f2c = &sphere;
        filter.SetShape(&sphere);
        SetTargets();
    }
    void Destroy(int) asm("fn_80181AE4");         // destructor
};

struct TypeId { U32 value, mask; };
struct ObjInfo { U16 f0, flags; };
struct Obj { U32 type; char p4[0x80 - 4]; GP(ObjInfo) info; };
struct Hit { char p0[0x18]; GP(Obj) obj; GP(void) touches; char p20[8]; GP(Hit) next; };
struct Player : Obj { char p84[0x32c - 0x84]; S32 hand; };
struct Ground { Vec3f pos, normal; GP(void) surface; };
struct Seg {
    Vec3f a, b;
    Seg() {}
    Seg(const Vec3f& p, const Vec3f& q) : a(p), b(q) {}
    Seg& operator=(const Seg& o) { a = o.a; b = o.b; return *this; }
};
struct Camera {
    char p0[0x10];
    GP(Player) player;              // +0x10
    U32 flags;                      // +0x14
    char p18[0x220 - 0x18];
    Vec3f pos;                      // +0x220  centre of the query
    Vec3f delta;                    // +0x22c  pos - nearest
    Vec3f nearest;                  // +0x238
    Vec3f second;                   // +0x244  offset of the second point from the nearest
    F32 secondDist;                 // +0x250
    F32 nearestDist;                // +0x254
    S32 state;                      // +0x258
};
extern "C" {
extern TypeId kClass_40000000[], lbl_803C5C5C[], kClass_Simple[];
extern GP(void) gWater;
extern GP(void) gSplashes;
int fn_802DD678(void*, Seg*, Ground*, int);   // ray vs world
int fn_802FC184(void*, Seg*, Ground*, int);   // ray vs objects (-1: none)
int fn_800FEA0C(Camera*, Obj*, int);
void fn_800F9D80(Camera*, Hit*, int);
void fn_800F9FF0(Camera*, Hit*, int);
void fn_800FA068(Camera*, Hit*, int);
}
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }

// Sphere (centre p, radius r) against the world for a camera: collects the contacts of a sphere query that leaves
// out the player, finds the ground under the sphere with two segment probes and writes the push-out vector to out
// (the ground lift when only the ground is touched). Returns whether a push was produced.
extern "C" int fn_800F905C(Camera* c, const Vec3f* p, float r, Vec3f* out)
{
    SphereQuery q;
    Sphere& s = q.sphere;
    s.At(*p, r);
    q.SetTarget(c->player);
    q.f1c = lbl_80405C0C | lbl_80405C14;
    gCollision->pool.Rewind();
    Result* res = gCollision->Find(&q);
    int ground = 0;
    if (c->state) c->state--;
    float lift;
    Vec3f top;
    Ground hit;
    Vec3f low = *p;
    top = low;
    low.y -= r;
    top.y += r * 0.5f;
    Seg s0(top, low);
    {
        Seg sg;
        sg = s0;
        if (c->player->hand == 7) {
            sg.a.y += 0.75f;
            sg.b.y -= 0.75f;
        }
        if (fn_802DD678(gWater, &sg, &hit, 0) || fn_802FC184(gSplashes, &sg, &hit, 0) != -1) {
            ground = 1;
            lift = r - (p->y - hit.pos.y);
            if (lift < 0.0f) lift = 0.0f;
        }
    }
    if (res) {
        Hit* h;
        c->pos = *p;
        float rr = r * r;
        c->nearestDist = 3.39e38f;
        for (h = res->hits; h; h = h->next) {
            Obj* o = h->obj;
            if (IsType(o, kClass_Simple) && fn_800FEA0C(c, o, 0)) continue;
            if (IsType(o, lbl_803C5C5C)) {
                fn_800F9D80(c, h, 0);
            } else if (IsType(o, kClass_40000000)) {
                fn_800F9FF0(c, h, 0);
            } else {
                if (o->info->flags & 1) continue;
                if (IsType(o, kClass_Simple) && (c->flags & 0x40000)) continue;
                fn_800FA068(c, h, 0);
            }
        }
        c->secondDist = 3.39e38f;
        for (h = res->hits; h; h = h->next) {
            Obj* o = h->obj;
            if (IsType(o, kClass_Simple) && fn_800FEA0C(c, o, 0)) continue;
            if (IsType(o, lbl_803C5C5C)) {
                fn_800F9D80(c, h, 1);
            } else if (IsType(o, kClass_40000000)) {
                fn_800F9FF0(c, h, 1);
            } else {
                if (o->info->flags & 1) continue;
                if (IsType(o, kClass_Simple) && (c->flags & 0x40000)) continue;
                fn_800FA068(c, h, 1);
            }
        }
        if (c->nearestDist < rr) {
            float len = sqrtf(c->nearestDist);
            if (!IsZero(len, r)) {
                *out = c->delta * (r / len - 1.0f);
                if (c->state) {
                    Vec3f along, dir;
                    dir = c->pos - c->nearest;
                    float k = Dot(*out, c->second) / c->second.Length();
                    along = c->second * k;
                    *out = *out - along;
                }
                if (ground && out->y < lift) out->y = lift;
                q.Destroy(2);
                return 1;
            }
        }
    }
    if (ground) {
        out->Set(0.0f, lift, 0.0f);
        q.Destroy(2);
        return 1;
    }
    q.Destroy(2);
    return 0;
}
