#include "port/types.h"
struct X { char pad[0x40]; F32 f40, f44, f48; };
struct N { GP(X) x; char pad[0xc]; GP(N) next; };
struct Mtx { F32 m[4][4]; };
struct W { char a[0x2e0]; S32 count[5]; S32 mode[5]; };
extern "C" {
extern Mtx lbl_803D5FB8;
extern GP(GP(N)) lbl_803D6A50[];
int SceneMgr__IsBucketEnabled(int);
void fn_80276990(X*, float);
}
extern "C" void fn_8029CAF4(W* o, int idx) {
    if (SceneMgr__IsBucketEnabled(idx)) {
        int start, end, step;
        switch (o->mode[idx]) {
        case 0:
        default:
            start = o->count[idx] - 1;
            end = -1;
            step = -1;
            break;
        case 1:
            start = 0;
            end = o->count[idx];
            step = 1;
            break;
        }
        for (int i = start; i != end; i += step) {
            for (N* n = lbl_803D6A50[idx][i]; n; n = n->next) {
                X* x = n->x;
                fn_80276990(x, -(lbl_803D5FB8.m[0][2] * x->f40 + lbl_803D5FB8.m[1][2] * x->f44 + lbl_803D5FB8.m[2][2] * x->f48 + lbl_803D5FB8.m[3][2]));
            }
        }
    }
}
