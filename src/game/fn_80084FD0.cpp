#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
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
    Chunk() {}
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
// Collision query classes: CStageEntity <- CQuery <- CQuerySeg (segment). Vtable pointers are plain members here.
struct Obj;
struct Id16 { S32 w[4]; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; } };
struct Ray;
extern "C" {
extern Id16 lbl_803C5CBC;
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BC0, lbl_80405BFC, lbl_80405C00, lbl_80405C0C;
float fn_8018D424(float);                      // sinf
float fn_8018D25C(float);                      // cosf
extern char lbl_80381640[], lbl_8037FC10[], lbl_80368728[], lbl_80344E68[], lbl_80344E50[];
}
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Obj) f28;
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
struct Targets : Chunk {
    char p14[4];
    S32 count; S32 f1c; GP(GP(Obj)) ids;
};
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
struct BoxShape {
    S32 type;
    Vec3f lo, hi;
    BoxShape() { type = 3; }
    Vec3f& Lo() { return lo; }
    Vec3f& Hi() { return hi; }
    void Set(const Vec3f& l, const Vec3f& h) { Lo() = l; Hi() = h; }
};
struct BoxQueryVt : Query {
    BoxQueryVt(const Id16& i) : Query(i) { vt = lbl_80368728; }
};
struct BoxQuery : BoxQueryVt {
    BoxShape shape;
    BoxQuery(const Id16& i = lbl_803C5CBC) : BoxQueryVt(i) {
        f34 = 1;
        f2c = &shape;
        filter.SetRay((Ray*)(void*)&shape);
        SetTargets();
    }
    void Destroy(int) asm("fn_80183B80");         // destructor
};
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(char) hits;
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
extern GP(Engine) lbl_80405750;
void fn_8021D378(Engine*, Result*, Pool*, Query*);
}
struct Engine {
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
struct Obj { U32 type; };
struct Touch { char p0[0x18]; GP(Obj) obj; char p1c[0x28 - 0x1c]; GP(Touch) next; };
struct Hit { char p0[0x1c]; GP(Touch) touches; char p20[8]; GP(Hit) next; };
// 3x3 matrix, row vectors.
struct Mat3 {
    F32 m[9];
    Mat3() {}
    Mat3& operator=(const Mat3& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    void SetEuler(const Vec3f& ang)
    {
        float a0 = ang.x;
        float s0 = fn_8018D424(a0), c0 = fn_8018D25C(a0);
        float a1 = ang.y;
        float s1 = fn_8018D424(a1), c1 = fn_8018D25C(a1);
        float a2 = ang.z;
        float s2 = fn_8018D424(a2), c2 = fn_8018D25C(a2);
        m[0] = c1 * c2;
        m[1] = s2;
        m[2] = -s1 * c2;
        m[3] = -c0 * c1 * s2 + s0 * s1;
        m[4] = c0 * c2;
        m[5] = c0 * s1 * s2 + s0 * c1;
        m[6] = s0 * c1 * s2 + c0 * s1;
        m[7] = -s0 * c2;
        m[8] = -s0 * s1 * s2 + c0 * c1;
    }
    Mat3 operator*(const Mat3& r) const
    {
        Mat3 t;
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        return t;
    }
    Mat3 operator*(float s) const
    {
        Mat3 t;
        t.m[0] = m[0] * s; t.m[1] = m[1] * s; t.m[2] = m[2] * s;
        t.m[3] = m[3] * s; t.m[4] = m[4] * s; t.m[5] = m[5] * s;
        t.m[6] = m[6] * s; t.m[7] = m[7] * s; t.m[8] = m[8] * s;
        return t;
    }
};
static inline Vec3f operator*(const Vec3f& v, const Mat3& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct M4 {
    F32 m[4][4];
    void Set(const Mat3& r)
    {
        m[0][0] = r.m[0]; m[0][1] = r.m[1]; m[0][2] = r.m[2]; m[0][3] = 0.0f;
        m[1][0] = r.m[3]; m[1][1] = r.m[4]; m[1][2] = r.m[5]; m[1][3] = 0.0f;
        m[2][0] = r.m[6]; m[2][1] = r.m[7]; m[2][2] = r.m[8]; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetPos(const Vec3f& p) { m[3][0] = p.x; m[3][1] = p.y; m[3][2] = p.z; }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Render instance: matrix, bounding sphere and box.
struct Inst;
struct Anim;
struct Sphere { U16 f0, flags; Vec3f c; F32 r; };
struct LodSet { GP(Sphere) s0; GP(Sphere) s1; union { GP(Sphere) s2; F32 d0; }; F32 d1; };
struct Bounder { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Update(Inst* i); };
struct Inst {
    U8 b0, flags; U16 h2; char pad4[8]; S32 bones; M4 m; Vec3f center; F32 radius; Vec3f lo; Vec3f hi;
    union { GP(Bounder) bounder; GP(Sphere) sphere; GP(LodSet) lods; };
    char p7c[0x108 - 0x7c]; U16 h108; char p10a[0x174 - 0x10a]; GP(Anim) anim;
    Sphere* Lod(float d)
    {
        if (!(h2 & 4)) return sphere;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
    void Bounds()
    {
        if (flags & 0x20) {
            bounder->Update(this);
        } else {
            Sphere* s = Lod(0.0f);
            if (s) {
                center = m.Transform(s->c);
                lo = Sub(center, radius);
                hi = Add(center, radius);
            }
        }
    }
};
struct Point { char p0[0x28]; Vec3f pos; };                                  // 0x34 bytes
struct Seg { char p0[0x18]; Vec3f start; Vec3f vel; char p30[0x3c]; };       // 0x6c bytes
struct Path {
    char p0[8]; S32 n; GP(Point) pts; char p10[0x2c]; GP(Seg) segs; char p40[0x2c]; F32 step;
    // Velocity along segment i: the stored one when the time step is unusable.
    Vec3f Vel(int i)
    {
        if (IsZero(step, 1.0f)) return segs[i].vel;
        float inv = 1.0f / step;
        return (pts[i].pos - segs[i].start).Ref() * inv;
    }
};
struct Chain { GP(Path) root; };
// Fixed list of the objects touched by a query, passed to the chain model.
template <int N> struct Collected {
    S32 f0;
    S32 count, cap;
    GP(GP(Obj)) data;
    GP(Obj) buf[N];
    Collected() { count = 0; cap = N; data = buf; }
    void Collect(Result* r)
    {
        if (!r) return;
        for (Hit* h = (Hit*)(void*)r->hits; h; h = h->next)
            for (Touch* t = h->touches; t; t = t->next) {
                if (count >= cap) return;
                data[count++] = t->obj;
            }
    }
};
struct Def {                             // weapon definition
    S32 type;
    S32 bounds;                          // 0x04
    Vec3f offset;                        // 0x08
    Vec3f angles;                        // 0x14
    char p20[0x30 - 0x20];
    F32 rate;                            // 0x30
    char p34[0x40 - 0x34];
    U32 flags;                           // 0x40
};
struct Weapon {
    GP(Def) def;
    char p4[0x30 - 4];
    GP(Inst) inst;                       // 0x30
    GP(Chain) chain;                     // 0x34
    S32 track;                           // 0x38
    Vec3f vel;                           // 0x3c
    S32 reset;                           // 0x48
    F32 scale;                           // 0x4c
};
struct Owner {
    char p0[0x34];
    Vec3f pos;                           // 0x34
    Mat3 rot;                            // 0x40
    char p64[0x80 - 0x64];
    GP(Inst) inst;                       // 0x80
    const Mat3& Rot() const { return rot; }
};
struct Clock { char p0[0x1c]; F32 dt; };
extern "C" {
extern Clock lbl_803D525C;
int fn_80084CB0(Weapon*);
Vec3f fn_80086178(Weapon*, Owner*, int, U8*);   // muzzle point, bone index to *a5; out a1=3 a5=1
void fn_8023BCCC(Owner*, int, Mat3*);    // bone matrix (3x3); out a3=12
void fn_8020CDD8(Mat3*);                 // orthonormalise
void fn_80239DD0(Chain*, float);
int fn_80289EA8(int, int);
void fn_80289F10(int, int);
void fn_80239E6C(Chain*, Vec3f*, Vec3f*, int);   // bounds of the chain; out a2=3 a3=3
void fn_80239E04(Chain*, void*);   // ign a2=0 a2=3 (word 0 = Collected::f0 is never written; word 3 = pointer to its buffer, stale stack while count (word 1, compared) is 0)
void fn_80239CBC(Chain*);
int fn_802B0D6C(Anim*, int, int);
}
// Muzzle update of weapon w held by o: returns 0 while the model is hidden or when the hand bone is degenerate.
// Gives the muzzle point (*start) and its orientation (*M: bone times owner rotation, *M2: fixed angles times M),
// grows the weapon's scale over time, poses the weapon model at the muzzle, lets its chain collide with the objects
// in its box and advances the model's animation.
extern "C" int fn_80084FD0(Weapon* w, Owner* o, int part, Mat3* M, Mat3* M2, Vec3f* start, int frame, S32*)
{
    int bones = 1;
    if (!o->inst->bones) bones = 0;
    if (fn_80084CB0(w)) return 0;
    PORT_TEMP0(U8, bone);
    if (bones) *start = fn_80086178(w, o, part, &bone);
    else *start = o->pos;
    if (w->def->flags & 0x100) w->scale += w->scale * w->def->rate * lbl_803D525C.dt;
    else w->scale += w->def->rate * lbl_803D525C.dt;
    if (!(w->def->flags & 0x80) && w->scale > 1.0f) w->scale = 1.0f;
    Mat3 E;
    E.SetIdentity();
    if (LenSq(w->def->angles) > 0.0f) E.SetEuler(w->def->angles);
    if (!(w->def->flags & 0x4000) && bones) {
        PORT_TEMP0(Mat3, B);
        fn_8023BCCC(o, bone, &B);
        if (__builtin_fabsf(B.m[0]) < 1e-7f && __builtin_fabsf(B.m[4]) < 1e-7f && __builtin_fabsf(B.m[8]) < 1e-7f) return 0;
        fn_8020CDD8(&B);
        *M = B * o->Rot();
    } else {
        *M = o->rot;
    }
    M4& pose = w->inst->m;
    pose.Set(E * (*M * w->scale));
    *M2 = E * *M;
    Vec3f p = *start + w->def->offset * *M;
    w->inst->m.SetPos(p);
    if (w->def->bounds) w->inst->Bounds();
    if (w->chain) {
        if (w->track) w->vel = w->chain->root->Vel(6);
        PORT_TEMP0(Vec3f, lo);
        PORT_TEMP0(Vec3f, hi);
        fn_80239DD0(w->chain, lbl_803D525C.dt);
        if (fn_80289EA8(0, 0x10)) fn_80289F10(0, 0);
        fn_80239E6C(w->chain, &lo, &hi, 0);
        PORT_TEMP0(BoxQuery, q);
        q.shape.Set(lo, hi);
        lbl_80405750->pool.Rewind();
        q.f1c = lbl_80405BC0 | lbl_80405BFC | lbl_80405C00 | lbl_80405C0C;
        PORT_TEMP0(Collected<50>, objs);
        objs.Collect(lbl_80405750->Find(&q));
        fn_80239E04(w->chain, &objs);
        if (w->reset) {
            fn_80239CBC(w->chain);
            w->reset = 0;
        }
        q.Destroy(2);
    }
    if (w->inst->anim) {
        if (w->def->flags & 2) {
            w->inst->h108 = o->inst->h108;
            fn_802B0D6C(w->inst->anim, 0, 1);
        } else {
            fn_802B0D6C(w->inst->anim, frame, 1);
        }
    }
    return 1;
}
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0,a2+0x80=0x92700000,0x9270000c=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0,a2+0x80=0x92700000,0x9270000c=0,0x92600014=0x3f000000,0x92600018=0x3e800000,0x9260001c=0x3f800000
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x100,a2+0x80=0x92700000,0x9270000c=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x100,a2+0x80=0x92700000,0x9270000c=0,0x92600014=0x3f000000,0x92600018=0x3e800000,0x9260001c=0x3f800000
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x80,a2+0x80=0x92700000,0x9270000c=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x80,a2+0x80=0x92700000,0x9270000c=0,0x92600014=0x3f000000,0x92600018=0x3e800000,0x9260001c=0x3f800000
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x4000,a2+0x80=0x92700000,0x9270000c=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x4000,a2+0x80=0x92700000,0x9270000c=0,0x92600014=0x3f000000,0x92600018=0x3e800000,0x9260001c=0x3f800000
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x4180,a2+0x80=0x92700000,0x9270000c=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0x4180,a2+0x80=0x92700000,0x9270000c=0,0x92600014=0x3f000000,0x92600018=0x3e800000,0x9260001c=0x3f800000
// ppcdiff-run: PPC_RET=fn_80084CB0=0 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,0x92600030=0x3f800000,a1+0x4c=0x3f000000,0x803D5278=0x3d4ccccd,0x92600040=0,a2+0x80=0x92700000,0x9270000c=1 PPC_AFTER=fn_8023BCCC:a3+0=0;fn_8023BCCC:a3+0x10=0;fn_8023BCCC:a3+0x20=0
// ppcdiff-run: PPC_RET=fn_80084CB0=1
