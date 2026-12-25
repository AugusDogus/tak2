#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000 PPC_RETF=fn_801B6C44=0
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000 PPC_AFTER=fn_8021D378:a2+0x14=0
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000 PPC_RETFSEQ=fn_802AB6B8=100/100/0.000001
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x9250025c=1,0x92500034=0,0x92500380=0,0x9250003c=0,0x92500388=0 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x9250025c=1,0x92500034=0,0x92500380=0,0x9250003c=0,0x92500388=0x3f800000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x9250025c=1,0x92500034=0,0x92500380=0,0x9250003c=0,0x92500388=0xbf800000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000 PPC_RETFSEQ=fn_802AB6B8=100/100/0.000001
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
// Collision queries on the stack.
struct Pool;
struct Mark;
struct Chunk { GP(Pool) pool; S32 prev, self, end; };   // block header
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
extern "C" {
extern char lbl_80344E50[], lbl_80344E68[], lbl_80381640[], lbl_8037FC10[], lbl_80384B20[];
}
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(char) hits;
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Pool* p) throw() { return p->Alloc(n); }
    Result(Pool* p) { hits = 0; vt = lbl_80344E50; pool = p; }
    Result() { pool = 0; hits = 0; vt = lbl_80344E50; }
};
static inline Result* NewResult(Pool* p) { if (p) return new (p) Result(p); return new Result; }
static inline void Dtor(Result* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Result* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free((Chunk*)n);
    } else
        Dtor(n, 3);
}
struct Flags {
    U32 v;
    Flags() { v = 0; }
    Flags(U32 x) { v = x; }
    void Insert(U32 val, U32 mask) { v = (v & ~mask) | (val & mask); }
};
struct Bits {                 // collision layers
    S32 v;
    Bits() {}
    Bits(const Bits& o) { v = o.v; }
    Bits& operator=(const Bits& o) { v = o.v; return *this; }
    void operator|=(const Bits& o) { v |= o.v; }
    Bits operator|(const Bits& o) const { Bits r(*this); r.v |= o.v; return r; }
};
struct EntityId { S32 a, b, c, d; EntityId& operator=(const EntityId& o) { a = o.a; b = o.b; c = o.c; d = o.d; return *this; } };
extern "C" {
extern EntityId lbl_803C5CAC;
extern Bits lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BF4, lbl_80405BCC;
extern U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4;
extern U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern F32 lbl_80405900, lbl_80405908;
struct World;
extern GP(World) lbl_80405750;
struct Entity;
void fn_8021D378(World*, Result*, Pool*, Entity*);
void fn_80004020(void*, int);
}
struct Shape;
struct ShapeList { char pad[0x18]; S32 count; S32 f1c; GP(GP(Shape)) items; };
struct Entity {
    EntityId id;
    Bits f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Shape) f28;
    GP(Shape) f2c;
    GP(void) vt;
    Entity(const EntityId& i, void* table)
    {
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
        vt = table;
    }
};
struct Filter {
    GP(void) vt;
    GP(Shape) shape;
    Filter() { vt = lbl_80344E68; shape = 0; }
    void Set(Shape* s) { shape = s; }
};
struct Query : Entity {
    S32 f34;
    Filter filter;
    GP(ShapeList) list;
    S32 owned;
    Mark mark;
    Query(void* table) : Entity(lbl_803C5CAC, lbl_8037FC10)
    {
        f10 |= lbl_80405BC8;
        list = 0;
        owned = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
        vt = table;
    }
    void Update()
    {
        if (!list) {
            f24 = 0;
            f28 = 0;
        } else {
            int n = list->count;
            if (n > 1) {
                f24 = 1;
            } else {
                f24 = 0;
                if (n == 1) f28 = list->items[0];
                else f28 = 0;
            }
        }
    }
    void SetShape(Shape* s)
    {
        f24 = 0;
        f34 = 1;
        f2c = s;
        filter.Set(s);
    }
    void Destroy(int) asm("fn_80004020");
};
static inline void SetBits(U32& f, U32 v, U32 m) { f = (f & ~m) | (v & m); }
static inline U32 Ins(U32 f, U32 v, U32 m) { return (f & ~m) | (v & m); }
static inline U32 DefaultFlags()
{
    U32 v = Ins(0, lbl_80406FBC, lbl_80406FD4);
    v = Ins(v, lbl_80406FAC, lbl_80406FD0);
    return Ins(v, lbl_80406FC0, lbl_80406FD8);
}
struct Shape {
    S32 kind;
    Vec3f start, dir;
    U32 flags;
    F32 lo, hi;
    char pad[8];
    S32 hit;
    Vec3f point;
    Shape()
    {
        kind = 1;
        start.Set(0.0f, 0.0f, 0.0f);
        dir.Set(1.0f, 0.0f, 0.0f);
        lo = 0.0f;
        hi = 1.0f;
        flags = DefaultFlags();
        hit = 0;
    }
};
struct QueryXZ : Query {
    Shape shape;
    QueryXZ() : Query(lbl_80384B20)
    {
        SetShape(&shape);
    }
};
// start and direction of the ray; `s` and `d` are the shape's own vectors, bound once by the caller
static inline void PutDown(Vec3f& s, Vec3f& d, float x, float y, float z, float a, float b, float c)
{
    s.y = y;
    d.Set(a, b, c);
    s.x = x;
    s.z = z;
}
// straight down from far above; clears the lower range bound as well
static inline void DefaultRay(Vec3f& s, Vec3f& d, F32& lo) { s.y = lbl_80405900; d.Set(0.0f, -1.0f, 0.0f); lo = 0.0f; s.x = 0.0f; s.z = 0.0f; }
static inline void RayFrom(Vec3f& s, Vec3f& d, const Vec3f& p, float up) { PutDown(s, d, p.x, p.y + up, p.z, 0.0f, -1.0f, 0.0f); }
struct World {
    S32 f0;
    Pool pool;
    Result* Find(Entity* q)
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
extern "C" {
extern F32 lbl_80406F68;
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
float fn_8018C24C(float, float);
float fn_801B6C44(float, float, float, float);      // time to fall from y0 to y1 with vy, gravity
void fn_80205B5C(void*, float, float, float);       // turn to yaw over time
}
static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline float LenXZ(const Vec3f& d) { return fn_8018CF54(d.x * d.x + d.z * d.z); }
static inline Vec3f& Pos(char* o) { return F(Vec3f, o, 0x34); }
static inline void SetVel(char* o, const Vec3f& v) { F(Vec3f, o, 0x64) = v; }

// Script: hop away from object arg0, landing within distance sqrt(arg3) of point (arg1, arg2) in
// x/z: sets the caller's velocity (+0x64); if it carries something, turns to face its anchor.
extern "C" void fn_8000CE64(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    Vec3f c;
    c.x = fn_802AB6B8(a, b);
    Vec3f& rc = c;
    rc.y = 3.39e38f;
    rc.z = fn_802AB6B8(a, b);
    float maxDist = fn_8018CF54(fn_802AB6B8(a, b));
    char* self = F(char*, a, 0xc8);
    Vec3f v = Pos(self) - Pos(o);
    SetY(v, 0.0f);
    v.Normalize();
    v *= 0.5f;
    SetY(v, 5.0f);

    lbl_80405750->pool.Rewind();
    PORT_TEMP0(QueryXZ, q);
    q.Update();
    Vec3f& st = q.shape.start;
    Vec3f& di = q.shape.dir;
    q.shape.hi = lbl_80405908;
    DefaultRay(st, di, q.shape.lo);
    SetBits(q.shape.flags, lbl_80406FBC, lbl_80406FD4);
    SetBits(q.shape.flags, lbl_80406FAC, lbl_80406FD0);
    SetBits(q.shape.flags, lbl_80406FC4, lbl_80406FD8);
    q.f14 = lbl_80405BF4 | lbl_80405BCC;
    RayFrom(st, di, Pos(self), 0.25f);
    float t;
    if (!lbl_80405750->Find(&q) || (t = fn_801B6C44(Y(Pos(self)), q.shape.point.y, v.y, F(float, self, 0x534))) == 0.0f) {
        q.Destroy(2);
        return;
    }
    Vec3f land = Pos(self) + v * t;
    float d = LenXZ(land - c);
    if (!(d <= maxDist)) {
        // pull the landing point back onto the circle
        float d0 = LenXZ(Pos(self) - c);
        float k = 0.0f;
        if (d - d0 != 0.0f) {
            k = (maxDist - d0) / (d - d0);
            k = Max(k, 0.0f);
        }
        land = Pos(self) + (land - Pos(self)) * k;
        v.x = (land.x - Pos(self).x) / t;
        v.z = (land.z - Pos(self).z) / t;
    }
    SetVel(self, v);
    if (F(int, self, 0x25c))
        fn_80205B5C(self, Atan2(F(float, self, 0x380) - Pos(self).x, F(float, self, 0x388) - Pos(self).z), t, 0.0f);
    q.Destroy(2);
}
