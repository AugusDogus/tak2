#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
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
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BD8, lbl_80405BDC, lbl_80405BF8, lbl_80405C0C;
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
extern "C" TypeId lbl_803C5C6C[], lbl_803C5CFC[];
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
struct M4;
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
struct M4 {
    F32 m[4][4];
    M4() {}
    void SetScale(float x, float y, float z)
    {
        m[0][0] = x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = z; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0], b10 = b.m[1][0], b20 = b.m[2][0], b30 = b.m[3][0];
        float b01 = b.m[0][1], b11 = b.m[1][1], b21 = b.m[2][1], b31 = b.m[3][1];
        float b02 = b.m[0][2], b12 = b.m[1][2], b22 = b.m[2][2], b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0]; y = a.m[0][1]; z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0]; y = a.m[1][1]; z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0]; y = a.m[2][1]; z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0]; y = a.m[3][1]; z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        fn_8000FBA0(this, &t);
    }
    void SetPos(const Vec3f& p) { m[3][0] = p.x; m[3][1] = p.y; m[3][2] = p.z; }
};
struct SoundBank { char pad[0x3c]; virtual void v0(); virtual char* Find(const char*); };
struct Owner { char pad[0x3c]; GP(SoundBank) sounds; };
struct BlobType { char pad0[0xc]; F32 gravity; char pad10[4]; F32 stick; F32 shrink; };
struct Blob {
    char pad0[8];
    GP(BlobType) type;                          // 0x08
    Vec3f pos, vel;                             // 0x0c, 0x18
    char pad24[0x30 - 0x24];
    Vec3f normal;                               // 0x30
    char pad3c[0x54 - 0x3c];
    M4 rot;                                     // 0x54
    char pad94[4];
    Vec3f scale;                                // 0x98
    F32 size, rate, fuse, delay, fade;          // 0xa4 .. 0xb4
    char padb8[0xc8 - 0xb8];
    U8 kind;                                    // 0xc8
    char padc9[0xd0 - 0xc9];
    U32 flags;                                  // 0xd0, bit 0: stuck
    char padd4[0xe4 - 0xd4];
    M4 mtx;                                     // 0xe4
    Vec3f center;                               // 0x124
    char pad130[4];
    Vec3f lo, hi;                               // 0x134, 0x140
    char pad14c[0x1c4 - 0x14c];
    GP(Owner) owner;                            // 0x1c4
};
static inline int Cast(SegQuery& q, HitRec& h) { return h.Fill(q.GetRay(), lbl_80405750->Find(&q)); }
struct Segment { Vec3f a, b; };
extern "C" {
extern F32 lbl_80406F68;                    // pi
extern GP(Vec3f) lbl_80404F90;              // blob bounds offsets (min, max)
extern GP(char) lbl_80404F98[2];            // splat effect per blob kind
int fn_80082908(Blob*, float);
int fn_80082848(Blob*, float);
int fn_8008276C(Blob*, float);
void fn_800826A8(Blob*, float);
int fn_80082594(Blob*, float);
int fn_8028D774(char*, Vec3f*, Vec3f*, int, int, float, float, int, float, float, int, int, int, int);
int fn_8026410C(SoundBank*, char*, Vec3f*);
int fn_802648D4(SoundBank*, char*, float);
int fn_802649BC(SoundBank*, char*);
int fn_8026A5CC(char*, int);
int fn_8020EC80(M4*, const Vec3f*, int, int, int);   // frame from a normal
}
// Blob update for frame time dt: age/shrink checks (0 when the blob dies); while flying, a fading
// timer can expire it, gravity moves it and a segment cast from its previous position sticks it to
// the first usable surface: splat effect and "glop" sound, stop, remember the surface normal and
// the stick life. Then update its bounds and its scale/orientation matrix.
extern "C" int fn_800816B0(Blob* b, float dt)
{
    if (!fn_80082908(b, dt)) return 0;
    if (!fn_80082848(b, dt)) return 0;
    fn_8008276C(b, dt);
    Segment seg;
    Vec3f g(0.0f, b->type->gravity, 0.0f);
    if (!(b->flags & 1)) {
        if (b->fade != 0.0f) {
            if (b->fade > 0.0f) {
                b->fade -= dt;
                if (b->fade < 0.0f) b->fade = 0.0f;
            } else if (b->fade < 0.0f) {
                b->fade += dt;
                if (b->fade > 0.0f) b->fade = 0.0f;
            }
            if (b->fade == 0.0f) return 0;
        }
        seg.a = b->pos;
        b->vel += g * dt;
        b->pos += b->vel * dt;
        seg.b = b->pos;
        PORT_TEMP0(SegQuery, q);
        q.GetRay().Set(seg.a, seg.b);
        q.GetRay().SetKind(lbl_80406FC4);
        HitRec h;
        lbl_80405750->pool.Rewind();
        q.f1c = lbl_80405BF8 | lbl_80405BDC | lbl_80405BD8 | lbl_80405C0C;
        if (Cast(q, h)) {
            b->pos = h.pos;
            fn_800826A8(b, -lbl_80406F68);
            b->rate = -1.0f / b->type->shrink;
            fn_8028D774(lbl_80404F98[b->kind], &b->pos, &h.nrm, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            SoundBank* sb = b->owner->sounds;
            if (sb) {
                char* s = sb->Find("glop");
                fn_8026410C(sb, s, &b->pos);
                fn_802648D4(sb, s, 1.0f);
                fn_802649BC(sb, s);
                if (s) fn_8026A5CC(s, 3);
            }
            ZeroVec(b->vel);
            fn_80082594(b, 2.0f);
            b->flags |= 1;
            b->normal = h.nrm;
            if (h.sub) b->delay = 0.001f;
            else b->delay = b->type->stick;
        }
        q.Destroy(2);
    }
    b->center = b->pos;
    b->hi = b->pos + lbl_80404F90[1] * b->size;
    b->lo = b->pos + lbl_80404F90[0] * b->size;
    fn_8020EC80(&b->rot, &b->normal, 2, 1, 1);
    Vec3f s = b->scale * b->size;
    b->mtx.SetScale(s.x, s.y, s.z);
    b->mtx.Mul(b->mtx, b->rot);
    b->mtx.SetPos(b->pos);
    return 1;
}
// ppcdiff-run:  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=a1+0xd0=0,a1+0xb4=0,a1+8=0x92a00000,0x92a0000c=0xc1200000,0x92a00018=0x3f800000,0x92a00014=0x3f000000,a1+0x1c4=0x92a10000,0x92a1003c=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92820034=0x92850000,0x92850020=1,0x9285001f=0x00,0x9250011c=0x92600000,0x92500000=0x92610000,0x92610004=0,0x92500054=0,0x92600034=0x3f800000,0x92600040=0x3f800000,0x92600044=0,0x92600048=0,0x92850004=0x00000500,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,0x9282001c=0x92880000,0x92820014=0,0x92850023=5,0x92830000=0x2055 PPC_VRET=3 PPC_RET=fn_80082908=1,fn_80082848=1
// ppcdiff-run:  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=a1+0xd0=0,a1+0xb4=0,a1+8=0x92a00000,0x92a0000c=0xc1200000,0x92a00018=0x3f800000,0x92a00014=0x3f000000,a1+0x1c4=0x92a10000,0x92a1003c=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92820034=0x92850000,0x92850020=1,0x9285001f=0x00,0x9250011c=0x92600000,0x92500000=0x92610000,0x92610004=0,0x92500054=0,0x92600034=0x3f800000,0x92600040=0x3f800000,0x92600044=0,0x92600048=0,0x92850004=0x00000500,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,0x9282001c=0x92880000,0x92820014=0,0x92850023=0,0x92830000=0x2055 PPC_VRET=3 PPC_RET=fn_80082908=1,fn_80082848=1
// ppcdiff-run:  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=a1+0xd0=0,a1+0xb4=0,a1+8=0x92a00000,0x92a0000c=0xc1200000,0x92a00018=0x3f800000,0x92a00014=0x3f000000,a1+0x1c4=0x92a10000,0x92a1003c=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92820034=0x92850000,0x92850020=1,0x9285001f=0x00,0x9250011c=0x92600000,0x92500000=0x92610000,0x92610004=0,0x92500054=0,0x92600034=0x3f800000,0x92600040=0x3f800000,0x92600044=0,0x92600048=0,0x92850004=0x00000500,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,0x9282001c=0x92880000,0x92820014=1,0x92830000=0x3055 PPC_VRET=3 PPC_RET=fn_80082908=1,fn_80082848=1
// ppcdiff-run:  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=a1+0xd0=0,a1+0xb4=0,a1+8=0x92a00000,0x92a0000c=0xc1200000,0x92a00018=0x3f800000,0x92a00014=0x3f000000,a1+0x1c4=0x92a10000,0x92a1003c=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92820034=0x92850000,0x92850020=1,0x9285001f=0x00,0x9250011c=0x92600000,0x92500000=0x92610000,0x92610004=0,0x92500054=0,0x92600034=0x3f800000,0x92600040=0x3f800000,0x92600044=0,0x92600048=0,0x92850004=0x00000500,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,0x9282001c=0x92880000,0x92820014=1,0x92830000=0x4055,0x92830098=0 PPC_VRET=3 PPC_RET=fn_80082908=1,fn_80082848=1
// ppcdiff-run:  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=a1+0xd0=0,a1+0xb4=0,a1+8=0x92a00000,0x92a0000c=0xc1200000,0x92a00018=0x3f800000,0x92a00014=0x3f000000,a1+0x1c4=0x92a10000,0x92a1003c=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92820034=0x92850000,0x92850020=1,0x9285001f=0x00,0x9250011c=0x92600000,0x92500000=0x92610000,0x92610004=0,0x92500054=0,0x92600034=0x3f800000,0x92600040=0x3f800000,0x92600044=0,0x92600048=0,0x92850004=0x00000500,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,0x9282001c=0x92880000,0x92820014=1,0x92830000=0x4055,0x92830098=0x92890000 PPC_VRET=3 PPC_RET=fn_80082908=1,fn_80082848=1
// ppcdiff-run:  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=a1+0xd0=0,a1+0xb4=0,a1+8=0x92a00000,0x92a0000c=0xc1200000,0x92a00018=0x3f800000,0x92a00014=0x3f000000,a1+0x1c4=0x92a10000,0x92a1003c=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92820034=0x92850000,0x92850020=1,0x9285001f=0x00,0x9250011c=0x92600000,0x92500000=0x92610000,0x92610004=0,0x92500054=0,0x92600034=0x3f800000,0x92600040=0x3f800000,0x92600044=0,0x92600048=0,0x92850004=0x00000500,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,0x9282001c=0x92880000,0x92820014=1,0x92830000=0x2055 PPC_VRET=3 PPC_RET=fn_80082908=1,fn_80082848=1
// ppcdiff-run:  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=a1+0xd0=0,a1+0xb4=0,a1+8=0x92a00000,0x92a0000c=0xc1200000,0x92a00018=0x3f800000,0x92a00014=0x3f000000,a1+0x1c4=0x92a10000,0x92a1003c=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92820034=0x92850000,0x92850020=1,0x9285001f=0x00,0x9250011c=0x92600000,0x92500000=0x92610000,0x92610004=0,0x92500054=0,0x92600034=0x3f800000,0x92600040=0x3f800000,0x92600044=0,0x92600048=0,0x92850004=0x00000500,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,0x9282001c=0x92880000,0x92820014=4,0x92830000=0x2055 PPC_VRET=3 PPC_RET=fn_80082908=1,fn_80082848=1
// ppcdiff-run:  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=a1+0xd0=0,a1+0xb4=0,a1+8=0x92a00000,0x92a0000c=0xc1200000,0x92a00018=0x3f800000,0x92a00014=0x3f000000,a1+0x1c4=0x92a10000,0x92a1003c=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0x10fffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92820034=0x92850000,0x92850020=1,0x9285001f=0x00,0x9250011c=0x92600000,0x92500000=0x92610000,0x92610004=0,0x92500054=0,0x92600034=0x3f800000,0x92600040=0x3f800000,0x92600044=0,0x92600048=0,0x92850004=0x00000500,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,0x9282001c=0x92880000,0x92820014=1,0x92830000=0x3055 PPC_VRET=3 PPC_RET=fn_80082908=1,fn_80082848=1
// ppcdiff-run: PPC_RET=fn_80082908=1,fn_80082848=1 PPC_POKE=a1+8=0x92a00000,a1+0x1c4=0x92a10000,0x92a1003c=0,a1+0xd0=0,a1+0xb4=0x3f000000 PPC_ARGS=f1=0.1
// ppcdiff-run: PPC_RET=fn_80082908=1,fn_80082848=1 PPC_POKE=a1+8=0x92a00000,a1+0x1c4=0x92a10000,0x92a1003c=0,a1+0xd0=0,a1+0xb4=0x3dcccccd PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_RET=fn_80082908=1,fn_80082848=1 PPC_POKE=a1+8=0x92a00000,a1+0x1c4=0x92a10000,0x92a1003c=0,a1+0xd0=0,a1+0xb4=0xbf000000 PPC_ARGS=f1=0.1
// ppcdiff-run: PPC_RET=fn_80082908=1,fn_80082848=1 PPC_POKE=a1+8=0x92a00000,a1+0x1c4=0x92a10000,0x92a1003c=0,a1+0xd0=0,a1+0xb4=0xbdcccccd PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_RET=fn_80082908=1,fn_80082848=1 PPC_POKE=a1+8=0x92a00000,a1+0x1c4=0x92a10000,0x92a1003c=0,a1+0xd0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80082908=0
// ppcdiff-run: PPC_RET=fn_80082908=1,fn_80082848=0
// ppcdiff-run:  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=a1+0xd0=0,a1+0xb4=0,a1+8=0x92a00000,0x92a0000c=0xc1200000,0x92a00018=0x3f800000,0x92a00014=0x3f000000,a1+0x1c4=0x92a10000,0x92a1003c=0x92b00000,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92820034=0x92850000,0x92850020=1,0x9285001f=0x00,0x9250011c=0x92600000,0x92500000=0x92610000,0x92610004=0,0x92500054=0,0x92600034=0x3f800000,0x92600040=0x3f800000,0x92600044=0,0x92600048=0,0x92850004=0x00000500,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,0x9282001c=0x92880000,0x92820014=1,0x92830000=0x3055 PPC_VRET=0x92b10000 PPC_RET=fn_80082908=1,fn_80082848=1
// ppcdiff-run:  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=a1+0xd0=0,a1+0xb4=0,a1+8=0x92a00000,0x92a0000c=0xc1200000,0x92a00018=0x3f800000,0x92a00014=0x3f000000,a1+0x1c4=0x92a10000,0x92a1003c=0x92b00000,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92820034=0x92850000,0x92850020=1,0x9285001f=0x00,0x9250011c=0x92600000,0x92500000=0x92610000,0x92610004=0,0x92500054=0,0x92600034=0x3f800000,0x92600040=0x3f800000,0x92600044=0,0x92600048=0,0x92850004=0x00000500,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,0x9282001c=0x92880000,0x92820014=1,0x92830000=0x3055 PPC_VRET=0 PPC_RET=fn_80082908=1,fn_80082848=1
// ppcdiff-run:  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=a1+0xd0=0,a1+0xb4=0,a1+8=0x92a00000,0x92a0000c=0xc1200000,0x92a00018=0x3f800000,0x92a00014=0x3f000000,a1+0x1c4=0x92a10000,0x92a1003c=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0x10fffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92820034=0x92850000,0x92850020=1,0x9285001f=0x00,0x9250011c=0x92600000,0x92500000=0x92610000,0x92610004=0,0x92500054=0,0x92600034=0x3f800000,0x92600040=0x3f800000,0x92600044=0,0x92600048=0,0x92850004=0x00000500,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,0x9282001c=0x92880000,0x92820014=1,0x92830000=0x3055 PPC_VRET=3 PPC_RET=fn_80082908=1,fn_80082848=1
