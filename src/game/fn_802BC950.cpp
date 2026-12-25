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
struct DLWriter { GP(char) start; S32 pos; GP(char) end; S32 pad; };
extern "C" {
extern GP(char) gGfxContext;               // owner with a mutex at +0x5c
extern GP(DLWriter) __GDCurrentDL;           // current display-list writer
void OSLockMutex(char*);                 // lock mutex
void OSUnlockMutex(char*);                 // unlock mutex
void GDInitGDLObj(DLWriter*, void*, int); // begin display list
void GDSetOverflowCallback(void (*)(void));        // set overflow callback
void fn_802BC948(void);                  // overflow callback
void GDSetTevOrder(int, int, int, int, int, int, int);   // tev order (stage pair)
void GDSetTexCoordGen(int, int, int, unsigned char, int);   // texcoord gen
void GDSetTevKonstantSel(int, int, int, int, int);             // tev swap (stage pair)
void GDSetTevColorCalc(int, int, int, int, int, int, int, int, unsigned char, int);   // colour combiner
void GDSetTevAlphaCalcAndSwap(int, int, int, int, int, int, int, int, unsigned char, int, int, int); // alpha combiner
void GDSetGenMode(unsigned char, unsigned char, unsigned char);  // stage/channel/texgen counts
void GDPadCurr32(void);                  // end of state
void GDFlushCurrToMem(void);                  // end display list
}
// Compile the TEV state into its display list (+0); dlSize = bytes written.
extern "C" void TevMaterial__BuildDisplayList(TevState* t)
{
    OSLockMutex(gGfxContext + 0x5c);
    DLWriter w;
    GDInitGDLObj(&w, t, 0x400);
    __GDCurrentDL = &w;
    GDSetOverflowCallback(fn_802BC948);
    TevStage* s = t->st;
    TevStage* n = t->st + 1;
    for (int i = 0; i < t->nStages; i++) {
        int odd = i & 1;
        if (!odd) GDSetTevOrder(i, s->coord, s->map, s->color, n->coord, n->map, n->color);
        if (i <= 7) GDSetTexCoordGen(s->genType, s->genSrc, s->genMtx, s->genNorm, s->genPost);
        if (!odd) GDSetTevKonstantSel(i, s->swapRas, s->swapTex, n->swapRas, n->swapTex);
        GDSetTevColorCalc(i, s->ca, s->cb, s->cc, s->cd, s->cop, s->cbias, s->cscale, s->cclamp, s->creg);
        GDSetTevAlphaCalcAndSwap(i, s->aa, s->ab, s->ac, s->ad, s->aop, s->abias, s->ascale, s->aclamp, s->areg, 0, 0);
        s++;
        n++;
    }
    GDSetGenMode(t->nChans, t->nTex, t->nStages);
    GDPadCurr32();
    GDFlushCurrToMem();
    t->dlSize = __GDCurrentDL->end - __GDCurrentDL->start;
    OSUnlockMutex(gGfxContext + 0x5c);
}
