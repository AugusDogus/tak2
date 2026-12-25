#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
// Sphere overlap query with an excluded object (vtable lbl_80373530, id lbl_803C5CEC, destructor fn_80181AE4,
// gCollisionInner, fn_8021E898), proved by fn_800F905C. Needs port/types.h, math/vec.h, game/vtab.h; define struct Hit.
//   SphereQuery q; Sphere& s = q.sphere; s.At(*p, r); q.SetTarget(obj); q.f1c = A | B;
//   gCollision->pool.Rewind(); Result* res = gCollision->Find(&q); ... q.Destroy(2) before every return.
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
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
    void* operator new(size_t n, Pool* p) throw() { return p->Alloc(n); }
#else
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, Pool* p) throw() { return p->Alloc(n); }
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

struct Engine;
extern "C" {
extern GP(Engine) gCollision;
void CCollisionMgr_Cast(Engine*, Result*, Pool*, Query*);   // in a4=38 ign a4=28 a4=29 a4=30 a4=31 a4=32 a4=33 a4=35 a4=34 a4=36 a4=37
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

extern "C" float sinf(float);   // sinf
extern "C" float cosf(float);   // cosf
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotX(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    // *this = *this * r
    void Mul(const M33& r) {
        M33 t;
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        *this = t;
    }
};
inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
extern "C" {
extern U32 lbl_803D5268[];               // frames per second * 1000
extern S32 lbl_803D5298[];
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F88;           // pi / 180
float atan2f(float, float);         // atan2
}
struct Hit;
struct Model { char pad[0x104]; U32 flags; };
struct Player { char pad[0x34]; Vec3f pos; Mtx33 rot; char p64[0x1c]; GP(Model) model; char p84[0x2e8]; F32 yaw; };
struct Ovr {
    char pad[0x10]; GP(Player) player; char p14[0xc]; Vec3f look, eye; char p38[0x7c];
    S32 on; F32 time, sweep, left, step; Vec3f from;
};
static inline float Fabs(float x) { return x < 0.0f ? -x : x; }
static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline void AddY(Vec3f& v, float k) { v.y += k; }
static inline float LenXZ(const Vec3f& v) { return sqrtf(v.x * v.x + v.z * v.z); }
static inline float Rate() { return (float)lbl_803D5268[0] * 0.001f; }
// Swing-around camera point (o+0x2c) behind the subject (o+0x10): while active the distance eases to 2.5 / 5, the swing
// angle (+0xbc) unwinds, the point is placed behind the subject's heading and tested with a 0.25 sphere query (blocked:
// fall back to the saved point); when inactive it sits 1.5 behind the subject.
extern "C" void fn_80103DB4(Ovr* o)
{
    Vec3f eye, d, to, v, dir;
    M33 m;
    to = o->player->pos;
    eye = o->eye;
    o->step = o->left / (o->time / Rate());
    float want = o->sweep != 0.0f ? 2.5f : 5.0f;
    if (o->on & 1) {
        d = eye - to;
        float dist = LenXZ(d);
        float step = 8.0f / (o->time / Rate());
        if (!(Fabs(dist - want) >= step)) dist = want;
        else if (!(dist <= want)) dist -= step;
        else dist += step;
        if (!(o->on & 0x100) && !(Fabs(o->sweep) >= 50.0f * lbl_80406F88)) {
            o->on |= 0x100;
            o->step *= 0.5f;
        }
        if (!(Fabs(o->sweep) >= Fabs(o->step))) {
            o->sweep = 0.0f;
            o->player->model->flags &= ~0x20000;
        } else {
            o->sweep -= o->step;
        }
        to = o->player->pos;
        AddY(to, 2.5f);
        dir = o->eye - to;
        NormFast(dir);
        Yaw(dir);
        float zero = 0.0f;                    // kept over the two calls in retail
        m.SetRotY(o->player->yaw);
        v.Set(zero, 0.0f, -dist);
        v = v * m;
        m.SetRotY(-o->sweep);
        v = v * m;
        o->eye = v + to;
        SphereQuery q;
        Sphere& s = q.sphere;
        s.At(o->eye, 0.25f);
        q.SetTarget(0);
        q.f1c = lbl_80405C0C | lbl_80405C14;
        gCollision->pool.Rewind();
        Result* res = gCollision->Find(&q);
        o->look = o->player->pos;
        AddY(o->look, 0.5f);
        if (res || lbl_803D5298[0] == 0) {
            o->eye = o->from;
            o->sweep = 0.0f;
            o->player->model->flags &= ~0x20000;
            q.Destroy(2);
            return;
        }
        q.Destroy(2);
    } else {
        o->look = o->player->pos;
        AddY(o->look, 0.5f);
        o->eye.Set(0.0f, 0.0f, -1.5f);
        o->eye = o->eye * o->player->rot;
        o->eye += o->look;
    }
}
