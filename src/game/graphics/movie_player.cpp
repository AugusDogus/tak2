// Plays the full screen movies (Bink) in a thread of their own, and shows the messages of the disc drive while they play.
#define OWNS_80238B2C
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/sound.h"
#include "game/text.h"
#include "game/texture.h"

enum {
    kThreadStackSize = 0x8000,
    kThreadPriority = 20
};
enum { kDrawQuads = 5 };                // primitive of VertexStream__Draw
enum { kBinkSurface32A = 5 };           // pixel format of BinkCopyToBuffer: 32 bits with alpha
enum { kMovieTextureFormat = 0x1C };    // TextureDesc::format

// Asked after each frame, with the context given to MoviePlayer__Play: nonzero stops the movie.
typedef int (*SkipTest)(void* context);
// Gives the text to show for a FileError.
typedef const char* (*DiscErrorText)(int error);

// The start of the handle of an open movie, as in the Bink library.
struct Bink {
    U32 width, height;
    U32 frames;
    U32 frameNum;                       // 0x0C, the first frame is 1
    U32 lastFrameNum;
    U32 frameRate, frameRateDiv;        // 0x14
    U32 readError;                      // 0x1C
};

// How the sound of Bink gets its memory in ARAM.
struct BinkSoundMemory {
    int (*alloc)(int size);
    void (*free)();
};

struct OSThread { char data[0x318]; };
struct DVDFileInfo { char data[0x3C]; };

// The message about the disc drive, on a black screen.
struct DiscMessage {
    MenuItem background;
    TextItem text;

    DiscMessage()
    {
        background.AddChild(&text);
        background.SetTexture(((Font*)DefaultFont__Get())->textures, kNoImage, 0, 1, 1);
        background.SetCornerColor(0, 0.0f, 0.0f, 0.0f, 1.0f);
        background.SetCornerColor(1, 0.0f, 0.0f, 0.0f, 1.0f);
        background.SetCornerColor(2, 0.0f, 0.0f, 0.0f, 1.0f);
        background.SetCornerColor(3, 0.0f, 0.0f, 0.0f, 1.0f);
        background.SetPos(0.0f, 0.0f);
        background.SetWidth((float)gScreenWidth.width);
        background.SetHeight((float)gScreenWidth.height);
        background.SetLayer(0xF00D);
        text.SetPivot(0.5f, 0.5f);
        text.SetScreenPos(0.5f, 0.5f);
        text.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        text.SetWrapWidth(512.0f);
        background.Show();
        background.Draw();
    }
};

extern "C" {
extern const char* lbl_80405FBC;        // path of the movie on the disc
extern SkipTest lbl_80405FC0;           // may be null
extern void* lbl_80405FC4;              // context of the skip test
extern S32 lbl_80405FC8;                // FileError of the disc drive
extern S32 lbl_80405FCC;                // set once a movie is open: the movie thread shows the disc errors
extern F32 lbl_80405FD0;                // volume, 0 to 1
extern Bink* lbl_80405FD4;              // the open movie
extern U16 lbl_80405FD8;                // id of the texture the movie is drawn with, 0 for none
extern S32 lbl_80405FDC;                // next free ARAM address for Bink, -1 before a movie was started
extern DiscErrorText lbl_80405FE0;
extern Vec3f lbl_803D570C[4];           // corners of the movie, in units of the screen
extern Vec2f lbl_803D573C[4];           // their texture coordinates

int DVDConvertPathToEntrynum(const char* path);
int DVDGetDriveStatus();
int DVDCheckDisk();
int DVDOpen(const char* path, DVDFileInfo* file);
int DVDReadAsyncPrio(DVDFileInfo* file, void* to, int size, int offset, void* callback, int priority);
int DVDClose(DVDFileInfo* file);
int DVDCancel(DVDFileInfo* file);
void OSResumeThread(OSThread* thread);
void OSCancelThread(OSThread* thread);
void VIWaitForRetrace();
void DCFlushRange(void* data, unsigned size);
void GXDrawDone();
void GXInvalidateTexAll();

Bink* OpenBink(const char* path, int flags) asm("BinkOpen");
void CloseBink(Bink* movie) asm("BinkClose");
U16 NewTextureId() asm("TexBind__Alloc");
void* TextureImage(int id) asm("TexBind__GetImageData");
void ClearFrame(int flags, Color* color, F32* rect) asm("Gfx__Clear");

int MoviePlayer__ThreadMain();
void MoviePlayer__SetupRendering();
}

