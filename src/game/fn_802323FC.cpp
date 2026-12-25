// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
struct Pool {
    GP(char) base;
    S32 p4, p8;
    U32 lo;
    S32 p10;
    U32 cur;
    S32 id;
    bool Locked() const { return id < 0; }
    bool Owns(int k) const { return Locked() && k == id; }
    int Lock()
    {
        if (Locked()) return 0;
        id |= 0x80000000;
        return id;
    }
    void Unlock(int k)
    {
        if (k == id) {
            id = (k & 0x7fffffff) + 1;
            if (id < 0) id = 0;
        }
    }
    void Reset(int k) { if (k == id) cur = p8; }
};
struct Reg {
    GP(Pool) pool;
    S32 count;
    GP(void) last;
    S32 id;
    S32 p10, p14;
    void Attach(Pool* p)
    {
        if (pool && id) pool->Unlock(id);
        pool = p;
        id = 0;
        if (!pool->Owns(id)) id = pool->Lock();
    }
    void Clear()
    {
        count = 0;
        pool->Reset(id);
        p10 = 0;
        p14 = 0;
    }
    int Count() const { return count; }
};
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
struct Box {
    Vec3f c;
    F32 h;
    bool Contains(const Vec3f& p) const
    {
        Vec3f a = Abs(p - c);
        return !(a.x > h) && !(a.y > h) && a.z <= h;
    }
};
static inline void AddX(Vec3f& v, const F32& d) { v.x += d; }
static inline void AddY(Vec3f& v, const F32& d) { v.y += d; }
static inline void AddZ(Vec3f& v, const F32& d) { v.z += d; }
static inline void SubX(Vec3f& v, const F32& d) { v.x -= d; }
static inline void SubY(Vec3f& v, const F32& d) { v.y -= d; }
static inline void SubZ(Vec3f& v, const F32& d) { v.z -= d; }
struct Cell { char pad[0x28]; Box box; };
struct O {
    Vec3f from, to;
    char pad18[0x18];
    Vec3f pos;
    F32 step;
    char pad40[0x18];
    GP(Pool) pool;
    char pad5c[0x10];
    S32 done;
    char pad70[0x774 - 0x70];
    Reg found;
};
extern "C" {
Cell* fn_80232684(O*, Vec3f*);
void fn_80232AB4(O*, Cell*);
int fn_8021E284(Box*, Vec3f*, Vec3f*);
}
// Walks the octree cells along the segment until one has entries or the end point is reached.
extern "C" int fn_802323FC(O* o)
{
    Reg* r = &o->found;
    r->Attach(o->pool);
    r->Clear();
    while (!o->done && !o->found.Count()) {
        Cell* n = fn_80232684(o, &o->pos);
        if (!n) {
            o->done = 1;
            return 0;
        }
        fn_80232AB4(o, n);
        switch (fn_8021E284(&n->box, &o->from, &o->to)) {
        case 0: AddX(o->pos, o->step); break;
        case 3: SubX(o->pos, o->step); break;
        case 1: AddY(o->pos, o->step); break;
        case 4: SubY(o->pos, o->step); break;
        case 2: AddZ(o->pos, o->step); break;
        case 5: SubZ(o->pos, o->step); break;
        }
        o->done = n->box.Contains(o->to);
    }
    return o->found.Count();
}
