#include "port/types.h"
#include "math/vec.h"
#include "game/alloc.h"
struct Tri;
struct Box;
struct Rec;
struct Tracker;
extern "C" {
extern char lbl_8037FE30[];
extern GP(Vec3f) lbl_803A81F4[];
extern const U32 lbl_80406FB4, lbl_80406FB8, lbl_80406FD0, lbl_80406FD8;
int fn_80231B58(Box* box, Rec* rec, int filter);   // sets the swept box up for a record; 0: no overlap
Tri* fn_80232068(Box* box, int stamp);             // next triangle of the current record
int fn_80236A28(Tri* tri, Vec3f* p);               // point in triangle
void LineToTerrain__SetHitPoint(Box* box, Vec3f* p);              // reports the accepted point to the box walk
void CollideStack__ReleaseMarker(void* it);                        // ends the triangle walk
}
// Bump allocator and the growable array that lives in it (or on the heap).
struct Arena;
struct Block {
    GP(Arena) arena;
    S32 prev;
    S32 top, end;
};
struct Arena {
    GP(char) base;
    S32 p4, p8;
    U32 used;
    S32 last;
    U32 size;
    char* Top() { return base + used; }
    void* Alloc(unsigned n)
    {
        if (used + n >= size) return 0;
        Block* p = (Block*)(base + used);
        p->prev = last;
        last = used;
        used += n;
        p->top = used;
        p->end = used;
        return p;
    }
};
struct Hit {
    GP(Tri) tri;
    Vec3f pos;
    F32 t;
    Hit() {}
};
struct HitArray : Block {
    GP(char) vt;
    S32 grow, count, cap;
    GP(Hit) data;
    HitArray(Arena* a)
    {
        vt = lbl_8037FE30;
        arena = a;
        cap = 0;
        count = 0;
        data = (Hit*)a->Top();
    }
    HitArray(int g)
    {
        vt = lbl_8037FE30;
        arena = 0;
        cap = 0;
        count = 0;
        grow = g;
        data = 0;
    }
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
    void* operator new(size_t n, Arena* a) throw() { return a->Alloc(n); }
#else
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Arena* a) throw() { return a->Alloc(n); }
#endif
    void Clear() { count = 0; }
    int Count() const { return count; }
    char* Extend(int size)
    {
        Arena* p = arena;
        unsigned old = p->used;
        unsigned top1 = old + size;
        if (top1 >= p->size) return 0;
        p->used = top1;
        top = p->used;
        end = p->used;
        return p->base + old;
    }
    bool Resize(int n)
    {
        Hit* nd = new Hit[n];
        if (!nd) return false;
        for (int i = 0; i < cap; i++) nd[i] = data[i];
        if (data) operator delete[](data);
        data = nd;
        cap = n;
        return true;
    }
    bool ExtendBy(int extra)
    {
        if (!Extend(extra * sizeof(Hit))) return false;
        cap += extra;
        return true;
    }
    Hit* Alloc(int n)
    {
        int extra = n + count - cap;
        if (extra > 0) {
            if (!arena) {
                int add = grow;
                while (add < extra) add += grow;
                if (!Resize(cap + add)) return 0;
            } else {
                if (!ExtendBy(extra)) return 0;
            }
        }
        Hit* d = data + count;
        count += n;
        return d;
    }
    bool Shrink(int size)
    {
        Arena* p = arena;
        int e = end;
        if (p->base + (e - size - 0x14) < (char*)this) return false;
        if (e == (S32)p->used) {
            p->used = e - size;
            top = p->used;
            end = p->used;
        } else
            end = e - size;
        return true;
    }
    void Free(int n)
    {
        if (arena) {
            if (!Shrink(n * sizeof(Hit))) return;
            cap -= n;
        }
        count -= n;
    }
};
// throw(): the placement form can return 0, so the constructor call is guarded
static inline HitArray* NewHitArray(Arena* a) { if (a) return new (a) HitArray(a); return new HitArray(5); }

