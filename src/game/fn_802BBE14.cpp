#include "port/types.h"
struct TevGen { S32 type, src, mtx; U8 norm; S32 post; };
struct TevStage {
    S32 coord, map, color;               // +0x00 tev order
    TevGen gen;                          // +0x0c texcoord gen
    S32 ca, cb, cc, cd;                  // +0x20 colour inputs
    S32 cop, cbias, cscale;              // +0x30
    U8 cclamp;                           // +0x3c
    S32 creg;                            // +0x40
    S32 aa, ab, ac, ad;                  // +0x44 alpha inputs
    S32 aop, abias, ascale;              // +0x54
    U8 aclamp;                           // +0x60
    S32 areg;                            // +0x64
    S32 swapRas, swapTex;                // +0x68
};
struct TevState {
    char dl[0x400]; GP(TevState) next; GP(TevState) prev;
    U8 nStages, nChans, nTex;
    TevStage st[16];
    S32 dlSize0, dlSize1, dlSize;
};
struct Layer { U16 id; U8 op, b3, b4, b5, b6, flags; char pad[0x20]; };
struct Key { S32 x0; U8 count, pad5; Layer l[1]; };
struct Sys { char pad[0x34]; S32 f34; };
extern "C" {
void TevMaterial__InitDefaults(TevState*);
void TevMaterial__BuildDisplayList(TevState*);
extern GP(Sys) gGfxContext;
int TexBind__IsPaletteAllocated(int);
}
extern "C" TevState* fn_802BBE14(TevState* o, Key* p, int flag, int d)
{
    TevMaterial__InitDefaults(o); int n = 0; int hdr = 0, ok = 0, k = 0; TevStage* s = o->st; Layer* e = p->l; int a = 0xa, b = 5; int count = p->count;
    if (count == 0) {
        s->coord = 0xff; s->map = 0xff; s->color = 4;
        s->gen.type = 0; s->gen.src = 1; s->gen.mtx = 4;
        s->swapRas = 0; s->swapTex = 0;
        s->ca = 0xf; s->cb = 0xf; s->cc = 0xf; s->cd = a;
        s->cop = 0; s->cbias = 0; s->cscale = 0; s->cclamp = 1; s->creg = 0;
        s->aa = 7; s->ab = 7; s->ac = 7; s->ad = b;
        s->aop = 0; s->abias = 0; s->ascale = 0; s->aclamp = 1; s->areg = 0;
        n++;
        s++;
    } else {
        for (; count; count--) {
            if ((e->flags & 2) && flag) { s->gen.type = k; s->gen.src = 0; s->gen.mtx = 1; }
            else { s->gen.type = k; s->gen.src = 1; s->gen.mtx = 4 + hdr++; }
            int c = 8;
            if (TexBind__IsPaletteAllocated(e->id)) {
                TevStage* t = s++; s->gen = t->gen; t->coord = k; t->map = ok; t->color = 4;
                t->swapRas = 0; t->swapTex = 0;
                t->ca = 0xf; t->cb = 0xf; t->cc = 0xf; t->cd = c;
                t->cop = 0; t->cbias = 0; t->cscale = 0; t->cclamp = 1; t->creg = 1;
                t->aa = 7; t->ab = 7; t->ac = 7; t->ad = b;
                t->aop = 0; t->abias = 0; t->ascale = 0; t->aclamp = 1; t->areg = 1;

                c = 2; b = 1; ok++; n++;
            }
            s->coord = k; s->map = ok; s->color = 4;
            s->swapRas = 0; s->swapTex = 0;
            switch (e->op) {
            case 0:
                break;
            case 1:
                s->ca = a; s->cb = c; s->cc = 9; s->cd = 0xf;
                s->cop = 0; s->cbias = 0; s->cscale = 0; s->cclamp = 1; s->creg = 0;
                s->aa = 7; s->ab = 7; s->ac = 7; s->ad = b;
                s->aop = 0; s->abias = 0; s->ascale = 0; s->aclamp = 1; s->areg = 0;
                break;
            case 2:
                s->ca = 0xf; s->cb = 0xf; s->cc = 0xf; s->cd = c;
                s->cop = 0; s->cbias = 0; s->cscale = 0; s->cclamp = 1; s->creg = 0;
                s->aa = 7; s->ab = 4; s->ac = 7;
                s->aop = 0; s->abias = 0; s->ascale = 0; s->aclamp = 1; s->areg = 0;
                break;
            case 3:
                s->ca = 0xf; s->cb = c; s->cc = a; s->cd = 0xf;
                s->cop = 0; s->cbias = 0; s->cscale = 0; s->cclamp = 1; s->creg = 0;
                s->aa = 7; s->ab = 4; s->ac = b; s->ad = 7;
                s->aop = 0; s->abias = 0; s->ascale = 0; s->aclamp = 1; s->areg = 0;
                break;
            case 4:
                s->swapRas = 0x1d;
                s->ca = a; s->cb = c; s->cc = 0xe; s->cd = 0xf;
                s->cop = 0; s->cbias = 0; s->cscale = 0; s->cclamp = 1; s->creg = 0;
                s->aa = 7; s->ab = 7; s->ac = 7; s->ad = b;
                s->aop = 0; s->abias = 0; s->ascale = 0; s->aclamp = 1; s->areg = 0;
                break;
            case 5:
                s->ca = 0xf; s->cb = 0xf; s->cc = 0xf; s->cd = c;
                s->cop = 0; s->cbias = 0; s->cscale = 0; s->cclamp = 1; s->creg = 0;
                s->swapTex = 0x1d;
                s->aa = 7; s->ab = 7; s->ac = 7; s->ad = 6;
                s->aop = 0; s->abias = 0; s->ascale = 0; s->aclamp = 1; s->areg = 0;
                break;
            case 7:
                s->ca = a; s->cb = 0xf; s->cc = c; s->cd = 0xf;
                s->cop = 0; s->cbias = 0; s->cscale = 0; s->cclamp = 1; s->creg = 0;
                s->aa = 7; s->ab = 4; s->ac = b; s->ad = 7;
                s->aop = 0; s->abias = 0; s->ascale = 0; s->aclamp = 1; s->areg = 0;
                break;
            }
            n++;
            ok++;
            k++;
            s++;
            e++;
            a = 0;
            b = 0;
        }
    }
    s->coord = 0xff; s->map = 0xff; s->color = 4;
    s->gen.type = k; s->gen.src = 1; s->gen.mtx = 4;
    s->swapRas = 0; s->ca = 0xf; s->cb = 0xf; s->cc = 0xf; s->cd = 0; s->cop = 0; s->cbias = 0; s->cscale = 0; s->cclamp = 1; s->creg = 0; s->swapTex = 0x1c; s->aa = 7; s->ab = 0; s->ac = 6; s->ad = 7; s->aop = 0; s->abias = 0; s->ascale = 0; s->aclamp = 1; s->areg = 0;
    n++; o->nStages = n; o->nChans = k; o->nTex = 1;
    o->dlSize0 = gGfxContext->f34; o->dlSize1 = d;
    TevMaterial__BuildDisplayList(o);
    return o;
}
