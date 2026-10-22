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
extern GP(char) lbl_804058E4;               // owner with a mutex at +0x5c
extern GP(DLWriter) lbl_80406308;           // current display-list writer
void fn_8019DD60(char*);                 // lock mutex
void fn_8019DE3C(char*);                 // unlock mutex
void fn_80324848(DLWriter*, void*, int); // begin display list
void fn_803249B4(void (*)(void));        // set overflow callback
void fn_802BC948(void);                  // overflow callback
void fn_8032664C(int, int, int, int, int, int, int);   // tev order (stage pair)
void fn_803255D8(int, int, int, unsigned char, int);   // texcoord gen
void fn_8032648C(int, int, int, int, int);             // tev swap (stage pair)
void fn_80325FCC(int, int, int, int, int, int, int, int, unsigned char, int);   // colour combiner
void fn_80326218(int, int, int, int, int, int, int, int, unsigned char, int, int, int); // alpha combiner
void fn_80325B98(unsigned char, unsigned char, unsigned char);  // stage/channel/texgen counts
void fn_8032488C(void);                  // end of state
void fn_80324860(void);                  // end display list
}
// Compile the TEV state into its display list (+0); dlSize = bytes written.
extern "C" void fn_802BC950(TevState* t)
{
    fn_8019DD60(lbl_804058E4 + 0x5c);
    DLWriter w;
    fn_80324848(&w, t, 0x400);
    lbl_80406308 = &w;
    fn_803249B4(fn_802BC948);
    TevStage* s = t->st;
    TevStage* n = t->st + 1;
    for (int i = 0; i < t->nStages; i++) {
        int odd = i & 1;
        if (!odd) fn_8032664C(i, s->coord, s->map, s->color, n->coord, n->map, n->color);
        if (i <= 7) fn_803255D8(s->genType, s->genSrc, s->genMtx, s->genNorm, s->genPost);
        if (!odd) fn_8032648C(i, s->swapRas, s->swapTex, n->swapRas, n->swapTex);
        fn_80325FCC(i, s->ca, s->cb, s->cc, s->cd, s->cop, s->cbias, s->cscale, s->cclamp, s->creg);
        fn_80326218(i, s->aa, s->ab, s->ac, s->ad, s->aop, s->abias, s->ascale, s->aclamp, s->areg, 0, 0);
        s++;
        n++;
    }
    fn_80325B98(t->nChans, t->nTex, t->nStages);
    fn_8032488C();
    fn_80324860();
    t->dlSize = lbl_80406308->end - lbl_80406308->start;
    fn_8019DE3C(lbl_804058E4 + 0x5c);
}
