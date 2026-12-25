#include "port/types.h"
struct RenderMode {                      // GXRenderModeObj
    S32 tvMode;
    U16 fbWidth, efbHeight, xfbHeight;   // +0x04
    char pad0a[0xf];
    U8 aa;                               // +0x19
    U8 sample[12][2];                    // +0x1a
    U8 vfilter[7];                       // +0x32
};
struct Gfx {
    S32 width;                           // +0x00
    S32 height;                          // +0x04
    char pad08[0x44 - 0x08];
    S32 fifoSize;                        // +0x44
    GP(char) fifoBuf;                    // +0x48
    GP(void) fifo;                       // +0x4c
    GP(RenderMode) mode;                 // +0x50
};
struct Renderer { char pad[0x3c]; S32 cullA, cullB; };
struct GXCol { U8 r, g, b, a; };
struct Node;
struct List {
    GP(Node) head; GP(Node) tail; S32 owns; S32 count;
    List() { head = tail = 0; owns = 1; count = 0; }
};
struct FrameLists {
    List a; List b; S32 x20;
    FrameLists() { x20 = 0; }
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
};
struct M4;
extern "C" {
extern Gfx gScreenWidth;
extern RenderMode GXNtsc480IntDf;          // NTSC
extern RenderMode GXPal528IntDf;          // PAL
extern RenderMode GXMpal480IntDf;          // MPAL
extern M4 lbl_803DA554;                  // screen mapping
extern GP(char) lbl_80406094[2];         // external frame buffers
extern GP(char) lbl_80406098;            // line buffer
extern U8 lbl_8040609C;                  // current external frame buffer
extern GP(char) lbl_80405860;            // current frame buffer
extern U16 lbl_8040609E;                 // draw sync token
extern GP(FrameLists) lbl_804060A4[2];   // swapped every frame
extern GP(FrameLists) lbl_8040586C;      // lists collecting for the next frame
extern GP(Renderer) gGfxContext;
void fn_802706B0(void);
unsigned VIGetTvFormat(void);
char* MemAlloc(int, int);             // aligned heap allocation
void DCInvalidateRange(void*, int);
void VIConfigure(RenderMode*);           // VIConfigure
void* GXInit(void*, int);
void GXSetPixelFmt(int, int);
void GXSetViewport(float, float, float, float, float, float);   // GXSetViewport
void GXSetScissor(int, int, int, int);    // GXSetScissor
void GXSetDispCopySrc(unsigned short, unsigned short, unsigned short, unsigned short);   // GXSetDispCopySrc
int GXSetDispCopyDst(unsigned short, unsigned short);   // GXSetDispCopyDst
void GXSetDispCopyYScale(float);                 // GXSetDispCopyYScale
void GXSetCopyFilter(unsigned char, unsigned char (*)[2], int, unsigned char*);   // GXSetCopyFilter
void GXSetCopyClamp(int);
void GXSetColorUpdate(int);
void GXSetZMode(int, int, int);         // GXSetZMode
void GXSetCullMode(int);
void GXSetCopyClear(GXCol, unsigned);       // GXSetCopyClear
void GXCopyDisp(char*, int);            // GXCopyDisp
void GXDrawDone(void);
void VISetBlack(int);
void VISetPreRetraceCallback(void (*)(void));        // VI retrace callback
void fn_802B3BD8(void);
void VIWaitForRetrace(void);
void GXCallDisplayList(int, int);
void fn_802B95F0(void);
void GXSetVtxAttrFmt(int, int, int, int, int);   // GXSetVtxAttrFmt
void GXSetTevOrder(int, int, int, int);    // GXSetTevOrder (stage, coord, map, colour)
void GXSetTexCoordScaleManually(int, int, int, int);    // per texgen
int Mtx44_Copy(M4*, const M4*);         // out-of-line copy of operator=
void DEMOSetGPHangMetric(int);
void GXSetDrawSyncCallback(void (*)(void));
void fn_802B3E98(void);
void GXSetDrawSync(unsigned short);        // GXSetDrawSync
void GXFlush(void);                  // GXFlush
void GXGetFifoPtrs(void*, GP(char)*, GP(char)*);   // GXGetFifoPtrs
void GXEnableBreakPt(char*);
void MemDebugStub(void*);
void GXResetOverflowCount(void);
}
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        Mtx44_Copy(this, &t);
    }
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetTranslate(float x, float y, float z)
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
    void SetScale(float x, float y, float z)
    {
        m[0][0] = x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = z; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void PostTranslate(float x, float y, float z)
    {
        PORT_TEMP0(M4, t);
        t.SetTranslate(x, y, z);
        Mul(*this, t);
    }
    void PostScale(float x, float y, float z)
    {
        PORT_TEMP0(M4, t);
        t.SetScale(x, y, z);
        Mul(*this, t);
    }
};
// GX and VI start-up: render mode by TV format, fifo and external frame buffer, viewport and copy
// set-up, black clear, vertex formats, screen-mapping matrix, per-frame lists.
extern "C" int gfxInitVideo(void)
{
    fn_802706B0();
    RenderMode* rm;
    switch (VIGetTvFormat()) {
    case 0:
        rm = &GXNtsc480IntDf;
        break;
    case 1:
        rm = &GXPal528IntDf;
        gScreenWidth.fifoSize -= 0xf000;
        break;
    case 2:
        rm = &GXMpal480IntDf;
        break;
    }
    gScreenWidth.mode = rm;
    gScreenWidth.width = rm->fbWidth;
    gScreenWidth.height = rm->xfbHeight;
    int xfbSize = ((rm->fbWidth + 15) & 0xfff0) * rm->xfbHeight * 2;
    gScreenWidth.fifoBuf = MemAlloc(gScreenWidth.fifoSize + xfbSize, 0x20);
    lbl_80406098 = MemAlloc(rm->fbWidth * 2, 0x20);
    DCInvalidateRange(gScreenWidth.fifoBuf, gScreenWidth.fifoSize + xfbSize);
    lbl_80406094[0] = gScreenWidth.fifoBuf + gScreenWidth.fifoSize;
    VIConfigure(rm);
    gScreenWidth.fifo = GXInit(gScreenWidth.fifoBuf, gScreenWidth.fifoSize);
    GXSetPixelFmt(0, 0);
    GXSetViewport(0.0f, 0.0f, (float)rm->fbWidth, (float)rm->xfbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, rm->fbWidth, rm->efbHeight);
    GXSetDispCopySrc(0, 0, rm->fbWidth, rm->efbHeight);
    GXSetDispCopyDst(rm->fbWidth, rm->xfbHeight);
    GXSetDispCopyYScale((float)rm->xfbHeight / (float)rm->efbHeight);
    GXSetCopyFilter(rm->aa, rm->sample, 1, rm->vfilter);
    GXSetCopyClamp(3);
    GXSetColorUpdate(1);
    GXSetZMode(1, 3, 1);
    GXSetCullMode(1);
    GXCol black;
    black.r = 0;
    black.g = 0;
    black.b = 0;
    black.a = 0xff;
    GXSetCopyClear(black, 0xffffff);
    GXCopyDisp(lbl_80406094[0], 1);
    GXCopyDisp(lbl_80406094[0], 0);
    GXDrawDone();
    DCInvalidateRange(lbl_80406094[0], xfbSize);
    lbl_8040609C = 0;
    lbl_80405860 = lbl_80406094[0];
    VISetBlack(0);
    VISetPreRetraceCallback(fn_802B3BD8);
    VIWaitForRetrace();
    GXCallDisplayList(gGfxContext->cullA, gGfxContext->cullB);
    fn_802B95F0();
    // formats 0 to 3: position, normal, colour, texture coordinates 0 to 7
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 10, 0, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    GXSetVtxAttrFmt(0, 14, 1, 4, 0);
    GXSetVtxAttrFmt(0, 15, 1, 4, 0);
    GXSetVtxAttrFmt(0, 16, 1, 4, 0);
    GXSetVtxAttrFmt(0, 17, 1, 4, 0);
    GXSetVtxAttrFmt(0, 18, 1, 4, 0);
    GXSetVtxAttrFmt(0, 19, 1, 4, 0);
    GXSetVtxAttrFmt(0, 20, 1, 4, 0);
    GXSetVtxAttrFmt(1, 9, 1, 4, 0);
    GXSetVtxAttrFmt(1, 10, 0, 1, 6);
    GXSetVtxAttrFmt(1, 11, 1, 5, 0);
    GXSetVtxAttrFmt(1, 13, 1, 4, 0);
    GXSetVtxAttrFmt(1, 14, 1, 4, 0);
    GXSetVtxAttrFmt(1, 15, 1, 4, 0);
    GXSetVtxAttrFmt(1, 16, 1, 4, 0);
    GXSetVtxAttrFmt(1, 17, 1, 4, 0);
    GXSetVtxAttrFmt(1, 18, 1, 4, 0);
    GXSetVtxAttrFmt(1, 19, 1, 4, 0);
    GXSetVtxAttrFmt(1, 20, 1, 4, 0);
    GXSetVtxAttrFmt(2, 9, 1, 4, 0);
    GXSetVtxAttrFmt(2, 10, 0, 4, 0);
    GXSetVtxAttrFmt(2, 11, 0, 0, 0);
    GXSetVtxAttrFmt(2, 13, 1, 4, 0);
    GXSetVtxAttrFmt(2, 14, 1, 4, 0);
    GXSetVtxAttrFmt(2, 15, 1, 4, 0);
    GXSetVtxAttrFmt(2, 16, 1, 4, 0);
    GXSetVtxAttrFmt(2, 17, 1, 4, 0);
    GXSetVtxAttrFmt(2, 18, 1, 4, 0);
    GXSetVtxAttrFmt(2, 19, 1, 4, 0);
    GXSetVtxAttrFmt(2, 20, 1, 4, 0);
    GXSetVtxAttrFmt(3, 9, 1, 4, 0);
    GXSetVtxAttrFmt(3, 10, 0, 1, 6);
    GXSetVtxAttrFmt(3, 11, 0, 0, 0);
    GXSetVtxAttrFmt(3, 13, 1, 4, 0);
    GXSetVtxAttrFmt(3, 14, 1, 4, 0);
    GXSetVtxAttrFmt(3, 15, 1, 4, 0);
    GXSetVtxAttrFmt(3, 16, 1, 4, 0);
    GXSetVtxAttrFmt(3, 17, 1, 4, 0);
    GXSetVtxAttrFmt(3, 18, 1, 4, 0);
    GXSetVtxAttrFmt(3, 19, 1, 4, 0);
    GXSetVtxAttrFmt(3, 20, 1, 4, 0);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOrder(1, 0xff, 0xff, 4);
    GXSetTevOrder(2, 0xff, 0xff, 4);
    GXSetTevOrder(3, 0xff, 0xff, 4);
    GXSetTevOrder(4, 0xff, 0xff, 4);
    GXSetTevOrder(5, 0xff, 0xff, 4);
    GXSetTevOrder(6, 0xff, 0xff, 4);
    GXSetTevOrder(7, 0xff, 0xff, 4);
    GXSetTevOrder(8, 0xff, 0xff, 0xff);
    GXSetTevOrder(9, 0xff, 0xff, 0xff);
    GXSetTevOrder(10, 0xff, 0xff, 0xff);
    GXSetTevOrder(11, 0xff, 0xff, 0xff);
    GXSetTevOrder(12, 0xff, 0xff, 0xff);
    GXSetTevOrder(13, 0xff, 0xff, 0xff);
    GXSetTevOrder(14, 0xff, 0xff, 0xff);
    GXSetTevOrder(15, 0xff, 0xff, 0xff);
    GXSetTexCoordScaleManually(0, 1, 1, 1);
    GXSetTexCoordScaleManually(1, 1, 1, 1);
    GXSetTexCoordScaleManually(2, 1, 1, 1);
    GXSetTexCoordScaleManually(3, 1, 1, 1);
    GXSetTexCoordScaleManually(4, 1, 1, 1);
    GXSetTexCoordScaleManually(5, 1, 1, 1);
    GXSetTexCoordScaleManually(6, 1, 1, 1);
    GXSetTexCoordScaleManually(7, 1, 1, 1);
    lbl_803DA554.SetIdentity();
    lbl_803DA554.PostTranslate(1.0f, -1.0f, 0.0f);
    lbl_803DA554.PostScale(0.5f, -0.5f, 1.0f);
    DEMOSetGPHangMetric(1);
    GXSetDrawSyncCallback(fn_802B3E98);
    lbl_8040609E = 0x8000;
    GXSetDrawSync(lbl_8040609E);
    GXFlush();
    GXFlush();
    PORT_TEMP0(GP(char), rd);
    PORT_TEMP0(GP(char), wr);
    GXGetFifoPtrs(gScreenWidth.fifo, &rd, &wr);
    GXEnableBreakPt(wr);
    lbl_804060A4[0] = new FrameLists;
    MemDebugStub(lbl_804060A4[0]);
    lbl_804060A4[1] = new FrameLists;
    MemDebugStub(lbl_804060A4[1]);
    lbl_8040586C = lbl_804060A4[0];
    GXResetOverflowCount();
    return 1;
}
