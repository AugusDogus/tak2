#include "port/types.h"
#include "math/vec.h"
struct Pool;
struct Result;
struct Query;
struct CollMgr;
struct Prim;
struct Id16 { S32 w[4]; };
struct Flags {
    U32 v;
    Flags() {}
    Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
};
extern "C" {
extern GP(CollMgr) gCollision;
extern Id16 kClass_64000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, kLayer10000000, kLayerC0000000;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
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
    GP(char) hits;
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
        f30 = 0;
        U32 f = Bits::Mix(0, lbl_80406FBC, lbl_80406FD4);
        f = Bits::Mix(f, lbl_80406FAC, lbl_80406FD0);
        t0 = 0.0f;
        t1 = 1.0f;
        f = Bits::Mix(f, lbl_80406FC0, lbl_80406FD8);
        flags.v = f;
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void SetKind(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
    void Set(const Vec3f& a, const Vec3f& b) { Start() = a; Dir() = b - a; }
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
    void Destroy(int) asm("CastQuery_dtor_a");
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
    TriHit* GetTri() { TriHit* r = &tri; if (!tri.tri) r = 0; return r; }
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
                if (y->prim == r.prim) return x;
        return 0;
    }
    int Fill(Ray& r, Result* n) {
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
                if (!sm) surf = 0xff;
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
static inline int Cast(SegQuery& q, HitRec& h) { return h.Fill(q.GetRay(), gCollision->Find(&q)); }
struct M4;
extern "C" M4* fn_802C137C(M4*, const M4*);
struct M4 {
    F32 m[16];
    M4() {}
    void Mul(const M4& a, const M4& b);
    Vec3f Pos() const { return Vec3f(m[12], m[13], m[14]); }
    Vec3f Col2() const { return Vec3f(m[2], m[6], m[10]); }
};
inline void M4::Mul(const M4& a, const M4& b)
{
    PORT_TEMP0(M4, r);
    float b0 = b.m[0], b1 = b.m[1], b2 = b.m[2], b3 = b.m[3];
    float b4 = b.m[4], b5 = b.m[5], b6 = b.m[6], b7 = b.m[7];
    float b8 = b.m[8], b9 = b.m[9], b10 = b.m[10], b11 = b.m[11];
    float b12 = b.m[12], b13 = b.m[13], b14 = b.m[14], b15 = b.m[15];
    float x, y, z, w;
    x = a.m[0]; y = a.m[1]; z = a.m[2]; w = a.m[3];
    r.m[0] = x * b0 + y * b4 + z * b8 + w * b12;
    r.m[1] = x * b1 + y * b5 + z * b9 + w * b13;
    r.m[2] = x * b2 + y * b6 + z * b10 + w * b14;
    r.m[3] = x * b3 + y * b7 + z * b11 + w * b15;
    x = a.m[4]; y = a.m[5]; z = a.m[6]; w = a.m[7];
    r.m[4] = x * b0 + y * b4 + z * b8 + w * b12;
    r.m[5] = x * b1 + y * b5 + z * b9 + w * b13;
    r.m[6] = x * b2 + y * b6 + z * b10 + w * b14;
    r.m[7] = x * b3 + y * b7 + z * b11 + w * b15;
    x = a.m[8]; y = a.m[9]; z = a.m[10]; w = a.m[11];
    r.m[8] = x * b0 + y * b4 + z * b8 + w * b12;
    r.m[9] = x * b1 + y * b5 + z * b9 + w * b13;
    r.m[10] = x * b2 + y * b6 + z * b10 + w * b14;
    r.m[11] = x * b3 + y * b7 + z * b11 + w * b15;
    x = a.m[12]; y = a.m[13]; z = a.m[14]; w = a.m[15];
    r.m[12] = x * b0 + y * b4 + z * b8 + w * b12;
    r.m[13] = x * b1 + y * b5 + z * b9 + w * b13;
    r.m[14] = x * b2 + y * b6 + z * b10 + w * b14;
    r.m[15] = x * b3 + y * b7 + z * b11 + w * b15;
    fn_802C137C(this, &r);
}
static inline M4 operator*(const M4& a, const M4& b) { PORT_TEMP0(M4, r); r.Mul(a, b); return r; }
static inline Vec4f Xform(const Vec3f& v, const M4& m)
{
    return Vec4f(v.x * m.m[0] + v.y * m.m[4] + v.z * m.m[8] + m.m[12],
                 v.x * m.m[1] + v.y * m.m[5] + v.z * m.m[9] + m.m[13],
                 v.x * m.m[2] + v.y * m.m[6] + v.z * m.m[10] + m.m[14],
                 v.x * m.m[3] + v.y * m.m[7] + v.z * m.m[11] + m.m[15]);
}
static inline Vec2f operator*(const Vec2f& v, float s) { return Vec2f(v.x * s, v.y * s); }
struct Flare {
    char p0[0xc];
    F32 pos;
    S32 f10;
    S32 useSize;
    F32 minSize, maxSize;
    char p20[4];
    F32 minAlpha, maxAlpha;
    char p2c[0x98 - 0x2c];
};
struct SurfList {
    GP(S32) data;
    S32 count;
    int Count() const { return count; }
    S32& operator[](int i) { return data[i]; }
};
struct FlareSet {
    char p0[0xc];
    S32 active;
    char p10[4];
    Vec3f pos;
    Vec2f margin;
    GP(Flare) flares;
    U32 count;
    U32 shown;
    S32 prim;
    F32 f38;
    S32 hidden;
    S32 flicker;
    F32 freq, amp, speed;
    Vec3f lastCam;
    F32 lastTime;
    SurfList pass;
};
struct Clock { F32 time; F32 dt; F32 f8; F32 fc; };
struct Perlin;
extern "C" {
extern Clock lbl_803D5280;
extern M4 lbl_803E744C;                 // projection
extern Perlin lbl_803E03C4;
extern F32 lbl_80406F68;                // pi
int LensFlare__SetEnabled(FlareSet*, unsigned);   // show or hide
void fn_802F1CC8(Flare*, float, float, float, float, float, float);
void fn_802F3884(FlareSet*, float, float);
void fn_802F3990(FlareSet*);
float fn_802F41D8(Perlin*, float);
float fn_80307E38(float, float, float); // clamp
float acosf(float);               // acosf
float atan2f(float, float);        // atan2f
float sinf(float);               // sinf
float cosf(float);               // cosf
}
// Screen position (0 to 1) of a point; false when it is behind the camera or too far outside.
static inline bool Project(const Vec3f& p, const M4& vp, const Vec2f& margin, Vec2f& out)
{
    Vec4f c;
    c = Xform(p, vp);
    if (c.w < 0.0f) return false;
    Vec2f h;
    h = margin * c.w;
    const Vec2f& e = h;
    if (c.x < -h.x || c.x > h.x || c.y < -e.y || !(c.y <= e.y)) return false;
    float inv = 1.0f / c.w;
    out.x = c.x * inv * 0.5f + 0.5f;
    out.y = c.y * inv * -0.5f + 0.5f;
    return true;
}
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline void Negate(Vec3f& v) { v = -v; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float Clamp1(float v)
{
    if (!(v >= -1.0f)) v = -1.0f;
    if (!(v <= 1.0f)) v = 1.0f;
    return v;
}
// Lens flare: hidden while its source is off screen, occluded when a segment from the camera to the source hits a surface that
// is not in the pass-through list. The elements lie on the line through the screen centre.
extern "C" void fn_802F229C(FlareSet* p, const M4& view)
{
    if (!p->active) return;
    if (!p->count) return;
    if (p->hidden) {
        LensFlare__SetEnabled(p, 0);
        return;
    }
    Vec2f screen;
    M4 vp = view * lbl_803E744C;
    if (!Project(p->pos, vp, p->margin, screen)) {
        LensFlare__SetEnabled(p, 0);
        return;
    }
    Vec3f t;
    t = view.Pos();
    Vec3f cam(t.x * view.m[0] + t.y * view.m[1] + t.z * view.m[2],
              t.x * view.m[4] + t.y * view.m[5] + t.z * view.m[6],
              t.x * view.m[8] + t.y * view.m[9] + t.z * view.m[10]);
    Negate(cam);
    Vec3f fwd;
    fwd = view.Col2();
    Negate(fwd);
    LensFlare__SetEnabled(p, 1);
    gCollision->pool.Rewind();
    PORT_TEMP0(SegQuery, q);
    q.f14 = kLayerC0000000 | kLayer10000000;
    q.GetRay().Set(cam, p->pos);
    q.GetRay().SetKind(lbl_80406FC4);
    HitRec h;
    int hit = Cast(q, h);
    if (hit) {
        for (int i = 0; i < p->pass.Count(); i++) {
            if (h.surf == p->pass[i]) {
                hit = 0;
                break;
            }
        }
    }
    float dx = screen.x - 0.5f;
    float dy = screen.y - 0.5f;
    float ang = Atan2(dy, dx) * 0.5f;
    float co = cosf(ang);
    float si = sinf(ang);
    Vec3f d = p->pos - cam;
    NormFast(d);
    float dot = Dot(fwd, d);
    float off = __builtin_fabsf(acosf(Clamp1(dot))) / lbl_80406F68;
    float fade = 1.0f - off * 4.0f;
    float pulse;
    if (!p->flicker)
        pulse = 1.0f;
    else {
        float sp = (cam - p->lastCam).Length() / (lbl_803D5280.time - p->lastTime) / p->speed;
        if (!(sp <= 1.0f)) sp = 1.0f;
        pulse = __builtin_fabsf(fn_802F41D8(&lbl_803E03C4, lbl_803D5280.time * p->freq)) * p->amp + (1.0f - sp);
        if (!(pulse <= 1.0f)) pulse = 1.0f;
    }
    for (unsigned i = 0; i < p->count; i++) {
        float k = p->flares[i].pos;
        float x = dx * k + 0.5f;
        float y = dy * k + 0.5f;
        float size;
        if (!p->flares[i].useSize) size = 1.0f;
        else size = fn_80307E38((p->flares[i].maxSize - p->flares[i].minSize) * (fade * fade * fade) + p->flares[i].minSize, p->flares[i].minSize, p->flares[i].maxSize);
        float alpha;
        if (hit) alpha = 0.0f;
        else alpha = fn_80307E38((p->flares[i].maxAlpha - p->flares[i].minAlpha) * fade + p->flares[i].minAlpha, p->flares[i].minAlpha, p->flares[i].maxAlpha) * pulse;
        fn_802F1CC8(&p->flares[i], x, y, co, si, size, alpha);
    }
    if (hit) fn_802F3990(p);
    else fn_802F3884(p, dot, 1.0f - off);
    p->lastCam = cam;
    p->lastTime = lbl_803D5280.time;
    q.Destroy(2);
}
