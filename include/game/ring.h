#ifndef GAME_RING_H
#define GAME_RING_H
#include "game/array.h"

// A "ring" is an Array whose elements are read with wrap-around indices (Array::At, Get, Slot).

// Handle of a heap-allocated array of pointers; deletes the elements if it owns them (descriptive name).
// T must be a complete type where elements are deleted.
template <class T> struct RingRef {
    GP(Array<GP(T)>) r;
    S32 owns;

    RingRef() {}
    RingRef(int n)
    {
        r = new Array<GP(T)>(n);
        owns = 0;
    }
    RingRef(int c, int g, int own = 0)
    {
        r = new Array<GP(T)>(c, g);
        owns = own;
    }
    RingRef(int c, int g, int clear, int own)
    {
        r = new Array<GP(T)>(c, g, clear);
        owns = own;
    }
    ~RingRef()
    {
        Clear();
        delete r;
    }

    int Count() const { return r->count; }
    GP(T)& Get(int i) const { return r->Get(i); }
    GP(T)& At(int i) const { return r->At(i); }
    GP(T)* Slot(int i) const { return r->Slot(i); }
    int Add(T* v) { return r->Add(v); }
    // Removes element i and deletes it if it is owned.
    int Delete(int i)
    {
        if (owns) {
            GP(T)* p = Slot(i);
            if (p) delete *p;
        }
        return r->RemoveAt(i);
    }
    void Clear()
    {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) delete r->Get(i);
        }
        r->Clear();
    }
};
typedef RingRef<char> RingRefChar;
SIZE_CHECK(RingRefChar, 0x8);
#endif
