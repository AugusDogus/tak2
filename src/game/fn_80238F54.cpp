#include "port/types.h"
#include "math/vec.h"
struct Movie {
    S32 width, height;
    S32 frames, frame;
    char pad10[0xc];
    S32 restarted;
};
struct TexDesc { S32 kind; char pad4[0xc]; S16 w, h; char pad14[0x34]; };
struct Color { U8 r, g, b, a; };
struct DVDFileInfo { char d[0x3c]; };
struct Screen { S32 w, h; char pad8[0x38]; };
extern "C" {
extern S32 lbl_80405FBC;                // movie file
extern GP(Movie) lbl_80405FD4;          // open movie
extern F32 lbl_80405FD0;                // volume
extern U16 lbl_80405FD8;                // texture id
extern S32 lbl_80405FCC;                // playing
extern int (*lbl_80405FC0)(void*);      // stop callback
extern GP(void) lbl_80405FC4;
extern S32 lbl_80405FC8;                // disc error to show
extern const char* (*lbl_80405FE0)(int);
extern Screen gScreenWidth;
extern Vec3f lbl_803D570C[4];           // quad
void fn_802992A8(int);
Movie* BinkOpen(int, int);
int BinkSetVolume(Movie*, int, int);
void fn_802BF038(int, int);
unsigned short fn_802BEF4C(void);
void* memset(void*, int, unsigned);
int fn_802BF5E4(unsigned short, int, TexDesc*, int);
void* TexBind__GetImageData(int);
int TexBind__GetImageSize(int);
void TextureStageState__SetupStage(int, int, int, int, int, int, int);
void DCFlushRange(void*, unsigned);
void GXInvalidateVtxCache(void);
void fn_802B39F8(int, Color*, int);
void GXFlush(void);
int BinkDoFrame(Movie*);
int BinkCopyToBuffer(Movie*, void*, int, int, int, int, int);
void GXInvalidateTexAll(void);
void fn_802B8FE0(int, int, int);
int gfxFifoHangCheck(int);
void BinkClose(Movie*);
int BinkNextFrame(Movie*);
int BinkWait(Movie*);
int DVDOpen(const char*, DVDFileInfo*);
void* MemAlloc(int, int);
int DVDReadAsyncPrio(DVDFileInfo*, void*, int, int, void*, int);
int DVDClose(DVDFileInfo*);
int DVDCancel(DVDFileInfo*);
void VIWaitForRetrace(void);
void CMenuItem_AddChild(void*, void*);
int* fn_802C792C(void);
void Sphere__SetTexture(void*, int, int, int, int, int);
void Sphere__SetCornerColor(void*, int, float, float, float, float);
void CMenuItem_SetPos(void*, float, float);
void fn_802D3198(void*, float);
void fn_802D31A0(void*, float);
void fn_802D31F4(void*, int);
void CMenuItem_SetSize(void*, float, float);
void fn_802D3024(void*, float, float);
void CMenuItem_SetColor(void*, float, float, float, float);
void fn_802D8B10(void*, float);
void fn_802D3DC0(void*);
void CMenuItem_Draw(void*);
void fn_8029EBC0(void);
void fn_8029EBE8(void);
void CTextItem_SetText(void*, const char*);
void UiAnimator__UpdateAll(float);
void fn_802D2420(void);
void CTextItem_dtor(void*, int);
void CMenuItem_dtor(void*, int);
void fn_8023960C(void);
}
struct Sprite {
    char d[0x19c];
    Sprite() asm("CMenuItem_ctor");
    ~Sprite() { CMenuItem_dtor(this, 2); }
};
struct Text {
    char d[0x1ec];
    Text() asm("CTextItem_ctor");
    ~Text() { CTextItem_dtor(this, 2); }
};
// Message box shown while the disc cannot be read.
struct ErrorBox : Sprite {
    Text text;
    ErrorBox()
    {
        CMenuItem_AddChild(this, &text);
        Sphere__SetTexture(this, *fn_802C792C(), 0x12345678, 0, 1, 1);
        Sphere__SetCornerColor(this, 0, 0.0f, 0.0f, 0.0f, 1.0f);
        Sphere__SetCornerColor(this, 1, 0.0f, 0.0f, 0.0f, 1.0f);
        Sphere__SetCornerColor(this, 2, 0.0f, 0.0f, 0.0f, 1.0f);
        Sphere__SetCornerColor(this, 3, 0.0f, 0.0f, 0.0f, 1.0f);
        CMenuItem_SetPos(this, 0.0f, 0.0f);
        fn_802D3198(this, (float)gScreenWidth.w);
        fn_802D31A0(this, (float)gScreenWidth.h);
        fn_802D31F4(this, 0xf00d);
        CMenuItem_SetSize(&text, 0.5f, 0.5f);
        fn_802D3024(&text, 0.5f, 0.5f);
        CMenuItem_SetColor(&text, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_802D8B10(&text, 512.0f);
        fn_802D3DC0(this);
        CMenuItem_Draw(this);
    }
};
// Intro movie thread: plays the movie into a texture on a centred quad until it ends or the stop callback says so. After a disc
// error it reopens the disc, shows the message until the error is gone and starts the movie again.
extern "C" int fn_80238F54(void)
{
    fn_802992A8(1);
    lbl_80405FD4 = BinkOpen(lbl_80405FBC, 0);
    if (!lbl_80405FD4) return 0;
    BinkSetVolume(lbl_80405FD4, 0, (int)(lbl_80405FD0 * 32768.0f));
    int w = lbl_80405FD4->width;
    int h = lbl_80405FD4->height;
    if (lbl_80405FD8) {
        fn_802BF038(lbl_80405FD8, 0);
        lbl_80405FD8 = 0;
    }
    lbl_80405FD8 = fn_802BEF4C();
    if (!lbl_80405FD8) return 0;
    TexDesc desc;
    memset(&desc, 0, sizeof(desc));
    desc.kind = 0x1c;
    desc.w = w;
    desc.h = h;
    fn_802BF5E4(lbl_80405FD8, 0, &desc, 1);
    void* buf = TexBind__GetImageData(lbl_80405FD8);
    int size = TexBind__GetImageSize(lbl_80405FD8);
    TextureStageState__SetupStage(0, 1, lbl_80405FD8, 2, 0, 0, 1);
    if (w < gScreenWidth.w || h < gScreenWidth.h) {
        float x = (float)gScreenWidth.w - (float)w;
        float y = (float)gScreenWidth.h - (float)h;
        x = x / (float)gScreenWidth.w * 0.5f;
        y = y / (float)gScreenWidth.h * 0.5f;
        float x1 = 1.0f - x, y1 = 1.0f - y;
        lbl_803D570C[0].Set(x, y, 0.0f);
        lbl_803D570C[1].Set(x1, y, 0.0f);
        lbl_803D570C[2].Set(x1, y1, 0.0f);
        lbl_803D570C[3].Set(x, y1, 0.0f);
    } else {
        lbl_803D570C[0].Set(0.0f, 0.0f, 0.0f);
        lbl_803D570C[1].Set(1.0f, 0.0f, 0.0f);
        lbl_803D570C[2].Set(1.0f, 1.0f, 0.0f);
        lbl_803D570C[3].Set(0.0f, 1.0f, 0.0f);
    }
    DCFlushRange(lbl_803D570C, sizeof(lbl_803D570C));
    GXInvalidateVtxCache();
    Color col;
    *(U32*)&col = 0;
    lbl_80405FCC = 1;
    col.a = 255;
    int stop;
    for (;;) {
        fn_802B39F8(3, &col, 0);
        GXFlush();
        BinkDoFrame(lbl_80405FD4);
        BinkCopyToBuffer(lbl_80405FD4, buf, w * 4, h, 0, 0, 5);
        DCFlushRange(buf, size);
        GXInvalidateTexAll();
        fn_802B8FE0(5, 0, 4);
        gfxFifoHangCheck(1);
        if (lbl_80405FD4->frame == lbl_80405FD4->frames) {
            BinkClose(lbl_80405FD4);
            lbl_80405FD4 = 0;
            return 0;
        }
        if (lbl_80405FC0) stop = lbl_80405FC0(lbl_80405FC4);
        if (stop) {
            BinkClose(lbl_80405FD4);
            lbl_80405FD4 = 0;
            return 0;
        }
        BinkNextFrame(lbl_80405FD4);
        if (lbl_80405FD4->restarted) {
            DVDFileInfo fi;
            BinkClose(lbl_80405FD4);
            lbl_80405FD4 = 0;
            if (!DVDOpen("opening.bnr", &fi)) return 0;
            if (!DVDReadAsyncPrio(&fi, MemAlloc(0x20, 0x20), 0x20, 0, 0, 2)) {
                DVDClose(&fi);
                return 0;
            }
            VIWaitForRetrace();
            ErrorBox* box = new ErrorBox;
            while (lbl_80405FC8) {
                fn_802B39F8(3, &col, 0);
                fn_8029EBC0();
                CTextItem_SetText(&box->text, lbl_80405FE0(lbl_80405FC8));
                CMenuItem_Draw(box);
                UiAnimator__UpdateAll(33.333335876464844f);
                fn_802D2420();
                fn_8029EBE8();
                gfxFifoHangCheck(1);
            }
            DVDCancel(&fi);
            DVDClose(&fi);
            delete box;
            lbl_80405FD4 = BinkOpen(lbl_80405FBC, 0);
            if (!lbl_80405FD4) return 0;
            BinkSetVolume(lbl_80405FD4, 0, (int)(lbl_80405FD0 * 32768.0f));
            fn_8023960C();
            TextureStageState__SetupStage(0, 1, lbl_80405FD8, 2, 0, 0, 1);
        } else {
            while (BinkWait(lbl_80405FD4)) {}
        }
    }
}
