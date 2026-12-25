#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
// Vertical line query with an ignore list (SetTargetList) and hit record fill, proved by fn_801E5EE8.
// Needs port/types.h, math/vec.h, game/vtab.h and a struct Obj { U32 type at 0, GP(SurfMap) surfaces at 0x98 } where marked.
//   gCollision->pool.Rewind(); QueryXZ q; q.SetTargetList(fn_8021E48C(o, o->f588, 0), 0); q.f1c = mask; q.Above(pos, h);
//   HitRec hit; int ok = Cast(q, hit); ... q.Destroy(2);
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
// Collision query classes: CStageEntity <- CQuery <- vertical line query. Vtable pointers are plain members here.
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
extern Id16 kClass_68000000;
extern F32 lbl_80405900, lbl_80405908;
extern Flags kLayerNone, kLayerAll, kLayer20000000, lbl_80405BD8, lbl_80405BDC;
extern const U32 lbl_80406FAC, lbl_80406FB4, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B20[], lbl_80344E68[], lbl_80344E50[];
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
    void ScanTargets() {
        int n = targets->count;
        if (n > 1) {
            f24 = 1;
        } else {
            f24 = 0;
            if (n == 1) f28 = targets->ids[0];
            else f28 = 0;
        }
    }
    void SetTargets() {
        if (targets == 0) {
            f24 = 0;
            f28 = 0;
            return;
        }
        ScanTargets();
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
    void SetTargetList(Targets* l, int own) {
        FreeTargets();
        targets = l;
        if (!l) {
            owns = 0;
            if (f34) {
                f24 = 0;
                f28 = 0;
            }
        } else {
            owns = own;
            if (owns && targets->pool) mark.Set(targets->pool);
            if (f34) ScanTargets();
        }
    }
};
struct Bits {
    U32 v;
    Bits() {}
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
    void SetSeg(const Vec3f& a, const Vec3f& b) { start = a; dir = b - a; }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void Init(U32 c, float a, float b) {
        t0 = a;
        t1 = b;
        flags.v = (flags.v & ~lbl_80406FD4) | (lbl_80406FBC & lbl_80406FD4);
        flags.v = (flags.v & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
        flags.v = (flags.v & ~lbl_80406FD8) | (c & lbl_80406FD8);
    }
};
struct QueryXZVt : Query {
    QueryXZVt(const Id16& i) : Query(i) { vt = lbl_80384B20; }
};
struct QueryXZ : QueryXZVt {
    Ray ray;
    Ray& GetRay() { return ray; }
    void SetTop(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, -1.0f, 0.0f); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    QueryXZ(const Id16& i = kClass_68000000) : QueryXZVt(i) {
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
struct Shape { S32 kind; Vec3f lo, hi; F32 radius; GP(Mtx33) rot; GP(Vec3f) pos; const Vec3f& Center() const { return *pos; } };
struct Body {                            // collision body of an object
    VS8(a) VS3(b)
    virtual int Find(const Vec3f& p, const Vec3f& dir, int);     // slot 11
    VS2(c)
    virtual Shape* GetShape();                                   // slot 14
};
struct Anim { char p0[0xc]; U32 frames2; };
struct Tex { char p0[0x10]; GP(Anim) anim; unsigned Frames() const { return anim->frames2 >> 1; } };
struct Model { char p0[2]; U16 flags; char p4[0x90 - 4]; GP(Tex) tex; };
struct Obj {
    U32 type; char p4[0x34 - 4];
    Vec3f pos;                           // 0x34
    char p40[0x80 - 0x40];
    GP(Model) model;                     // 0x80
    char p84[0x98 - 0x84];
    GP(Body) surfaces;                   // 0x98
    char p9c[0xb0 - 0x9c];
    S32 ground;                          // 0xb0
    char pb4[0xbc - 0xb4];
    Vec3f tint;                          // 0xbc
    char pc8[0x138 - 0xc8];
    Shape box;                           // 0x138
};
extern "C" TypeId kClass_40000000[], kClass_Protagonist[], kClass_Simple[];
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
                Body* sm = sub->surfaces;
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
static inline int Cast(QueryXZ& q, HitRec& h) { return h.Fill(q.GetRay(), gCollision->Find(&q)); }


extern "C" {
extern char lbl_803736A8[], lbl_80344EA0[];      // vtables of the box pair query and of its base
extern const U32 lbl_80407018;
struct Player;
int fn_8023B9F8(Player*, const char*);           // node by name
void fn_802AD470(int, float);                    // node scale
void fn_80119034(Player*);
int TextureAnim__SetFrame(Tex*, U16);                      // animation frame
void fn_8023BFA4(Player*);
Obj* fn_8010F4E0(Player*);                       // zone
void fn_8010F520(Player*, int);
void fn_8023C578(Player*, U16);                  // ground colour from a material
void fn_8023C734(Player*, Vec3f*);               // ground colour
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Overlap query of two oriented boxes.
struct Pooled {
    GP(Pool) pool; S32 link[3]; GP(char) vt;
    Pooled(Pool* p) { vt = lbl_80344EA0; pool = p; }
    ~Pooled() { vt = lbl_80344EA0; }
};
struct Pair : Pooled {
    S32 kind; GP(Shape) a; GP(Shape) b;
    Pair(Pool* p, char* v, const int& k, Shape* x, Shape* y) : Pooled(p) { kind = k; vt = v; a = x; b = y; }
};
struct Pair3 : Pair {
    U32 flags; S32 hit; Vec3f pts[48]; char pad[0x3e0 - 0x28 - 48 * 12];
    Pair3(Shape* x, Shape* y) : Pair(0, lbl_803736A8, 3, x, y) { flags = 0; }
    int Quick()                                  // bounding spheres, cached
    {
        if (!(flags & lbl_80407018)) {
            Vec3f d = a->Center() - b->Center();
            float r = a->radius + b->radius;
            hit = LenSq(d.Ref()) < r * r;
            flags |= lbl_80407018;
        }
        return hit;
    }
};
struct State { S32 f0; VS8(a) VS3(b) virtual void Tick(); };     // slot 11
struct Camera { char p0[0x40]; Vec3f pos; Mtx33 rot; };
struct Player : Obj {
    char p160[0x21c - 0x160];
    F32 health, healthMax;               // 0x21c
    char p224[0x368 - 0x224];
    S32 onGround;                        // 0x368
    char p36c[0x408 - 0x36c];
    GP(State) state;                     // 0x408
    char p40c[0x5bc4 - 0x40c];
    GP(Camera) cam;                      // 0x5bc4
    char p5bc8[0x6344 - 0x5bc8];
    S32 lookOn; Vec3f look;              // 0x6344
    char p6354[0x64d8 - 0x6354];
    GP(Obj) carried;                     // 0x64d8
    char p64dc[0x6508 - 0x64dc];
    S32 f6508;
    char p650c[0x6534 - 0x650c];
    F32 stretch, stretchTo, stretchV;    // 0x6534
    void UpdateStretch()                 // damped spring
    {
        stretchV += (stretch - stretchTo) * -0.2f + stretchV * -0.1f;
        stretch += stretchV;
        if (stretch >= 8.0f) {
            stretchTo = 0.1f;
            stretch = 0.1f;
            stretchV = 0.0f;
        }
    }
};
// Player per-frame housekeeping: stretch spring, health-driven animation frame, zone overlap, carried object follow,
// ground material under the feet, and the look-ahead point of the camera.
extern "C" void fn_801126E8(Player* p)
{
    if (!p->onGround) return;
    p->UpdateStretch();
    int node = fn_8023B9F8(p, "head");
    if (node) fn_802AD470(node, p->stretch);
    fn_80119034(p);
    Tex* tex = p->model->tex;
    if (tex) {
        unsigned n = tex->Frames();
        if (p->f6508) TextureAnim__SetFrame(tex, (U16)(p->health / p->healthMax * (float)(n - 1) + (float)n));
        else TextureAnim__SetFrame(tex, (U16)(p->health / p->healthMax * (float)(n - 1)));
    }
    p->state->Tick();
    fn_8023BFA4(p);
    Obj* zone = fn_8010F4E0(p);
    if (zone) {
        if (!zone->surfaces) {
            fn_8010F520(p, 0);
        } else {
            Shape* s = zone->surfaces->GetShape();
            if (s) {
                PORT_TEMP(Pair3, pair)(s, &p->box);
                if (!pair.Quick()) fn_8010F520(p, 0);
            }
        }
    }
    if (p->carried && (p->carried->model->flags & 1)) p->carried->pos = p->pos;
    if (p->ground == 1) {
        gCollision->pool.Rewind();
        PORT_TEMP0(QueryXZ, q);                  // handed to guest code by address
        q.f1c = lbl_80405BD8;
        q.Above(p->pos, 1.0f);
        PORT_TEMP0(HitRec, hit);
        if (!Cast(q, hit)) fn_8023C578(p, 0xffff);
        else if (hit.sub) fn_8023C734(p, &hit.sub->tint);
        else fn_8023C578(p, hit.mat);
        q.Destroy(2);
    }
    if (p->lookOn) {
        Vec3f ofs(0.0f, 0.0f, -10.0f);
        p->look = p->cam->pos + ofs * p->cam->rot;
    }
}
