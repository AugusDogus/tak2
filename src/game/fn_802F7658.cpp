#include "port/types.h"
struct Chunk {
    char pad[0x74];
    U32 serial;
    U8 locks, busy;
    char pad2[2];
    GP(Chunk) next;
    int IsLocked() const { int r = 1; if (locks == 0) r = 0; return r; }
    int IsBusy() const { int r = 1; if (busy == 0) r = 0; return r; }
};
struct Trail {
    char pad[0x40];
    GP(Chunk) head;
    Chunk* Oldest() const {
        Chunk* c = head;
        while (c) {
            if (!c->IsLocked() && !c->IsBusy()) return c;
            c = c->next;
        }
        return c;
    }
};
struct Ring {
    GP(GP(Trail)) a;
    S32 n;
    int Count() const { return n; }
    GP(Trail)& operator[](int k) { return a[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(Trail)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct RingRef {
    GP(Ring) r;
    int Count() const { return r->Count(); }
    GP(Trail)& At(int k) { return r->At(k); }
};
struct Owner { char pad[0x1c]; RingRef trails; };
extern "C" void LevelObjectList__FreeEntry(Trail*, Chunk*);
extern "C" void fn_802F7658(Owner* o) {
    for (int k = 3; k >= 0; k--) {
        Chunk* best = 0;
        Trail* owner;
        for (int i = 0; i < o->trails.Count(); i++) {
            Trail* t = o->trails.At(i);
            Chunk* c = t->Oldest();
            if (c && (!best || c->serial < best->serial)) {
                best = c;
                owner = t;
            }
        }
        if (!best) return;
        if (!best->IsLocked()) LevelObjectList__FreeEntry(owner, best);
    }
}
