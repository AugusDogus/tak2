#include "port/types.h"
extern "C" float fn_8018CF54(float x);
inline bool IsZero(float f, float ref) {
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}
struct Vec3f {
    F32 x, y, z;
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
    int operator==(const Vec3f& o) const { return x == o.x && y == o.y && z == o.z; }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(x + o.x, y + o.y, z + o.z); }
    Vec3f operator-(const Vec3f& o) const { return Vec3f(x - o.x, y - o.y, z - o.z); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
    Vec3f operator-() const { return Vec3f(-x, -y, -z); }
    Vec3f operator*=(float s) { *this = *this * s; return *this; }
    Vec3f operator+=(const Vec3f& o) { Vec3f t = *this + o; *this = t; return t; }
    Vec3f operator-=(const Vec3f& o) { Vec3f t = *this - o; *this = t; return t; }
    float Sum() const { return X() + Y() + Z(); }
    const Vec3f& Ref() const { return *this; }
    float Length() const { return fn_8018CF54((*this * *this).Ref().Sum()); }
    void Normalize() {
        float l = Length();
        if (!IsZero(l, 1.0f)) *this *= 1.0f / l;
    }
};
// Blob (pool node): list links, position, velocity, cell, size, life, kind, flags.
struct Blob {
    GP(Blob) prev;
    GP(Blob) next;
    char pad8[4];
    Vec3f pos;
    Vec3f vel;
    Vec3f pad24;
    Vec3f cell;
    char pad3c[0xa4 - 0x3c];
    F32 size;
    char pada8[8];
    F32 life;
    char padb4[0xc8 - 0xb4];
    U8 kind;
    char padc9[7];
    U32 flags;
    void Grow(float s)
    {
        float n = s * 0.1f + size;
        if (!(n <= 0.2f)) n = 0.2f;
        size = n;
    }
};
extern "C" {
extern GP(char) lbl_80404FA0[2];         // splash effect name per blob kind
void fn_800826A8(Blob*, float);
void fn_80081634(Blob*, int);            // destructor (2 = don't free)
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
inline GP(char)& SplashName(int kind) { return lbl_80404FA0[kind]; }
struct Pool {
    GP(Blob) head;
    S32 n;
    GP(void) blocks;
    S32 used;
    void Free(Blob* e)
    {
        if (e) {
            fn_80081634(e, 2);
            e->prev = head;
            head = e;
        }
    }
};
struct List {
    GP(Blob) head;
    GP(Blob) tail;
    S32 owns;
    S32 count;
    void Remove(Blob* e)
    {
        if (head == e) head = e->next;
        else e->prev->next = e->next;
        if (tail == e) tail = e->prev;
        else e->next->prev = e->prev;
        e->prev = 0;
        e->next = 0;
        count--;
    }
};
struct PoolList : List {
    Pool pool;
    void Free(Blob* e) { Remove(e); pool.Free(e); }
};
struct Mgr {
    char pad[0x1c];
    PoolList list;
};
// Blob interaction: for every pair of active, untouched blobs of the same kind in the same cell,
// push their surfaces together; if they overlap (or nearly touch) mark both touched, then either
// merge them (overlap or centres almost coincide: the bigger absorbs the smaller, both stop) or
// nudge their velocities apart weighted by relative size (owns its literals).
extern "C" void fn_8008338C(Mgr* o)
{
    for (Blob* p = o->list.head; p;) {
        Blob* c = p;
        p = p->next;
        c->flags &= ~8;
    }
    for (Blob* na = o->list.head; na;) {
        Blob* a = na;
        na = na->next;
        for (Blob* nb = o->list.head; nb;) {
            Blob* b = nb;
            nb = nb->next;
            if (a != b && (a->flags & 1) && (b->flags & 1) && !(a->flags & 8) && !(b->flags & 8) && a->kind == b->kind
                && a->cell == b->cell) {
                Vec3f pa = a->pos;
                Vec3f pb = b->pos;
                Vec3f d = pb - pa;
                float d2 = (d * d).Ref().Sum();
                Vec3f n = d;
                n.Normalize();
                float ra = a->size * 0.1f;
                float rb = b->size * 0.1f;
                int close = d2 <= ra * ra + rb * rb;
                pa += n * ra;
                pb -= n * rb;
                d = pb - pa;
                float dd = (d * d).Ref().Sum();
                if (!close && dd >= 1e-4f) continue;
                a->flags |= 8;
                b->flags |= 8;
                if (!close && d2 > 2.5e-5f) {
                    float sa = a->size * 0.1f, sb = b->size * 0.1f;
                    float wa, wb;
                    if (sa > sb) {
                        wa = (sa - sb) / (sa + sb);
                        wb = 1.0f - wa;
                    } else {
                        wb = (sb - sa) / (sa + sb);
                        wa = 1.0f - wb;
                    }
                    a->vel += n * (wa * 0.0025f);
                    b->vel += -(n * (wb * 0.0025f));
                } else {
                    float sa = a->size, sb = b->size;
                    a->vel.Zero();
                    b->vel.Zero();
                    float life;
                    if (a->life < b->life) life = a->life;
                    else life = b->life;
                    if (sa > sb) {
                        a->Grow(sb);
                        fn_800826A8(a, 0.0f);
                        a->life = life;
                        fn_8028D774(SplashName(b->kind), &b->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                        o->list.Free(b);
                    } else {
                        b->Grow(sa);
                        fn_800826A8(b, 0.0f);
                        b->life = life;
                        fn_8028D774(SplashName(a->kind), &a->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                        o->list.Free(a);
                        break;
                    }
                }
            }
        }
    }
}
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,a1+0x20=0x92610000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,0x9260000c=0,0x92600010=0,0x92600014=0,0x9261000c=0x3c23d70a,0x92610010=0,0x92610014=0,0x926000a4=0x3f800000,0x926100a4=0x3f000000,0x926000b0=0x40000000,0x926100b0=0x3f800000,0x926000c8=0x05000000,0x926100c8=0x05000000,0x926000d0=1,0x926100d0=1,0x92600030=0,0x92600034=0,0x92600038=0,0x92610030=0,0x92610034=0,0x92610038=0,0x92600018=0,0x9260001c=0,0x92600020=0,0x92610018=0,0x9261001c=0,0x92610020=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,a1+0x20=0x92610000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,0x9260000c=0,0x92600010=0,0x92600014=0,0x9261000c=0x3c23d70a,0x92610010=0,0x92610014=0,0x926000a4=0x3f000000,0x926100a4=0x3f800000,0x926000b0=0x40000000,0x926100b0=0x3f800000,0x926000c8=0x05000000,0x926100c8=0x05000000,0x926000d0=1,0x926100d0=1,0x92600030=0,0x92600034=0,0x92600038=0,0x92610030=0,0x92610034=0,0x92610038=0,0x92600018=0,0x9260001c=0,0x92600020=0,0x92610018=0,0x9261001c=0,0x92610020=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,a1+0x20=0x92610000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,0x9260000c=0,0x92600010=0,0x92600014=0,0x9261000c=0x3e19999a,0x92610010=0,0x92610014=0,0x926000a4=0x3f800000,0x926100a4=0x3f000000,0x926000b0=0x40000000,0x926100b0=0x3f800000,0x926000c8=0x05000000,0x926100c8=0x05000000,0x926000d0=1,0x926100d0=1,0x92600030=0,0x92600034=0,0x92600038=0,0x92610030=0,0x92610034=0,0x92610038=0,0x92600018=0,0x9260001c=0,0x92600020=0,0x92610018=0,0x9261001c=0,0x92610020=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,a1+0x20=0x92610000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,0x9260000c=0,0x92600010=0,0x92600014=0,0x9261000c=0x3e19999a,0x92610010=0,0x92610014=0,0x926000a4=0x3f000000,0x926100a4=0x3f800000,0x926000b0=0x40000000,0x926100b0=0x3f800000,0x926000c8=0x05000000,0x926100c8=0x05000000,0x926000d0=1,0x926100d0=1,0x92600030=0,0x92600034=0,0x92600038=0,0x92610030=0,0x92610034=0,0x92610038=0,0x92600018=0,0x9260001c=0,0x92600020=0,0x92610018=0,0x9261001c=0,0x92610020=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,a1+0x20=0x92610000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,0x9260000c=0,0x92600010=0,0x92600014=0,0x9261000c=0x40a00000,0x92610010=0,0x92610014=0,0x926000a4=0x3f800000,0x926100a4=0x3f000000,0x926000b0=0x40000000,0x926100b0=0x3f800000,0x926000c8=0x05000000,0x926100c8=0x05000000,0x926000d0=1,0x926100d0=1,0x92600030=0,0x92600034=0,0x92600038=0,0x92610030=0,0x92610034=0,0x92610038=0,0x92600018=0,0x9260001c=0,0x92600020=0,0x92610018=0,0x9261001c=0,0x92610020=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,a1+0x20=0x92610000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,0x9260000c=0,0x92600010=0,0x92600014=0,0x9261000c=0x3c23d70a,0x92610010=0,0x92610014=0,0x926000a4=0x3f800000,0x926100a4=0x3f000000,0x926000b0=0x40000000,0x926100b0=0x3f800000,0x926000c8=0x05000000,0x926100c8=0x06000000,0x926000d0=1,0x926100d0=1,0x92600030=0,0x92600034=0,0x92600038=0,0x92610030=0,0x92610034=0,0x92610038=0,0x92600018=0,0x9260001c=0,0x92600020=0,0x92610018=0,0x9261001c=0,0x92610020=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,a1+0x20=0x92610000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,0x9260000c=0,0x92600010=0,0x92600014=0,0x9261000c=0x3c23d70a,0x92610010=0,0x92610014=0,0x926000a4=0x3f800000,0x926100a4=0x3f000000,0x926000b0=0x40000000,0x926100b0=0x3f800000,0x926000c8=0x05000000,0x926100c8=0x05000000,0x926000d0=1,0x926100d0=0,0x92600030=0,0x92600034=0,0x92600038=0,0x92610030=0,0x92610034=0,0x92610038=0,0x92600018=0,0x9260001c=0,0x92600020=0,0x92610018=0,0x9261001c=0,0x92610020=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,a1+0x20=0x92610000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,0x9260000c=0,0x92600010=0,0x92600014=0,0x9261000c=0x3c23d70a,0x92610010=0,0x92610014=0,0x926000a4=0x3f800000,0x926100a4=0x3f000000,0x926000b0=0x40000000,0x926100b0=0x3f800000,0x926000c8=0x05000000,0x926100c8=0x05000000,0x926000d0=1,0x926100d0=9,0x92600030=0,0x92600034=0,0x92600038=0,0x92610030=0,0x92610034=0,0x92610038=0,0x92600018=0,0x9260001c=0,0x92600020=0,0x92610018=0,0x9261001c=0,0x92610020=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,a1+0x20=0x92610000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,0x9260000c=0,0x92600010=0,0x92600014=0,0x9261000c=0x3c23d70a,0x92610010=0,0x92610014=0,0x926000a4=0x3f800000,0x926100a4=0x3f000000,0x926000b0=0x40000000,0x926100b0=0x3f800000,0x926000c8=0x05000000,0x926100c8=0x05000000,0x926000d0=1,0x926100d0=1,0x92600030=0,0x92600034=0,0x92600038=0,0x92610030=0x3f800000,0x92610034=0,0x92610038=0,0x92600018=0,0x9260001c=0,0x92600020=0,0x92610018=0,0x9261001c=0,0x92610020=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0
