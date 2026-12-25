#include "port/types.h"
#include "math/vec.h"
// Downward line query on the stack.
struct Pool;
struct Mark;
// Header of a block of the stack-like pool.
struct Chunk {
    GP(Pool) pool;
    S32 prev, self, end;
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
extern "C" {
extern char lbl_80344E50[], lbl_80344E68[], lbl_80381640[], lbl_8037FC10[], lbl_80384B20[];
}
struct Result : Chunk {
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
        n->pool->Free(n);
    } else
        Dtor(n, 3);
}
// Set of layer bits.
struct Flags {
    U32 v;
    Flags() {}
    Flags(const Flags& o) { v = o.v; }
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
};
struct EntityId { S32 w[4]; };
struct World;
struct Entity;
struct Ray;
struct Part;
extern "C" {
extern EntityId lbl_803C5CAC;
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BF4, lbl_80405BCC;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FC8;
extern const U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern F32 lbl_80405900, lbl_80405908;
extern GP(World) lbl_80405750;
void fn_8021D378(World*, Result*, Pool*, Entity*);
void fn_80004020(void*, int);
}
struct ShapeList { char pad[0x18]; S32 count; S32 f1c; GP(S32) ids; };
struct Entity {
    EntityId id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24;
    S32 f28;
    GP(Ray) f2c;
    GP(char) vt;
    Entity(const EntityId& i)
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
    }
};
struct Filter {
    GP(char) vt;
    GP(Ray) ray;
    Filter() { vt = lbl_80344E68; ray = 0; }
    void Set(Ray* r) { ray = r; }
};
struct QueryVt : Entity {
    QueryVt(const EntityId& i) : Entity(i) { vt = lbl_8037FC10; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(ShapeList) list;
    S32 owned;
    Mark mark;
    Query(const EntityId& i) : QueryVt(i)
    {
        f10 |= lbl_80405BC8;
        list = 0;
        owned = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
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
                if (n == 1) f28 = list->ids[0];
                else f28 = 0;
            }
        }
    }
};
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Bits {
    U32 v;
    Bits() {}
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
struct Ray {
    S32 kind;
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    GP(Part) prim;
    S32 f30;
    Vec3f hit;
    Ray() {
        kind = 1;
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
struct QueryXZVt : Query {
    QueryXZVt(const EntityId& i) : Query(i) { vt = lbl_80384B20; }
};
struct QueryXZ : QueryXZVt {
    Ray ray;
    void SetTop(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, -1.0f, 0.0f); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    QueryXZ(const EntityId& i = lbl_803C5CAC) : QueryXZVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.Set(&ray);
        Update();
        ray.Init(lbl_80406FC4, 0.0f, lbl_80405908);
        SetTop(lbl_80405900);
        SetXZ(0.0f, 0.0f);
    }
};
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
static inline Result* Cast(Entity* q) { lbl_80405750->pool.Rewind(); return lbl_80405750->Find(q); }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
// Matrix times column vector
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline void Add(Vec3f& r, const Vec3f& v) { r += v.Ref(); }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
struct Wheel {
    char p0[0x44];
    U8 state;                       // +0x44 which force model holds the wheel
    char p45[0x8a8 - 0x45];
    U8 State() const { return state; }
};
struct WheelSlot { GP(char) inst; Wheel w; };           // 0x8ac bytes
struct Axle { F32 width; F32 f4; WheelSlot side[2]; };  // 0x1160 bytes
struct Rider { char p0[8]; F32 thrust; };
struct Vehicle {
    char p0[0x34];
    Vec3f pos;                      // +0x34
    Mtx33 rot;                      // +0x40
    Vec3f vel;                      // +0x64
    char p70[0x19c - 0x70];
    F32 mass;                       // +0x19c
    char p1a0[0x1ec - 0x1a0];
    Vec3f center;                   // +0x1ec
    Mtx33 orient;                   // +0x1f8
    char p21c[0x25c - 0x21c];
    F32 spin;                       // +0x25c
    char p260[0x268 - 0x260];
    F32 groundY;                    // +0x268
    char p26c[0x30c - 0x26c];
    Vec3f force;                    // +0x30c (body space)
    Vec3f torque;                   // +0x318 (body space)
    char p324[0x42c - 0x324];
    GP(Rider) rider;                // +0x42c
    S32 driven;                     // +0x430
    char p434[0x4a4 - 0x434];
    F32 drag;                       // +0x4a4
    F32 airDelay;                   // +0x4a8
    char p4ac[0x578 - 0x4ac];
    F32 dragScale;                  // +0x578
    char p57c[0x584 - 0x57c];
    F32 clock;                      // +0x584 time since a wheel last left the ground
    char p588[0x5c0 - 0x588];
    Axle axle[2];                   // +0x5c0
    char p2880[0x2ae8 - 0x2880];
    Vec3f turn;                     // +0x2ae8 pending torque, world space
    char p2af4[0x2b18 - 0x2af4];
    F32 speed;                      // +0x2b18
    Vec3f hitForce;                 // +0x2b1c pending collision impulse
    Vec3f hitTorque;                // +0x2b28
    Vec3f hitPos;                   // +0x2b34
    char p2b40[0x2bc8 - 0x2b40];
    S32 frozen;                     // +0x2bc8
    // Add a force applied at a world point.
    void AddForce(const Vec3f& f, const Vec3f& p)
    {
        Vec3f bf = MulCol(orient, f);
        Add(force, bf);
        torque += Cross(MulCol(orient, p - center), bf);
    }
    void AddForce(const Vec3f& f) { force += MulCol(orient, f); }
    void AddTorque(const Vec3f& t) { torque += MulCol(orient, t); }
};
extern "C" {
extern F32 lbl_803D5278[];          // frame time
extern Vec3f lbl_803D3C4C;          // gravity
extern const U8 lbl_80406467;       // wheel state: on the ground
extern GP(char) lbl_80404F64;
void fn_801AF0B8(Vehicle*);
void fn_800EBB84(Wheel*);
void fn_800E5EB8(Vehicle*, Wheel*, float);
int fn_80066B3C(char*);
}
static inline float Abs(float x) { return __builtin_fabsf(x); }
// Force accumulation of the vehicle for one frame. Frozen: ground probe, damped turning torque and all four wheels.
// Moving: wheel contacts, pending turning torque, the rider's thrust once the wheels have settled, gravity, a pending
// collision impulse with its torque, drag, then the wheels that are off the ground.
extern "C" void fn_800E45F4(Vehicle* s)
{
    fn_801AF0B8(s);
    if (s->frozen) {
        PORT_TEMP0(QueryXZ, q);
        q.f14 = lbl_80405BF4;
        const Vec3f& pos = s->pos;
        q.Above(pos, 0.25f);
        if (Cast(&q)) s->groundY = q.ray.hit.y;
        float damp = lbl_803D5278[0] * -150000.0f;
        SetY(s->turn, Y(s->turn) + s->spin * damp);
        if (Abs(Y(s->turn)) > 1.0f) s->AddTorque(s->turn);
        SetY(s->turn, 0.0f);
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++) {
                fn_800EBB84(&s->axle[i].side[j].w);
                fn_800E5EB8(s, &s->axle[i].side[j].w, 0.0f);
            }
        }
        fn_80004020(&q, 2);
        return;
    }
    int i, j;
    int air = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            fn_800EBB84(&s->axle[i].side[j].w);
            if (!(lbl_80406467 & s->axle[i].side[j].w.State())) air = 1;
        }
    }
    if (Y(s->turn) != 0.0f) {
        s->AddTorque(s->turn);
        SetY(s->turn, 0.0f);
    }
    if (!air && s->driven && fn_80066B3C(lbl_80404F64) && s->clock > s->airDelay) {
        if (s->rider->thrust != 0.0f) {
            float push = lbl_803D5278[0] * 50000.0f;
            Vec3f t(s->rider->thrust * push, 0.0f, 0.0f);
            s->AddTorque(t);
        }
    }
    s->AddForce(MulCol(s->rot, lbl_803D3C4C * s->mass));
    if (X(s->hitForce) != 0.0f) {
        s->AddForce(s->hitForce, s->hitPos);
        s->AddTorque(s->hitTorque);
        Zero(s->hitForce);
    }
    Vec3f v = MulCol(s->rot, s->vel);
    s->AddForce(v * (-s->drag * s->dragScale));
    if (air) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (!(lbl_80406467 & s->axle[i].side[j].w.State())) fn_800E5EB8(s, &s->axle[i].side[j].w, 0.0f);
            }
        }
        s->clock = 0.0f;
    }
    s->speed = s->vel.Length();
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x2bc8=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x2bc8=1,a1+0x2aec=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x2bc8=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x2bc8=1,a1+0x2aec=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=0 PPC_POKE=a1+0x2bc8=0,a1+0x610=0xff000000,a1+0xebc=0xff000000,a1+0x1770=0xff000000,a1+0x201c=0xff000000,a1+0x430=0,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=0 PPC_POKE=a1+0x2bc8=0,a1+0x610=0xff000000,a1+0xebc=0xff000000,a1+0x1770=0xff000000,a1+0x201c=0xff000000,a1+0x430=1,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=a1+0x2bc8=0,a1+0x610=0xff000000,a1+0xebc=0xff000000,a1+0x1770=0xff000000,a1+0x201c=0xff000000,a1+0x430=0,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=a1+0x2bc8=0,a1+0x610=0xff000000,a1+0xebc=0xff000000,a1+0x1770=0xff000000,a1+0x201c=0xff000000,a1+0x430=1,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=0 PPC_POKE=a1+0x2bc8=0,a1+0x610=0,a1+0xebc=0,a1+0x1770=0,a1+0x201c=0xff000000,a1+0x430=0,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=0 PPC_POKE=a1+0x2bc8=0,a1+0x610=0,a1+0xebc=0,a1+0x1770=0,a1+0x201c=0xff000000,a1+0x430=1,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=a1+0x2bc8=0,a1+0x610=0,a1+0xebc=0,a1+0x1770=0,a1+0x201c=0xff000000,a1+0x430=0,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=a1+0x2bc8=0,a1+0x610=0,a1+0xebc=0,a1+0x1770=0,a1+0x201c=0xff000000,a1+0x430=1,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=a1+0x2bc8=0,a1+0x610=0xff000000,a1+0xebc=0xff000000,a1+0x1770=0xff000000,a1+0x201c=0xff000000,a1+0x430=1,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=a1+0x2bc8=0,a1+0x610=0xff000000,a1+0xebc=0xff000000,a1+0x1770=0xff000000,a1+0x201c=0xff000000,a1+0x430=1,a1+0x42c=0x92600000,0x92600008=0,a1+0x2b1c=0,a1+0x2aec=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_CMPVALS=1
