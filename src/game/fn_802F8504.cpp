#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
extern "C" {
void* memset(void*, int, unsigned);
void fn_802EA61C(void*, int);  // destructor of the member at +0xc
}
struct Emitter {
    char pad[0xc];
    ~Emitter() { fn_802EA61C(pad + 0xc, 2); }
};
struct Ripple {
    char pad[0x30];
    GP(Emitter) fx;
    ~Ripple() { delete fx; }
};
template <class T> struct Ring {
    GP(GP(T)) data;
    S32 count, cap, grow, clearOnFree;
    GP(T)& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(T)& At(int k) { k = Wrap(k); return (*this)[k]; }
    void Clear()
    {
        if (clearOnFree && data) memset(data, 0, cap * sizeof(data[0]));
        count = 0;
    }
    void Free()
    {
        if (data) delete data;
        count = 0;
        cap = 0;
        data = 0;
    }
};
template <class T> struct RingRef {
    GP(Ring<T>) r;
    S32 owns;
    void Clear()
    {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) delete r->At(i);
        }
        r->Clear();
    }
    void Free()
    {
        Clear();
        r->Free();
    }
};
struct Mesh { char pad[0x18]; virtual ~Mesh(); };
struct VertBuf;
extern "C" {
void fn_802C0BD8(VertBuf*, int);  // deleting destructor
extern S32 lbl_804060F8;
extern RingRef<Ripple> lbl_803E749C[], lbl_803E74A4[], lbl_803E748C[], lbl_803E7494[];
extern GP(Mesh) lbl_804060E0;
extern GP(VertBuf) lbl_804060E4;
extern GP(F32) lbl_804060F0;
}
static inline void Destroy(VertBuf* p) { if (p) fn_802C0BD8(p, 3); }
extern "C" void fn_802F8504() {
    if (!lbl_804060F8) return;
    lbl_804060F8 = 0;
    lbl_803E749C->Free();
    lbl_803E74A4->Free();
    lbl_803E748C->Free();
    lbl_803E7494->Free();
    if (lbl_804060E0) delete lbl_804060E0;
    lbl_804060E0 = 0;
    if (lbl_804060E4) Destroy(lbl_804060E4);
    lbl_804060E4 = 0;
    if (lbl_804060F0) delete[] lbl_804060F0;
    lbl_804060F0 = 0;
}
