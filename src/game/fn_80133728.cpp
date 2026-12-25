#include "math/plain_calls.h"
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
#ifdef TAK2_HOST
typedef __SIZE_TYPE__ SizeT;
#else
typedef unsigned SizeT;
#endif
// Collision query on the stack: pool of query results, query classes, hit record.
struct Pool;
struct Mark;
struct Chunk {
    GP(Pool) pool;
    S32 prev, self, end;
    Chunk() {}
    int IsFirst() const { return prev == -1; }
    virtual ~Chunk();
};
struct Hit;
extern "C" Chunk* fn_80181434(Chunk* n, Pool* p);   // constructor of the marker node
struct Pool {
    GP(char) base;
    S32 f4;
    U32 size;
    S32 top;
    S32 last;
    U32 limit;
    char pad[0x30 - 0x18];
    GP(Mark) marks;
    char* Alloc(int n)
    {
        int off = top;
        if ((unsigned)(off + n) >= limit) return 0;
        Chunk* p = (Chunk*)(base + off);
        p->prev = last;
        last = top;
        top = last + n;
        p->self = top;
        p->end = top;
        return (char*)p;
    }
    int IsEmpty() const { return last == -1; }
    // The predicates decide the order of spilled addresses in big functions (each one adds to the instruction count of gcse).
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
    Chunk* Get() const { return node; }
    int IsTail() const { return next == 0; }
    Mark() { Clear(); }
    void Unlink(Pool* p)
    {
        if (this == p->marks) p->marks = prev;
        prev->next = next;
        if (!IsTail()) next->prev = prev;
    }
    void Release()
    {
        if (node) {
            Pool* p = node->pool;
            Unlink(p);
            node->~Chunk();
            p->Free(Get());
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
extern "C" {
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
}
struct Res {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(char) vt;
    GP(Hit) hits;
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, Pool* p) throw() { return p->Alloc(n); }
    Res(Pool* p) { vt = lbl_80344E50; pool = p; hits = 0; }
};
static inline Res* NewResult(Pool* p) { if (p) return new (p) Res(p); return new Res(p); }
static inline void Dtor(Res* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Res* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free((Chunk*)(void*)n);
    } else
        Dtor(n, 3);
}
struct Id16 { S32 w[4]; };
struct Flags {
    U32 v;
    Flags() {}
    Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
};
struct Prim;
struct Ray;
struct Obj;
static inline void Zero(Vec3f& v) { v.Set(0.0f, 0.0f, 0.0f); }
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 kClass_64000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, lbl_80405C28;
extern const U32 lbl_80406FAC, lbl_80406FB4, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern GP(Pool) gCollisionInner;                    // pool of the target lists
Res* fn_8021E898(Pool*, Obj*, int, ...);         // target list for an object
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
    GP(Ray) ray;
    Filter() { vt = lbl_80344E68; ray = 0; }
    void SetRay(Ray* r) { ray = r; }
};
struct Targets : Chunk { char p14[4]; S32 count; S32 f1c; GP(GP(Obj)) ids; };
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
    void Drop() {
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
    void SetTarget(Obj* o) {
        if (owns) Drop();
        if (f34) {
            f24 = 0;
            f28 = o;
        }
        if (!o) {
            targets = 0;
            owns = 0;
            return;
        }
        targets = (Targets*)(void*)fn_8021E898(gCollisionInner, o, 0);
        owns = 1;
        mark.Set(gCollisionInner);
    }
    void Done() {
        Drop();
        targets = 0;
        owns = 0;
    }
};
struct Bits {
    U32 v;
    void Set(U32 x, U32 mask) { v &= ~mask; v |= x & mask; }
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
        Bits f;
        f.v = 0;
        f.Set(lbl_80406FBC, lbl_80406FD4);
        f.Set(lbl_80406FAC, lbl_80406FD0);
        f.Set(lbl_80406FC0, lbl_80406FD8);
        flags = f;
        f30 = 0;
        t0 = 0.0f;
        t1 = 1.0f;
    }
    void SetKind(U32 k) { flags.v = (flags.v & ~lbl_80406FD4) | (k & lbl_80406FD4); }
    void SetMode(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
};
struct SegQueryVt : Query {
    SegQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B70; }
};
struct SegQuery : SegQueryVt {
    Ray ray;
    void Destroy(int) asm("CastQuery_dtor_a");
    Ray& GetRay() { return ray; }
    SegQuery(const Id16& i = kClass_64000000) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
};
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
struct TriHit { GP(Tri) tri; Vec3f pos; };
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
    TriHit* GetTri() { if (!tri.tri) return 0; return &tri; }
};
struct TypeId { U32 value, mask; U32 Mask() const { return mask; } U32 Value() const { return value; } int Has(U32 k) const { return (k & mask) == value; } };
struct SurfMap {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
    virtual void S10();
    virtual int Find(const Vec3f& p, const Vec3f& dir, int);
};
struct Obj { U32 Type() const { return type; } U32 type; char p4[0x98 - 4]; GP(SurfMap) surfaces; };
extern "C" TypeId kClass_40000000[], kClass_Protagonist[];
static inline bool IsType(const Obj* o, const TypeId* t) { return (o->Type() & t->mask) == t->value; }
// Same test for a type word that is already loaded.
static inline bool IsBody(const Obj* o, const TypeId* t) { return (o->type & t->Mask()) == t->value; }
struct Touch { char p0[0x1c]; GP(Prim) prim; char p20[8]; GP(Touch) next; };
struct Hit { char p0[0x18]; GP(Obj) obj; GP(Touch) touches; char p20[8]; GP(Hit) next; };
// Horizontal part of a vector. The references matter: a load through them does not alias the stores of r.
static inline void Flat(Vec3f& r, const F32& x, const F32& z) { r.Set(x, 0.0f, z); }
// One more inline level around an address: the loop pass counts it, so the address gets its own register before the loop.
static inline Vec3f& SelfV(Vec3f& v) { return v; }
struct HitRec {
    GP(Obj) obj;
    GP(Obj) sub;
    Vec3f pos, nrm;
    U16 mat;
    U8 surf;
    F32 t;
    GP(Prim) prim;
    GP(Hit) owner;
    S32 hasCol;
    F32 shade;
    Vec3f col;
    HitRec() { sub = 0; }
    HitRec& operator=(const HitRec& o) {
        sub = o.sub;
        pos = o.pos;
        nrm = o.nrm;
        mat = o.mat;
        surf = o.surf;
        t = o.t;
        prim = o.prim;
        hasCol = o.hasCol;
        shade = o.shade;
        col = o.col;
        return *this;
    }
    Vec3f& Col() { return col; }
    Vec3f& Nrm() { return nrm; }
    static Hit* FindOwner(Res* n, const Ray& r) {
        for (Hit* x = n->hits; x; x = x->next)
            for (Touch* y = x->touches; y; y = y->next)
                if (y->prim == r.prim) return x;
        return 0;
    }
    int Fill(Ray& r, Res* n) {
        if (!n) { sub = 0; return 0; }
        U32 mode = r.flags.v & lbl_80406FD8;
        if (mode == lbl_80406FCC) {
            int any = 1;
            sub = 0;
            if (!r.prim) any = 0;
            return any;
        }
        if (mode == lbl_80406FC0) {
            sub = 0;
            return 1;
        }
        if (!r.prim) { sub = 0; return 0; }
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
Zero(Col());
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
            } else if (IsBody(obj, kClass_Protagonist)) {
                sub = obj;
                mat = 0xffff;
                SurfMap* sm = sub->surfaces;
                if (!sm) surf = 0xff;
                else surf = sm->Find(pos, -SelfV(Nrm()), -1);
            } else {
                sub = 0;
                mat = 0xffff;
                surf = 0xff;
            }
            break;
        case 4:
            pos = p->pos4;
            nrm = p->nrm4;
            sub = 0;
            mat = 0xffff;
            surf = 0xff;
            break;
        }
        return 1;
    }
};
struct Engine;
extern "C" {
extern GP(Engine) gCollision;
void CCollisionMgr_Cast(Engine*, Res*, Pool*, Query*);
}
struct Engine {
    S32 f0;
    Pool pool;
    Res* Find(Query* q)
    {
        Pool* p = &pool;
        Res* n = NewResult(p);
        if (!n) return 0;
        CCollisionMgr_Cast(this, n, p, q);
        if (!n->hits) {
            Delete(n);
            n = 0;
        }
        return n;
    }
};
static inline int Cast(SegQuery& q, HitRec& h) { return h.Fill(q.GetRay(), gCollision->Find(&q)); }

