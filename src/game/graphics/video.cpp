// Start of the graphics hardware, begin and end of a frame with the check for a hung GPU, the full screen blur, clearing,
// and the setters of the default view and fog.
#include "game/functions.h"
#include "game/engine.h"
#include "game/gfx.h"
#include "game/gx.h"
#include "math/color.h"

enum { VI_NTSC = 0, VI_PAL = 1, VI_MPAL = 2 };

enum { kHangRetraces = 360 };            // the GPU counts as hung after 6 seconds at 60 Hz

// Values of GfxState::state.
enum {
    kGfxStopped = 0x12345678,
    kGfxRunning = 0x87654321
};

// Only the first member is used; the types of the others are a guess.
struct GfxState {
    U32 state;
    S32 unk_04, unk_08;
    F32 unk_0C[5];
};

// Registers of the processor interface; what is written to the pipe goes to the fifo.
struct HardwareRegisters {
    char unk_0000[0x8000];
    GxPipe pipe;
};
#define GX_PIPE (((volatile HardwareRegisters*)0xCC000000)->pipe)

extern "C" {
extern _GXRenderModeObj GXNtsc480IntDf, GXPal528IntDf, GXMpal480IntDf;

unsigned VIGetTvFormat();
void VISetBlack(int);
void VISetNextFrameBuffer(void*);
void VIFlush();
void VIWaitForRetrace();
void DCInvalidateRange(void*, int);
void* GXInit(void*, int);
void GXDrawDone();
int OSReport(const char*, ...);
void GXSetDispCopyDst_void(unsigned short, unsigned short) asm("GXSetDispCopyDst");    // Gfx__Clear needs it without a result
}

S32 gCallEndFrameHook = 0;                    // call fn_802B39F0 at the end of the frame
char* gNextFrameBuffer = 0;                   // frame buffer to show from the next retrace on
volatile U32 gRetraceCount = 0;               // counts the retraces
FrameMemory* gDrawnFrameMemory = 0;           // of the frame that the GPU draws
FrameMemory* gFrameMemory = 0;
S16 gDrawSyncToken = 0;                       // last draw sync token
// No code uses these six and the ten after the next variable.
static S32 lbl_80405874 = 1;
static S32 lbl_80405878 = 0;
static S32 lbl_8040587C = 1;
static S32 lbl_80405880 = 0;
static S32 lbl_80405884 = 0;
static S32 lbl_80405888 = 0;
U32 gOverflowCheckFrames = 0;                 // frames since the fifo overflows were reported
static S32 lbl_80405890 = 0;
static S32 lbl_80405894 = 0;
static S32 lbl_80405898 = 0;
static S32 lbl_8040589C = 0;
static S32 lbl_804058A0 = 0;
static S32 lbl_804058A4 = 0;
static S32 lbl_804058A8 = 0;
static S32 lbl_804058AC = 0;
static S32 lbl_804058B0 = 0;
static S32 lbl_804058B4 = 0;

char* gFrameBuffers[1];                       // the external frame buffer; there are no more
char* gScratchFrameBuffer;                    // target of copies that only clear
U8 gFrameBufferIndex;                         // current external frame buffer
U16 gFrameToken;                              // draw sync token that the end of the frame waits for
volatile U32 gRetracesThisFrame;              // retraces since the last frame
FrameMemory* gFrameMemories[2];               // swapped every frame
static S32 lbl_804060AC, lbl_804060B0, lbl_804060B4;     // no code uses them

DisplayInfo gDisplay = {
    640, 480, 640, 480,
    1.0f, 190.0f, 65.0f,                      // nearZ, farZ, fov
    50.0f, 90.0f, 1, { 0, 0, 0, 0 }, 0, 0.5f, // the fog
    { 0, 0, 0, 0 }, kClear_Color | kClear_Depth,
    0, 1, 0xA0000                             // frame, unk_40, fifoSize
};
GfxState gGfxState = { kGfxStopped, 0, 0, { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f } };

