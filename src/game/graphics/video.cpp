// Start of the graphics hardware, begin and end of a frame with the check for a hung GPU, the full screen blur, clearing,
// and the setters of the default view and fog.
#define OWNS_802B18E0
#include "game/functions.h"
#include "game/engine.h"
#include "game/gfx.h"
#include "game/offset.h"
#include "math/color.h"

// GXRenderModeObj of the graphics library.
struct _GXRenderModeObj {
    S32 tvMode;
    U16 fbWidth, efbHeight, xfbHeight;   // 0x04
    U16 xOrigin, yOrigin, width, height; // 0x0A, on the screen
    S32 xfbMode;                 // 0x14
    U8 fieldRendering;           // 0x18
    U8 antialias;                // 0x19
    U8 samplePattern[12][2];     // 0x1A
    U8 vfilter[7];               // 0x32
};
OFFSET_CHECK(_GXRenderModeObj, vfilter, 0x32);

// Engine settings for drawing, up to the members used here.
struct RenderSettings {
    char unk_00[0x10];
    S32 alwaysClear;             // 0x10, Gfx__Clear always clears the colour
    char unk_14[0x4C];
    U8 frameRetraces;            // 0x60, least number of retraces per frame, 0: do not wait
};
OFFSET_CHECK(RenderSettings, frameRetraces, 0x60);

// Constants of the graphics library.
enum {
    GX_CULL_FRONT = 1,
    GX_LEQUAL = 3,
    GX_CLAMP_TOP_BOTTOM = 3,
    GX_MAX_Z24 = 0xFFFFFF
};
enum { GX_VA_POS = 9, GX_VA_NRM = 10, GX_VA_CLR0 = 11, GX_VA_TEX0 = 13 };
enum { GX_POS_XYZ = 1, GX_NRM_XYZ = 0, GX_CLR_RGB = 0, GX_CLR_RGBA = 1, GX_TEX_ST = 1 };
enum { GX_S8 = 1, GX_F32 = 4, GX_RGB565 = 0, GX_RGBA8 = 5 };
enum { GX_TEXCOORD_NULL = 0xFF, GX_TEXMAP_NULL = 0xFF, GX_COLOR0A0 = 4, GX_COLOR_NULL = 0xFF };
enum { GX_PERF0_NONE = 0x23, GX_PERF1_NONE = 0x16 };
enum { VI_NTSC = 0, VI_PAL = 1, VI_MPAL = 2 };

enum { kDrawQuads = 5 };                 // primitive of VertexStream__Draw
enum { kHangRetraces = 360 };            // the GPU counts as hung after 6 seconds at 60 Hz

// Flags of Gfx__Clear.
enum ClearFlag {
    kClear_Color = 1,
    kClear_Depth = 2
};

// Values of lbl_803A93DC.
enum {
    kGfxStopped = 0x12345678,
    kGfxRunning = 0x87654321
};

// Registers of the processor interface; what is written to the pipe goes to the fifo.
struct HardwareRegisters {
    char unk_0000[0x8000];
    union {
        U8 u8;
        U16 u16;
        U32 u32;
    } pipe;
};
#define GX_PIPE (((volatile HardwareRegisters*)0xCC000000)->pipe)

