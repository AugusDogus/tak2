#include "port/types.h"
extern "C" void fn_80306734(void* o, int a, int b, int c);
struct Ring { GP(GP(void)) a; S32 n; };
struct R2 { GP(Ring) r; };
struct O { char pad[0xc]; GP(Ring) r; };
extern "C" R2* lbl_804060DC;
extern "C" void fn_802FC390(O* o, int k, int x, int b, int c) {
    if (x >= 0 && x < lbl_804060DC->r->n && k >= 0) {
        Ring* r = o->r; int n = r->n;
        if (k < n) {
            while (k < 0) k += n;
            GP(void)* a = r->a;
            while (k >= n) k -= n;
            fn_80306734((*(GP(void)*)((char*)(int)a + (k << 2))), x, b, c);
        }
    }
}
