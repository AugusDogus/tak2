// ppcdiff-plain: off random pool counts loop past the step limit; steered destructor inputs (four pools with elements, clear flags) below
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1 PPC_POKE=0x81000144=0x82000000,0x81000148=1,0x82000000=0x82000100,0x82000004=2,0x82000008=4,0x82000010=1,0x82000100=0x86000000,0x82000104=0x00000000,0x810000e0=0x83000000,0x810000e4=1,0x83000000=0x83000100,0x83000004=2,0x83000008=4,0x83000010=0,0x83000100=0x87000000,0x83000104=0x87000100,0x81000010=0x84000000,0x81000014=1,0x84000000=0x84000100,0x84000004=1,0x84000008=4,0x84000010=1,0x84000100=0x88000000,0x81000000=0x85000000,0x81000004=1,0x85000000=0x85000100,0x85000004=2,0x85000008=4,0x85000010=0,0x85000100=0x89000000,0x85000104=0x89000100,0x81000294=0x8a000000,0x810002cc=0,0x810002d0=1,0x81000298=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x81000144=0x82000000,0x81000148=0,0x82000000=0x82000100,0x82000004=0,0x82000008=4,0x82000010=0,0x810000e0=0x83000000,0x810000e4=0,0x83000000=0x83000100,0x83000004=0,0x83000008=4,0x83000010=0,0x81000010=0x84000000,0x81000014=0,0x84000000=0x84000100,0x84000004=0,0x84000008=4,0x84000010=0,0x81000000=0x85000000,0x81000004=0,0x85000000=0x85000100,0x85000004=0,0x85000008=4,0x85000010=0,0x81000294=0,0x810002cc=0x8a000000,0x81000298=1,0x810002d0=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_SEEDSTUB=1 PPC_POKE=0x81000144=0x82000000,0x81000148=1,0x82000000=0x82000100,0x82000004=2,0x82000008=4,0x82000010=1,0x82000100=0x86000000,0x82000104=0x00000000,0x810000e0=0x83000000,0x810000e4=1,0x83000000=0x83000100,0x83000004=2,0x83000008=4,0x83000010=1,0x83000100=0x87000000,0x83000104=0x87000100,0x81000010=0x84000000,0x81000014=1,0x84000000=0x84000100,0x84000004=1,0x84000008=4,0x84000010=1,0x84000100=0x88000000,0x81000000=0x85000000,0x81000004=1,0x85000000=0x85000100,0x85000004=2,0x85000008=4,0x85000010=1,0x85000100=0x89000000,0x85000104=0x89000100,0x81000294=0x8a000000,0x810002cc=0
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
