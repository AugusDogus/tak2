#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8021EC98=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a5=0
// ppcdiff: poke=0x80405750:0x92100000
// ppcdiff: poke=0x92100018:0x400
// ppcdiff: poke=0x92100010:0
// ppcdiff: poke=0x92100004:0x92180000
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/vtab.h"
#include "game/poolmark.h"
static inline void MarkInit(Mark* m) {
    m->node = 0;
    m->off = -1;
    m->prev = 0;
    m->next = 0;
    m->top = 0;
}

extern "C" {
// nullish=fn_8021EC98 gptr=lbl_80405750 gmem=0:0x18:0x400 gmem=0:0x10:0x0 gmem=0:0x4:0x92180000
extern GP(char) lbl_80405750;               // engine globals (+0x4: node pool)
extern U32 lbl_80407084, lbl_80407090;
char* fn_8021EC98(char* a, char* b, char* pool);   // collision test of two bodies, returns a hit record
void fn_80181434(char* node, char* pool);
}

// Body with vptr at +0x30: slot 31 = collide with another body (other, hit, 0), returns a flag mask.
struct Body {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS7(d) virtual unsigned Collide(char* other, char* hit, int);
};

// Collide body `b` against every node of a list (the list is walked from `start`'s next link, or from
// the head at *list when start is 0), building a hit record per overlap in a scoped pool mark. Hits whose
// flags do not intersect lbl_80407090 are linked into the record list at (*out)+0x14; stops at the first hit
// that does. Returns the accumulated flags.
extern "C" unsigned fn_802453C8(char* unused, GP(char)* out, Body* b, GP(char)* list, char* start) {
    unsigned flags = lbl_80407084;
    char* pool;
    Mark m;
    MarkInit(&m);
    char* n = start;
    while ((n = n ? F(char*, n, 0x14) : *list) != 0) {
        Body* o = F(Body*, n, 0);
        char* hit = fn_8021EC98((char*)b, (char*)o, lbl_80405750 + 4);
        if (hit) {
            pool = lbl_80405750 + 4;
            MarkRelease(&m);
            int off = F(int, pool, 0xc);
            char* node;
            if ((unsigned)(off + 0x14) >= F(unsigned, pool, 0x14)) {
                node = 0;
            } else {
                node = F(char*, pool, 0) + off;
                F(int, node, 4) = F(int, pool, 0x10);
                int t = F(int, pool, 0xc);
                F(int, pool, 0x10) = t;
                F(int, pool, 0xc) = t + 0x14;
                F(int, node, 8) = t + 0x14;
                F(int, node, 0xc) = F(int, pool, 0xc);
            }
            if (node) {
                fn_80181434(node, pool);
                m.node = node;
                m.next = 0;
                m.prev = F(Mark*, pool, 0x30);
                m.top = F(int, pool, 0xc);
                m.off = off;
                F(Mark*, F(char*, pool, 0x30), 8) = &m;
                F(Mark*, pool, 0x30) = &m;
            }
            unsigned r = b->Collide((char*)o, hit, 0);
            unsigned r2 = o->Collide((char*)b, hit, 0);
            flags |= r | r2;
            pool = lbl_80405750 + 4;
            {
                char* top = F(char*, pool, 0x30);
                int t8 = F(int, pool, 8);
                F(int, pool, 0xc) = F(int, top, 0xc);
                F(int, pool, 0x14) = t8;
                F(int, pool, 0x10) = F(int, top, 0x10);
            }
            MarkRelease(&m);
            if (flags & lbl_80407090) {
                MarkRelease(&m);
                return flags;
            }
            char* l = *out;
            F(int, hit, 0x24) = 0;
            F(int, hit, 0x28) = F(int, l, 0x14);
            F(int, hit, 0x30) = 1;
            F(char*, hit, 0x20) = l;
            F(char*, l, 0x14) = hit;
        }
    }
    MarkRelease(&m);
    return flags;
}
