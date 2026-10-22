#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Blob (pool node): list links, position, velocity, cell, size, life, kind, flags.
struct Blob { GP(Blob) prev; GP(Blob) next; char pad[4]; Vec3f pos; Vec3f vel; Vec3f pad24; Vec3f cell; char pad3c[0xa4 - 0x3c];
              F32 size; char padA8[8]; F32 life; char padB4[0xc8 - 0xb4]; unsigned char kind; char padC9[7]; U32 flags; };
struct Pool { char pad[0x1c]; GP(Blob) head; GP(Blob) tail; char pad24[4]; S32 count; GP(Blob) free; };   // count +0x28, free +0x2c (list base +0x1c: +0xc, +0x10)
extern "C" {
extern GP(char) lbl_80404FA0[];             // splash effect name per blob kind
void fn_800826A8(Blob*, float);
void fn_80081634(Blob*, int);            // destructor (2 = don't free)
void fn_8028D774(char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
}
static inline void Release(Pool* o, Blob* b)
{
    if (o->head == b) o->head = b->next;
    else b->prev->next = b->next;
    if (o->tail == b) o->tail = b->prev;
    else b->next->prev = b->prev;
    b->prev = 0;
    b->next = 0;
    o->count--;
    if (b) {
        fn_80081634(b, 2);
        *(GP(Blob)*)b = o->free;
        o->free = b;
    }
}
// The bigger blob absorbs the smaller: grows by a tenth of its size (at most 0.2),
// keeps the shorter life; a splash plays where the absorbed one was.
static inline void Absorb(Pool* o, Blob* big, Blob* small, float life)
{
    float s = small->size * 0.1f + big->size;
    if (!(s <= 0.2f)) s = 0.2f;
    big->size = s;
    fn_800826A8(big, 0.0f);
    big->life = life;
    fn_8028D774(lbl_80404FA0[small->kind], &small->pos, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    Release(o, small);
}

// Blob interaction: for every pair of active, untouched blobs of the same kind in the same cell,
// push their surfaces together; if they overlap (or nearly touch) mark both touched, then either
// merge them (overlap or centres almost coincide: the bigger absorbs the smaller, both stop) or
// nudge their velocities apart weighted by relative size (owns its literals).
extern "C" void fn_8008338C(Pool* o)
{
    for (Blob* p = o->head; p; p = p->next) p->flags &= ~8;
    Blob* na;
    for (Blob* a = o->head; a; a = na) {
        na = a->next;
        Blob* nb = o->head;
        if (!nb) continue;
        float k = 0.0025f;
        float zero = 0.0f;
        do {
            Blob* b = nb;
            nb = nb->next;
            if (a == b) continue;
            if (!(a->flags & 1) || !(b->flags & 1) || (a->flags & 8) || (b->flags & 8)) continue;
            if (a->kind != b->kind) continue;
            int same = 0;
            if (a->cell.x == b->cell.x && a->cell.y == b->cell.y) same = a->cell.z == b->cell.z;
            if (!same) continue;
            Vec3f pa = a->pos;
            Vec3f pb = b->pos;
            Vec3f d = pb - pa;
            float d2 = (d * d).Ref().Sum();
            Vec3f n = d;
            n.Normalize();
            float ra = a->size * 0.1f;
            float rb = b->size * 0.1f;
            pa = pa + n * ra;
            int close = d2 <= ra * ra + rb * rb;
            pb = pb - n * rb;
            d = pb - pa;
            float dd = (d * d).Ref().Sum();
            if (!close && !(dd < 1e-4f)) continue;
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
                a->vel = a->vel + n * (wa * k);
                Vec3f m = n * (wb * k);
                b->vel = b->vel + Vec3f(-m.x, -m.y, -m.z);
                continue;
            }
            float sb = b->size, sa = a->size;
            a->vel.x = zero; a->vel.y = zero; a->vel.z = zero;
            b->vel.x = zero; b->vel.z = zero; b->vel.y = zero;
            float life = b->life;
            if (a->life < life) life = a->life;
            if (sa > sb) {
                Absorb(o, a, b, life);
            } else {
                Absorb(o, b, a, life);
                break;
            }
        } while (nb);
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
