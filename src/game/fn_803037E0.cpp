#include "port/types.h"
struct Prim { char p[0x1c]; };
extern "C" void fn_802BDE44(Prim*);
extern "C" void fn_802BDD70(Prim*, int, int, int, int, int, int, int);
struct Tex { char p0[0x44]; S16 id; char p46[0x55]; U8 f9b; };
struct Ring {
    GP(GP(Tex)) a; S32 n;
    GP(Tex)& operator[](int k) { return a[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(Tex)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct Mat { char p0[0x10]; GP(Ring) texs; };
struct Water {
    char p0[0x40];
    GP(Mat) mat;
    char p44[0x198];
    S32 nPrims;
    char p1e0[0x24];
    Prim a[5];
    char p290[4];
    Prim layers[14];
    Prim last;
    char p438[4];
    S16 hasLast;
};
extern "C" void fn_803037E0(Water* p, int n)
{
    int i;
    for (i = 0; i < p->nPrims; i++) fn_802BDE44(&p->a[i]);
    if (p->hasLast) fn_802BDE44(&p->last);
    for (i = 0; i < n; i++) {
        Tex* t = p->mat->texs->At(i);
        fn_802BDE44(&p->layers[i]);
        fn_802BDD70(&p->layers[i], 0, t->id, 3, 0, 0, 1, t->f9b);
    }
}
