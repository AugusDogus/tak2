#include "port/types.h"
struct M4 {
    F32 m[16];
};
struct Draw {
    U8 b0, state;
    U16 flags;
    char pad4[0xc];
    M4 mtx;
    char x50[0x10];
    char x60[0x10];
};
struct Node { GP(Draw) d; char pad[0xc]; GP(Node) link; };
struct View {
    char pad[0x2c4];
    F32 pos[3];
    char pad2d0[0x10];
    S32 counts[5];
    S32 modes[5];
    F32 steps[5];
};
struct Mgr { char pad[0x3c]; GP(View) view; char pad40[8]; GP(GP(Node)) lists[5]; };
struct Pass { char pad[0x28]; S32 active; };
extern "C" {
extern Mgr lbl_803D6A08;
extern Pass lbl_803D6D1C;
extern M4 lbl_803D5FB8;                   // view matrix
int SceneMgr__IsBucketEnabled(int);
int Frustum__TestSphereAndAABBIn(char*, char*, char*, int, int, int);
int fn_802993EC(void);
void fn_802B23A0(int);
void fn_802BA2C4(int);
void MatrixStack__Push(void);
void MatrixStack__Pop(void);
void MatrixStack__MultMatrix(M4*);
void fn_80276990(Draw*, float);
}
extern "C" void fn_8029CBFC(View* v, int idx, char* clip, Draw* skip)
{
    if (!SceneMgr__IsBucketEnabled(idx)) return;
    int i, end, step;
    switch (v->modes[idx]) {
    case 0:
    default:
        i = v->counts[idx] - 1;
        end = -1;
        step = -1;
        break;
    case 1:
        i = 0;
        end = v->counts[idx];
        step = 1;
        break;
    }
    for (; i != end; i += step) {
        Node* n = lbl_803D6A08.lists[idx][i];
        while (n) {
            Node* c = n;
            n = n->link;
            Draw* d = c->d;
            if (d == skip) continue;
            if (lbl_803D6D1C.active && (d->state & 0x80)) continue;
            int vis = 1;
            if (clip) vis = Frustum__TestSphereAndAABBIn(clip, d->x50, d->x60, 0, 0, (d->flags >> 9) & 1);
            if (!vis) continue;
            if (fn_802993EC()) {
                fn_802B23A0(0);
                fn_802BA2C4(2);
                MatrixStack__Push();
                MatrixStack__MultMatrix(&d->mtx);
            }
            fn_80276990(d, -(lbl_803D5FB8.m[2] * d->mtx.m[12] + lbl_803D5FB8.m[6] * d->mtx.m[13] + lbl_803D5FB8.m[10] * d->mtx.m[14] + lbl_803D5FB8.m[14]));
            if (fn_802993EC()) {
                fn_802B23A0(0);
                fn_802BA2C4(2);
                MatrixStack__Pop();
            }
        }
    }
}