extern "C" {
extern RenderSettings lbl_803D6BE0;
extern _GXRenderModeObj GXNtsc480IntDf, GXPal528IntDf, GXMpal480IntDf;

extern U32 lbl_803A93DC[];               // kGfxRunning or kGfxStopped
extern Mtx44 lbl_803DA554;               // from -1..1 to texture coordinates, for environment maps
extern Vec3f lbl_803DA594[4];            // corners of the blur quad
extern Vec2f lbl_803DA5C4[4];            // and their texture coordinates
extern S32 lbl_8040585C;                 // call fn_802B39F0 at the end of the frame
extern char* lbl_80405860;               // frame buffer to show from the next retrace on
extern volatile U32 lbl_80405864;        // counts the retraces
extern FrameMemory* lbl_80405868;        // of the frame that the GPU draws
extern S16 lbl_80405870;                 // last draw sync token
extern U32 lbl_8040588C;                 // frames since the fifo overflows were reported
extern char* lbl_80406094[2];            // external frame buffers; only the first is allocated
extern char* lbl_80406098;               // target of copies that only clear
extern U8 lbl_8040609C;                  // current external frame buffer
extern U16 lbl_8040609E;                 // draw sync token that the end of the frame waits for
extern volatile U32 lbl_804060A0;        // retraces since the last frame
extern FrameMemory* lbl_804060A4[2];     // swapped every frame

unsigned VIGetTvFormat();
void VISetBlack(int);
void VISetNextFrameBuffer(void*);
void VIFlush();
void VIWaitForRetrace();
void DCInvalidateRange(void*, int);
void DCFlushRange(void*, int);
void* GXInit(void*, int);
void GXDrawDone();
void GXSetDispCopyDst_void(unsigned short, unsigned short) asm("GXSetDispCopyDst");    // Gfx__Clear needs it without a result
int OSReport(const char*, ...);

unsigned Gfx__PackColor(const Color* color);
void TextureStageState__SetupStage(int stage, int enabled, int texture, int tevMode, int wrapS, int wrapT, int filter);
void RenderState__Change(int id, int value);
void RenderState__Reset();
void TextureStageState__SelectStage(int stage);
void fn_802B39F0();
void fn_802B39F4();
void Gfx__RetraceCallback();
void DEMOSetGPHangMetric(int on);
void Gfx__ReportGpHang();
void Gfx__DrawSyncCallback(S16 token);
}

