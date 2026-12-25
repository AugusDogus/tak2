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
extern Gfx lbl_803A9380;
extern RenderMode lbl_803AF3E0;          // NTSC
extern RenderMode lbl_803AF7DC;          // PAL
extern RenderMode lbl_803AF638;          // MPAL
extern M4 lbl_803DA554;                  // screen mapping
extern GP(char) lbl_80406094[2];         // external frame buffers
extern GP(char) lbl_80406098;            // line buffer
extern U8 lbl_8040609C;                  // current external frame buffer
extern GP(char) lbl_80405860;            // current frame buffer
extern U16 lbl_8040609E;                 // draw sync token
extern GP(FrameLists) lbl_804060A4[2];   // swapped every frame
extern GP(FrameLists) lbl_8040586C;      // lists collecting for the next frame
extern GP(Renderer) lbl_804058E4;
void fn_802706B0(void);
unsigned VIGetTvFormat(void);
char* fn_801BA0CC(int, int);             // aligned heap allocation
void DCInvalidateRange(void*, int);
void fn_801A3790(RenderMode*);           // VIConfigure
void* GXInit(void*, int);
void fn_80323634(int, int);
void fn_80323BD8(float, float, float, float, float, float);   // GXSetViewport
void fn_80323C20(int, int, int, int);    // GXSetScissor
void fn_80320C3C(unsigned short, unsigned short, unsigned short, unsigned short);   // GXSetDispCopySrc
int fn_80320D34(unsigned short, unsigned short);   // GXSetDispCopyDst
void fn_80320F14(float);                 // GXSetDispCopyYScale
void fn_80321058(unsigned char, unsigned char (*)[2], int, unsigned char*);   // GXSetCopyFilter
void fn_80320EBC(int);
void fn_80323574(int);
void fn_803235CC(int, int, int);         // GXSetZMode
void fn_80320BA0(int);
void fn_80320FE0(GXCol, unsigned);       // GXSetCopyClear
void fn_80321274(char*, int);            // GXCopyDisp
void GXDrawDone(void);
void VISetBlack(int);
void fn_801A2AF0(void (*)(void));        // VI retrace callback
void fn_802B3BD8(void);
void VIWaitForRetrace(void);
void fn_80323820(int, int);
void fn_802B95F0(void);
void fn_8031F558(int, int, int, int, int);   // GXSetVtxAttrFmt
void fn_80323014(int, int, int, int);    // GXSetTevOrder (stage, coord, map, colour)
void fn_803223E8(int, int, int, int);    // per texgen
int fn_8000FBA0(M4*, const M4*);         // out-of-line copy of operator=
void fn_802B3C28(int);
void fn_803206FC(void (*)(void));
void fn_802B3E98(void);
void fn_80320474(unsigned short);        // GXSetDrawSync
void fn_8032013C(void);                  // GXFlush
void fn_8031E88C(void*, GP(char)*, GP(char)*);   // GXGetFifoPtrs
void fn_8031E968(char*);
void fn_801BADE8(void*);
void fn_8031EC88(void);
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
        fn_8000FBA0(this, &t);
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
extern "C" int fn_802B25C8(void)
{
    fn_802706B0();
    RenderMode* rm;
    switch (VIGetTvFormat()) {
    case 0:
        rm = &lbl_803AF3E0;
        break;
    case 1:
        rm = &lbl_803AF7DC;
        lbl_803A9380.fifoSize -= 0xf000;
        break;
    case 2:
        rm = &lbl_803AF638;
        break;
    }
    lbl_803A9380.mode = rm;
    lbl_803A9380.width = rm->fbWidth;
    lbl_803A9380.height = rm->xfbHeight;
    int xfbSize = ((rm->fbWidth + 15) & 0xfff0) * rm->xfbHeight * 2;
    lbl_803A9380.fifoBuf = fn_801BA0CC(lbl_803A9380.fifoSize + xfbSize, 0x20);
    lbl_80406098 = fn_801BA0CC(rm->fbWidth * 2, 0x20);
    DCInvalidateRange(lbl_803A9380.fifoBuf, lbl_803A9380.fifoSize + xfbSize);
    lbl_80406094[0] = lbl_803A9380.fifoBuf + lbl_803A9380.fifoSize;
    fn_801A3790(rm);
    lbl_803A9380.fifo = GXInit(lbl_803A9380.fifoBuf, lbl_803A9380.fifoSize);
    fn_80323634(0, 0);
    fn_80323BD8(0.0f, 0.0f, (float)rm->fbWidth, (float)rm->xfbHeight, 0.0f, 1.0f);
    fn_80323C20(0, 0, rm->fbWidth, rm->efbHeight);
    fn_80320C3C(0, 0, rm->fbWidth, rm->efbHeight);
    fn_80320D34(rm->fbWidth, rm->xfbHeight);
    fn_80320F14((float)rm->xfbHeight / (float)rm->efbHeight);
    fn_80321058(rm->aa, rm->sample, 1, rm->vfilter);
    fn_80320EBC(3);
    fn_80323574(1);
    fn_803235CC(1, 3, 1);
    fn_80320BA0(1);
    GXCol black;
    black.r = 0;
    black.g = 0;
    black.b = 0;
    black.a = 0xff;
    fn_80320FE0(black, 0xffffff);
    fn_80321274(lbl_80406094[0], 1);
    fn_80321274(lbl_80406094[0], 0);
    GXDrawDone();
    DCInvalidateRange(lbl_80406094[0], xfbSize);
    lbl_8040609C = 0;
    lbl_80405860 = lbl_80406094[0];
    VISetBlack(0);
    fn_801A2AF0(fn_802B3BD8);
    VIWaitForRetrace();
    fn_80323820(lbl_804058E4->cullA, lbl_804058E4->cullB);
    fn_802B95F0();
    // formats 0 to 3: position, normal, colour, texture coordinates 0 to 7
    fn_8031F558(0, 9, 1, 4, 0);
    fn_8031F558(0, 10, 0, 4, 0);
    fn_8031F558(0, 11, 1, 5, 0);
    fn_8031F558(0, 13, 1, 4, 0);
    fn_8031F558(0, 14, 1, 4, 0);
    fn_8031F558(0, 15, 1, 4, 0);
    fn_8031F558(0, 16, 1, 4, 0);
    fn_8031F558(0, 17, 1, 4, 0);
    fn_8031F558(0, 18, 1, 4, 0);
    fn_8031F558(0, 19, 1, 4, 0);
    fn_8031F558(0, 20, 1, 4, 0);
    fn_8031F558(1, 9, 1, 4, 0);
    fn_8031F558(1, 10, 0, 1, 6);
    fn_8031F558(1, 11, 1, 5, 0);
    fn_8031F558(1, 13, 1, 4, 0);
    fn_8031F558(1, 14, 1, 4, 0);
    fn_8031F558(1, 15, 1, 4, 0);
    fn_8031F558(1, 16, 1, 4, 0);
    fn_8031F558(1, 17, 1, 4, 0);
    fn_8031F558(1, 18, 1, 4, 0);
    fn_8031F558(1, 19, 1, 4, 0);
    fn_8031F558(1, 20, 1, 4, 0);
    fn_8031F558(2, 9, 1, 4, 0);
    fn_8031F558(2, 10, 0, 4, 0);
    fn_8031F558(2, 11, 0, 0, 0);
    fn_8031F558(2, 13, 1, 4, 0);
    fn_8031F558(2, 14, 1, 4, 0);
    fn_8031F558(2, 15, 1, 4, 0);
    fn_8031F558(2, 16, 1, 4, 0);
    fn_8031F558(2, 17, 1, 4, 0);
    fn_8031F558(2, 18, 1, 4, 0);
    fn_8031F558(2, 19, 1, 4, 0);
    fn_8031F558(2, 20, 1, 4, 0);
    fn_8031F558(3, 9, 1, 4, 0);
    fn_8031F558(3, 10, 0, 1, 6);
    fn_8031F558(3, 11, 0, 0, 0);
    fn_8031F558(3, 13, 1, 4, 0);
    fn_8031F558(3, 14, 1, 4, 0);
    fn_8031F558(3, 15, 1, 4, 0);
    fn_8031F558(3, 16, 1, 4, 0);
    fn_8031F558(3, 17, 1, 4, 0);
    fn_8031F558(3, 18, 1, 4, 0);
    fn_8031F558(3, 19, 1, 4, 0);
    fn_8031F558(3, 20, 1, 4, 0);
    fn_80323014(0, 0xff, 0xff, 4);
    fn_80323014(1, 0xff, 0xff, 4);
    fn_80323014(2, 0xff, 0xff, 4);
    fn_80323014(3, 0xff, 0xff, 4);
    fn_80323014(4, 0xff, 0xff, 4);
    fn_80323014(5, 0xff, 0xff, 4);
    fn_80323014(6, 0xff, 0xff, 4);
    fn_80323014(7, 0xff, 0xff, 4);
    fn_80323014(8, 0xff, 0xff, 0xff);
    fn_80323014(9, 0xff, 0xff, 0xff);
    fn_80323014(10, 0xff, 0xff, 0xff);
    fn_80323014(11, 0xff, 0xff, 0xff);
    fn_80323014(12, 0xff, 0xff, 0xff);
    fn_80323014(13, 0xff, 0xff, 0xff);
    fn_80323014(14, 0xff, 0xff, 0xff);
    fn_80323014(15, 0xff, 0xff, 0xff);
    fn_803223E8(0, 1, 1, 1);
    fn_803223E8(1, 1, 1, 1);
    fn_803223E8(2, 1, 1, 1);
    fn_803223E8(3, 1, 1, 1);
    fn_803223E8(4, 1, 1, 1);
    fn_803223E8(5, 1, 1, 1);
    fn_803223E8(6, 1, 1, 1);
    fn_803223E8(7, 1, 1, 1);
    lbl_803DA554.SetIdentity();
    lbl_803DA554.PostTranslate(1.0f, -1.0f, 0.0f);
    lbl_803DA554.PostScale(0.5f, -0.5f, 1.0f);
    fn_802B3C28(1);
    fn_803206FC(fn_802B3E98);
    lbl_8040609E = 0x8000;
    fn_80320474(lbl_8040609E);
    fn_8032013C();
    fn_8032013C();
    PORT_TEMP0(GP(char), rd);
    PORT_TEMP0(GP(char), wr);
    fn_8031E88C(lbl_803A9380.fifo, &rd, &wr);
    fn_8031E968(wr);
    lbl_804060A4[0] = new FrameLists;
    fn_801BADE8(lbl_804060A4[0]);
    lbl_804060A4[1] = new FrameLists;
    fn_801BADE8(lbl_804060A4[1]);
    lbl_8040586C = lbl_804060A4[0];
    fn_8031EC88();
    return 1;
}
