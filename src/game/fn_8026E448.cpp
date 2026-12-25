#include "port/types.h"
struct V3 { S32 a, b, c; };
struct O { char pad[0x18]; S32 n; GP(V3) p; };
extern "C" {
extern F32 lbl_80382D64[];
int fn_8026BB24(O*);
void fn_801BDA74(V3*, V3*, int);
void fn_801BDB48(V3*, int, float);
}
extern "C" void SplinePath__DebugDraw(O* o) {
    for (int i = 0; i < o->n; i++) {
        V3 a = o->p[i];
        V3 b;
        if (i == o->n - 1) {
            if (fn_8026BB24(o)) b = o->p[0];
            else b = a;
        } else {
            b = o->p[i + 1];
        }
        fn_801BDA74(&a, &b, 3);
        fn_801BDB48(&a, 3, lbl_80382D64[0]);
        if (i == 0) fn_801BDB48(&a, 1, lbl_80382D64[0]);
        if (i == o->n - 1) fn_801BDB48(&b, 0, lbl_80382D64[0]);
    }
}
