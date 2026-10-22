#include "port/types.h"
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_80245E6C=0 PPC_FEWVALS=2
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
extern GP(char) lbl_80405750;               // engine globals (+0x4: node pool, +0x38/+0x1088: contact buffers)
void fn_80181434(char* node, char* pool);
char* fn_80246050(char* o, char* ctx, char* b, char* buf);
char* fn_80245E6C(char* o, char* ctx, char* b, char* c);
}

// Body with vptr at +0x30: slot 32 = test/handle a pair, 33 = register a contact.
struct Body {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) virtual int Pair(char* other, char* hit);
    virtual void Contact(char* other, char* hit);
};

// Resolve contacts between every pair of bodies in the list at o (+0x14 links): contact buffers
// for each body, then pairwise through fn_80245E6C; temporary nodes come from a scoped pool mark.
extern "C" void fn_80245948(char* o, char* ctx) {
    char* pool = lbl_80405750 + 4;
    Mark m;
    MarkInit(&m);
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
    for (char* a = F(char*, o, 0); a; a = F(char*, a, 0x14)) {
        Body* b = F(Body*, a, 0);
        char* r = fn_80246050(o, ctx, (char*)b, lbl_80405750 + 0x38);
        if (r) b->Contact(lbl_80405750 + 0x38, r);
        r = fn_80246050(o, ctx, (char*)b, lbl_80405750 + 0x1088);
        if (r) b->Contact(lbl_80405750 + 0x1088, r);
        for (char* n = F(char*, a, 0x14); n; n = F(char*, n, 0x14)) {
            Body* c = F(Body*, n, 0);
            r = fn_80245E6C(o, ctx, (char*)b, (char*)c);
            if (r) {
                if (!b->Pair((char*)c, r)) {
                    if (!c->Pair((char*)b, r)) {
                        b->Contact((char*)c, r);
                        c->Contact((char*)b, r);
                    }
                }
            }
        }
    }
    MarkRelease(&m);
    MarkRelease(&m);
}
