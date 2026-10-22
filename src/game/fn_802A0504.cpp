#include "port/types.h"
extern "C" {
void memset(void*, int, int);
void memcpy(void*, const void*, ...);
void memmove(void*, const void*, int);
char* fn_801BA0CC(int, int);             // aligned heap allocation
}
struct Ring {
    GP(GP(void)) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clear;
    S32 owns;
    int Insert(int at, void* const& v) {
        if (count == cap) {
            int old = count * 4;
            int bytes = (count + grow) * 4;
            GP(void)* p = new void*[count + grow];
            if (!p) return 0;
            if (data) {
                memcpy(p, data, old);
                if (data) delete data;
            }
            data = p;
            cap += grow;
            if (clear) memset((char*)p + old, 0, bytes - old);
        }
        GP(void)* d = data + at;
        int n = count - at;
        if (n) memmove(d + 1, d, n * 4);
        *d = v;
        count++;
        return 1;
    }
};
static inline Ring* NewRing(int cap, int grow)
{
    Ring* r = new Ring;
    r->data = new void*[cap];
    r->count = 0; r->cap = cap; r->grow = grow; r->clear = 0; r->owns = 0;
    return r;
}
// Free-list pool: nodes of `size` bytes allocated `per` at a time; blocks kept in a ring.
struct Pool {
    GP(char) head;                          // +0x0 free list (next pointer at +0)
    S32 grow;                            // +0x4
    GP(Ring) blocks;                        // +0x8
    S32 ready;                           // +0xc
    void Init(int g, int size, int per) {
        grow = g;
        head = 0;
        ready = 0;
        if (grow == 0) {
            Ring* r = new Ring;
            r->data = new void*[1];
            r->cap = 1; r->owns = 0; r->count = 0; r->grow = 0; r->clear = 0;
            blocks = r;
        } else {
            blocks = NewRing(8, grow);
        }
        char* b = new char[size * per];
        if (b && blocks->Insert(blocks->count, b)) {
            char* first = 0;
            char* last = 0;
            char* p = b;
            for (int i = 0; i < per; i++) {
                if (i == 0) first = p;
                if (i == per - 1) last = p;
                *(GP(char)*)p = p + size;
                p += size;
            }
            *(GP(char)*)last = head;
            head = first;
        }
    }
};
struct Rec { S32 w0; S32 pad4; U16 h8; char rest[0x8c - 0xa]; };
struct List { GP(Rec) head; GP(Rec) tail; S32 count; };
struct NodePool { S32 w0, w4, w8, wc; Pool pool; };   // 0x20
struct Mgr {
    List free;                           // +0x00
    List used;                           // +0x0c
    GP(Rec) records;                        // +0x18
    S32 pad1c;
    S32 count;                           // +0x20
    S32 nodes;                           // +0x24
    GP(NodePool) pool;                      // +0x28
    char block[0x28];                    // +0x2c
    char rest[0xa8 - 0x54];
};
extern "C" {
extern Mgr lbl_803D7078;
void fn_801BBAB8(List*, int);            // list ctor (link offset)
void fn_801BBACC(List*, Rec*, int, int); // chain array elements into list
}
// Init: n records (0x8c bytes, link at +4) on the free list, and a pool of m 0x9c-byte nodes.
extern "C" int fn_802A0504(int n, int m)
{
    memset(&lbl_803D7078, 0, 0xa8);
    if (n) {
        Mgr* g = &lbl_803D7078;
        g->count = n;
        g->nodes = m;
        g->records = (Rec*)fn_801BA0CC(n * 0x8c, 8);
        fn_801BBAB8(&g->free, 4);
        fn_801BBACC(&g->free, g->records, g->count, 0x8c);
        fn_801BBAB8(&g->used, 4);
        Rec* r = g->records;
        for (int i = 0; i < g->count; i++) {
            r->w0 = 0;
            r->h8 = 0;
            r++;
        }
        NodePool* p = (NodePool*)operator new(0x20);
        p->w4 = 0; p->w0 = 0; p->w8 = 0; p->wc = 0;
        p->pool.grow = 0; p->pool.head = 0; p->pool.ready = 0;
        if (!m) p->pool.blocks = 0;
        else {
            Ring* rg = new Ring;
            rg->data = new void*[1];
            rg->cap = 1; rg->owns = 0; rg->count = 0; rg->grow = 0; rg->clear = 0;
            p->pool.blocks = rg;
            char* b = new char[m * 0x9c];
            if (b && rg->Insert(rg->count, b)) {
                char* first = 0;
                char* last = 0;
                char* q = b;
                for (unsigned i = 0; i < (unsigned)m; i++) {
                    if (i == 0) first = q;
                    if (i == (unsigned)m - 1) last = q;
                    *(GP(char)*)q = q + 0x9c;
                    q += 0x9c;
                }
                *(GP(char)*)last = p->pool.head;
                p->pool.head = first;
            }
        }
        lbl_803D7078.pool = p;
        lbl_803D7078.pool->pool.ready = 1;
        memset(lbl_803D7078.block, 0, 0x28);
    }
    return 1;
}
