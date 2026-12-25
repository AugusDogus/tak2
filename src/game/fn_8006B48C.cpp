#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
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
struct Obj;
struct Id16 {
    S32 a, b, c, d;
    Id16& operator=(const Id16& o) { a = o.a; b = o.b; c = o.c; d = o.d; return *this; }
};
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
};
struct Prim;
struct Ray;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 lbl_803C5C9C, lbl_803C5CBC;
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BC0, lbl_80405BE4;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char lbl_80381640[], lbl_8037FC10[], lbl_80384B70[], lbl_80368728[], lbl_80344E68[], lbl_80344E50[];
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
struct Query;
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
    Ray() {
        type = 1;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        t0 = 0.0f;
        t1 = 1.0f;
        f30 = 0;
        flags.v = Bits::Mix(Bits::Mix(Bits::Mix(0, lbl_80406FBC, lbl_80406FD4), lbl_80406FAC, lbl_80406FD0),
                            lbl_80406FC0, lbl_80406FD8);
    }
    void SetMode(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void Set(const Vec3f& s, const Vec3f& d) { Start() = s; Dir() = d; }
};
struct SegQueryVt : Query {
    SegQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B70; }
};
struct SegQuery : SegQueryVt {
    Ray ray;
    Ray& GetRay() { return ray; }
    SegQuery(const Id16& i = lbl_803C5C9C) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
    void Destroy(int) asm("fn_8002E9AC");         // destructor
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
    void Destroy(int) asm("fn_80183B80");        // destructor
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
struct SurfMap {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
    virtual void S10();
    virtual int Find(const Vec3f& p, const Vec3f& dir, int);
};
struct Mtx44 { F32 m[16]; Vec3f Pos() const { return Vec3f(m[12], m[13], m[14]); } };
struct ActorDef { char p0[0x20]; char name[1]; };
struct Actor { char p0[0x10]; Mtx44 world; char p50[0x94 - 0x50]; GP(ActorDef) def; };
struct Hit;
struct ObjBase {
    U32 type;
    char p4[0x30 - 4];
    virtual void s0(); virtual void s1(); virtual void s2();
    virtual void Mark(Hit*);                     // debug mark
};
struct Obj : ObjBase {
    char p34[0x80 - 0x34];
    GP(Actor) actor;
    char p84[0x98 - 0x84];
    GP(SurfMap) surfaces;
};
extern "C" TypeId lbl_803C5C6C[], lbl_803C5CFC[];
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
struct Touch { char p0[0x1c]; GP(Prim) prim; char p20[8]; GP(Touch) next; };
struct Hit { char p0[0x18]; GP(Obj) obj; GP(Touch) touches; char p20[8]; GP(Hit) next; };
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
            if (IsType(obj, lbl_803C5C6C)) {
                Surface* s = p->surface;
                sub = 0;
                mat = s->mat;
                surf = s->surf;
            } else if (IsType(obj, lbl_803C5CFC)) {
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
struct Engine;
struct ObjList { GP(void) head; };
struct RoomMgr { char p0[0x14]; ObjList objs; };
extern "C" {
extern GP(Engine) lbl_80405750;
extern GP(RoomMgr) lbl_80405778;
void fn_8021D378(Engine*, Result*, Pool*, Query*);
void fn_8021D828(Engine*, Result*, Pool*, Query*, ObjList*, void*);   // only the objects of a list
void fn_802367E4(void*);
}
struct Engine {
    S32 f0;
    Pool pool;
    char p38[0x6c - 0x38];
    S32 draw;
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
    Result* Find(Query* q, ObjList* l)
    {
        Pool* p = &pool;
        Result* n = NewResult(p);
        if (!n) return 0;
        fn_8021D828(this, n, p, q, l, l->head);
        if (!n->hits) {
            Delete(n);
            n = 0;
        }
        return n;
    }
};
static inline int Cast(SegQuery& q, HitRec& h) {
    lbl_80405750->pool.Rewind();
    return h.Fill(q.GetRay(), lbl_80405750->Find(&q));
}
struct Rot33 {
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Camera {
    Mtx44 view;
    Vec3f pos;
    Rot33 rot;
    // Camera space to world space.
    Vec3f ToWorld(const Vec3f& v) const {
        float x = v.x - view.m[12], y = v.y - view.m[13], z = v.z - view.m[14];
        return Vec3f(x * view.m[0] + y * view.m[1] + z * view.m[2],
                     x * view.m[4] + y * view.m[5] + z * view.m[6],
                     x * view.m[8] + y * view.m[9] + z * view.m[10]);
    }
};
struct SurfNames { S32 f0; virtual const char* Name(int); };
extern "C" {
extern F32 lbl_803A9394[];                     // probe length
extern GP(SurfNames) lbl_80405780;
extern GP(Camera) lbl_8040572C;
const char* fn_802D6284(const char*, ...);     // format into a static buffer
void fn_8006E1B8(int line, const char*);       // debug text line (empty in this build)
void fn_8020EB48(Mtx44*, Vec3f*);              // matrix -> Euler angles
void fn_801BE16C(Vec3f*, Vec3f*, int, int, int, float);   // debug arrow
void fn_80237434(void*, int);
void fn_802374D4(void*, int);
}
struct Debug {
    char p0[0x52c];
    U32 boxMode;
    S32 segMode;
};
// Debug probes (when enabled): a segment from the camera along its view direction, with the hit (position, object
// name, origin, rotation, surface name) printed and an arrow at it; and the objects in a 10-unit box, its
// centre 5 units in front of the camera, with one of four filters, marked (mode 4 tweaks the first hit's model instead).
extern "C" void fn_8006B48C(Debug* self)
{
    int hit = 0;
    if (self->segMode) {
        Vec3f fwd;
        fwd = lbl_8040572C->rot.Fwd();
        HitRec h;
        SegQuery q;
        q.ray.Set(lbl_8040572C->pos, fwd * -lbl_803A9394[0]);
        q.GetRay().SetMode(lbl_80406FC4);
        hit = Cast(q, h);
        if (hit) {
            int surf;
            fn_8006E1B8(3, fn_802D6284("ColXYZ: %.1f %.1f %.1f", (float)h.pos.x, (float)h.pos.y, (float)h.pos.z));
            if (h.sub) {
                surf = h.sub->surfaces->Find(h.pos, -h.nrm, -1);
                fn_8006E1B8(5, fn_802D6284("Actor: %s", h.sub->actor->def->name));
                Vec3f rot;
                fn_8020EB48(&h.sub->actor->world, &rot);
                Vec3f p = h.sub->actor->world.Pos();
                fn_8006E1B8(1, fn_802D6284("ACTOR pos[XYZ]: %.3f  %.3f  %.3f", (float)p.x, (float)p.y, (float)p.z));
                fn_8006E1B8(2, fn_802D6284("ACTOR rot[XYZ]: %.3f  %.3f  %.3f", (float)rot.x, (float)rot.y, (float)rot.z));
            } else {
                surf = h.surf;
                fn_8006E1B8(5, fn_802D6284("Static collision data"));
                fn_8006E1B8(1, fn_802D6284(" "));
                fn_8006E1B8(2, fn_802D6284(" "));
            }
            if (surf == 0xff) fn_8006E1B8(4, fn_802D6284("Material: %s", "Invalid Surface"));
            else fn_8006E1B8(4, fn_802D6284("Material: %s", lbl_80405780->Name(surf)));
            fn_801BE16C(&h.pos, &h.nrm, 5, 1, 3, 1.0f);
        }
        q.Destroy(2);
    }
    if (self->boxMode) {
        Vec3f v(0.0f, 0.0f, -5.0f);
        v = lbl_8040572C->ToWorld(v);
        Vec3f ext(5.0f, 5.0f, 5.0f);
        BoxQuery q;
        q.f10 |= lbl_80405BE4;
        q.shape.Set(v - ext, v + ext);
        lbl_80405750->pool.Rewind();
        switch (self->boxMode) {
        case 1: {
            q.f1c = lbl_80405BC0;
            Result* r = lbl_80405750->Find(&q, &lbl_80405778->objs);
            if (r) {
                for (Hit* x = (Hit*)(void*)r->hits; x; x = x->next) x->obj->Mark(x);
                if (r) Delete(r);
            }
            break;
        }
        case 2: {
            Result* r = lbl_80405750->Find(&q, &lbl_80405778->objs);
            if (r) {
                for (Hit* x = (Hit*)(void*)r->hits; x; x = x->next) x->obj->Mark(x);
                if (r) Delete(r);
            }
            break;
        }
        case 3: {
            q.f14 = lbl_80405BC0;
            Result* r = lbl_80405750->Find(&q);
            if (r) {
                for (Hit* x = (Hit*)(void*)r->hits; x; x = x->next) x->obj->Mark(x);
                if (r) Delete(r);
            }
            break;
        }
        case 4: {
            q.f14 = lbl_80405BC0;
            Result* r = lbl_80405750->Find(&q);
            if (r) {
                char* m = (char*)(void*)((Hit*)(void*)r->hits)->touches->prim + 0x28;
                fn_80237434(m, 1);
                fn_802374D4(m, 5);
            }
            break;
        }
        }
        fn_802367E4(&lbl_80405750->draw);
        q.Destroy(2);
    }
}
