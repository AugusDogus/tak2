#include "port/types.h"
extern "C" void fn_80191044(char*, const char*, int);   // strncpy
extern "C" void memset(void*, int, int);
inline void* operator new(unsigned, void* p) { return p; }
// Script variable: flags at +0, vptr at +4 (virtual dtor first).
struct Var {
    S32 flags;
    virtual ~Var();
};
struct Ring {
    GP(GP(Var)) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clear;
    S32 owns;
    Ring(int c, int g, int clr) {
        if (c) data = new Var*[c]; else data = 0;
        count = 0; cap = c; owns = 0; grow = g; clear = clr;
        if (clear && data) memset(data, 0, cap * 4);
    }
    ~Ring() { if (data) delete data; }
    void Clear() {
        if (clear && data) memset(data, 0, cap * 4);
        count = 0;
    }
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    RingRef(int c, int g, int clr) { r = new Ring(c, g, clr); owns = 1; }
    ~RingRef() {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) {
                Var* x = Get(i);
                if (x) delete x;
            }
        }
        r->Clear();
        delete r;
    }
    Var* Get(int i) const {
        Ring* q = r;
        int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data[i];
    }
};
// Variable group: name, kind, owned variables (+0x28) and sub-groups (+0x30).
struct Elem {
    char name[0x20];
    S32 kind;                            // +0x20
    GP(char) s24;
    RingRef items;                       // +0x28
    GP(Ring) subs;                          // +0x30
};

// Variable group ctor (Ring field stores ordered for this function; fn_801C5EF8 uses another order): name (31 characters), kind, item ring and, for kind != 0,
// an owned sub-group ring.
extern "C" Elem* fn_801C5DFC(Elem* e, const char* name, int kind)
{
    new (&e->items) RingRef(8, 8, 0);
    fn_80191044(e->name, name, 0x1f);
    e->name[0x1f] = 0;
    e->kind = kind;
    e->s24 = 0;
    if (kind) {
        Ring* r = new Ring(8, 0x80, 0);
        e->subs = r;
        r->owns = 1;
    } else {
        Ring* r = new Ring(0, 0x80, 0);
        r->owns = 0;
        e->subs = r;
    }
    return e;
}
