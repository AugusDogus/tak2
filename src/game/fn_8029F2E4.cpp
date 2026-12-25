// ppcdiff-run: PPC_RET=fn_8029FAF8=0
// ppcdiff-run: PPC_ARGS=a1=0x12345678,a4=0x1
// ppcdiff-run: PPC_ARGS=a1=0x12345678,a4=0x0
// ppcdiff-run: PPC_ARGS=a4=0x11
// ppcdiff-run: PPC_ARGS=a4=0x13
// ppcdiff-run: PPC_ARGS=a4=0x4
// ppcdiff-run: PPC_ARGS=a4=0x204
// ppcdiff-run: PPC_ARGS=a4=0x200
// ppcdiff-run: PPC_ARGS=a4=0xc
// ppcdiff-run: PPC_RET=fn_8019096C=0 PPC_FEWVALS=2
#include "port/types.h"
#define NO_TEXTURE 0x12345678
struct Quad { float v[12]; };            // 4 positions
struct QuadUV { float v[8]; };           // 4 texture coordinates
struct Colors { U32 c[4]; };              // 4 vertex colours
struct Sprite {
    char pad[8];
    U32 flags;                      // +0x08
    S32 xc;
    U16 tex;                  // +0x10
    U16 x12;
    U16 layer;                // +0x14
    U16 x16;
    S32 handle;                          // +0x18
    unsigned char alpha;                 // +0x1c
    char pad1d[3];
    S32 x20;
    S32 x24;
    Quad posBuf;                         // +0x28
    GP(Quad) pos;                           // +0x58
    QuadUV uvBuf;                        // +0x5c
    GP(QuadUV) uv;                          // +0x7c
    Colors colBuf;                  // +0x80
    GP(Colors) colors;                    // +0x90
};
extern "C" {
extern char lbl_803D6F9C[];              // sprite list
extern QuadUV lbl_803D6AB4;              // default uvs
extern Colors lbl_803A9084;         // default colours (white)
extern GP(char) lbl_803D6FAC[];             // current texture set
Sprite* fn_8029FAF8(void);               // allocate sprite
void fn_801B79F0(char*, Sprite*);        // push head
unsigned short fn_802B7F44(char*, int);  // texture id of entry
int fn_8019096C(const void*, const void*, int);   // memcmp
}
// Create a sprite: texture tex (entry of the current set unless flag 0x200, 0x12345678 = none),
// positions/uvs/colours copied (flags 1/2/4 keep the caller's arrays); returns its handle.
extern "C" int fn_8029F2E4(int tex, unsigned short a, unsigned short layer, unsigned flags, Quad* pos,
                           QuadUV* uv, Colors* col, int x20)
{
    Sprite* s = fn_8029FAF8();
    if (tex != NO_TEXTURE) {
        // nothing left here in retail, but the compare is made before the null check (a stripped debug check?)
    }
    if (!s) return 0;
    fn_801B79F0(lbl_803D6F9C, s);
    if (tex != NO_TEXTURE) tex &= 0xffffff;
    if ((flags & 0x10) || tex == NO_TEXTURE) {
        flags &= ~2;
        uv = &lbl_803D6AB4;
    }
    if (flags & 8) {
        flags &= ~4;
        col = &lbl_803A9084;
        flags |= 0x20;
    }
    s->x20 = x20;
    if (tex == NO_TEXTURE) s->tex = 0;
    else if (flags & 0x200) s->tex = tex;
    else s->tex = fn_802B7F44(lbl_803D6FAC[0], tex);
    s->x12 = a;
    s->layer = layer;
    if (flags & 1) {
        s->pos = pos;
    } else {
        s->pos = &s->posBuf;
        if (pos) s->posBuf = *pos;
    }
    if (flags & 2) {
        s->uv = uv;
    } else {
        s->uv = &s->uvBuf;
        if (uv) s->uvBuf = *uv;
    }
    if (flags & 4) {
        s->colors = col;
    } else {
        s->colors = &s->colBuf;
        if (col) {
            s->colBuf = *col;
            if (!(flags & 0x20) && !fn_8019096C(&col->c[0], &col->c[1], 4) && !fn_8019096C(&col->c[0], &col->c[2], 4)
                && !fn_8019096C(&col->c[0], &col->c[3], 4))
                flags |= 0x20;
        }
    }
    s->flags = flags;
    s->alpha = 0xff;
    return s->handle;
}
