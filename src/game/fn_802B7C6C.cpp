#include "port/types.h"
extern "C" { int TexBind__GetWidth(int h); int TexBind__GetHeight(int h); int TexBind__GetImageData(int h); void GXSetTexCopySrc(int a, int b, int c, int d); void GXSetTexCopyDst(int a, int b, int c, int d); void GXCopyTex(int a, int b); void GXPixModeSync(void); }
struct G { char pad[6]; U16 h6; char pad2[8]; U32 w10; };
extern "C" G lbl_803DAE68;
extern "C" short TextureMgr__CaptureScreenTexture(void) {
    G* g = &lbl_803DAE68;
    int k = 4;
    unsigned short h = g->h6;
    unsigned short a = TexBind__GetWidth(h);
    unsigned short b = TexBind__GetHeight(h);
    int p = TexBind__GetImageData(h);
    if (!p) return 0;
    if ((g->w10 & 0x3f) == 0x12) k = 3;
    GXSetTexCopySrc(0, 0, a, b);
    GXSetTexCopyDst(a, b, k, 0);
    GXCopyTex(p, 0);
    GXPixModeSync();
    return h;
}
