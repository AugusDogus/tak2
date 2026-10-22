#include "port/types.h"
extern "C" {
void memset(void*, int, int);
void memcpy(void*, const void*, ...);
void memmove(void*, const void*, int);
extern char lbl_803821D0[];              // sound channel vtable
extern char lbl_80381860[];              // "music"
extern char lbl_80381868[];              // "dialog"
char* fn_8025DAE0(char*);                // base ctor
char* fn_8025FF6C(char*);                // channel base ctor
void fn_8026014C(char*, const char*);    // name a channel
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
struct RingRef { GP(Ring) r; S32 owns; };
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
            blocks = NewRing(8, 4);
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
struct Mgr {
    char base[0xcc];
    char chan[0xb8];                     // +0xcc dialog channel (vptr at +0xb0 inside)
    S32 w184;                            // +0x184
    RingRef ringA;                       // +0x188
    RingRef ringB;                       // +0x190
    Pool pool78a;                        // +0x198 0x78-byte nodes, 8 per block
    Pool pool78b;                        // +0x1a8 0x78-byte nodes, 16 per block
    Pool pool44;                         // +0x1b8 0x44-byte nodes, 8 per block
    S32 list[4];                         // +0x1c8
};
// Sound manager ctor: base ("music" channel), "dialog" channel, two rings, three node pools.
extern "C" Mgr* fn_8025A980(Mgr* m)
{
    fn_8025DAE0((char*)m);
    fn_8025FF6C(m->chan);
    *(GP(char)*)(m->chan + 0xb0) = lbl_803821D0;
    m->ringA.r = NewRing(8, 4);
    m->ringA.owns = 0;
    m->ringB.r = NewRing(8, 4);
    m->ringB.owns = 0;
    m->pool78a.Init(4, 0x78, 8);
    m->pool78b.Init(8, 0x78, 16);
    m->pool44.Init(4, 0x44, 8);
    m->list[1] = 0;
    m->list[0] = 0;
    m->list[3] = 0;
    m->list[2] = 1;
    m->ringA.r->owns = 1;
    m->ringB.r->owns = 1;
    m->pool78a.ready = 1;
    m->pool78b.ready = 1;
    m->pool44.ready = 1;
    m->w184 = 0;
    fn_8026014C((char*)m, lbl_80381860);
    fn_8026014C(m->chan, lbl_80381868);
    return m;
}