static inline void SetTexCoordFormats(int format)
{
    GXSetVtxAttrFmt(format, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(format, GX_VA_TEX0 + 1, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(format, GX_VA_TEX0 + 2, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(format, GX_VA_TEX0 + 3, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(format, GX_VA_TEX0 + 4, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(format, GX_VA_TEX0 + 5, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(format, GX_VA_TEX0 + 6, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(format, GX_VA_TEX0 + 7, GX_TEX_ST, GX_F32, 0);
}

static inline FrameMemory* NewFrameMemory()
{
    FrameMemory* memory = new FrameMemory;
    memory->current = 0;
    return memory;
}

// Starts the video output and the GPU: render mode for the TV format, fifo and frame buffer in one block, a black screen,
// vertex formats, TEV stages, and the memory of the frames.
extern "C" int gfxInitVideo()
{
    fn_802706B0();
    _GXRenderModeObj* mode;
    switch (VIGetTvFormat()) {
    case VI_NTSC:
        mode = &GXNtsc480IntDf;
        break;
    case VI_PAL:
        mode = &GXPal528IntDf;
        gScreenWidth.fifoSize -= 0xF000;     // for the larger frame buffer
        break;
    case VI_MPAL:
        mode = &GXMpal480IntDf;
        break;
    }
    gScreenWidth.mode = mode;
    gScreenWidth.width = mode->fbWidth;
    gScreenWidth.height = mode->xfbHeight;
    int xfbSize = ((mode->fbWidth + 15) & 0xFFF0) * mode->xfbHeight * 2;
    gScreenWidth.fifoBuffer = (char*)MemAlloc(gScreenWidth.fifoSize + xfbSize, 32);
    lbl_80406098 = (char*)MemAlloc(mode->fbWidth * 2, 32);
    DCInvalidateRange(gScreenWidth.fifoBuffer, gScreenWidth.fifoSize + xfbSize);
    lbl_80406094[0] = gScreenWidth.fifoBuffer + gScreenWidth.fifoSize;
    VIConfigure(mode);
    gScreenWidth.fifo = (_GXFifoObj*)GXInit(gScreenWidth.fifoBuffer, gScreenWidth.fifoSize);
    GXSetPixelFmt(0, 0);
    GXSetViewport(0.0f, 0.0f, (float)mode->fbWidth, (float)mode->xfbHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, mode->fbWidth, mode->efbHeight);
    GXSetDispCopySrc(0, 0, mode->fbWidth, mode->efbHeight);
    GXSetDispCopyDst(mode->fbWidth, mode->xfbHeight);
    GXSetDispCopyYScale((float)mode->xfbHeight / (float)mode->efbHeight);
    GXSetCopyFilter(mode->antialias, (unsigned)mode->samplePattern, 1, mode->vfilter);
    GXSetCopyClamp(GX_CLAMP_TOP_BOTTOM);
    GXSetColorUpdate(1);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetCullMode(GX_CULL_FRONT);
    Color black;
    black.r = 0;
    black.g = 0;
    black.b = 0;
    black.a = 0xFF;
    GXSetCopyClear(black, GX_MAX_Z24);
    GXCopyDisp(lbl_80406094[0], 1);
    GXCopyDisp(lbl_80406094[0], 0);
    GXDrawDone();
    DCInvalidateRange(lbl_80406094[0], xfbSize);
    lbl_8040609C = 0;
    lbl_80405860 = lbl_80406094[0];
    VISetBlack(0);
    VISetPreRetraceCallback((void*)Gfx__RetraceCallback);
    VIWaitForRetrace();
    GXCallDisplayList(gGfxContext->matrixList, gGfxContext->matrixListSize);
    MatrixStack__InitAll();

    // Vertex formats 0 and 2 have float normals, 1 and 3 have bytes; 2 and 3 have 16-bit colours.
    GXSetVtxAttrFmt(0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    SetTexCoordFormats(0);
    GXSetVtxAttrFmt(1, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(1, GX_VA_NRM, GX_NRM_XYZ, GX_S8, 6);
    GXSetVtxAttrFmt(1, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    SetTexCoordFormats(1);
    GXSetVtxAttrFmt(2, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(2, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(2, GX_VA_CLR0, GX_CLR_RGB, GX_RGB565, 0);
    SetTexCoordFormats(2);
    GXSetVtxAttrFmt(3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(3, GX_VA_NRM, GX_NRM_XYZ, GX_S8, 6);
    GXSetVtxAttrFmt(3, GX_VA_CLR0, GX_CLR_RGB, GX_RGB565, 0);
    SetTexCoordFormats(3);

    GXSetTevOrder(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOrder(1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOrder(2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOrder(3, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOrder(4, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOrder(5, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOrder(6, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOrder(7, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOrder(8, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(9, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(10, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(11, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(12, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(13, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(14, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(15, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);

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
    GXSetDrawSyncCallback((void*)Gfx__DrawSyncCallback);
    lbl_8040609E = 0x8000;
    GXSetDrawSync(lbl_8040609E);
    GXFlush();
    GXFlush();
    char* readPtr;
    char* writePtr;
    GXGetFifoPtrs(gScreenWidth.fifo, &readPtr, &writePtr);
    GXEnableBreakPt(writePtr);

    lbl_804060A4[0] = NewFrameMemory();
    MemDebugStub(lbl_804060A4[0]);
    lbl_804060A4[1] = NewFrameMemory();
    MemDebugStub(lbl_804060A4[1]);
    lbl_8040586C = lbl_804060A4[0];
    GXResetOverflowCount();
    return 1;
}

// Begins a frame.
extern "C" int Gfx__BeginFrame()
{
    fn_802B7870();
    gScreenWidth.frame++;
    GXInvalidateVtxCache();
    return 1;
}

static inline void FreeContents(FrameBlock* block) { MemFree(block->data); }
static inline void FreeContents(DeferredFrees* frees)
{
    for (int i = 0; i < frees->count; i++) MemFree(frees->items[i]);
}

// List::DeleteAll, with what the nodes hold.
template <class T> static inline void FreeAll(List<T>& list)
{
    while (list.head) {
        T* node = list.head;
        list.head = node->next;
        if (list.tail == node) list.tail = node->prev;
        else node->next->prev = node->prev;
        if (list.owns) {
            if (node) {
                FreeContents(node);
                delete node;
            }
        } else {
            node->prev = 0;
            node->next = 0;
        }
        list.count--;
    }
}

static inline void CopyToFrameBuffer(_GXRenderModeObj* mode, int buffer)
{
    GXSetDispCopySrc(0, 0, mode->fbWidth, mode->efbHeight);
    GXSetDispCopyDst(mode->fbWidth, mode->xfbHeight);
    GXSetDispCopyYScale((float)mode->xfbHeight / (float)mode->efbHeight);
    GXSetCopyFilter(mode->antialias, (unsigned)mode->samplePattern, 1, mode->vfilter);
    // Written out because lbl_80406094[buffer] is folded to lbl_80406094[0].
    int offset = buffer * sizeof(char*);
    char* buffers = (char*)lbl_80406094;
    GXCopyDisp(*(char**)(buffers + offset), 0);
    GXFlush();
}

// Ends a frame: copies it to the external frame buffer, waits until the GPU has drawn the frame before it, frees that
// frame's memory and waits for the retraces the settings ask for. If the GPU hangs, its state is reported and the game stops.
// waitForThis: waits for this frame instead, and copies it after that.
extern "C" int gfxFifoHangCheck(int waitForThis)
{
    Profiler__Start(PROFILE_RENDER_ASYNC);
    _GXRenderModeObj* mode = gScreenWidth.mode;
    if (TextureMgr__GetFramebufferTextureId()) TextureMgr__CaptureFramebufferTexture();
    else TextureMgr__SetFramebufferCaptured(0);
    int buffer = 0;
    U16 token = (lbl_8040609E + 1) | 0x8000;
    GXFlush();
    GXSetDrawSync(token);
    GXFlush();
    GXFlush();
    char* readPtr;
    char* writePtr;
    GXGetFifoPtrs(gScreenWidth.fifo, &readPtr, &writePtr);
    if (!waitForThis) CopyToFrameBuffer(mode, buffer);
    else lbl_8040609E = token;
    unsigned start = lbl_80405864;
    while (GXReadDrawSync() != lbl_8040609E) {
        if (lbl_80405864 - start > kHangRetraces) {
            char* hangRead;
            char* hangWrite;
            GXGetFifoPtrs(gScreenWidth.fifo, &hangRead, &hangWrite);
            U8 overHigh;
            U8 underLow;
            U8 readIdle;
            U8 commandIdle;
            U8 breakpoint;
            GXGetGPStatus(&overHigh, &underLow, &readIdle, &commandIdle, &breakpoint);
            OSReport("Graphics FIFO hang at Read = 0x%08X, Write = 0x%08X\n", hangRead, hangWrite);
            OSReport("  OverHi = %d, Underlow = %d, ReadIdle = %d, CmdIdle = %d, Brkpt = %d\n", overHigh, underLow, readIdle,
                     commandIdle, breakpoint);
            Gfx__ReportGpHang();
            asm volatile (".long 1");    // an illegal instruction: stop here
        }
    }
    if (++lbl_8040588C > 30) {
        int overflows = GXGetOverflowCount();
        if (overflows) OSReport("Overflow count = %d\n", overflows);
        GXResetOverflowCount();
        lbl_8040588C = 0;
    }
    Profiler__Stop(PROFILE_RENDER_ASYNC);
    FrameMemory* drawn = lbl_80405868;
    if (drawn) {
        FreeAll(drawn->blocks);
        FreeAll(drawn->frees);
        drawn->current = 0;
    }
    Profiler__Start(PROFILE_VSYNC);
    if (lbl_803D6BE0.frameRetraces) {
        do VIWaitForRetrace(); while (lbl_804060A0 < lbl_803D6BE0.frameRetraces);
        lbl_804060A0 = 0;
    }
    Profiler__Stop(PROFILE_VSYNC);
    if (waitForThis) CopyToFrameBuffer(mode, buffer);
    FrameMemory* built = lbl_8040586C;
    FrameMemory* next = lbl_804060A4[0];
    lbl_80405868 = built;
    if (built == next) next = lbl_804060A4[1];
    lbl_8040586C = next;
    if (lbl_8040585C) {
        fn_802B39F0();
        lbl_8040585C = 0;
    }
    if (waitForThis) buffer ^= 1;
    lbl_8040609C = buffer;
    lbl_8040609E = token;
    if (!waitForThis) GXEnableBreakPt(writePtr);
    return 1;
}

// Sets the blur: alpha of the last frame, 0 to switch it off, and its size in eighths of a pixel.
extern "C" void Gfx__SetBlur(int alpha, int size)
{
    gScreenWidth.blurAlpha = alpha;
    gScreenWidth.blurSize = size;
}

// Draws the blur: the captured last frame over the whole screen, enlarged by blurSize, with twice blurAlpha as its alpha.
extern "C" void Gfx__DrawBlur()
{
    DisplayInfo* display = &gScreenWidth;
    if (!display->blurAlpha) return;
    if (!TextureMgr__IsFramebufferCaptured()) return;
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    MatrixStack__Ortho(0.0f, 1.0f, 0.0f, 1.0f, -1.0f, 1.0f);
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    VertexStream__SetPositionArray(3, 1, 0, lbl_803DA594);
    VertexStream__SetTexCoordArray(2, 1, 0, lbl_803DA5C4);
    VertexStream__Enable(kVertexStream_Position);
    VertexStream__Enable(kVertexStream_TexCoord);
    VertexStream__Disable(kVertexStream_Color);
    VertexStream__Disable(kVertexStream_Normal);
    RenderState__Change(kRenderState_CullMode, 2);
    RenderState__Change(kRenderState_DepthTest, 0);
    RenderState__Change(kRenderState_Lighting, 0);
    Color color;
    color.r = 0xFF;
    color.g = 0xFF;
    color.b = 0xFF;
    color.a = Min(display->blurAlpha * 2, 0xFF);
    RenderState__Change(kRenderState_Color, Gfx__PackColor(&color));
    float border = (float)display->blurSize * 0.125f;
    float u = border / (float)display->width;
    float v = border / (float)display->height;
    lbl_803DA5C4[0].x = u;
    lbl_803DA5C4[1].y = v;
    lbl_803DA5C4[0].y = v;
    lbl_803DA5C4[3].x = u;
    lbl_803DA5C4[1].x = 1.0 - u;
    lbl_803DA5C4[2].x = 1.0 - u;
    lbl_803DA5C4[2].y = 1.0 - v;
    lbl_803DA5C4[3].y = 1.0 - v;
    DCFlushRange(lbl_803DA5C4, sizeof(lbl_803DA5C4));
    TextureStageState__SetupStage(0, 1, TextureMgr__GetFramebufferTexture(), 3, 0, 0, 1);
    TextureStageState__SetupStage(1, 0, 0, 0, 0, 0, 0);
    GXCallDisplayList(gGfxContext->matrixList, gGfxContext->matrixListSize);
    VertexStream__Draw(kDrawQuads, 0, 4);
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Pop();
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__Pop();
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__Pop();
}

// Called at the end of a frame when lbl_8040585C is set; does nothing.
extern "C" void fn_802B39F0() {}

// Called by Gfx__Initialize; does nothing.
extern "C" void fn_802B39F4() {}

// Clears the screen or a part of it (ClearFlag). rect: x, y, width and height as fractions of the screen, 0 for all of it.
// The GPU clears while it copies, so this copies to a scratch buffer.
extern "C" void Gfx__Clear(int flags, const Color* color, const float* rect)
{
    if (lbl_803D6BE0.alwaysClear) flags |= kClear_Color;
    if (!flags) return;
    if (flags & kClear_Depth) RenderState__Change(kRenderState_DepthWrite, 1);
    _GXRenderModeObj* mode = gScreenWidth.mode;
    if (!rect) {
        GXSetDispCopySrc(0, 0, mode->fbWidth, mode->efbHeight);
    } else {
        GXSetDispCopySrc((U16)(mode->fbWidth * rect[0]), (U16)(mode->efbHeight * rect[1]), (U16)(mode->fbWidth * rect[2]),
                         (U16)(mode->efbHeight * rect[3]));
    }
    GXSetDispCopyDst_void(0, 0);
    Color clear;
    clear.r = color->r;
    clear.g = color->g;
    clear.b = color->b;
    clear.a = color->a;
    GXSetCopyClear(clear, GX_MAX_Z24);
    if (!(flags & kClear_Color)) GXSetColorUpdate(0);
    if (flags & kClear_Depth) RenderState__Change(kRenderState_DepthWrite, 1);
    else RenderState__Change(kRenderState_DepthWrite, 0);
    GXCopyDisp(lbl_80406098, 1);
    GXSetColorUpdate(1);
}

// Called by the video interface before each retrace, in the interrupt: counts it and shows the new frame.
extern "C" void Gfx__RetraceCallback()
{
    lbl_804060A0 = lbl_804060A0 + 1;
    lbl_80405864 = lbl_80405864 + 1;
    if (lbl_80405860) {
        VISetNextFrameBuffer(lbl_80405860);
        lbl_80405860 = 0;
        VIFlush();
    }
}

// Sets up the counters that Gfx__ReportGpHang reads (from the demo library of the SDK): writes GPU registers through the fifo.
// 0x61 loads a register of the blitting processor, 0x10 of the transform unit.
extern "C" void DEMOSetGPHangMetric(int on)
{
    if (on) {
        GXSetGPMetric(GX_PERF0_NONE, GX_PERF1_NONE);
        GX_PIPE.u8 = 0x61;
        GX_PIPE.u32 = 0x2402C004;
        GX_PIPE.u8 = 0x61;
        GX_PIPE.u32 = 0x23000020;
        GX_PIPE.u8 = 0x10;
        GX_PIPE.u16 = 0;
        GX_PIPE.u16 = 0x1006;
        GX_PIPE.u32 = 0x84400;
    } else {
        GX_PIPE.u8 = 0x61;
        GX_PIPE.u32 = 0x24000000;
        GX_PIPE.u8 = 0x61;
        GX_PIPE.u32 = 0x23000000;
        GX_PIPE.u8 = 0x10;
        GX_PIPE.u16 = 0;
        GX_PIPE.u16 = 0x1006;
        GX_PIPE.u32 = 0;
    }
}

// Reports why the GPU hangs (from the demo library of the SDK): reads the counters twice to see which units still work.
extern "C" void Gfx__ReportGpHang()
{
    U8 unused, readIdle, commandIdle;
    U32 xfBottom0, xfTop0, rasReady0, setupReady0;
    U32 xfBottom1, xfTop1, rasReady1, setupReady1;

    GXReadXfRasMetric(&xfBottom0, &xfTop0, &rasReady0, &setupReady0);
    GXReadXfRasMetric(&xfBottom1, &xfTop1, &rasReady1, &setupReady1);

    unsigned xfTopIdle = (xfTop1 - xfTop0) == 0;
    unsigned xfBottomIdle = (xfBottom1 - xfBottom0) == 0;
    unsigned setupReady = (setupReady1 - setupReady0) > 0;
    unsigned rasReady = (rasReady1 - rasReady0) > 0;

    GXGetGPStatus(&unused, &unused, &readIdle, &commandIdle, &unused);
    OSReport("GP status %d%d%d%d%d%d --> ", readIdle, commandIdle, xfTopIdle, xfBottomIdle, setupReady, rasReady);

    if (!xfBottomIdle && setupReady)
        OSReport("GP hang due to XF stall bug.\n");
    else if (!xfTopIdle && xfBottomIdle && setupReady)
        OSReport("GP hang due to unterminated primitive.\n");
    else if (!commandIdle && xfTopIdle && xfBottomIdle && setupReady)
        OSReport("GP hang due to illegal instruction.\n");
    else if (readIdle && commandIdle && xfTopIdle && xfBottomIdle && setupReady && rasReady)
        OSReport("GP appears to be not hung (waiting for input).\n");
    else
        OSReport("GP is in unknown state.\n");
}

// Draw sync callback: keeps the token the GPU has reached.
extern "C" void Gfx__DrawSyncCallback(S16 token) { lbl_80405870 = token; }

// Starts the graphics; 0 when the video output cannot be started.
extern "C" int Gfx__Initialize()
{
    lbl_803A93DC[0] = kGfxRunning;
    if (!gfxInitVideo()) return 0;
    fn_802B96B0();
    fn_802B39F4();
    RenderState__Reset();
    Gfx__SetFullViewport();
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__LoadIdentity();
    return 1;
}

// Marks the graphics as stopped.
extern "C" void Gfx__MarkStopped() { lbl_803A93DC[0] = kGfxStopped; }

// Default view distances, field of view and fog.
extern "C" void Gfx__SetNearZ(float nearZ) { gScreenWidth.nearZ = nearZ; }

extern "C" void Gfx__SetFarZ(float farZ) { gScreenWidth.farZ = farZ; }

extern "C" void Gfx__SetFov(float fov) { gScreenWidth.fov = fov; }

extern "C" void Gfx__SetFogStart(float start) { gScreenWidth.fogStart = start; }

extern "C" void Gfx__SetFogEnd(float end) { gScreenWidth.fogEnd = end; }

extern "C" void Gfx__SetFogEnabled(int on) { gScreenWidth.fog = on; }

extern "C" void Gfx__SetFogColor(Color color) { gScreenWidth.fogColor = color; }

extern "C" void Gfx__SetFogMode(int mode) { gScreenWidth.fogMode = mode; }

extern "C" void Gfx__SetFogDensity(float density) { gScreenWidth.fogDensity = density; }

// Colour the views are cleared to.
extern "C" void Gfx__SetClearColor(Color color) { OFF(Color, &gScreenWidth, 0x34) = color; }

// Whether the views clear the colour too, or only the depth.
extern "C" void Gfx__SetClearColorEnabled(int on)
{
    if (on) gScreenWidth.flags = kClear_Color | kClear_Depth;
    else gScreenWidth.flags = kClear_Depth;
}
