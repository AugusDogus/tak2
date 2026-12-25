#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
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
struct Prim;
struct Ray;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 kClass_68000000, lbl_803C5CBC;
extern Flags kLayerNone, kLayerAll, kLayer20000000, kLayerC0000000, lbl_80405BC0, lbl_80405C0C, lbl_80405C00, lbl_80405BE0;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FC8, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B20[], lbl_80368728[], lbl_80344E68[], lbl_80344E50[];
extern GP(Pool) gCollisionInner;                 // shape pool
extern F32 lbl_80405900, lbl_80405908;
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
    Vec3f hit;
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
    void Init(U32 c, float a, float b) {
        U32 f = flags.v;
        f = Bits::Mix(f, lbl_80406FBC, lbl_80406FD4);
        f = Bits::Mix(f, lbl_80406FAC, lbl_80406FD0);
        f = Bits::Mix(f, c, lbl_80406FD8);
        flags.v = f;
        t1 = b;
        t0 = a;
    }
    int IsSolid() const
    {
        U32 k = flags.v & lbl_80406FD8;
        return k == lbl_80406FC4 || k == lbl_80406FC8;
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
};
struct LineQueryVt : Query {
    LineQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B20; }
};
// Vertical line query.
struct LineQuery : LineQueryVt {
    Ray ray;
    void SetTop(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, -1.0f, 0.0f); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    LineQuery(const Id16& i = kClass_68000000) : LineQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
        ray.Init(lbl_80406FC4, 0.0f, lbl_80405908);
        SetTop(lbl_80405900);
        SetXZ(0.0f, 0.0f);
    }
    void Destroy(int) asm("CQuery__dtor");         // destructor
};
struct BoxShape {
    S32 type;
    Vec3f lo, hi;
    S32 f1c;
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



struct TypeId { U32 value, mask; };
struct Obj { U32 type; };
extern "C" TypeId kClass_40000000[], kClass_Protagonist[], kClass_Avatar[];
static inline int IsType(const Obj* o, const TypeId* t) { return (o->type & t->mask) == t->value; }
struct Mat { char p0[4]; U16 id; };
struct MatRef { GP(Mat) mat; };
struct Tri { char p0[0x58]; U16 mat; };
struct Prim {
    char p0[0x14]; S32 kind; char p18[4]; GP(Tri) tri; char p20[0x34 - 0x20]; MatRef ref;
    const MatRef* Mtl() const { const MatRef* m = &ref; if (!ref.mat) m = 0; return m; }
};
struct Touch { char p0[0x18]; GP(Obj) obj; GP(Prim) prim; char p20[8]; GP(Touch) next; };
struct Hit { char p0[0x18]; GP(Obj) obj; GP(Touch) touches; char p20[8]; GP(Hit) next; };
static inline const Hit* FindHit(const Hit* h, const Ray* s)
{
    for (; h; h = h->next)
        for (const Touch* x = h->touches; x; x = x->next)
            if (x->prim == s->prim) return h;
    return 0;
}
static inline U16 Material(const Ray* s, Result* r)
{
    if (s->IsSolid()) {
        const Prim* p = s->prim;
        switch (p->kind) {
        case 0:
            return p->Mtl()->mat->id;
        case 1:
            if (IsType(FindHit((Hit*)(void*)r->hits, s)->obj, kClass_40000000)) return p->tri->mat;
            break;
        }
    }
    return 0xffff;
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
static inline Result* Cast(Query* q) { gCollision->pool.Rewind(); return gCollision->Find(q); }
struct M4 {
    F32 m[4][4];
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
// Render instance: matrix, bounding sphere and box.
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }
struct Inst;
struct Anim;
struct Level { char p0[0xc]; S32 id; };
struct Sphere { U16 f0, flags; Vec3f c; F32 r; };
struct LodSet { GP(Sphere) s0; GP(Sphere) s1; union { GP(Sphere) s2; F32 d0; }; F32 d1; };
struct Bounder { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Update(Inst* i); };
struct Inst {
    U8 b0, flags; U16 h2; char pad4[0xc]; M4 m; Vec3f center; F32 radius; Vec3f lo; Vec3f hi;
    union { GP(Bounder) bounder; GP(Sphere) sphere; GP(LodSet) lods; };
    char p7c[0x94 - 0x7c]; GP(Level) level; char p98[0xac - 0x98]; F32 shown; char pb0[0x174 - 0xb0]; GP(Anim) anim;
    Sphere* Lod(float d)
    {
        if (!(h2 & 4)) return sphere;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
    // Bounding sphere at distance d; 0 when a Bounder computes the bounds.
    Sphere* GetSphere(float d)
    {
        if (flags & 0x20) return 0;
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
struct Model { GP(Path) root; };
// Fixed list of the objects touched by a query, passed to the model.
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
struct Info { char p0[0xd0]; F32 fade, fd4, volume; char name[4]; };
struct CameraVt { virtual int View(Vec3f*); };
struct Camera : CameraVt { char p4[0x14]; F32 time; };
struct Prog { char p0[0x3c]; virtual void s0(); virtual void* Find(const char*); };
struct Globals { char p0[0x38a4]; GP(Prog) sounds; };
struct Clock { char p0[0x1c]; F32 dt; };
struct SelfVt {
    char p0[0x30];
    VS8(a) VS3(b) virtual void Show(int);        // vptr at 0x30, entry 0x60
};
struct Self : SelfVt {
    Vec3f pos;                                   // 0x34
    char p40[0x80 - 0x40];
    GP(Inst) inst;                               // 0x80
    char p84[0xa0 - 0x84];
    GP(Model) model;                             // 0xa0
    char pa4[0xd8 - 0xa4];
    S32 stamp;                                   // 0xd8
    char pdc[0x40c - 0xdc];
    GP(Info) info;                               // 0x40c
    char p410[0x438 - 0x410];
    S32 hidden;                                  // 0x438
    F32 alpha;                                   // 0x43c
    S32 faded;                                   // 0x440
    F32 fade;                                    // 0x444
    GP(Obj) touched;                             // 0x448
    F32 wait;                                    // 0x44c
    char p450[4];
    S32 said;                                    // 0x454
    S32 dirty;                                   // 0x458
};
extern "C" {
extern S32 lbl_80404F74;
extern GP(Camera) gWorldObj3818;
extern GP(Globals) gWorld;
extern S32 lbl_803D6A94[];
extern Clock gTime;
extern F32 lbl_8040506C;
extern S32 lbl_80405F88;                         // random state
int fn_8028AC10();
void fn_8023C384(Self*, int);
void fn_8023C578(Self*, U16);
void BoneChainSet__SetTimeScale(Model*, float);
int WindMgr__CollectActive(int, int);
void fn_80289F10(int, int);
int fn_802B0D6C(Anim*, S16, int);
int BoneChainSet__SetExternalForceScale(Model*, float);
void fn_80239E6C(Model*, Vec3f*, Vec3f*, int);
void BoneChainSet__SetUpdateMode(Model*, void*);
int fn_8026410C(Prog*, void*, Vec3f*);
int fn_802648D4(Prog*, void*, float);
int SfxPlayer__StartVoice(Prog*, void*);
int VoiceHandle__Destroy(void*, int);
float fn_801CDF9C(S32*, float);
int Rand__RangeInt(S32*, int, int);
void fn_8009F410(Self*, int);
float RandRange(S32*, float, float);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Moves v towards 0 by step.
static inline void Decay(F32& v, float step)
{
    if (v > 0.0f) {
        v -= step;
        if (v < 0.0f) v = 0.0f;
    } else if (v < 0.0f) {
        v += step;
        if (v > 0.0f) v = 0.0f;
    }
}
// Per-frame update of an object with an animated model (+0xa0). While +0x458 is set it only refreshes the ground
// material, the animation and the bounds. Otherwise the model is shown or hidden and faded in, collides with the
// objects in its box, and touching one while it moves fast enough plays a sound and may trigger fn_8009F410.
extern "C" void fn_8009DD10(Self* o)
{
    o->touched = 0;
    if (o->dirty) {
        int marked = 0;
        if ((o->inst->GetSphere(0.0f)->flags & 0x100) && !(o->inst->h2 & 0x80)) marked = 1;
        if (marked) {
            o->stamp = fn_8028AC10();
            fn_8023C384(o, 1);
            PORT_TEMP0(LineQuery, q);
            q.f14 = kLayerC0000000;
            const Ray* ray = &q.ray;
            q.Above(o->pos, 1.0f);
            Result* r = Cast(&q);
            if (r) fn_8023C578(o, Material(ray, r));
            else fn_8023C578(o, 0xffff);
            fn_8023C384(o, 2);
            q.Destroy(2);
        }
        o->inst->shown = gWorldObj3818->time - 5.0f;
        if (!(o->inst->h2 & 0x7008)) o->inst->h2 |= 0x1400;
        if (o->model) {
            BoneChainSet__SetTimeScale(o->model, gTime.dt);
            if (WindMgr__CollectActive(0, 0x10)) fn_80289F10(0, 0);
        }
        if (o->inst->anim) fn_802B0D6C(o->inst->anim, (S16)(gTime.dt * 300.0f), 1);
        o->inst->Bounds();
        o->dirty = 0;
        return;
    }
    if (!lbl_80404F74 || o->hidden || gWorldObj3818->View(&o->pos) > 3) {
        o->Show(1);
        o->faded = 1;
        return;
    }
    if (__builtin_fabsf(o->alpha - 1.0f) >= 0.0000001f) {
        o->faded = 1;
    } else {
        if (o->faded) {
            o->faded = 0;
            o->fade = o->info->fade;
        }
        if (o->fade > 0.0f) {
            o->fade -= gTime.dt;
            if (o->model) {
                float v = o->info->volume;
                if (o->fade > 0.0f) v *= 1.0f - o->fade / o->info->fade;
                BoneChainSet__SetExternalForceScale(o->model, v);
            }
        }
    }
    if (o->inst->anim && o->model && o->inst->level->id == lbl_803D6A94[0] && gWorldObj3818->View(&o->pos) <= 0 && !o->faded) {
        PORT_TEMP0(Vec3f, lo);
        PORT_TEMP0(Vec3f, hi);
        fn_80239E6C(o->model, &lo, &hi, 0);
        PORT_TEMP0(BoxQuery, q);
        q.shape.Set(lo, hi);
        gCollision->pool.Rewind();
        q.f1c = lbl_80405BC0 | lbl_80405C0C | lbl_80405C00 | lbl_80405BE0;
        q.SetTarget((Obj*)(void*)o);
        Result* r = gCollision->Find(&q);
        PORT_TEMP0(Collected<50>, objs);
        objs.Collect(r);
        BoneChainSet__SetUpdateMode(o->model, &objs);
        if (r) {
            for (Hit* h = (Hit*)(void*)r->hits; h; h = h->next) {
                if (!o->touched) {
                    if (IsType(h->obj, kClass_Protagonist)) o->touched = h->obj;
                } else if (IsType(h->obj, kClass_Avatar)) { o->touched = h->obj; break; }
            }
        }
        Clock& clock = gTime;
        BoneChainSet__SetTimeScale(o->model, clock.dt);
        if (WindMgr__CollectActive(0, 0x10)) fn_80289F10(0, 0);
        Decay(o->wait, clock.dt);
        if (o->said && !o->touched) o->said = 0;
        if (o->touched) {
            Path* p = o->model->root;
            Vec3f vel = p->Vel(p->n - 1);
            if (o->wait == 0.0f && LenSq(vel) > 0.2f * 0.2f) {
                float s = vel.Length() * 0.25f;
                if (s > 1.0f) s = 1.0f;
                Prog* snd = gWorld->sounds;
                if (snd) {
                    void* h = snd->Find(o->info->name);
                    if (h) {
                        fn_8026410C(snd, h, &o->pos);
                        fn_802648D4(snd, h, s);
                        SfxPlayer__StartVoice(snd, h);
                        VoiceHandle__Destroy(h, 3);
                    }
                }
                o->wait = 0.4f;
            }
            if (IsType(o->touched, kClass_Avatar) && lbl_8040506C == 0.0f && LenSq(vel) > 2.25f && !o->said) {
                o->said = 1;
                if (fn_801CDF9C(&lbl_80405F88, 100.0f) < 15.0f) {
                    fn_8009F410(o, Rand__RangeInt(&lbl_80405F88, 3, 6));
                    lbl_8040506C = RandRange(&lbl_80405F88, 0.75f, 1.0f) * 30.0f;
                }
            }
        }
        fn_802B0D6C(o->inst->anim, (S16)(gTime.dt * 300.0f), 1);
        q.Destroy(2);
    }
    o->Show(0);
}