// Stops the program. The word is not a valid instruction.
#define TRAP() asm volatile (".long 1")

// Memory functions of the Bink library.
extern "C" void* MoviePlayer__BinkAlloc(int size) { return MemAlloc(size, 32); }

extern "C" int MoviePlayer__BinkFree(void* memory) { return MemFree(memory); }

// Gives Bink ARAM behind the samples of the game. It is never freed: each movie starts again at the same address.
extern "C" int MoviePlayer__AllocAram(int size)
{
    int address = lbl_80405FDC;
    if (address == -1) TRAP();
    size = (size + 31) & ~31;
    lbl_80405FDC = address + size;
    return address;
}

extern "C" void MoviePlayer__FreeAram() {}

// Constructor and destructor of the player, which has no members.
extern "C" void* MoviePlayer__Construct(void* self) { return self; }

extern "C" void MoviePlayer__Destroy(void* self, int flags)
{
    if (flags & 1) ::operator delete(self);
}

// Makes the path on the disc from the name of a movie.
extern "C" void MoviePlayer__BuildPath(const char* name, char* path)
{
    strcpy(path, "data_gcn/fmv/");
    strcat(path, name);
    strcat(path, ".bik");
    char* p = path;
    for (U8 c = *p; c; c = *++p) {
        if (c == '\\') *p = '/';
    }
}

// Whether a movie is on the disc.
extern "C" int MoviePlayer__MovieExists(const char* name)
{
    char path[0x80];
    MoviePlayer__BuildPath(name, path);
    return DVDConvertPathToEntrynum(path) != -1;
}

// Sets up the Bink library and the render states for movies.
extern "C" int MoviePlayer__Open(void* self, DiscErrorText errorText, float volume)
{
    BinkSoundMemory memory = { MoviePlayer__AllocAram, MoviePlayer__FreeAram };
    RADSetMemory((void*)MoviePlayer__BinkAlloc, (void*)MoviePlayer__BinkFree);
    lbl_80405FD0 = volume;
    lbl_80405FDC = -1;
    lbl_80405FD4 = 0;
    BinkSetSoundSystem((void*)BinkOpenNGCSound, &memory);
    lbl_80405FD8 = 0;
    MoviePlayer__SetupRendering();
    lbl_80405FE0 = errorText;
    GXFlush();
    GXDisableBreakPt();
    GXDrawDone();
    return 1;
}

// Ends the last frame and takes back the matrices of MoviePlayer__SetupRendering.
extern "C" void MoviePlayer__Close(void* self)
{
    char* read;
    char* write;
    GXFlush();
    GXGetFifoPtrs(gScreenWidth.fifo, &read, &write);
    GXEnableBreakPt(write);
    gfxFifoHangCheck(0);
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Pop();
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__Pop();
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__Pop();
}

