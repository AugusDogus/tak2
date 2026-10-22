#include "port/types.h"
extern "C" { void fn_8026924C(void* p); void fn_8026063C(void* o, int a); }
struct Ring { GP(GP(void)) a; S32 n; };
struct O { char pad[0x184]; S32 c184; GP(Ring) r; };
extern "C" void fn_8025B5C0(O* o, int a) {
    if (o->c184) {
        o->c184 = 0;
        int i = 0;
        int flag = a != 0;
        while (i < o->r->n) {
            int k = i; int ni = i + 1;
            Ring* r = o->r; int m = r->n;
            while (k < 0) k += m;
            GP(void)* v = r->a;
            while (k >= m) k -= m;
            fn_8026924C(v[k]);
            i = ni;
        }
        fn_8026063C((char*)o + 0xcc, 0);
        if (flag) fn_8026063C(o, 0);
    }
}
