#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
struct Chunk { S32 pool, prev, self, end; };
struct Mark { S32 node, prev, next, top, last; };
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
    void Rewind()
    {
        top = marks->top;
        last = marks->last;
        limit = size;
    }
};
// Collision manager.
struct World {
    S32 f0;
    Pool pool;                               // +4
    char pad[0x64 - 0x38];
    S32 cells;                               // +0x64
};
extern "C" {
extern U32 lbl_80406FAC, lbl_80406FB4, lbl_80406FBC, lbl_80406FC0;
extern U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern GP(World) lbl_80405750;
extern char lbl_8037A2E0[];                  // all-hits result vtable
int fn_801C14E8(char*);                      // hit array init
int fn_80226984(void*);                      // cast; in a1=8
}
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Bits {
    U32 v;
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
struct Ray {
    S32 type;
    Vec3f start, dir;
    Bits flags;                              // +0x1c
    F32 t0, t1, t;
    S32 owner;
    S32 f30;
    Ray() {
        type = 1;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        t0 = 0.0f;
        f30 = 0;
        t1 = 1.0f;
        flags.v = Bits::Mix(Bits::Mix(Bits::Mix(0, lbl_80406FBC, lbl_80406FD4), lbl_80406FAC, lbl_80406FD0), lbl_80406FC0, lbl_80406FD8);
    }
    void SetSeg(const Vec3f& a, const Vec3f& b) { start = a; dir = b - a; }
    void SetKind(U32 k) { flags.v = (flags.v & ~lbl_80406FD4) | (k & lbl_80406FD4); }
    void SetMode(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
};
// All-hits result node.
struct AllHits {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(char) vt;                             // +0x10
    S32 f14;
    GP(Ray) ray;                             // +0x18
    S32 cells;                               // +0x1c
    char p20[0x34 - 0x20];
    S32 busy;                                // +0x34
    char p38[0x48 - 0x38];
    S32 arr;                                 // +0x48
    S32 f4c;
    GP(Pool) f50;
    char p54[0x5c - 0x54];
    char hits[0x7f0 - 0x5c];
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
    void* operator new(size_t n, Pool* p) throw() { return p->Alloc(n); }
#else
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Pool* p) throw() { return p->Alloc(n); }
#endif
    AllHits(Pool* p, Ray* r, S32 c) {
        pool = p;
        ray = r;
        f14 = 0;
        vt = lbl_8037A2E0;
        cells = c;
        fn_801C14E8(hits);
        f50 = p;
        busy = 0;
        arr = 0;
    }
};
static inline AllHits* NewHits(Pool* p, Ray* r, S32 c) { if (p) return new (p) AllHits(p, r, c); return new AllHits(p, r, c); }
struct RayCast {
    char pad[0x804];
    GP(AllHits) result;                      // +0x804
    S32 cursor;                              // +0x808
};
// Start an "all hits" ray query from a towards b; the result node is kept in self+0x804 and read
// with fn_801C1298 (cursor +0x808). Returns the cast result (0 if the node could not be made).
extern "C" int fn_801C1054(RayCast* self, const Vec3f* a, const Vec3f* b)
{
    PORT_TEMP0(Ray, ray);                    // kept in the result node: guest memory on the host
    ray.SetSeg(*a, *b);
    ray.SetKind(lbl_80406FB4);
    ray.SetMode(lbl_80406FC0);
    World* w = lbl_80405750;
    w->pool.Rewind();
    self->result = NewHits(&w->pool, &ray, w->cells);
    if (!self->result) return 0;
    self->cursor = 0;
    return fn_80226984(self->result);
}
