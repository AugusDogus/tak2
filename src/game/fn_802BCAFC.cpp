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
struct DLWriter { GP(char) start; S32 pad; GP(char) cur; S32 pad2; };
struct Render {
    S32 w0, w4, w8, wc, w10;
    GP(TevState) tev0;                      // +0x14
    GP(TevState) tev1;                      // +0x18
    F32 f1c;                           // +0x1c
    S32 w20, w24, w28;
    unsigned char b2c, b2d, b2e, b2f;
    S32 w30, w34, w38;
    GP(char) dl;                            // +0x3c sub display lists
    S32 len0;                            // +0x40
    GP(char) dl1; S32 len1;                 // +0x44
    GP(char) dl2; S32 len2;                 // +0x4c
    GP(char) dl3; S32 len3;                 // +0x54
    char mutex[0x18];                    // +0x5c
};
extern "C" {
extern const F32 lbl_803849A4[];
extern GP(Render) lbl_804058E4;
extern GP(DLWriter) lbl_80406308;
void fn_8019DD28(char*);                 // init mutex
void fn_801BBAA8(int);                   // set allocation alignment
TevState* fn_802BBDE4(void*);            // TEV state ctor
void fn_802BC950(TevState*);             // compile TEV state
void fn_80324848(DLWriter*, void*, int); // begin display list
void fn_803249B4(void (*)(void));        // set overflow callback
void fn_802BC948(void);
void fn_803275DC(int, int, int, int, int, int, int, int, int);
void fn_80325A0C(int);
void fn_8032488C(void);                  // end of state
void fn_80324860(void);                  // end display list
}
static inline int DLSize() { return lbl_80406308->cur - lbl_80406308->start; }
// Renderer state ctor: two TEV setups compiled to display lists, then four small display lists
// (pointer/length pairs at +0x3c..+0x58).
extern "C" Render* fn_802BCAFC(Render* r)
{
    r->w4 = 0; r->w0 = 0; r->w8 = 1; r->wc = 0;
    lbl_804058E4 = r;
    fn_8019DD28(r->mutex);
    r->w10 = 0; r->w34 = 0; r->w38 = 0; r->w20 = 0; r->w24 = 0;
    r->b2c = 0; r->b2d = 0; r->b2e = 0; r->b2f = 0;
    r->f1c = lbl_803849A4[0];
    r->w28 = -1; r->w30 = -1;

    fn_801BBAA8(0x20);
    r->tev0 = fn_802BBDE4(operator new(0xb18));
    r->tev0->nTex = 0; r->tev0->nStages = 1; r->tev0->nChans = 1;
    TevStage* s = r->tev0->st;
    s->coord = 0; s->map = 0; s->color = 0xff;
    s->genType = 0; s->genSrc = 0; s->genMtx = 0;
    s->ca = 0xf; s->cb = 0xf; s->cc = 0xf; s->cd = 8;
    s->cop = 0; s->cbias = 0; s->cscale = 0; s->cclamp = 1; s->creg = 0;
    s->aa = 7; s->ab = 7; s->ac = 7; s->ad = 4;
    s->aop = 0; s->abias = 0; s->ascale = 0; s->aclamp = 1; s->areg = 0;
    fn_802BC950(r->tev0);

    fn_801BBAA8(0x20);
    r->tev1 = fn_802BBDE4(operator new(0xb18));
    r->tev1->nTex = 1; r->tev1->nStages = 1; r->tev1->nChans = 0;
    s = r->tev1->st;
    s->ca = 0xf; s->cb = 0xf; s->cc = 0xf; s->cd = 6;
    s->cop = 0; s->cbias = 0; s->cscale = 0; s->cclamp = 1; s->creg = 0;
    s->aa = 7; s->ab = 7; s->ac = 7; s->ad = 3;
    s->aop = 0; s->abias = 0; s->ascale = 0; s->aclamp = 1; s->areg = 0;
    fn_802BC950(r->tev1);

    r->dl = new char[0xa0];
    DLWriter w;
    fn_80324848(&w, r->dl, 0x400);
    lbl_80406308 = &w;
    fn_803249B4(fn_802BC948);
    int prev = DLSize();
    fn_803275DC(0, 0x1e, 0x3c, 0x3c, 0x3c, 0x3c, 0x3c, 0x3c, 0x3c);
    fn_8032488C();
    r->len0 = DLSize() - prev;
    {
        char* c = lbl_80406308->cur;
        prev = (int)lbl_80406308->start;   // the original keeps start in prev's register
        r->dl1 = c;
        prev = (int)c - prev;
    }
    fn_80325A0C(1);
    fn_8032488C();
    r->len1 = DLSize() - prev;
    {
        char* c = lbl_80406308->cur;
        prev = (int)lbl_80406308->start;   // the original keeps start in prev's register
        r->dl2 = c;
        prev = (int)c - prev;
    }
    fn_80325A0C(2);
    fn_8032488C();
    r->len2 = DLSize() - prev;
    {
        char* c = lbl_80406308->cur;
        prev = (int)lbl_80406308->start;   // the original keeps start in prev's register
        r->dl3 = c;
        prev = (int)c - prev;
    }
    fn_80325A0C(0);
    fn_8032488C();
    r->len3 = DLSize() - prev;
    fn_80324860();
    return r;
}
