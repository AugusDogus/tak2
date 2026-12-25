
#include "port/types.h"
#include "math/vec.h"
// Segment query against the collision manager gCollision (as in fn_8010137C, with the hit point and normal of the result). The
// members of Id16 are assigned one by one and the destructor goes through Self(): both decide the registers.
struct Pool;
struct Result;
struct Query;
struct CollMgr;
struct Id16 {
    S32 a, b, c, d;
    Id16& operator=(const Id16& o) { a = o.a; b = o.b; c = o.c; d = o.d; return *this; }
};
struct Flags {
    U32 v;
    Flags() {}
    Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
};
extern "C" {
extern GP(CollMgr) gCollision;
extern Id16 kClass_64000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, kLayerC0000000;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FC8, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
void CCollisionMgr_Cast(CollMgr*, Result*, Pool*, Query*);   // runs the query: fills the result's hit list
void CastQuery_dtor_a(Query*, int);                        // query destructor
}
// A block taken from the pool; its users have their vtable pointer at +0x10.
struct Chunk { GP(Pool) pool; S32 prev, self, end; };
struct Mark {
    GP(Chunk) node;
    GP(Mark) prev;
    GP(Mark) next;
    S32 top, last;
    Mark() { node = 0; prev = 0; next = 0; top = 0; last = -1; }
};
// Stack-like pool for query results.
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
    void Rewind()
    {
        top = marks->top;
        last = marks->last;
        limit = size;
    }
};
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(void) hits;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
    void* operator new(size_t n, Pool* p) throw() { return p->Alloc(n); }
