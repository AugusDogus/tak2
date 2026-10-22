#include "port/types.h"
extern "C" void fn_802FF9B0(void* o, void* v);
struct V3 { S32 x, y, z; };
struct Ring { GP(GP(void)) a; S32 n; };
struct R2 { GP(Ring) r; };
extern "C" R2* lbl_804060DC;
extern "C" void fn_802FC2FC(GP(Ring)* o, int k, V3* v) {
    if (k >= 0 && k < lbl_804060DC->r->n) {
        V3 c = *v;
        Ring* r = *o; int n = r->n;
        while (k < 0) k += n;
        GP(void)* a = r->a;
        while (k >= n) k -= n;
        fn_802FF9B0(a[k], &c);
    }
}
