// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int TexBind__GetWidth(int);
int TexBind__GetHeight(int);
int TexBind__GetImageData(int);
void GXSetTexCopySrc(int, int, int, int);
void GXSetTexCopyDst(int, int, int, int);
void GXCopyTex(int, int);
void GXPixModeSync(void);

typedef struct { char pad[8]; U16 id; U16 padX; S32 flag; } CapDB;
extern CapDB lbl_803DAE68[];

short TextureMgr__CaptureFramebufferTexture(void) {
    CapDB *db = lbl_803DAE68;
    unsigned short id = db->id;
    unsigned short w;
    unsigned short h;
    int p;
    if (id == 0) {
        return 0;
    }
    w = (unsigned short)TexBind__GetWidth(id);
    h = (unsigned short)TexBind__GetHeight(id);
    p = TexBind__GetImageData(id);
    if (p == 0) {
        db->flag = p;
        return 0;
    }
    GXSetTexCopySrc(0, 0, w, h);
    GXSetTexCopyDst(w, h, 4, 0);
    GXCopyTex(TexBind__GetImageData(id), 0);
    GXPixModeSync();
    db->flag = 1;
    return (short)id;
}
}
