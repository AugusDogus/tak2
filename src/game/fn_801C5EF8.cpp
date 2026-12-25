#include "port/types.h"
extern "C" int strncpy(char*, const char*, int);   // strncpy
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
        grow = g; count = 0; cap = c; owns = 0; clear = clr;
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
    Var*& Get(int i) const {
        Ring* q = r;
        int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data[i];
    }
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
};
// Variable group: name, kind, owned variables (+0x28) and sub-groups (+0x30).
struct Elem {
    char name[0x20];
    S32 kind;                            // +0x20
    GP(char) s24;
    RingRef items;                       // +0x28
    GP(Ring) subs;                          // +0x30
};
// Variable group ctor with capacity cap: name (31 characters), kind, item ring and, for kind != 0,
// an owned sub-group ring.
extern "C" Elem* VariableContext__ConstructWithCapacity(Elem* e, const char* name, int kind, int cap)
{
    new (&e->items) RingRef(cap, 8, 0);
    strncpy(e->name, name, 0x1f);
    e->name[0x1f] = 0;
    e->s24 = 0;
    e->kind = kind;
    if (kind) {
        Ring* r = new Ring(cap, 0x80, 0);
        e->subs = r;
        r->owns = 1;
    } else {
        Ring* r = new Ring(0, 0x80, 0);
        r->owns = 0;
        e->subs = r;
    }
    return e;
}
