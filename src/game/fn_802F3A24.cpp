#include "port/types.h"
extern "C" { extern const F32 lbl_803D5280[]; void fn_802F3CD8(void* s); }
struct It { S32 a; F32 b; F32 c; S32 d0, d1; };
struct S { It it[4]; S32 n; };
extern "C" void fn_802F3A24(S* s, int a, float f1, float f2) {
    if (s->n + 1 <= 3) {
        It* e = &s->it[s->n];
        float k = lbl_803D5280[0];
        if (e->b < k) {
            float t = k + f1;
            float u = t + f2;
            e->c = t;
            e->b = u;
            e->a = a;
            e->d1 = 0;
        }
        s->n = s->n + 1;
        fn_802F3CD8(s);
    }
}