// Plays a movie to its end and watches the disc drive meanwhile. failed is set if the thread cannot be created or if the
// drive reports an error before the movie is open.
extern "C" int MoviePlayer__Play(void* self, const char* name, S32* failed, SkipTest skip, void* context)
{
    char path[0x80];
    OSThread thread;
    void* result[2];
    lbl_80405FDC = (lbl_80405794->aramTop + 31) & ~31;
    *failed = 0;
    MoviePlayer__BuildPath(name, path);
    lbl_80405FBC = path;
    lbl_80405FC0 = skip;
    lbl_80405FC4 = context;
    lbl_80405FC8 = 0;
    lbl_80405FCC = 0;

    char* stack = (char*)MemAlloc(kThreadStackSize, 8);
    if (!OSCreateThread(&thread, (void*)MoviePlayer__ThreadMain, 0, stack + kThreadStackSize, kThreadStackSize, kThreadPriority, 0)) {
        MemFree(stack);
        *failed = 1;
        return 0;
    }
    OSResumeThread(&thread);
    for (;;) {
        if (OSIsThreadTerminated(&thread)) {
            OSJoinThread(&thread, result);
            MemFree(stack);
            if (lbl_80405FD8) TexBind__Release(lbl_80405FD8, 0);
            lbl_80405FD8 = 0;
            return 1;
        }
        // The stack of the cancelled thread is not freed.
        if (lbl_80405FC8 && !lbl_80405FCC) {
            OSCancelThread(&thread);
            if (lbl_80405FD4) CloseBink(lbl_80405FD4);
            lbl_80405FD4 = 0;
            if (lbl_80405FD8) TexBind__Release(lbl_80405FD8, 0);
            lbl_80405FD8 = 0;
            *failed = 1;
            return 1;
        }
        // An error is only cleared when DVDCheckDisk finds the disc.
        int error = DVD__MapStatusToFileError(DVDGetDriveStatus(), 0);
        if (error || (lbl_80405FC8 && DVDCheckDisk())) lbl_80405FC8 = error;
        VIWaitForRetrace();
    }
}

// The movie thread: draws the movie as a textured quad, in the middle of the screen if it is smaller, until it ends or the
// skip test stops it. After a read error it shows a message until the drive is ready, then plays the movie from the start.
extern "C" int MoviePlayer__ThreadMain()
{
    Clock__SetSingleStepLength(1);                     // clock steps of 1/60 s
    lbl_80405FD4 = OpenBink(lbl_80405FBC, 0);
    if (!lbl_80405FD4) return 0;
    BinkSetVolume(lbl_80405FD4, 0, (int)(lbl_80405FD0 * 32768.0f));
    int width = lbl_80405FD4->width;
    int height = lbl_80405FD4->height;
    if (lbl_80405FD8) {
        TexBind__Release(lbl_80405FD8, 0);
        lbl_80405FD8 = 0;
    }
    lbl_80405FD8 = NewTextureId();
    if (!lbl_80405FD8) return 0;
    TextureDesc desc;
    memset(&desc, 0, sizeof(desc));
    desc.format = kMovieTextureFormat;
    desc.width = width;
    desc.height = height;
    TexBind__Create(lbl_80405FD8, 0, &desc, 1);
    void* image = TextureImage(lbl_80405FD8);
    int imageSize = TexBind__GetImageSize(lbl_80405FD8);
    TextureStageState__SetupStage(0, 1, lbl_80405FD8, 2, 0, 0, 1);
    if (width < gScreenWidth.width || height < gScreenWidth.height) {
        float left = (float)gScreenWidth.width - (float)width;
        float top = (float)gScreenWidth.height - (float)height;
        left = left / (float)gScreenWidth.width * 0.5f;
        top = top / (float)gScreenWidth.height * 0.5f;
        float right = 1.0f - left, bottom = 1.0f - top;
        lbl_803D570C[0].Set(left, top, 0.0f);
        lbl_803D570C[1].Set(right, top, 0.0f);
        lbl_803D570C[2].Set(right, bottom, 0.0f);
        lbl_803D570C[3].Set(left, bottom, 0.0f);
    } else {
        lbl_803D570C[0].Set(0.0f, 0.0f, 0.0f);
        lbl_803D570C[1].Set(1.0f, 0.0f, 0.0f);
        lbl_803D570C[2].Set(1.0f, 1.0f, 0.0f);
        lbl_803D570C[3].Set(0.0f, 1.0f, 0.0f);
    }
    DCFlushRange(lbl_803D570C, sizeof(lbl_803D570C));
    GXInvalidateVtxCache();
    Color black = { 0, 0, 0, 0 };
    lbl_80405FCC = 1;
    black.a = 255;
    int stop;                           // not initialised in the original: undefined without a skip test
    for (;;) {
        ClearFrame(3, &black, 0);
        GXFlush();
        BinkDoFrame(lbl_80405FD4);
        BinkCopyToBuffer(lbl_80405FD4, image, width * 4, height, 0, 0, kBinkSurface32A);
        DCFlushRange(image, imageSize);
        GXInvalidateTexAll();
        VertexStream__Draw(kDrawQuads, 0, 4);
        gfxFifoHangCheck(1);
        if (lbl_80405FD4->frameNum == lbl_80405FD4->frames) {
            CloseBink(lbl_80405FD4);
            lbl_80405FD4 = 0;
            return 0;
        }
        if (lbl_80405FC0) stop = lbl_80405FC0(lbl_80405FC4);
        if (stop) {
            CloseBink(lbl_80405FD4);
            lbl_80405FD4 = 0;
            return 0;
        }
        BinkNextFrame(lbl_80405FD4);
        if (lbl_80405FD4->readError) {
            CloseBink(lbl_80405FD4);
            lbl_80405FD4 = 0;
            // Any file that is on the disc will do: the read is cancelled when the drive is ready again.
            DVDFileInfo file;
            if (!DVDOpen("opening.bnr", &file)) return 0;
            if (!DVDReadAsyncPrio(&file, MemAlloc(32, 32), 32, 0, 0, 2)) {
                DVDClose(&file);
                return 0;
            }
            VIWaitForRetrace();
            DiscMessage* message = new DiscMessage;
            while (lbl_80405FC8) {
                ClearFrame(3, &black, 0);
                EffectHandle__SwapBuffers();
                message->text.SetText(lbl_80405FE0(lbl_80405FC8));
                message->background.Draw();
                UiAnimator__UpdateAll(33.333336f);
                MenuItem__DrawQueued();
                EffectHandle__DrawAll();
                gfxFifoHangCheck(1);
            }
            DVDCancel(&file);
            DVDClose(&file);
            delete message;
            lbl_80405FD4 = OpenBink(lbl_80405FBC, 0);
            if (!lbl_80405FD4) return 0;
            BinkSetVolume(lbl_80405FD4, 0, (int)(lbl_80405FD0 * 32768.0f));
            MoviePlayer__SetupRendering();
            TextureStageState__SetupStage(0, 1, lbl_80405FD8, 2, 0, 0, 1);
        } else {
            while (BinkWait(lbl_80405FD4)) {}
        }
    }
}

