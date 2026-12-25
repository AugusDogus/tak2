#include "port/types.h"
// TEV stage record (0x70 bytes): order, texgen, colour/alpha combiner settings, swap.
struct TevStage {
    S32 coord, map, color;               // +0x00 tev order
    S32 genType, genSrc, genMtx;         // +0x0c texcoord gen
    unsigned char genNorm;               // +0x18
    S32 genPost;                         // +0x1c
    S32 ca, cb, cc, cd;                  // +0x20 colour inputs
    S32 cop, cbias, cscale;              // +0x30
    unsigned char cclamp;                // +0x3c
    S32 creg;                            // +0x40
    S32 aa, ab, ac, ad;                  // +0x44 alpha inputs
    S32 aop, abias, ascale;              // +0x54
    unsigned char aclamp;                // +0x60
    S32 areg;                            // +0x64
    S32 swapRas, swapTex;                // +0x68
};
struct TevState {
    char dl[0x400];                      // +0x000 display list
    char pad400[8];
    unsigned char nStages;               // +0x408
    unsigned char nChans;                // +0x409
    unsigned char nTex;                  // +0x40a
    TevStage st[16];                     // +0x40c
    S32 dlSize0;                         // +0xb0c
    S32 dlSize1;                         // +0xb10
    S32 dlSize;                          // +0xb14
};
// TEV state defaults: one stage, all 16 stage records reset.
extern "C" void TevMaterial__InitDefaults(TevState* t)
{
    t->nTex = 0;
    t->nStages = 1;
    t->nChans = 0;
    TevStage* s = t->st;
    for (int i = 0; i < 16; i++) {
        s->coord = 0xff; s->map = 0xff; s->color = 0xff;
        s->genType = 0; s->genSrc = 1; s->genMtx = 4; s->genNorm = 0; s->genPost = 0x7d;
        s->ca = 0xf; s->cb = 0xf; s->cc = 0xf; s->cd = 0xa;
        s->cop = 0; s->cbias = 0; s->cscale = 0; s->cclamp = 1; s->creg = 0;
        s->aa = 7; s->ab = 7; s->ac = 7; s->ad = 5;
        s->aop = 0; s->abias = 0; s->ascale = 0; s->aclamp = 1; s->areg = 0;
        s->swapRas = 0; s->swapTex = 0;
        s++;
    }
    t->dlSize0 = 0;
    t->dlSize1 = 0;
    t->dlSize = 0;
}
