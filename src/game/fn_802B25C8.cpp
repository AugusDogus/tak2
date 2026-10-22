#include "port/types.h"
// GX/VI start-up (DEMOInit-style): render mode by TV format, FIFO + external frame buffer,
// viewport/scissor/copy setup, black clear, vertex formats, screen-mapping matrix, two lists.
struct RenderMode {                      // GXRenderModeObj
    S32 viTVmode;
    U16 fbWidth;              // +0x4
    U16 efbHeight;            // +0x6
    U16 xfbHeight;            // +0x8
    char pad0a[0x19 - 0x0a];
    unsigned char aa;                    // +0x19
    unsigned char samplePattern[12][2];  // +0x1a
    unsigned char vfilter[7];            // +0x32
};
struct GfxGlobals {
    S32 fbWidth;                         // +0x00
    S32 xfbHeight;                       // +0x04
    char pad08[0x44 - 0x08];
    S32 fifoSize;                        // +0x44
    GP(char) fifoBuf;                       // +0x48
    GP(void) fifo;                          // +0x4c
    GP(RenderMode) rmode;                   // +0x50
};
struct Color { unsigned char r, g, b, a; };
struct List { S32 head, tail, owns, count; S32 head2, tail2, owns2, count2; S32 extra; };
extern "C" {
extern GfxGlobals lbl_803A9380;
extern RenderMode lbl_803AF3E0;          // NTSC
extern RenderMode lbl_803AF7DC;          // PAL
extern RenderMode lbl_803AF638;          // MPAL
extern const F32 lbl_803845D8[];       // 0.0
extern const F32 lbl_803845DC[];       // 1.0
extern const F32 lbl_803845E0[];       // -1.0
extern const F32 lbl_803845E4[];       // 0.5
extern const F32 lbl_803845E8[];       // -0.5
extern F32 lbl_803DA554[16];           // screen-mapping matrix
extern GP(char) lbl_80406094;               // external frame buffer
extern GP(char) lbl_80406098;               // line buffer (fbWidth * 2)
extern unsigned char lbl_8040609C;
extern GP(char) lbl_80405860;               // current frame buffer
extern U16 lbl_8040609E;
extern GP(List) lbl_804060A4;
extern GP(List) lbl_804060A8;
extern GP(List) lbl_8040586C;
extern GP(char) lbl_804058E4;               // renderer state
void fn_802706B0(void);
int VIGetTvFormat(void);
char* fn_801BA0CC(int, int);             // aligned heap allocation
void DCInvalidateRange(void*, int);
void fn_801A3790(RenderMode*);           // VIConfigure
void* GXInit(void*, int);
void fn_80323634(int, int);
void fn_80323BD8(float, float, float, float, float, float);   // GXSetViewport
void fn_80323C20(int, int, int, int);    // GXSetScissor
void fn_80320C3C(int, int, int, int);    // GXSetDispCopySrc
void fn_80320D34(int, int);              // GXSetDispCopyDst
void fn_80320F14(float);                 // GXSetDispCopyYScale
void fn_80321058(int, unsigned char (*)[2], int, unsigned char*);   // GXSetCopyFilter
void fn_80320EBC(int);
void fn_80323574(int);
void fn_803235CC(int, int, int);         // GXSetZMode
void fn_80320BA0(int);
void fn_80320FE0(Color, unsigned);       // GXSetCopyClear
void fn_80321274(char*, int);            // GXCopyDisp
void GXDrawDone(void);
void VISetBlack(int);
void fn_801A2AF0(void (*)(void));        // VI retrace callback
void fn_802B3BD8(void);
void VIWaitForRetrace(void);
void fn_80323820(int, int);
void fn_802B95F0(void);
void fn_8031F558(int, int, int, int, int);   // GXSetVtxAttrFmt
void fn_80323014(int, int, int, int);   // GXSetTevOrder (stage, coord, map, colour)
void fn_803223E8(int, int, int, int);   // per texgen
void fn_8000FBA0(F32*, F32*);        // copy 4x4 matrix
void fn_802B3C28(int);
int fn_803206FC(void (*)(void));
void fn_802B3E98(void);
void fn_80320474(int);
void fn_8032013C(void);
void fn_8031E88C(void*, GP(char)*, GP(char)*); // GXGetFifoPtrs  out a2=1 a3=1
void fn_8031E968(char*);
void fn_801BADE8(void);
void fn_8031EC88(void);
}
static inline List* NewList()
{
    List* l = (List*)operator new(0x24);
    l->tail = 0; l->head = 0; l->owns = 1; l->count = 0;
    l->tail2 = 0; l->head2 = 0; l->count2 = 0; l->owns2 = 1; l->extra = 0;
    return l;
}
extern "C" int fn_802B25C8(void)
{
    GfxGlobals* g = &lbl_803A9380;
    fn_802706B0();
    RenderMode* rm;
    switch (VIGetTvFormat()) {
    case 0: rm = &lbl_803AF3E0; break;
    case 1: rm = &lbl_803AF7DC; g->fifoSize = g->fifoSize - 0x10000 + 0x1000; break;
    case 2: rm = &lbl_803AF638; break;
    }
    g->rmode = rm;
    g->fbWidth = rm->fbWidth;
    g->xfbHeight = rm->xfbHeight;
    int xfbSize = ((rm->fbWidth + 15) & 0xfff0) * rm->xfbHeight * 2;
    g->fifoBuf = fn_801BA0CC(g->fifoSize + xfbSize, 0x20);
    lbl_80406098 = fn_801BA0CC(rm->fbWidth * 2, 0x20);
    DCInvalidateRange(g->fifoBuf, g->fifoSize + xfbSize);
    lbl_80406094 = g->fifoBuf + g->fifoSize;
    fn_801A3790(rm);
    g->fifo = GXInit(g->fifoBuf, g->fifoSize);
    fn_80323634(0, 0);
    float zero = lbl_803845D8[0];
    fn_80323BD8(zero, zero, (float)rm->fbWidth, (float)rm->xfbHeight, zero, lbl_803845DC[0]);
    fn_80323C20(0, 0, rm->fbWidth, rm->efbHeight);
    fn_80320C3C(0, 0, rm->fbWidth, rm->efbHeight);
    fn_80320D34(rm->fbWidth, rm->xfbHeight);
    fn_80320F14((float)rm->xfbHeight / (float)rm->efbHeight);
    fn_80321058(rm->aa, rm->samplePattern, 1, rm->vfilter);
    fn_80320EBC(3);
    fn_80323574(1);
    fn_803235CC(1, 3, 1);
    fn_80320BA0(1);
    Color black = { 0, 0, 0, 0xff };
    fn_80320FE0(black, 0xffffff);
    fn_80321274(lbl_80406094, 1);
    fn_80321274(lbl_80406094, 0);
    GXDrawDone();
    DCInvalidateRange(lbl_80406094, xfbSize);
    lbl_8040609C = 0;
    lbl_80405860 = lbl_80406094;
    VISetBlack(0);
    fn_801A2AF0(fn_802B3BD8);
    VIWaitForRetrace();
    fn_80323820(*(S32*)(lbl_804058E4 + 0x3c), *(S32*)(lbl_804058E4 + 0x40));
    fn_802B95F0();
    // vertex formats 0..3: attributes 9 (pos), 10 (normal), 11 (colour), 13..20 (tex coords)
    for (int f = 0; f < 4; f++) {
        fn_8031F558(f, 9, 1, 4, 0);
        if (f & 1) fn_8031F558(f, 10, 0, 1, 6);
        else fn_8031F558(f, 10, 0, 4, 0);
        if (f < 2) fn_8031F558(f, 11, 1, 5, 0);
        else fn_8031F558(f, 11, 0, 0, 0);
        for (int a = 13; a <= 20; a++) fn_8031F558(f, a, 1, 4, 0);
    }
    for (int s = 0; s < 16; s++) fn_80323014(s, 0xff, 0xff, s < 8 ? 4 : 0xff);
    for (int t = 0; t < 8; t++) fn_803223E8(t, 1, 1, 1);
    // screen mapping: identity, translate (1, -1, 0), then scale (0.5, -0.5, 1)
    float one = lbl_803845DC[0];
    F32* G = lbl_803DA554;
    float L[16];
    float M[16];
    int i;
    for (i = 0; i < 16; i++) G[i] = (i % 5 == 0) ? one : zero;
    for (i = 0; i < 16; i++) L[i] = (i % 5 == 0) ? one : zero;
    L[12] = one; L[13] = lbl_803845E0[0]; L[14] = zero;
    for (i = 0; i < 16; i++) M[i] = L[i];
    M[3] = zero; M[7] = zero; M[11] = zero; M[15] = one;
    fn_8000FBA0(G, M);
    for (i = 0; i < 16; i++) L[i] = zero;
    L[0] = lbl_803845E4[0]; L[5] = lbl_803845E8[0]; L[10] = one; L[15] = one;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 3; c++)
            M[r * 4 + c] = G[r * 4] * L[c] + G[r * 4 + 1] * L[4 + c] + G[r * 4 + 2] * L[8 + c] +
                           (r == 3 ? L[12 + c] : zero);
    M[3] = zero; M[7] = zero; M[11] = zero; M[15] = one;
    fn_8000FBA0(G, M);
    fn_802B3C28(1);
    fn_803206FC(fn_802B3E98);
    lbl_8040609E = 0x8000;
    fn_80320474(0x8000);
    fn_8032013C();
    fn_8032013C();
    char* rd;
    char* wr;
    fn_8031E88C(g->fifo, &rd, &wr);
    fn_8031E968(wr);
    lbl_804060A4 = NewList();
    fn_801BADE8();
    lbl_804060A8 = NewList();
    fn_801BADE8();
    lbl_8040586C = lbl_804060A4;
    fn_8031EC88();
    return 1;
}