Mtx44 gEnvironmentMatrix;                      // from -1..1 to texture coordinates, for environment maps
// Corners of the unit square and their texture coordinates, which Gfx__DrawBlur changes.
Vec3f gUnitSquare[4] = { Vec3f(0.0f, 0.0f, 0.0f), Vec3f(1.0f, 0.0f, 0.0f), Vec3f(1.0f, 1.0f, 0.0f), Vec3f(0.0f, 1.0f, 0.0f) };
Vec2f gUnitSquareCoords[4] = { Vec2f(0.0f, 0.0f), Vec2f(1.0f, 0.0f), Vec2f(1.0f, 1.0f), Vec2f(0.0f, 1.0f) };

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
        gDisplay.fifoSize -= 0xF000;     // for the larger frame buffer
        break;
    case VI_MPAL:
        mode = &GXMpal480IntDf;
        break;
    }
    gDisplay.mode = mode;
    gDisplay.width = mode->fbWidth;
    gDisplay.height = mode->xfbHeight;
    int xfbSize = ((mode->fbWidth + 15) & 0xFFF0) * mode->xfbHeight * 2;
    gDisplay.fifoBuffer = (char*)MemAlloc(gDisplay.fifoSize + xfbSize, 32);
    gScratchFrameBuffer = (char*)MemAlloc(mode->fbWidth * 2, 32);
    DCInvalidateRange(gDisplay.fifoBuffer, gDisplay.fifoSize + xfbSize);
    gFrameBuffers[0] = gDisplay.fifoBuffer + gDisplay.fifoSize;
    VIConfigure(mode);
    gDisplay.fifo = (_GXFifoObj*)GXInit(gDisplay.fifoBuffer, gDisplay.fifoSize);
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
    GXCopyDisp(gFrameBuffers[0], 1);
    GXCopyDisp(gFrameBuffers[0], 0);
    GXDrawDone();
    DCInvalidateRange(gFrameBuffers[0], xfbSize);
    gFrameBufferIndex = 0;
    gNextFrameBuffer = gFrameBuffers[0];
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

    gEnvironmentMatrix.SetIdentity();
    gEnvironmentMatrix.PostTranslate(1.0f, -1.0f, 0.0f);
    gEnvironmentMatrix.PostScale(0.5f, -0.5f, 1.0f);

    DEMOSetGPHangMetric(1);
    GXSetDrawSyncCallback((void*)Gfx__DrawSyncCallback);
    gFrameToken = 0x8000;
    GXSetDrawSync(gFrameToken);
    GXFlush();
    GXFlush();
    char* readPtr;
    char* writePtr;
    GXGetFifoPtrs(gDisplay.fifo, &readPtr, &writePtr);
    GXEnableBreakPt(writePtr);

    gFrameMemories[0] = new FrameMemory;
    MemDebugStub(gFrameMemories[0]);
    gFrameMemories[1] = new FrameMemory;
    MemDebugStub(gFrameMemories[1]);
    gFrameMemory = gFrameMemories[0];
    GXResetOverflowCount();
    return 1;
}

// Begins a frame.
extern "C" int Gfx__BeginFrame()
{
    fn_802B7870();
    gDisplay.frame++;
    GXInvalidateVtxCache();
    return 1;
}

static inline void CopyToFrameBuffer(_GXRenderModeObj* mode, int buffer)
{
    GXSetDispCopySrc(0, 0, mode->fbWidth, mode->efbHeight);
    GXSetDispCopyDst(mode->fbWidth, mode->xfbHeight);
    GXSetDispCopyYScale((float)mode->xfbHeight / (float)mode->efbHeight);
    GXSetCopyFilter(mode->antialias, (unsigned)mode->samplePattern, 1, mode->vfilter);
    // Written out because gFrameBuffers[buffer] is folded to gFrameBuffers[0].
    int offset = buffer * sizeof(char*);
    char* buffers = (char*)gFrameBuffers;
    GXCopyDisp(*(char**)(buffers + offset), 0);
    GXFlush();
}