// Sets the matrices, render states and vertex arrays for the quad. The matrices are pushed, MoviePlayer__Close pops them.
extern "C" void MoviePlayer__SetupRendering()
{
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
    RenderState__Change(kRenderState_CullMode, 2);
    RenderState__Change(kRenderState_DepthTest, 0);
    RenderState__Change(kRenderState_Lighting, 0);
    RenderState__Change(kRenderState_AlphaTest, 0);
    Color white;
    white.r = 255;
    white.g = 255;
    white.b = 255;
    white.a = 255;
    RenderState__Change(kRenderState_Color, Gfx__PackColor(&white));
    TextureStageState__SetupStage(1, 0, 0, 0, 0, 0, 0);
    GXCallDisplayList(gGfxContext->matrixList, gGfxContext->matrixListSize);
    VertexStream__SetPositionArray(3, 1, 0, lbl_803D570C);
    VertexStream__SetTexCoordArray(2, 1, 0, lbl_803D573C);
    VertexStream__Enable(kVertexStream_Position);
    VertexStream__Enable(kVertexStream_TexCoord);
    VertexStream__Disable(kVertexStream_Color);
    VertexStream__Disable(kVertexStream_Normal);
}

// Construction of the globals: the quad covers the whole screen.
extern "C" void fn_80239768(int initialize, int priority)
{
    if (priority == 0xffff && initialize) {
        Vec3f* corner = lbl_803D570C;
        corner->Set(0.0f, 0.0f, 0.0f); corner++;
        corner->Set(1.0f, 0.0f, 0.0f); corner++;
        corner->Set(1.0f, 1.0f, 0.0f); corner++;
        corner->Set(0.0f, 1.0f, 0.0f);
        Vec2f* uv = lbl_803D573C;
        uv->Set(0.0f, 0.0f); uv++;
        uv->Set(1.0f, 0.0f); uv++;
        uv->Set(1.0f, 1.0f); uv++;
        uv->Set(0.0f, 1.0f);
    }
}

// Runs before main.
extern "C" void fn_802397F4() { fn_80239768(1, 0xffff); }
