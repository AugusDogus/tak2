#include "port/types.h"
extern "C" float sqrtf(float x);   // sqrtf
inline bool IsZero(float f, float ref) {
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}
struct Mtx33 { F32 m[9]; };
// As in math/vec.h, but Sum() and Set() go through the component accessors.
struct Vec3f {
    F32 x, y, z;
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    void SetX(float v) { x = v; }
    void SetY(float v) { y = v; }
    void SetZ(float v) { z = v; }
    void Set(float ax, float ay, float az) { SetX(ax); SetY(ay); SetZ(az); }
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(x + o.x, y + o.y, z + o.z); }
    Vec3f operator-(const Vec3f& o) const { return Vec3f(x - o.x, y - o.y, z - o.z); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
    Vec3f operator*(const Mtx33& M) const {
        return Vec3f(x * M.m[0] + y * M.m[3] + z * M.m[6],
                     x * M.m[1] + y * M.m[4] + z * M.m[7],
                     x * M.m[2] + y * M.m[5] + z * M.m[8]);
    }
    Vec3f operator*=(float s) { *this = *this * s; return *this; }
    Vec3f operator+=(const Vec3f& o) { Vec3f t = *this + o; *this = t; return t; }
    float Sum() const { return X() + Y() + Z(); }
    const Vec3f& Ref() const { return *this; }
    float Length() const { return sqrtf((*this * *this).Ref().Sum()); }
};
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
struct Flags {                                  // no constructors: with them the globals are scheduled differently
    U32 v;
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
};
struct Prim;
struct Ray;
static inline void ZeroVec(Vec3f& v) { v.Set(0.0f, 0.0f, 0.0f); }
extern "C" {
extern Id16 kClass_68000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, kLayerC0000000, lbl_80405BD8;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FC8, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B20[], lbl_80344E68[], lbl_80344E50[];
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
            f24 = 0;
            f28 = o;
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
        start.Set(0.0f, 0.0f, 0.0f);
        dir.Set(1.0f, 0.0f, 0.0f);
        t1 = 1.0f;
        U32 f = 0;
        f = Bits::Mix(f, lbl_80406FBC, lbl_80406FD4);
        f = Bits::Mix(f, lbl_80406FAC, lbl_80406FD0);
        f = Bits::Mix(f, lbl_80406FC0, lbl_80406FD8);
        flags.v = f;
        f30 = 0;
        t0 = 0.0f;
    }
    void Init(U32 c, float a, float b) {
        t0 = a;
        t1 = b;
        flags.v = (flags.v & ~lbl_80406FD4) | (lbl_80406FBC & lbl_80406FD4);
        flags.v = (flags.v & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
        flags.v = (flags.v & ~lbl_80406FD8) | (c & lbl_80406FD8);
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
    LineQuery* Self() { return this; }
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
struct Box { S32 type; Vec3f lo, hi; F32 radius; };
extern "C" char lbl_803736A8[], lbl_80344EA0[];
// Overlap query of two oriented boxes.
struct Pooled {
    GP(Pool) pool; S32 link[3]; GP(char) vt;
    Pooled(Pool* p) { vt = lbl_80344EA0; pool = p; }
    ~Pooled() { vt = lbl_80344EA0; }
};
struct Pair : Pooled {
    S32 kind; GP(Box) a; GP(Box) b;
    Pair(Pool* p, int k, Box* x, Box* y) : Pooled(p) { vt = lbl_803736A8; kind = k; a = x; b = y; }
};
struct Pair3 : Pair {
    U32 flags; S32 hit; Vec3f pts[48]; char pad[0x3e0 - 0x28 - 48 * 12];
    Pair3(Box* x, Box* y) : Pair(0, 3, x, y) { flags = 0; }
};
extern "C" int fn_8022961C(Pair*);
struct Obj {
    U32 type;
    char p4[0x34 - 4];
    Vec3f pos;              // +0x34
    Mtx33 rot;              // +0x40
    char p64[0x138 - 0x64];
    Box box;                // +0x138
    char p158[0x270 - 0x158];
    S32 fixedAim;
    char p274[0x27c - 0x274];
    Vec3f aim;              // +0x27c
    Vec3f aimOffset;        // +0x288
    Vec3f& Pos() { return pos; }
    void CheckAim() { if (!fixedAim) aim = aimOffset * rot + pos; }
    Box* Shape() { return &box; }
};
struct Node { GP(Obj) obj; char pad[0x10]; GP(Node) next; };
struct List {
    GP(Node) head;
    char pad[8];
    // The node after n; the first one when n is null.
    Node* Next(Node* n) {
        if (n) return n->next;
        return head;
    }
};
struct Globals { char pad[0x20]; List second; List first; };
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(Globals) gActorMgr;      // object lists
extern TypeId kClass_Floater[];         // type of the characters pushed apart
}
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetUnitX(Vec3f& v) { v.x = 1.0f; v.y = 0.0f; v.z = 0.0f; }
// Normalises v; 0 when it has no length.
static inline int Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return 0;
    v *= 1.0f / l;
    return 1;
}
// Push the character self out of every other character (type kClass_Floater) whose box overlaps its own, sideways and by the size of
// both boxes, then put it back on the ground with a downward ray and refresh its aim point.
extern "C" void fn_801F8C58(Obj* self)
{
    float size = LenSq(self->box.hi);
    Node* n = gActorMgr->first.Next(0);
    while (n) {
        Obj* o = n->obj;
        n = gActorMgr->first.Next(n);
        if (o == self) continue;
        if (!IsType(o, kClass_Floater)) continue;
        float other = LenSq(o->Shape()->hi);
        if (other > 1000.0f) continue;
        Vec3f d = self->Pos() - o->Pos();
        if (LenSq(d) >= size + other) continue;
        PORT_TEMP(Pair3, p)(self->Shape(), o->Shape());   // handed to guest code by address
        if (fn_8022961C(&p)) {
            SetY(d, 0.0f);
            if (!Normalize(d)) SetUnitX(d);
            d *= sqrtf(size + other);
            self->Pos() += d;
            gCollision->pool.Rewind();
            PORT_TEMP0(LineQuery, q);
            q.f1c = lbl_80405BD8;
            q.SetTarget(self);
            q.Above(self->Pos(), 1.0f);
            if (gCollision->Find(&q)) SetY(self->pos, q.ray.hit.y);
            self->CheckAim();
            q.Destroy(2);
        }
    }
}