// Ends a frame: copies it to the external frame buffer, waits until the GPU has drawn the frame before it, frees that
// frame's memory and waits for the retraces the settings ask for. If the GPU hangs, its state is reported and the game stops.
// waitForThis: waits for this frame instead, and copies it after that.
extern "C" int Gfx__EndFrame(int waitForThis)
{
    Profiler__Start(PROFILE_RENDER_ASYNC);
    _GXRenderModeObj* mode = gDisplay.mode;
    if (TextureMgr__GetFramebufferTextureId()) TextureMgr__CaptureFramebufferTexture();
    else TextureMgr__SetFramebufferCaptured(0);
    int buffer = 0;
    U16 token = (gFrameToken + 1) | 0x8000;
    GXFlush();
    GXSetDrawSync(token);
    GXFlush();
    GXFlush();
    char* readPtr;
    char* writePtr;
    GXGetFifoPtrs(gDisplay.fifo, &readPtr, &writePtr);
    if (!waitForThis) CopyToFrameBuffer(mode, buffer);
    else gFrameToken = token;
    unsigned start = gRetraceCount;
    while (GXReadDrawSync() != gFrameToken) {
        if (gRetraceCount - start > kHangRetraces) {
            char* hangRead;
            char* hangWrite;
            GXGetFifoPtrs(gDisplay.fifo, &hangRead, &hangWrite);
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
    if (++gOverflowCheckFrames > 30) {
        int overflows = GXGetOverflowCount();
        if (overflows) OSReport("Overflow count = %d\n", overflows);
        GXResetOverflowCount();
        gOverflowCheckFrames = 0;
    }
    Profiler__Stop(PROFILE_RENDER_ASYNC);
    FrameMemory* drawn = gDrawnFrameMemory;
    if (drawn) {
        drawn->blocks.DeleteAll();
        drawn->frees.DeleteAll();
        drawn->current = 0;
    }
    Profiler__Start(PROFILE_VSYNC);
    if (gRenderSettings.frameRetraces) {
        do VIWaitForRetrace(); while (gRetracesThisFrame < gRenderSettings.frameRetraces);
        gRetracesThisFrame = 0;
    }
    Profiler__Stop(PROFILE_VSYNC);
    if (waitForThis) CopyToFrameBuffer(mode, buffer);
    FrameMemory* built = gFrameMemory;
    FrameMemory* next = gFrameMemories[0];
    gDrawnFrameMemory = built;
    if (built == next) next = gFrameMemories[1];
    gFrameMemory = next;
    if (gCallEndFrameHook) {
        fn_802B39F0();
        gCallEndFrameHook = 0;
    }
    if (waitForThis) buffer ^= 1;
    gFrameBufferIndex = buffer;
    gFrameToken = token;
    if (!waitForThis) GXEnableBreakPt(writePtr);
    return 1;
}

// Sets the blur: alpha of the last frame, 0 to switch it off, and its size in eighths of a pixel.
extern "C" void Gfx__SetBlur(int alpha, int size)
{
    gDisplay.blurAlpha = alpha;
    gDisplay.blurSize = size;
}

// Draws the blur: the captured last frame over the whole screen, enlarged by blurSize, with twice blurAlpha as its alpha.
extern "C" void Gfx__DrawBlur()
{
    DisplayInfo* display = &gDisplay;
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
    VertexStream__SetPositionArray(3, kVertexComponent_F32, 0, gUnitSquare);
    VertexStream__SetTexCoordArray(2, kVertexComponent_F32, 0, gUnitSquareCoords);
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
    gUnitSquareCoords[0].x = u;
    gUnitSquareCoords[1].y = v;
    gUnitSquareCoords[0].y = v;
    gUnitSquareCoords[3].x = u;
    gUnitSquareCoords[1].x = 1.0 - u;
    gUnitSquareCoords[2].x = 1.0 - u;
    gUnitSquareCoords[2].y = 1.0 - v;
    gUnitSquareCoords[3].y = 1.0 - v;
    DCFlushRange(gUnitSquareCoords, sizeof(gUnitSquareCoords));
    TextureStageState__SetupStage(0, 1, TextureMgr__GetFramebufferTexture(), kTevMode_Modulate, 0, 0, 1);
    TextureStageState__SetupStage(1, 0, 0, 0, 0, 0, 0);
    GXCallDisplayList(gGfxContext->matrixList, gGfxContext->matrixListSize);
    VertexStream__Draw(kPrimitive_Quads, 0, 4);
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Pop();
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__Pop();
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__Pop();
}

// Draws a grid on the ground, as a test. Lost in the link, because nothing calls it: the constants are retail's, the code is a guess.
extern "C" void Gfx__Dropped2()
{
    Vec3f from, to;
    RenderState__Change(kRenderState_KonstAlpha0, RenderState__FloatToBits(0.05f));
    Color color = { 255, 255, 255, 255 };
    from.Set(-500.0f, 0.0f, -500.0f);
    to.Set(500.0f, 0.0f, -500.0f);
    MatrixStack__Scale(1.0f, 1.0f, 1.0f);
    for (int i = 0; i <= 20; i++) {
        DebugDraw__QueueLine(&from, &to, &color);
        from.z += 50.0f;
        to.z += 50.0f;
    }
    MatrixStack__Scale(0.5f, 0.5f, 0.5f);
    from.Set(-1000.0f, 0.0f, 0.0f);
    to.Set(1000.0f, 0.0f, 0.0f);
    DebugDraw__QueueLine(&from, &to, &color);
}

// Called at the end of a frame when gCallEndFrameHook is set; does nothing.
extern "C" void fn_802B39F0() {}

// Called by Gfx__Initialize; does nothing.
extern "C" void fn_802B39F4() {}

// Clears the screen or a part of it (ClearFlag). rect: x, y, width and height as fractions of the screen, 0 for all of it.
// The GPU clears while it copies, so this copies to a scratch buffer.
extern "C" void Gfx__Clear(int flags, const Color* color, const float* rect)
{
    if (gRenderSettings.alwaysClear) flags |= kClear_Color;
    if (!flags) return;
    if (flags & kClear_Depth) RenderState__Change(kRenderState_DepthWrite, 1);
    _GXRenderModeObj* mode = gDisplay.mode;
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
    GXCopyDisp(gScratchFrameBuffer, 1);
    GXSetColorUpdate(1);
}

// Prints a message of the checks in the debug version of the graphics library. Lost in the link, because nothing calls it: the text is
// retail's, the code is a guess.
extern "C" void Gfx__Dropped3(int level, unsigned id, const char* message)
{
    OSReport("Level %d, Warning %03d: %s\n", level, id, message);
}

// Called by the video interface before each retrace, in the interrupt: counts it and shows the new frame.
extern "C" void Gfx__RetraceCallback()
{
    gRetracesThisFrame = gRetracesThisFrame + 1;
    gRetraceCount = gRetraceCount + 1;
    if (gNextFrameBuffer) {
        VISetNextFrameBuffer(gNextFrameBuffer);
        gNextFrameBuffer = 0;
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
extern "C" void Gfx__DrawSyncCallback(S16 token) { gDrawSyncToken = token; }

// Starts the graphics; 0 when the video output cannot be started.
extern "C" int Gfx__Initialize()
{
    gGfxState.state = kGfxRunning;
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
extern "C" void Gfx__MarkStopped(int) { gGfxState.state = kGfxStopped; }

// Default view distances, field of view and fog.
extern "C" void Gfx__SetNearZ(float nearZ) { gDisplay.nearZ = nearZ; }

extern "C" void Gfx__SetFarZ(float farZ) { gDisplay.farZ = farZ; }

extern "C" void Gfx__SetFov(float fov) { gDisplay.fov = fov; }

extern "C" void Gfx__SetFogStart(float start) { gDisplay.fogStart = start; }

extern "C" void Gfx__SetFogEnd(float end) { gDisplay.fogEnd = end; }

extern "C" void Gfx__SetFogEnabled(int on) { gDisplay.fog = on; }

extern "C" void Gfx__SetFogColor(Color color) { gDisplay.fogColor = color; }

extern "C" void Gfx__SetFogMode(int mode) { gDisplay.fogMode = mode; }

extern "C" void Gfx__SetFogDensity(float density) { gDisplay.fogDensity = density; }

// Colour the views are cleared to.
extern "C" void Gfx__SetClearColor(Color color) { gDisplay.clearColor = color; }

// Whether the views clear the colour too, or only the depth.
extern "C" void Gfx__SetClearColorEnabled(int on)
{
    if (on) gDisplay.clearFlags = kClear_Color | kClear_Depth;
    else gDisplay.clearFlags = kClear_Depth;
}