#else
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Pool* p) throw() { return p->Alloc(n); }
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
struct CollMgr {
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
struct Bits {
    U32 v;
    Bits() {}
    void Set(U32 x, U32 mask) { v = (v & ~mask) | (x & mask); }
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// What a segment hit: kind 0 is a triangle of a mesh, 1 a shape, 4 a plane.
struct Mat { char p0[8]; Vec3f nrm; Vec3f Nrm() const { return nrm; } };
struct Contact { GP(Mat) mat; Vec3f pos; };
struct Prim {
    char p0[0x14];
    S32 kind;
    char p18[0x34 - 0x18];
    Contact tri;                        // 0x34
    char p44[0x64 - 0x44];
    Vec3f planePos, planeNrm;           // 0x64, 0x70
    Vec3f shapePos, shapeNrm;           // 0x7c, 0x88
    const Contact* Tri() const { const Contact* c = &tri; if (!tri.mat) c = 0; return c; }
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
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void Set(const Vec3f& s, const Vec3f& d) { Start() = s; Dir() = d; }
    void SetSeg(const Vec3f& s, const Vec3f& e) { Start() = s; Dir() = e - s; }
    int IsSolid() const
    {
        U32 k = flags.v & lbl_80406FD8;
        return k == lbl_80406FC4 || k == lbl_80406FC8;
    }
    int GetPos(Vec3f& out) const
    {
        if (!IsSolid()) return 0;
        const Prim* p = prim;
        switch (p->kind) {
        case 0: out = p->Tri()->pos; break;
        case 1: out = p->shapePos; break;
        case 4: out = p->planePos; break;
        default: return 0;
        }
        return 1;
    }
    int GetNormal(Vec3f& out) const
    {
        if (!IsSolid()) return 0;
        const Prim* p = prim;
        switch (p->kind) {
        case 0: out = p->Tri()->mat->Nrm(); break;
        case 1: out = p->shapeNrm; break;
        case 4: out = p->planeNrm; break;
        default: return 0;
        }
        return 1;
    }
    void SetKind(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
};
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24, f28;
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
    GP(Ray) ray;
    Filter() { vt = lbl_80344E68; ray = 0; }
    void SetRay(Ray* r) { ray = r; }
};
struct Targets { char p0[0x18]; S32 count; S32 f1c; GP(S32) ids; };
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
};
struct SegQueryVt : Query {
    SegQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B70; }
};
struct SegQuery : SegQueryVt {
    Ray ray;
    SegQuery(const Id16& i = kClass_64000000) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
    Ray& GetRay() { return ray; }
    SegQuery* Self() { return this; }
    ~SegQuery() { CastQuery_dtor_a(Self(), 2); }
};
extern "C" {
float sinf(float);   // sinf
float cosf(float);   // cosf
}
// 3x3 rotation: Set(M4), SetRotX/Y/Z, Mul, RotateY/RotateZ on a member matrix (s->obj->rot.RotateY(a)), proved by fn_80284508.
// Needs port/types.h, struct M4 { F32 m[4][4]; }, sinf (sinf), cosf (cosf).
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotX(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    void SetRotZ(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = s; m[2] = 0.0f;
        m[3] = -s; m[4] = c; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    // *this = *this * r
    void Mul(const M33& r)
    {
        PORT_TEMP0(M33, t);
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
    M33& Ref() { return *this; }   // writes the rotation through a pointer, as the original does
    // *this = *this * rotation about Y / Z
    void RotateY(float a)
    {
        M33 t;
        t.Ref().SetRotY(a);
        Mul(t);
    }
    void RotateZ(float a)
    {
        M33 t;
        t.Ref().SetRotZ(a);
        Mul(t);
    }
};
// Angle wrap with the +-1000 sanity check, and yaw of a direction (proved by fn_80208F18, fn_80205D20, fn_802060C4)
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
float atan2f(float, float);   // atan2f
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
extern "C" {
extern S32 lbl_80407084, lbl_80407098, lbl_8040708C;
extern F32 lbl_80406F88;                       // degrees to radians
extern F32 lbl_803D5278[];                     // frame time
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
struct Actor {
    char p0[0x34];
    Vec3f pos;                  // 0x34
    M33 rot;                    // 0x40
    Vec3f vel;                  // 0x64
    char p70[0x2a0 - 0x70];
    Vec3f ang;                  // 0x2a0
    char p2ac[0x33c - 0x2ac];
    F32 baseYaw;                // 0x33c
    char p340[0x518 - 0x340];
    S32 stuck;                  // 0x518
    Vec3f& Ang() { return ang; }
    Vec3f& Pos() { return pos; }
};
static inline void SetEuler(M33& m, const Vec3f& a) { m.SetRotX(a.x); m.RotateZ(a.z); m.RotateY(a.y); }
static inline int Cast(SegQuery& q) { Result* r = gCollision->Find(&q); int hit = 1; if (!r) hit = 0; return hit; }
// fn_801E7370: contact response of actor p at contact point c with surface normal n. Moving into the surface (v.n < 0): the
// normal component of the velocity (p+0x64) is removed (result |= lbl_80407098); then a ray from 0.5 above the actor along the
// horizontal direction to the contact is cast. On a hit with a steep surface (n.y < 0.8) the actor turns away: a yaw difference
// beyond +-2.7 rad counts a stuck frame (p+0x518), otherwise the yaw p+0x2a4 is set to its turn base p+0x33c plus 180 deg/s times
// the frame time away from the wall and the frame p+0x40 is rebuilt from the Euler angles (result |= lbl_8040708C).
extern "C" int fn_801E7370(Actor* o, Vec3f* c, Vec3f* n)
{
    int res = lbl_80407084;
    if (Dot(o->vel, *n) < 0.0f) {
        Vec3f d;
        d = *n * -Dot(o->vel, *n);
        o->vel += d;
        res |= lbl_80407098;
        Vec3f dir = *c - o->pos;
        dir.Normalize();
        gCollision->pool.Rewind();
        SegQuery q;
        q.f14 = kLayerC0000000;
        Vec3f end = *c + dir;
        q.GetRay().SetKind(lbl_80406FCC);
        q.GetRay().SetSeg(o->Pos(), end);
        q.GetRay().Start().y = o->Pos().y + 0.5f;
        q.GetRay().Dir().y = 0.0f;
        if (Cast(q) && n->y < 0.8f) {
            float w = Atan2(n->x, n->z);
            float a = WrapPi(o->Ang().y - w);
            if (a > 2.7f || a < -2.7f) {
                o->stuck++;
            } else {
                float k;
                if (a > 0.0f) k = lbl_80406F88 * -180.0f;
                else k = lbl_80406F88 * 180.0f;
                o->Ang().y = o->baseYaw + k * lbl_803D5278[0];
                SetEuler(o->rot, o->Ang());
                res |= lbl_8040708C;
            }
        }
    }
    return res;
}
