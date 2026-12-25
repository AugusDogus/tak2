#include "port/types.h"
extern "C" void fn_802FF9B0(void* o, void* v);
struct V3 { F32 x, y, z; };
struct Ring {
    GP(GP(void)) a; S32 n;
    GP(void)& operator[](int k) { return a[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(void)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct R2 { GP(Ring) r; };
extern "C" R2* lbl_804060DC;
extern "C" void fn_802FC2FC(GP(Ring)* o, int k, V3* v) {
    if (k >= 0 && k < lbl_804060DC->r->n) {
        V3 c = *v;
        fn_802FF9B0((*o)->At(k), &c);
    }
}