extern "C" {
extern const F32 lbl_80406F68, lbl_80406F6C, lbl_80406F88;   // pi, 2 pi, degree
float sinf(float);    // sinf
float cosf(float);    // cosf
}
static inline float WrapPi(float t) {
    if (t > 1000.0f || !(t >= -1000.0f)) t = 0.0f;
    while (t < -lbl_80406F68) t += lbl_80406F6C;
    while (t > lbl_80406F68) t -= lbl_80406F6C;
    return t;
}
struct Rot : Mtx33 {
    Rot() {}
    Rot(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    void SetRotY(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
static inline Vec3f operator*(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline Vec3f Advance(Vec3f& p, const Vec3f& d) { p = p + d; return p; }
static inline Vec3f Retreat(Vec3f& p, const Vec3f& d) { p = p - d; return p; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Dot product through a named product vector; its address is live long enough to be kept outside the sweep loop.
static inline float DotTemp(const Vec3f& a, const Vec3f& b) { Vec3f p; Vec3f& r = p; r.Set(a.x * b.x, a.y * b.y, a.z * b.z); return r.Sum(); }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f d(v); Norm(Self(d)); return d; }
static inline bool Normalize(Vec3f& v) {
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
struct Player {
    char p0[0x34];
    Vec3f pos;
    Rot rot;
    Vec3f vel;
    char p70[0x1dc - 0x70];
    U32 flags;
    char p1e0[0x2a0 - 0x1e0];
    GP(F32) extent;           // half width, back, front
    char p2a4[0x2d4 - 0x2a4];
    Vec3f& Pos() { return pos; }
    Vec3f& Vel() { return vel; }
    F32 gravity;
    char p2d8[0x36c - 0x2d8];
    F32 yaw;
    char p370[0x3a4 - 0x370];
    Vec3f oldVel;
};
struct Tune { char p0[0x18]; F32 height; F32 f1c; char p20[0x5c - 0x20]; F32 radius; };
struct Speeds { F32 a, b, c; };
struct Surfaces {
    GP(Tune) tune;
    GP(Speeds) speeds;
    float A() const { return speeds->a; }
    float B() const { return speeds->b; }
};
struct Owner { VS5(a) virtual Obj* Body(); };
struct Control { char p0[4]; VS8(a) VS8(b) VS3(c) virtual Owner* Rider(); VS8(d) virtual Flags* Layers(); };
struct State {
    GP(Player) pl;
    char p4[0x124];
    Surfaces surf;
    char p130[0x638 - 0x130];
    GP(Control) control;
    char p63c[0x27d4 - 0x63c];
    F32 minSlope;
    char p27d8[0x27e4 - 0x27d8];
    S32 yMode;
    F32 f27e8, yaw, f27f0;
    S32 xMode;
    F32 xSpeed, xYaw;
    char p2800[4];
    F32 airTime;
    S32 f2808;
    S32 snap;
    char p2810[0x2824 - 0x2810];
    S32 onGround;
    GP(Obj) ground;
    S32 f282c;
    F32 slideTime;
    Vec3f n;
    F32 height;
    Vec3f pos;
    char p2850[0x2858 - 0x2850];
    S32 wasOnGround;
    GP(Obj) oldGround;
    S32 oldSurf;
    F32 f2864;
    Vec3f oldPos;
    F32 f2874;
    char p2878[0x28b0 - 0x2878];
    Vec3f move;
    Vec3f& Pos() { return pos; }
    Vec3f& N() { return n; }
    Vec3f& Move() { return move; }
    char p28bc[0x28c8 - 0x28bc];
    S32 f28c8, f28cc;
    char p28d0[0x28d8 - 0x28d0];
    F32 lift, step;
    char p28e0[4];
    F32 dt;
};
struct Mode { S32 f0; S32 id; };
struct Game { char p0[0x3a0]; GP(Mode) mode; };
extern "C" {
extern GP(Game) gWorld;
void fn_8013C2A4(State* s, Obj* o);
int fn_8013228C(State* s, Vec3f* a, Vec3f* b, Vec3f* c, F32* yaw, F32* f25c, Vec3f* d, F32* f260);
float fn_80140D94(Surfaces* e, int x);
float fn_80140DDC(Surfaces* e, int x);
float fn_80140E80(Surfaces* e, int x);
void fn_80140F9C(Surfaces* e, int x, F32* a, F32* b);
float fn_80140F10(Surfaces* e, int surf);
void fn_8013C708(State* s, F32* a, F32* b, int one, int flag, float d);
void fn_801325F0(State* s, float dt, float yaw, float b, float c, float d);
void fn_801327AC(State* s);
void fn_801327D8(State* s, float dt);
void fn_80132880(State* s, float dt, float yaw, float b);
void fn_80132924(State* s);
void fn_80132944(State* s, float yaw, float b);
void fn_8013296C(State* s, float dt, Vec3f* dir, Vec3f* c, Vec3f* b, float f);
void fn_80133100(State* s, float dt, Vec3f* dir);
void fn_80132B90(State* s, float dt, Vec3f* c, Vec3f* b, Vec3f* a, Vec3f* out);
void fn_80133154(State* s, Vec3f* out, float dt, float f);
void fn_80133558(State* s, Vec3f* out, float dt);
void fn_801335C4(State* s, float dt, Vec3f* a, Vec3f* d, Vec3f* out);
void fn_80133650(State* s, Vec3f* out);
void fn_8013368C(State* s, Vec3f* a, Vec3f* d, Vec3f* out);
void fn_8013C474(State* s, Obj* sub, Vec3f* p, Vec3f* out);
int fn_80139A78(State* s, Vec3f* p, float a, float b, HitRec* h);
void fn_8013C37C(State* s, HitRec* h);
void fn_8013C610(State* s);
float fn_801107DC(Player* o, float h);
}

// Per-frame update of the character mover s (player at s->pl): steering by mode (yMode), movement vector by mode (xMode), then a swept
// move of three probes (centre and two sides) that slides along the ground and stops at walls, a ground query below the new position
// and the vertical velocity / ground-snap bookkeeping.
extern "C" void fn_80133728(State* s, float dt)
{
    Vec3f v = s->pl->vel;
    SetY(v, 0.0f);
    float len = v.Length();
    float speed = len;
    s->dt = dt;
    fn_8013C2A4(s, s->oldGround);
    Vec3f A, B, C, D;
    F32 yaw, f25c, f260;
    int onPath = fn_8013228C(s, &A, &B, &C, &yaw, &f25c, &D, &f260);
    s->f2808 = 0;
    float d = WrapPi(s->yaw - yaw);
    if (!s->onGround) s->airTime += dt;
    else s->airTime = 0.0f;
    if (s->f28c8 && s->f28cc) {
        s->f28cc = 0;
        f25c = 0.0f;
        float ang = s->yaw;
        if (!s->snap) {
            if (__builtin_fabsf(d) < lbl_80406F88 * 120.0f && __builtin_fabsf(d) > lbl_80406F88 * 20.0f) {
                speed = len * 0.7f;
                ang = d * 0.35f + s->pl->yaw;
            }
        } else if (!(s->pl->flags & 2)) {
            if (__builtin_fabsf(d) > lbl_80406F88 * 20.0f) {
                speed = len * 0.5f;
                if (speed < 1.3f) speed = 1.3f;
                ang = d * 0.8f + s->pl->yaw;
            }
        } else {
            speed = 3.0f;
            if (__builtin_fabsf(d) > lbl_80406F88 * 20.0f) ang = d * 0.8f + s->pl->yaw;
        }
        yaw = ang;
        s->pl->yaw = ang;
        v.z = speed * cosf(ang);
        v.x = speed * sinf(ang);
        v.y = s->pl->vel.y;
        s->pl->oldVel = v;
        s->pl->vel = v;
    }
    switch (s->yMode) {
    case 0: {
        F32 a, b;
        if (onPath) {
            a = fn_80140D94(&s->surf, s->oldSurf);
            b = fn_80140DDC(&s->surf, s->oldSurf);
            fn_8013C708(s, &a, &b, 1, 1, d);
            fn_801325F0(s, dt, yaw, f25c, a, b);
        } else {
            a = s->surf.A();
            b = s->surf.B();
            fn_8013C708(s, &a, &b, 1, 0, d);
            fn_801325F0(s, dt, yaw, f25c, a, b);
        }
        break;
    }
    case 1: fn_801327AC(s); break;
    case 2: fn_801327D8(s, dt); break;
    case 3: fn_80132880(s, dt, yaw, f260); break;
    case 4: fn_80132924(s); break;
    case 5: fn_80132944(s, yaw, f260); break;
    }
    s->pl->rot.SetRotY(s->pl->yaw);
    Vec3f N;
    switch (s->xMode) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (s->xMode != 3) {
            Vec3f dir;
            switch (s->xMode) {
            case 0:
                dir = s->pl->rot.Fwd();
                break;
            case 1:
                dir.Set(sinf(s->xYaw), 0.0f, cosf(s->xYaw));
                break;
            case 2: {
                float a = s->pl->yaw + s->xYaw;
                dir.Set(sinf(a), 0.0f, cosf(a));
                break;
            }
            }
            if (onPath) {
                float f = fn_80140E80(&s->surf, s->oldSurf);
                if (s->xSpeed > 0.0f && f < 0.15f) {
                    F32 a, b;
                    fn_80140F9C(&s->surf, s->oldSurf, &a, &b);
                    if (a > 5.0f) f = 0.15f;
                }
                fn_8013296C(s, dt, &dir, &C, &B, f);
            } else {
                Vec3f T;
                float a;
                if (speed < 0.75f) {
                    a = s->yaw;
                    T.Set(0.0f, 0.0f, 1.0f);
                    Rot m(a);
                    T = T * m;
                    T = Unit(T);
                } else if (__builtin_fabsf(d) > lbl_80406F88 * 110.0f) {
                    a = dir.y;
                    T.Set(0.0f, 0.0f, 1.0f);
                    Rot m(a);
                    T = T * m;
                    T = Unit(T);
                } else {
                    T = dir;
                }
                fn_80133100(s, dt, &T);
            }
        }
        if (onPath) fn_80132B90(s, dt, &C, &B, &A, &N);
        else fn_80133154(s, &N, dt, s->surf.speeds->c);
        break;
    case 4: fn_80133558(s, &N, dt); break;
    case 5: fn_801335C4(s, dt, &A, &D, &N); break;
    case 6: fn_80133650(s, &N); break;
    case 7: fn_8013368C(s, &A, &D, &N); break;
    }
    Vec3f P = s->oldPos;
    Vec3f M = N;
    if (onPath) {
        if (s->oldGround) {
            Vec3f to = A - s->oldPos;
            float q = Dot(C, to) / C.y;
            if (q > 0.0f) P.y += q;
        }
        M.y = (-(M.x * C.x) - M.z * C.z) / C.y;
    }
    float top = s->oldPos.Ref().y + N.y;
    if (s->step > 0.0f) top += s->step;
    float lim = top - P.y;
    if (M.y < lim) M.y = lim;
    N.y += s->step;
    Vec3f V[3];
    Flat(Self(V[1]), M.x, M.z);
    if (!Normalize(Self(V[1]))) Self(V[1]).Set(1.0f, 0.0f, 0.0f);
    Self(V[1]) *= s->surf.tune->radius;
    V[1].y = s->surf.tune->height;
    V[0].Set(V[1].z, s->surf.tune->height, -V[1].x);
    Self(V[2]).Set(-V[1].z, s->surf.tune->height, V[1].x);
    int slid = 0;
    Obj* body = 0;
    Owner* rider = s->control->Rider();
    if (rider) body = rider->Body();
    gCollision->pool.Rewind();
    HitRec bh;
    HitRec h;
    PORT_TEMP0(SegQuery, q);         // handed to guest code by address
    q.f14 = *s->control->Layers();
    q.f1c = lbl_80405C28;
    q.SetTarget(body);
    q.GetRay().SetKind(lbl_80406FB4);
    q.GetRay().SetMode(lbl_80406FC4);
    for (;;) {
        bh.t = 1.1f;
        q.GetRay().dir = M;
        for (int k = 0; k < 3; k++) {
            q.GetRay().start = P + V[k];
            gCollision->pool.Rewind();
            if (Cast(q, h) && h.nrm.y > -0.9999f) bh = h;
        }
        if (bh.t >= 1.0f) {
            Advance(P, M);
            break;
        }
        if (bh.nrm.y < s->minSlope) {
            // wall: stop there and remove the velocity into it
            if (bh.nrm.y > 0.0f) {
                float up = s->surf.tune->height * bh.nrm.y;
                bh.t += up / DotTemp(bh.nrm, M);
            }
            Advance(P, M * bh.t);
            Vec3f W;                  // velocity of the thing that was hit
            N.x *= bh.t;
            N.z *= bh.t;
            if (bh.sub) fn_8013C474(s, bh.sub, &P, &W);
            else ZeroVec(W);
            float into = 1.0f / (1.0f - bh.nrm.y * bh.nrm.y);
            Vec3f X(into * bh.nrm.x, 0.0f, into * bh.nrm.z);
            into = (s->pl->vel.x - W.x) * bh.nrm.x + (s->pl->vel.z - W.z) * bh.nrm.z;
            if (into < 0.0f) {
                slid = 1;
                s->pl->vel.x -= into * X.x;
                s->pl->Vel().z -= into * X.z;
            }
            if (s->oldGround) {
                Vec3f Y;
                fn_8013C474(s, s->oldGround, &P, &Y);
                Retreat(W, Y);
            }
            into = (s->move.x - W.x) * bh.nrm.x + (s->Move().z - W.z) * bh.nrm.z;
            if (into < 0.0f) {
                s->move.x -= into * X.x;
                s->Move().z -= into * X.z;
            }
            break;
        }
        // walkable: move to the contact, continue along the surface with the rest of the step
        float rest = 1.0f - bh.t;
        Advance(P, M * bh.t);
        P.y = (Dot(bh.nrm, bh.pos) - P.x * bh.nrm.x - P.z * bh.nrm.z) / bh.nrm.y;
        M *= rest;
        M.y = (-(M.x * bh.nrm.x) - M.z * bh.nrm.z) / bh.nrm.y;
        lim = top - P.y;
        if (M.y < lim) M.y = lim;
    }
    q.Done();
    s->pos = s->oldPos + N;
    int ground = 0;
    if (fn_80139A78(s, &P, s->surf.tune->height, s->Pos().y - P.y - s->f2864 - s->surf.tune->f1c, &bh)) ground = bh.nrm.y >= s->minSlope;
    Vec3f W, X;
    float dotN;
    if (ground) {
        float oldY = s->Pos().y;
        s->Pos().y = bh.pos.y;
        float vy = s->pl->Vel().y;
        if (bh.sub != s->ground) {
            s->pl->Vel().y = vy * vy - 2.0f * s->pl->gravity * (s->Pos().y - oldY + s->lift);
            if (s->pl->Vel().y < 0.0f) s->pl->Vel().y = 0.0f;
            else if (vy >= 0.0f) s->pl->vel.y = sqrtf(s->pl->Vel().y);
            else s->pl->vel.y = -sqrtf(s->pl->Vel().y);
        }
        fn_8013C2A4(s, bh.sub);
        if (s->ground) fn_8013C474(s, s->ground, &s->pos, &W);
        else ZeroVec(W);
        X = s->pl->vel - W;
        dotN = Dot(bh.nrm, X);
        float sep;
        if (onPath) sep = dotN - fn_80140F10(&s->surf, bh.surf);
        else sep = X.y - 0.01f;
        if (sep > 0.0f) {
            s->slideTime = 0.0f;
            ground = 0;
            s->Pos().y = oldY;
            s->pl->vel.y = vy;
            fn_8013C610(s);
            fn_8013C2A4(s, 0);
        }
    } else {
        fn_8013C610(s);
        s->slideTime = 0.0f;
        fn_8013C2A4(s, 0);
    }
    if (ground) {
        fn_8013C37C(s, &bh);
        float rem = X.y - dotN / s->n.Ref().y;
        if (rem <= 1e-5f || slid) {
            s->pl->vel.y = rem + W.y;
        } else {
            int project = 1;
            if (s->wasOnGround) {
                float alt = X.y - Dot(C, X) / C.y;
                if (alt >= rem) {
                    s->pl->vel.y = rem + W.y;
                    project = 0;
                } else if (alt > X.y) {
                    SetY(X, alt);
                    dotN = Dot(s->n, X);
                    rem = X.y - dotN / s->N().y;
                }
            }
            if (project) {
                Vec3f Y(-X.x * rem, X.x * X.x + X.z * X.z, -X.z * rem);
                float den = Dot(Y, s->n);
                if (!IsZero(den, dotN)) {
                    Retreat(X, Y * (dotN / den));
                    if (X.y < -1e-5f) ZeroVec(X);
                } else
                    ZeroVec(X);
                s->pl->vel = X + W;
            }
        }
        s->onGround = 1;
        Vec3f g = s->pl->rot * s->n;
        Vec3f Z;
        SetY(Z, 0.0f);
        if (g.x > 0.0f) Z.x = -s->pl->extent[0];
        else Z.x = s->pl->extent[0];
        if (g.z > 0.0f) Z.z = s->pl->extent[2];
        else Z.z = s->pl->extent[1];
        Z = Z * s->pl->rot + s->pos;
        s->height = Dot(s->n, bh.pos - Z) / s->N().y + s->surf.tune->height;
    } else {
        s->onGround = 0;
        s->height = s->surf.tune->height;
    }
    s->height = fn_801107DC(s->pl, s->height + s->lift);
    if (gWorld->mode->id == 0x1c) s->Pos().z = 0.0f;
    s->pl->pos = s->pos;
    s->pl->Pos().y -= s->lift;
    s->f2874 = 0.0f;
    q.Destroy(2);
}
