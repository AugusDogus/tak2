#include "port/types.h"
extern "C" {
void* memset(void*, int, unsigned);
extern char lbl_8036E640[];
void fn_803042D4(void*, int);
}
// Owned element types: a flat one that only resets its vtable, two polymorphic ones, one with an out-of-line destructor.
struct Anim { char pad[0x18]; GP(char) vt; ~Anim() { vt = lbl_8036E640; } };
struct Wave { char pad[0x28]; virtual ~Wave(); };
struct Mat { char pad[4]; };
struct Tex { virtual ~Tex(); };
template <class T> struct Ring {
    GP(GP(T)) data;
    S32 count, cap, grow, clear, f14;
    ~Ring() { if (data) delete data; }
    void Clear() {
        if (clear && data) memset(data, 0, cap * 4);
        count = 0;
    }
};
template <class T> inline void Destroy(T* x) { if (x) delete x; }
inline void Destroy(Mat* x) { if (x) fn_803042D4(x, 3); }
template <class T> struct RingRef {
    GP(Ring<T>) r;
    S32 owns;
    T*& Get(int i) const {
        Ring<T>* q = r;
        int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data[i];
    }
    ~RingRef() {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) Destroy(Get(i));
        }
        r->Clear();
        delete r;
    }
};
struct Water {
    RingRef<Tex> texs;      // +0x00
    char pad8[0x10 - 0x8];
    RingRef<Mat> mats;      // +0x10
    char pad18[0xe0 - 0x18];
    RingRef<Wave> waves;    // +0xe0
    char padE8[0x144 - 0xe8];
    RingRef<Anim> anims;    // +0x144
    char pad14c[0x294 - 0x14c];
    GP(char) p294;
    char pad298[0x2cc - 0x298];
    GP(char) name;
    ~Water() {
        if (p294) delete[] p294;
        if (name) delete[] name;
    }
};
// The deleting destructor as g++ 2.95 lays it out: members in reverse order, then the storage if bit 0 is set.
extern "C" void fn_802FCC64(Water* o, int flags) {
    o->~Water();
    if (flags & 1) delete (char*)o;
}
