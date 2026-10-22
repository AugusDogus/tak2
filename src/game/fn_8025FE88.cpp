#include "port/types.h"
extern "C" { void* fn_8025EC08(void* e, char* name); }
struct Ring { GP(GP(void)) a; S32 n; };
struct O { GP(Ring) r; };
extern "C" void* fn_8025FE88(O* o, char* name, GP(void)* out) {
    if (name) {
        if (*name) {
            int i = 0;
            Ring* r = o->r;
            int nz = out != 0;
            while (i < r->n) {
                Ring* rr = r; int m = rr->n; int k = i;
                while (k < 0) k += m;
                GP(void)* a = rr->a;
                while (k >= m) k -= m;
                void* e = a[k];
                void* x = fn_8025EC08(e, name);
                if (x) { if (nz) *out = e; return x; }
                r = o->r;
                i++;
            }
        }
    }
    if (out) *out = 0;
    return 0;
}
