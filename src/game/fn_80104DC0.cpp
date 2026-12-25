#include "port/types.h"
// The one-line predicates (IsNull, IsHeap, IsTop, Fits ...) are part of the match: they fix the number of
// instructions before gcse, and with it the hash order that numbers the spill slots.
#include "math/vec.h"
#ifdef TAK2_HOST
typedef __SIZE_TYPE__ SizeT;
#else
typedef unsigned SizeT;
#endif
struct Pool;
struct Mark;
struct Chunk {
    GP(Pool) pool;
    S32 prev, self, end;
    int IsFirst() const { return prev == -1; }
    Chunk(Pool* p) { pool = p; }
    virtual ~Chunk();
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
    int Fits(unsigned n) const { return (unsigned)(top + n) < (unsigned)limit; }
    int IsEmpty() const { return last == -1; }
    void* Alloc(unsigned n)
    {
        if (!Fits(n)) return 0;
        Chunk* p = (Chunk*)(base + top);
        p->prev = last;
        last = top;
        top = last + n;
        p->self = top;
        p->end = top;
        return p;
    }
    int IsTop(const Chunk* n) const { return n->end == top; }
    void Free(Chunk* n)
    {
        if (IsTop(n)) {
            last = n->prev;
            if (IsEmpty()) {
                top = 0;
            } else {
                Chunk* p = (Chunk*)(base + last);
                top = p->end;
                p->self = top;
            }
        } else {
            ((Chunk*)(base + n->self))->prev = n->prev;
            if (!n->IsFirst()) ((Chunk*)(base + n->prev))->self = n->self;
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
// Collision query classes: CStageEntity <- CQuery <- CQueryXZ (vertical line). Vtable pointers are plain members here.
struct Id16 { S32 w[4]; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; } };
struct Prim;
struct Ray;
struct Query;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 lbl_803C5CCC, kClass_64000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, kLayerC0000000;
extern const U32 lbl_80406FAC, lbl_80406FB4, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80373580[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
void CastQuery_dtor_a(Query*, int);
void fn_801816FC(Query*, int);
}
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
    int NoTargets() const { return targets == 0; }
    void SetTargets() {
        if (NoTargets()) {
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
    void SetStart(const Vec3f& s) { start = s; }
    void SetDir(const Vec3f& d) { dir = d; }
    void SetMode(U32 k) { flags.v = (flags.v & ~lbl_80406FD4) | (k & lbl_80406FD4); }
    void SetKind(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
    int IsKind(U32 k) const { return (flags.v & lbl_80406FD8) == k; }
    int Missed() const { return prim == 0; }
    int Any() { int r = 1; if (!prim) r = 0; return r; }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
};
struct SegQueryVt : Query {
    SegQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B70; }
};
struct SegQuery : SegQueryVt {
    Ray ray;
    Ray& GetRay() { return ray; }
    SegQuery(const Id16& i = kClass_64000000) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
    void Destroy(int) asm("CastQuery_dtor_a");
};
struct Mat3 {
    F32 xx, xy, xz, yx, yy, yz, zx, zy, zz;
    Mat3() {}
    Mat3(float a, float b, float c, float d, float e, float f, float g, float h, float i) { xx = a; xy = b; xz = c; yx = d; yy = e; yz = f; zx = g; zy = h; zz = i; }
    Mat3& operator=(const Mat3& o) { xx = o.xx; xy = o.xy; xz = o.xz; yx = o.yx; yy = o.yy; yz = o.yz; zx = o.zx; zy = o.zy; zz = o.zz; return *this; }
};
static inline Vec3f operator-(const Vec3f& a, float s) { return Vec3f(a.x - s, a.y - s, a.z - s); }
static inline Vec3f operator+(const Vec3f& a, float s) { return Vec3f(a.x + s, a.y + s, a.z + s); }
struct Box {
    S32 type;
    Vec3f lo, hi;
    F32 radius;
    GP(Mat3) rot;
    GP(Vec3f) pos;
    Box(Mat3* r, Vec3f* p) { type = 2; rot = r; pos = p; }
    void Set(const Vec3f& c, float size) {
        float h = size * 0.5f;
        lo = c - h;
        hi = c + h;
    }
};
struct ObbQueryVt : Query {
    ObbQueryVt(const Id16& i) : Query(i) { vt = lbl_80373580; }
};
struct ObbQuery : ObbQueryVt {
    Box box;
    Mat3 rot;
    Vec3f pos;
    ObbQuery(const Id16& i = lbl_803C5CCC) : ObbQueryVt(i), box(&rot, &pos) {
        f34 = 1;
        f2c = &box;
        filter.SetRay((Ray*)&box);
        SetTargets();
    }
    Box& GetBox() { return box; }
    Mat3& Rot() { return rot; }
    Vec3f& Pos() { return pos; }
    void Set(const Mat3& m, const Vec3f& p, const Vec3f& c, float size) {
        Rot() = m;
        Pos() = p;
        box.Set(c, size);
    }
    void Destroy(int) asm("fn_801816FC");
};
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(char) hits;
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, Pool* p) throw() { return p->Alloc(n); }
    int Empty() const { return hits == 0; }
    int IsHeap() const { return pool == 0; }
    Result(Pool* p) { vt = lbl_80344E50; pool = p; hits = 0; }
};
static inline Result* NewResult(Pool* p) { if (p) return new (p) Result(p); return new Result(p); }
static inline void Dtor(Result* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Result* n)
{
    if (!n->IsHeap()) {
        Dtor(n, 2);
        n->pool->Free((Chunk*)n);
    } else
        Dtor(n, 3);
}

struct Index24 { U8 b[3]; int Get() const { return b[0] | (b[1] << 8) | (b[2] << 16); } };
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
struct Tri {
    char p0[4];
    U16 mat;
    U8 surf;
    char p7;
    Vec3f normal;
    char p14[0x1f - 0x14];
    U8 table;
    Index24 color;
    U8 shade;
    Vec3f Normal() const { return normal; }
    int HasColor() const { int r = 1; if (shade == 0) r = 0; return r; }
    Vec3f Color() const;
    float Shade() const { return (float)(shade - 1) * (1.0f / 254.0f); }
};
extern "C" GP(Vec3f) lbl_803A85F4[];           // vertex colour tables
inline Vec3f Tri::Color() const { return lbl_803A85F4[table][color.Get()]; }
struct TriHit { GP(Tri) tri; Vec3f pos; int None() const { return tri == 0; } };
struct Surface { char p0[0x58]; U16 mat; U8 surf; };
struct Prim {
    char p0[0x14];
    S32 type;
    char p18[4];
    GP(Surface) surface;
    char p20[0x34 - 0x20];
    TriHit tri;
    char p44[0x64 - 0x44];
    Vec3f pos4, nrm4;
    Vec3f pos1, nrm1;
    TriHit* GetTri() { TriHit* r = &tri; if (tri.None()) r = 0; return r; }
};
struct TypeId { U32 value, mask; };
struct SurfMap {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
    virtual void S10();
    virtual int Find(const Vec3f& p, const Vec3f& dir, int);
};
struct Obj { U32 type; char p4[0x98 - 4]; GP(SurfMap) surfaces; };
extern "C" TypeId kClass_40000000[], kClass_Protagonist[];
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
struct Touch { char p0[0x1c]; GP(Prim) prim; char p20[8]; GP(Touch) next; bool Is(Prim* p) const { return prim == p; } };
struct Hit { char p0[0x18]; GP(Obj) obj; GP(Touch) touches; char p20[8]; GP(Hit) next;
};
static inline int IsNull(const void* p) { return p == 0; }
struct HitRec {
    GP(Obj) obj;
    GP(Obj) sub;
    Vec3f pos, nrm;
    S16 mat;
    U8 surf;
    F32 t;
    GP(Prim) prim;
    GP(Hit) owner;
    S32 hasCol;
    F32 shade;
    Vec3f col;
    HitRec() { sub = 0; }
    Vec3f& Col() { return col; }
    Vec3f& Nrm() { return nrm; }
    static Hit* FindOwner(Result* n, const Ray& r) {
        for (Hit* x = (Hit*)(void*)n->hits; x; x = x->next)
            for (Touch* y = x->touches; y; y = y->next)
                if (y->Is(r.prim)) return x;
        return 0;
    }
    int Fill(Ray& r, Result* n) {
        if (IsNull(n)) { sub = 0; return 0; }
        if (r.IsKind(lbl_80406FCC)) {
            int any = 1;
            sub = 0;
            if (!r.prim) any = 0;
            return any;
        }
        if (r.IsKind(lbl_80406FC0)) {
            sub = 0;
            return 1;
        }
        if (r.Missed()) { sub = 0; return 0; }
        owner = FindOwner(n, r);
        obj = owner->obj;
        t = r.t;
        prim = r.prim;
        Prim* p = prim;
        switch (p->type) {
        case 0: {
            TriHit* m = p->GetTri();
            sub = 0;
            pos = m->pos;
            nrm = m->tri->Normal();
            mat = m->tri->mat;
            surf = m->tri->surf;
            if (m->tri->HasColor()) {
                hasCol = 1;
                col = m->tri->Color();
                shade = m->tri->Shade();
            } else {
                ZeroVec(Col());
                shade = 0.0f;
                hasCol = 0;
            }
            break;
        }
        case 1:
            pos = p->pos1;
            nrm = p->nrm1;
            if (IsType(obj, kClass_40000000)) {
                Surface* s = p->surface;
                sub = 0;
                mat = s->mat;
                surf = s->surf;
            } else if (IsType(obj, kClass_Protagonist)) {
                sub = obj;
                mat = -1;
                SurfMap* sm = sub->surfaces;
                if (IsNull(sm)) surf = 0xff;
                else surf = sm->Find(pos, -Nrm(), -1);
            } else {
                sub = 0;
                mat = -1;
                surf = 0xff;
            }
            break;
        case 4:
            pos = p->pos4;
            nrm = p->nrm4;
            sub = 0;
            mat = -1;
            surf = 0xff;
            break;
        }
        return 1;
    }
};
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
        if (IsNull(n)) return 0;
        CCollisionMgr_Cast(this, n, p, q);
        if (n->Empty()) {
            Delete(n);
            n = 0;
        }
        return n;
    }
};
struct Target {
    char p0[0x34];
    Vec3f pos;
    char p40[0x64 - 0x40];
    Vec3f vel;
    char p70[0x15c - 0x70];
    GP(Vec3f) center;
    char p160[0x36c - 0x160];
    F32 heading;
};
struct ChaseCam {
    char p0[0x10];
    GP(Target) target;
    char p14[0x2c - 0x14];
    Vec3f pos;                  // 0x2c
    S32 state;                  // 0x38
    char p3c[0x54 - 0x3c];
    F32 heading;                // 0x54
    F32 turn;                   // 0x58, heading speed
    S32 slow;                   // 0x5c
    S32 rising;                 // 0x60
    F32 lift;                   // 0x64
    F32 baseVel;                // 0x68
    int NoTarget() const { return target == 0; }
    int Is(int s) const { return state == s; }
};
extern "C" {
extern F32 lbl_803D5278[];                  // frame time
extern S32 lbl_8040514C;
extern F32 lbl_804050FC, lbl_80405100, lbl_80405104, lbl_80405108, lbl_8040510C;
extern F32 lbl_80406F68, lbl_80406F6C, lbl_80406F88, lbl_80406F8C;   // pi, 2 pi, degrees to radians and back
void MathUtil__OffsetPointXZByAngle(float degrees, float dist, Vec3f* from, Vec3f* to);
void fn_8021428C(Vec3f* eye, Vec3f* at, Vec3f* up, void* m);
int Contact__GetPlane(Hit*, Vec3f* point, Vec3f* normal);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline void Approach(F32& cur, float to, float rate, float dt)
{
    float d = to - cur;
    if (d > rate * dt) cur += rate * dt;
    else if (d < -rate * dt) cur -= rate * dt;
    else cur += d;
}
static inline float ClampUnit(float v)
{
    if (v > 1.0f) v = 1.0f;
    if (v < -1.0f) v = -1.0f;
    return v;
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline int Cast(SegQuery& q, HitRec& h) { gCollision->pool.Rewind(); return h.Fill(q.GetRay(), gCollision->Find(&q)); }

// Chase camera, per frame: swings the heading toward the target's, places the eye behind the target, keeps it out
// of walls (two ray queries and a small box query), then builds the view matrix m.
extern "C" void fn_80104DC0(ChaseCam* c, void* m)
{
    if (c->NoTarget()) return;
    if (lbl_8040514C) return;
    PORT_TEMP0(Vec3f, at);
    PORT_TEMP0(Vec3f, from);
    Vec3f eye, vel;
    PORT_TEMP0(Vec3f, up);
    Mtx33 unusedRot;                // takes stack space in the original, never used
    PORT_TEMP0(Vec3f, dir);
    PORT_TEMP0(Vec3f, zero);
    up.Set(0.0f, 1.0f, 0.0f);
    at = c->target->pos;
    AddY(at, 1.5f);
    zero.Set(0.0f, 0.0f, 0.0f);
    dir.Set(0.0f, 0.0f, 0.0f);
    float dt = lbl_803D5278[0];
    float ang = c->target->heading;
    float turn = WrapPi(ang - c->heading);
    if (c->state != 2) {
        float rate = lbl_804050FC * lbl_80406F88;
        float time = 0.75f;
        if (c->slow) {
            time *= 2.0f;
            rate *= 0.5f;
        }
        Approach(c->turn, turn / time, rate, dt);
        ang = c->turn * dt + c->heading;
    }
    MathUtil__OffsetPointXZByAngle(ang * lbl_80406F8C + 90.0f, 1.0f, &zero, &dir);
    if (c->Is(2)) c->state = 0;
    vel = c->target->vel;
    SetY(vel, 0.0f);
    if (Dot(vel, dir) < -10.0f) dir = -dir;
    eye = at - dir * 3.0f;
    eye.y += 1.5f;
    Vec3f side, axis, d;
    d = at - eye;
    Norm(d);
    axis.Set(0.0f, 1.0f, 0.0f);
    side = Cross(axis, d);
    float k = ClampUnit(__builtin_fabsf(c->turn * lbl_80406F8C * 0.01f));
    at += side * (WrapPi(c->target->heading - ang) * lbl_80406F8C * (1.0f / 90.0f)) * (k * 2.0f);
    if (c->rising) {
        c->lift = lbl_80405100 * (__builtin_fabsf(c->target->vel.y - c->baseVel) / lbl_80405104);
        if (c->lift > lbl_80405100) c->lift = lbl_80405100;
    } else if (c->lift > 0.0f) {
        c->lift -= lbl_80405108 * dt;
        if (c->lift < 0.0f) c->lift = 0.0f;
    }
    eye.y += c->lift;
    PORT_TEMP0(SegQuery, q);
    q.f14 = kLayerC0000000;
    q.GetRay().SetStart(at);
    q.GetRay().SetDir(eye - at);
    q.GetRay().SetMode(lbl_80406FB4);
    q.GetRay().SetKind(lbl_80406FC4);
    HitRec h;
    if (Cast(q, h)) {
        eye = h.pos;
        eye += h.nrm * 0.2f;
    }
    Vec3f mid = *c->target->center;
    q.f14 = kLayerC0000000;
    q.GetRay().SetStart(mid);
    q.GetRay().SetDir(eye - mid);
    q.GetRay().SetMode(lbl_80406FB4);
    q.GetRay().SetKind(lbl_80406FC4);
    if (Cast(q, h)) {
        eye = h.pos;
        eye += h.nrm * 0.2f;
    }
    Mat3 id;
    id.xx = 1.0f; id.xy = 0.0f; id.xz = 0.0f;
    id.yx = 0.0f; id.yy = 1.0f; id.yz = 0.0f;
    id.zx = 0.0f; id.zy = 0.0f; id.zz = 1.0f;
    Vec3f unusedVec;                // the same
    PORT_TEMP0(ObbQuery, b);
    Vec3f org;
    ZeroVec(org);
    b.Set(id, eye, org, lbl_8040510C);
    b.GetBox().radius = b.GetBox().hi.Length();
    b.f14 = kLayerC0000000;
    gCollision->pool.Rewind();
    Result* r = gCollision->Find(&b);
    if (r) {
        for (Hit* x = (Hit*)(void*)r->hits; x; x = x->next) {
            PORT_TEMP0(Vec3f, p);
            PORT_TEMP0(Vec3f, n);
            if (Contact__GetPlane(x, &p, &n)) {
                Vec3f e = eye - p;
                float len = e.Length();
                if (len < lbl_8040510C) eye += n * (lbl_8040510C - len);
            }
        }
    }
    from = eye;
    fn_8021428C(&from, &at, &up, m);
    c->pos = from;
    c->heading = ang;
    b.Destroy(2);
    q.Destroy(2);
}