struct T24 { unsigned char b0, b1, b2; int Get() const { return b0 | (b1 << 8) | (b2 << 16); } };
struct Tri {
    S32 stamp, f4;
    Vec3f n;
    S32 i14, i18;
    T24 i1c;
    unsigned char set;
    Vec3f N() const { return n; }
    Vec3f& P0() { return lbl_803A81F4[set][i14]; }
};
// Two Ref() levels: the second one is what lets the loop pass keep the address of the product in a register.
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Ref().Sum(); }
struct Ray {
    S32 type;
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    GP(Tracker) owner;
    static bool Has(U32 v, U32 f) { return (v & f) != 0; }
    Vec3f At(float s) const { Vec3f r = start + dir * s; return r; }
    bool InRange(float s) const
    {
        switch (flags & lbl_80406FD0) {
        case 0: return false;
        case 1: return s >= t0;
        case 2: return s <= t1;
        default: return s >= t0 && s <= t1;
        }
    }
    bool PlaneT(const Vec3f& n, const Vec3f& p, F32* out) const
    {
        float den = Dot(n, dir);
        U32 f = flags;
        if ((!Has(f, lbl_80406FB4) && den <= 0.0f) || (!Has(f, lbl_80406FB8) && den >= 0.0f)) return false;
        float num = Dot(n, (p - start).Ref());
        *out = num;
        if (IsZero(den, num)) return false;
        *out = *out / den;
        return InRange(*out);
    }
    bool HitPlane(GP(Tri)& tri, F32* out, Vec3f* pos) const
    {
        const Vec3f& n = tri->N();
        if (!PlaneT(n, tri->P0(), out)) return false;
        *pos = start + dir * *out;
        return true;
    }
};
// Cells of the world grid: up to 32 records each.
struct Rec {
    U32 mask;
    S32 f4[6];
    S32 key;
    S32 f20[4];
    S32 Key() const { return key; }
};
struct CellHead { U32 mask; };
struct Cell {
    GP(CellHead) head;
    Rec recs[32];
    S32 count, f608;
    GP(Cell) next;
    bool Active(const Rec* r) const { return (r->mask & head->mask) != 0; }
};
struct World { S32 f0, f4; GP(Cell) first; };
struct Box {
    Vec3f a, b;
    char p18[0x774 - 0x18];
    S32 walk[6];
    void Set(const Vec3f& p, const Vec3f& q) { a = p; b = q; }
    void Stop() { CollideStack__ReleaseMarker(walk); }
    void Report(Vec3f* p) { LineToTerrain__SetHitPoint(this, p); }
};
// Walks the triangles of one cell.
struct CellWalk {
    S32 filter;
    GP(Cell) cell;
    S32 idx;
    Box box;
    bool First(Cell* c)
    {
        cell = c;
        idx = 0;
        while (idx < cell->count) {
            Rec* r = &cell->recs[idx];
            if (cell->Active(r) && fn_80231B58(&box, r, filter)) return true;
            idx++;
        }
        return false;
    }
    Tri* Next()
    {
        Tri* t = fn_80232068(&box, cell->recs[idx].Key());
        if (t) return t;
        while (++idx < cell->count) {
            Rec* r = &cell->recs[idx];
            if (cell->Active(r) && fn_80231B58(&box, r, filter)) {
                t = fn_80232068(&box, r->key);
                if (t) return t;
            }
        }
        return 0;
    }
};
// Walks the triangles of all cells.
struct WorldWalk {
    GP(Cell) cell;
    CellWalk in;
    bool Valid() const { return cell != 0; }
    void SetSegment(const Vec3f& a, const Vec3f& b) { in.box.Set(a, b); }
    bool First(World* w)
    {
        cell = w->first;
        while (cell) {
            if (in.First(cell)) break;
            cell = cell->next;
        }
        return Valid();
    }
    Tri* Next()
    {
        Tri* t = in.Next();
        while (!t) {
            cell = cell->next;
            if (!cell) break;
            if (in.First(cell)) t = in.Next();
        }
        return t;
    }
};
struct Tracker : Block {
    GP(char) vt;
    S32 f14;
    GP(Ray) ray;
    GP(World) world;
    Hit cur, best;
    GP(HitArray) hits;
    WorldWalk walk;
    GP(Tracker) prevOwner;
    F32 prevT;

    bool Start(const Vec3f& a, const Vec3f& b)
    {
        walk.SetSegment(a, b);
        return walk.First(world);
    }
    bool HitCur() { bool r = false; if (ray->HitPlane(cur.tri, &cur.t, &cur.pos) && fn_80236A28(cur.tri, &cur.pos)) r = true; return r; }
    bool HitRec(Hit* h) { bool r = false; if (ray->HitPlane(h->tri, &h->t, &h->pos) && fn_80236A28(h->tri, &h->pos)) r = true; return r; }
    bool Find()
    {
        while ((cur.tri = walk.Next()) != 0) {
            if (HitCur()) {
                walk.in.box.Report(&cur.pos);
                return true;
            }
        }
        return false;
    }
    bool StartNear()
    {
        if (Start(ray->At(ray->t0), ray->At(ray->t1))) {
            prevT = ray->t1;
            return true;
        }
        return false;
    }
    bool StartFar()
    {
        if (Start(ray->At(ray->t1), ray->At(ray->t0))) {
            prevT = ray->t0;
            return true;
        }
        return false;
    }
    bool StartAny()
    {
        if (!ray->owner && Start(ray->At(ray->t0), ray->At(ray->t1))) return true;
        return false;
    }
    bool Nearer(float t) { if (!(t >= ray->t1)) { ray->t1 = t; return true; } return false; }
    bool Farther(float t) { if (!(t <= ray->t0)) { ray->t0 = t; return true; } return false; }
};
// Sweeps the ray through the world cells. Mode 0x10 keeps the nearest hit, 0x20 the farthest, 0x30 stops at the first one, 0 collects all of them.
extern "C" int fn_80226984(Tracker* o)
{
    switch (o->ray->flags & lbl_80406FD8) {
    case 0: {
        bool ok = o->Start(o->ray->At(o->ray->t0), o->ray->At(o->ray->t1));
        if (!ok || !(o->hits = NewHitArray(o->arena))) {
            o->walk.in.box.Stop();
            return 0;
        }
        o->hits->Clear();
        Hit* h = o->hits->Alloc(1);
        if (!h) {
            o->walk.in.box.Stop();
            return 0;
        }
        while ((h->tri = o->walk.Next()) != 0) {
            if (o->HitRec(h)) {
                h = o->hits->Alloc(1);
                if (!h) {
                    o->walk.in.box.Stop();
                    return o->hits->Count() > 0;
                }
            }
        }
        o->hits->Free(1);
        return o->hits->Count() > 0;
    }
    case 0x10:
        if (!o->StartNear()) return 0;
        while (o->Find()) {
            if (o->Nearer(o->cur.t)) o->best = o->cur;
        }
        break;
    case 0x20:
        if (!o->StartFar()) return 0;
        while (o->Find()) {
            if (o->Farther(o->cur.t)) o->best = o->cur;
        }
        break;
    case 0x30:
        if (!o->StartAny()) return 0;
        while (o->Find()) {
            o->ray->t = o->cur.t;
            o->best = o->cur;
            o->walk.in.box.Stop();
            break;
        }
        break;
    }
    if (!o->best.tri) return 0;
    Tracker* prev = o->ray->owner;
    o->ray->owner = o;
    o->prevOwner = prev;
    return 1;
}
