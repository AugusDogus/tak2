// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd
// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,0x80405750=0xfffffffc
// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,0x80406410=0x3f59999a
// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,a7+0x20=0x00010000
// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,a7+0x20=0x00020000,a7+4=0x3f000000
// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,a7+0x20=0x00020000,a7+4=0xbf000000
// ppcdiff-run: PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,a7+0x20=0x00020000
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,0x80405750=0xfffffffc
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=a2+0=0x3f800000,a2+0x14=0x3f800000,a2+0x28=0x3f800000,a2+0x3c=0x3f800000,a2+4=0,a2+8=0,a2+0xc=0,a2+0x10=0,a2+0x18=0,a2+0x1c=0,a2+0x20=0,a2+0x24=0,a2+0x2c=0,a2+0x30=0,a2+0x34=0,a2+0x38=0,a7+0=0,a7+4=0,a7+8=0x3f000000,a7+0xc=0xbf800000,a7+0x10=0,a7+0x14=0,a7+0x1c=0x3f800000,a7+0x20=0x00030000,a4+0=0x3f800000,0x8040640C=0x42c80000,0x80406408=0,0x80406410=0x3dcccccd,0x80405750=0x91800000,0x91800030=0x91900000,0x91800010=0xffffffff,0x91800008=0x100000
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
extern GP(CollMgr) lbl_80405750;
extern Id16 lbl_803C5C9C;
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BCC, lbl_80405BF4;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char lbl_80381640[], lbl_8037FC10[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
void fn_8021D378(CollMgr*, Result*, Pool*, Query*);   // runs the query: fills the result's hit list
void fn_8002E9AC(Query*, int);                        // query destructor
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
        fn_8021D378(this, n, p, q);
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
    void SetEnd(float t) { t1 = t; }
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
    void SetRay(Ray* r) { ray = r; }
};
struct Targets { char p0[0x18]; S32 count; S32 f1c; GP(S32) ids; };
struct QueryVt : StageEntity {
    QueryVt(const Id16& i) : StageEntity(i) { vt = lbl_8037FC10; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(Targets) targets;
    S32 owns;
    Mark mark;
    Query(const Id16& i) : QueryVt(i) {
        f10 |= lbl_80405BC8;
        targets = 0;
        owns = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
    }
    void Destroy(int) asm("fn_8002E9AC");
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
    SegQuery(const Id16& i = lbl_803C5C9C) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
    Ray& GetRay() { return ray; }
};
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
struct Sprite;
struct SpriteRef { GP(Sprite) p; };
struct Halo;
struct Glow {
    Vec3f pos;
    Vec3f dir;
    S32 color;
    F32 size;
    U16 flags;              // 1: visible from the front only, 2: turned towards the screen centre
    char p22[2];
};
struct GlowSet {
    char p0[0xc];
    S32 active;
    char p10[4];
    GP(Glow) glows;
    U32 count;
    SpriteRef sprites[10];
    GP(Halo) halos;
};
extern "C" {
extern F32 lbl_80406404, lbl_80406408, lbl_8040640C, lbl_80406410;   // aspect, fade start, fade end, 1 / fade range
extern F32 lbl_80406F68;                // pi
float fn_8018C24C(float, float);        // atan2f
void fn_802EE2AC(SpriteRef*, float x, float y, float size, float aspect, float ang, S32* col);
}
// Screen position (0 to 1) and depth of a point; false when it is outside the view.
static inline bool Project(const Vec3f& p, const M4& vp, Vec2f& out, float& w)
{
    Vec4f c;
    c = Xform(p, vp);
    if (c.z < 0.0f || c.z > c.w || c.x < -c.w || c.x > c.w || c.y < -c.w || !(c.y <= c.w)) return false;
    float inv = 1.0f / c.w;
    out.x = c.x * inv * 0.5f + 0.5f;
    out.y = c.y * inv * -0.5f + 0.5f;
    w = c.w;
    return true;
}
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Shows one lens glow: projects it, fades it with the distance and the viewing angle, and queues a sprite when nothing lies
// between the camera and the glow.
extern "C" void fn_802ECE70(GlowSet* o, const M4* vp, const Vec3f* cam, const Vec3f* fwd, U32* used, const Vec3f* eye, Glow* g)
{
    Vec2f screen;
    float w;
    if (!Project(g->pos, *vp, screen, w)) return;
    if (w > lbl_8040640C * 0.6f) return;
    float size = g->size;
    if (g->flags & 1) {
        float d = Dot(g->dir, *fwd);
        if (d > 0.0f) return;
        size *= -d;
    }
    size *= 1.0f - (w - lbl_80406408) * lbl_80406410;
    if (size < 0.01f) return;
    float lo = g->size * 0.2f;
    if (!(size >= lo)) size = lo;
    float ang;
    if (g->flags & 2) ang = Atan2(screen.y - 0.5f, screen.x - 0.5f);
    else ang = 0.0f;
    PORT_TEMP0(SegQuery, q);
    q.GetRay().Set(*eye, g->pos);
    q.GetRay().t1 = 0.98f;
    q.GetRay().SetKind(lbl_80406FCC);
    lbl_80405750->pool.Rewind();
    if (lbl_80405750->Find(&q)) {
        q.Destroy(2);
        return;
    }
    fn_802EE2AC(&o->sprites[(*used)++], screen.x, screen.y, size, lbl_80406404, ang, &g->color);
    q.Destroy(2);
}
